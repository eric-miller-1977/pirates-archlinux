// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

#include "NiPS2VramTxfr.h"

#include "NiPS2DmaTag.h"
#include "NiPS2GifDma.h"
#include "NiPS2GifTag.h"
#include "NiPS2Macros.h"
#include <NiMath.h>
#include <libgraph.h>

unsigned int NiPS2VramTxfr::ms_uiIPUImages = 0;
int NiPS2VramTxfr::ms_iDma2Hid;
unsigned int NiPS2VramTxfr::ms_uiImages = 0;
unsigned int NiPS2VramTxfr::ms_uiQWC = 0;

//----------------------------------------------------------------------------
NiPS2VramTxfr::~NiPS2VramTxfr()
{
    if (m_ucFormat != NORMAL)
    {
        delete[] m_puqGifPacket;
        DeleteSema(m_sSema);

        // Decrement IPU count and disable DMA handler is there are no more
        // IPU-generated images.
        
        if (--ms_uiIPUImages == 0)
        {
            // Disable DMA channel 2 handler.
            int iHandlers = RemoveDmacHandler(DMAC_GIF, ms_iDma2Hid);
            assert(iHandlers >= 0);
            
            if (iHandlers == 0)
            {
                DisableDmac(DMAC_GIF);
            }
        }
    }
}

//----------------------------------------------------------------------------
void NiPS2VramTxfr::Fill(const unsigned char* pucPixels, 
    unsigned int uiImageWidth, unsigned int uiImageHeight, 
    unsigned int uiBitsPP)
{
    m_ulTrxReg = SCE_GS_SET_TRXREG(uiImageWidth, uiImageHeight);
    m_pucPixelData = pucPixels;

    // Calculate transfer size in QUADWORDS
    unsigned int uiArea = uiImageWidth * uiImageHeight;
    unsigned int uiByteEls;

    uiByteEls = uiArea * uiBitsPP / 8;

    // Div by 16 to convert to quadwords
    m_uiTransferQWC = (uiByteEls + 15) >> 4; 

    if (m_uiTransferQWC > MAX_QWC)
    {
        unsigned int uiBRowStride = uiImageWidth * uiBitsPP / 8;
        
        assert((uiBRowStride & 0xf) == 0);
        unsigned int uiQWRowStride = uiBRowStride >> 4;
        unsigned int uiNumRows = MAX_QWC / uiQWRowStride;
        m_usPartialTransferQWC = uiQWRowStride * uiNumRows;
    }
    else
    {
        m_usPartialTransferQWC = m_uiTransferQWC;
    }
}

//----------------------------------------------------------------------------
void NiPS2VramTxfr::SetIPU(unsigned int uiWidth, unsigned int uiHeight,
    bool bColumnMajor)
{
    assert(m_ucFormat == NORMAL);
    assert(uiWidth >= 16 && (uiWidth % 16) == 0);
    assert(uiHeight >= 16 && (uiHeight % 16) == 0);

    unsigned int uiRowsPerBlock;

    if (bColumnMajor)
    {
        uiRowsPerBlock = uiHeight;
        m_ucFormat = IPU_COLUMN_MAJOR;
    }
    else
    {
        uiRowsPerBlock = 16;
        m_ucFormat = IPU_ROW_MAJOR;
    }
    unsigned int uiMBX = uiWidth / 16;
    unsigned int uiMBY = uiHeight / uiRowsPerBlock;
    unsigned int uiBlocks = uiMBX * uiMBY;
    u_long128* puqGifPacket = m_puqGifPacket = new u_long128[6 * uiBlocks + 1];

    unsigned int uiBytesPerPixel = 16 * m_uiTransferQWC / (uiWidth * uiHeight);
    unsigned int uiQuadsPerBlock = uiRowsPerBlock * uiBytesPerPixel;
    const unsigned char* pucPixels = m_pucPixelData;

    for (unsigned int j = 0; j < uiMBY; j++)
    {
        for (unsigned int i = 0; i < uiMBX; i++)
        {
            puqGifPacket[0] = NiPS2DmaTag(4, NiPS2DmaTag::CNT);
            puqGifPacket[1] = NiPS2GifTag(0, 2, SCE_GIF_PACKED, 1,
                SCE_GIF_PACKED_AD);
            puqGifPacket[2] = NiPS2ADRegister(SCE_GS_SET_TRXPOS(0, 0, 16 * i,
                16 * j, 0), SCE_GS_TRXPOS);
            puqGifPacket[3] = NiPS2ADRegister(SCE_GS_SET_TRXDIR(0),
                SCE_GS_TRXDIR);
            puqGifPacket[4] = NiPS2GifTag(0, uiQuadsPerBlock, SCE_GIF_IMAGE,
                0, 0);
            puqGifPacket[5] = NiPS2DmaTag(uiQuadsPerBlock, NiPS2DmaTag::REF,
                pucPixels);
            pucPixels += 16 * uiQuadsPerBlock;
            puqGifPacket += 6;
        }
    }
    
    // Setting the IRQ bit on the REF tag for the last block will cause
    // the D2_TADR register to point to the last tag in puqGifPacket (the RET
    // tag) when the DMAC interrupt handler is called. We'll stuff the 
    // "this" pointer into the unused bits of that tag so the interrupt
    // handler can decrement the transfer count and signal the semaphore
    // when the transfer count reaches 0.
    
    ((NiPS2DmaTag*) &puqGifPacket[-1])->SetIRQ();

    puqGifPacket[0] = NiQuad((unsigned long) this,
        NiPS2DmaTag(0, NiPS2DmaTag::RET));
    m_usTransferCount = 0;

    SemaParam kSema;
    kSema.initCount = 1;
    kSema.maxCount = USHRT_MAX;
    m_sSema = CreateSema(&kSema);
    assert(m_sSema != -1);

    if (ms_uiIPUImages++ == 0)
    {
        // Enable channel 2 DMA handler
        ms_iDma2Hid = AddDmacHandler2(DMAC_GIF, Dma2Handler, 0, NULL);
        assert(ms_iDma2Hid >= 0);
        EnableDmac(DMAC_GIF);
    }
}

//----------------------------------------------------------------------------
void NiPS2VramTxfr::Wait()
{
    assert(m_ucFormat != NORMAL);

    if (m_usTransferCount > 0)
    {
        // Image has been transferred since last call to this function.
        // Wait for the GIF DMA interrupt handler (NiPS2VramTxfr::Dma2Handler)
        // to signal the semaphore.
        
        WaitSema(m_sSema);
    }
    else
    {
        // The image might have been transferred last frame. If it was
        // transferred, the transfer(s) is(are) complete, and we need to
        // decrement the semaphore. If it wasn't transferred, a call to
        // WaitSema would never return, but a call to PollSema is harmless.
        // (Interrupt handlers run with interrupts disabled, so the decrement
        // of m_usTransferCount and the signal of the semaphore in
        // NiPS2VramTxfr::Dma2Handler can be considered atomic. If that was
        // not the case, a problem would arise if this code executed after
        // the decrement of m_usTransferCount but before the semaphore was
        // signalled.)

        PollSema(m_sSema);
    }
}

//----------------------------------------------------------------------------
void NiPS2VramTxfr::Transfer(NiPS2GifDma& kGifDma, unsigned long ulBitBltBuf,
    unsigned long ulTrxPos)
{
    if (m_ucFormat == NORMAL)
    {
        kGifDma.OpenTag(6);
        kGifDma.AddQuad(NiPS2GifTag(0, 4, SCE_GIF_PACKED, 1,
            SCE_GIF_PACKED_AD));
        kGifDma.AddADQuad(ulTrxPos, SCE_GS_TRXPOS);
        kGifDma.AddADQuad(ulBitBltBuf,SCE_GS_BITBLTBUF);
        kGifDma.AddADQuad(m_ulTrxReg, SCE_GS_TRXREG);
        kGifDma.AddADQuad(SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
        
        if (m_uiTransferQWC > MAX_QWC)
        {
            const unsigned char* pcCurrDataPtr = m_pucPixelData;
            unsigned int uiQWC = m_uiTransferQWC;
            unsigned int uiTransQWC = m_usPartialTransferQWC;
            for (;;)
            {
                uiTransQWC = NiMin((int) uiTransQWC, (int) uiQWC);
                kGifDma.AddQuad(
                    NiPS2GifTag(0, uiTransQWC, SCE_GIF_IMAGE, 0, 0));
                kGifDma.CloseCntTag();
                kGifDma.AddRefTag(uiTransQWC, pcCurrDataPtr);
                pcCurrDataPtr += (uiTransQWC << 4);
                uiQWC -= uiTransQWC;
                
                if (uiQWC == 0)
                    break;
                
                kGifDma.OpenTag(1);
            }
        }
        else
        {
            kGifDma.AddQuad(NiPS2GifTag(0, m_uiTransferQWC, SCE_GIF_IMAGE, 0,
                0));
            kGifDma.CloseCntTag();
            kGifDma.AddRefTag(m_uiTransferQWC, m_pucPixelData);
        }
    }
    else
    {
        kGifDma.OpenTag(3);
        kGifDma.AddQuad(NiPS2GifTag(0, 2, SCE_GIF_PACKED, 1,
            SCE_GIF_PACKED_AD));
        kGifDma.AddADQuad(ulBitBltBuf, SCE_GS_BITBLTBUF);
        kGifDma.AddADQuad(SCE_GS_SET_TRXREG(16, 1024), SCE_GS_TRXREG);
        kGifDma.CloseCallTag(m_puqGifPacket);
        m_usTransferCount++;
    }

    ms_uiImages++;
    ms_uiQWC += m_uiTransferQWC;
}

//---------------------------------------------------------------------------
int NiPS2VramTxfr::Dma2Handler(int iCh, void* pvArg, void* pvAddr)
{
    unsigned int uiCHCR = DGET_D2_CHCR();

    if (uiCHCR & (1 << 31)) // check IRQ bit
    {
        // D2_TADR holds the address of a DMA tag. In NiPS2VramTxfr::SetIPU,
        // we stuffed a pointer into the unused bits of that DMA tag.
        // Extract that pointer.

        unsigned int* puiMem = (unsigned int*) DGET_D2_TADR();
        NiPS2VramTxfr* pkTxfr = (NiPS2VramTxfr*) puiMem[2];

        // Now decrement the transfer count and signal the semaphore if the
        // transfer count has reached 0.

        if (--pkTxfr->m_usTransferCount == 0)
        {
            iSignalSema(pkTxfr->m_sSema);
        }

        // restart DMA
        DPUT_D2_CHCR(uiCHCR | D_CHCR_STR_M); 
    }

    ExitHandler();
    return 0;
}

