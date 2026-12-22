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

#include "NiPS2Renderer.h"
#include "NiPS2GifTag.h"
#include "NiPS2Macros.h"
#include "NiPS2RenderedTextureData.h"

#include <NiPixelData.h>
#include <NiRenderedTexture.h>

//---------------------------------------------------------------------------
NiPixelData* NiPS2Renderer::TakeScreenShot(
    const NiRect<unsigned int>* pkScreenRect)
{
    NiRect<unsigned int> kRect;

    // If no rectangle specified, capture entire screen.
    if (pkScreenRect == NULL)
    {
        kRect.m_left = 0;
        kRect.m_right = m_kRenderData.GetWidth() - 1;
        kRect.m_bottom = m_kRenderData.GetHeight() - 1;
        kRect.m_top = 0;
        pkScreenRect = &kRect;
    }
    else
    {
        kRect = *pkScreenRect;
    }

    unsigned int uiWidth = kRect.m_right - kRect.m_left + 1;
    unsigned int uiHeight = kRect.m_bottom - kRect.m_top + 1;
    unsigned int uiBitsPerPixel, auiMask[4];

    if (m_uiBackFBPSM == SCE_GS_PSMCT32)
    {
        uiBitsPerPixel = 32;
        auiMask[0] = 0xff;
        auiMask[1] = 0xff00;
        auiMask[2] = 0xff0000;
        auiMask[3] = 0xff000000;
    }
    else if (m_uiBackFBPSM == SCE_GS_PSMCT24)
    {
        uiBitsPerPixel = 24;
        auiMask[0] = 0xff;
        auiMask[1] = 0xff00;
        auiMask[2] = 0xff0000;
        auiMask[3] = 0;
    }
    else
    {
        assert(m_uiBackFBPSM == SCE_GS_PSMCT16 ||
            m_uiBackFBPSM == SCE_GS_PSMCT16S);
        uiBitsPerPixel = 16;
        auiMask[0] = 0x1f;
        auiMask[1] = (0x1f << 5);
        auiMask[2] = (0x1f << 10);
        auiMask[3] = 0;
    }

    // Convert back buffer page address to block address:
    unsigned int uiSBP = m_auiFBP[m_uiBackBuffer] * 32;

    NiPixelFormat kFormat(auiMask[0], auiMask[1], auiMask[2], auiMask[3],
        uiBitsPerPixel);
    NiPixelData* pkPixelData = new NiPixelData(uiWidth, uiHeight, kFormat);
    unsigned char* pucPixels = pkPixelData->GetPixels();

    GetVRAM(kRect.m_left, kRect.m_top, uiWidth, uiHeight, m_uiBackFBPSM,
        uiSBP, m_uiBackFBW, pucPixels);

    return pkPixelData;
}

//---------------------------------------------------------------------------
// Return value contains the rendered texture. If pkPixelData is not NULL, 
// its dimensions determine the size of the transfer, and it
// must have a pixel format that is compatible with pkTexture's format. 
// If pkPixelData is NULL, this function allocates an NiPixelData of 
// the correct pixel format and with width equal to pkTexture's width minus
// uiLeft and height equal to pkTexture's height minus uiTop. In either
// case, the app must see to it that the returned NiPixelData is eventually
// freed.

NiPixelData* NiPS2Renderer::GetRenderedTexture(
    const NiRenderedTexture* pkTexture, NiPixelData* pkPixelData,
    unsigned int uiLeft, unsigned int uiTop)
{
    assert(pkTexture != NULL);

    NiPS2RenderedTextureData* pkTextureData =
        (NiPS2RenderedTextureData*) pkTexture->GetRendererData();
    const NiPixelFormat* pkSrcFormat = pkTextureData->GetPixelFormat();
    unsigned int uiSrcWidth = pkTexture->GetWidth();

    if (pkPixelData == NULL)
    {
        unsigned int uiSrcHeight = pkTexture->GetHeight();
        assert(uiSrcWidth > uiLeft);
        assert(uiSrcHeight > uiTop);

        pkPixelData = new NiPixelData(uiSrcWidth - uiLeft,
            uiSrcHeight - uiTop, *pkSrcFormat);
    }

    const NiPixelFormat& kDstFormat = pkPixelData->GetPixelFormat();
    unsigned int uiDstBPP = kDstFormat.GetBitsPerPixel();

    // Make sure format of pkPixelData and pkTexture are compatible.
#ifdef _DEBUG
    unsigned int uiSrcBPP = pkSrcFormat->GetBitsPerPixel();
    assert(uiSrcBPP == 16 && uiDstBPP == 16 ||
        (uiSrcBPP == 24 || uiSrcBPP == 32) &&
        (uiDstBPP == 24 || uiDstBPP == 32));
#endif

    unsigned int uiPSM;

    switch (uiDstBPP)
    {
        case 32:
            uiPSM = SCE_GS_PSMCT32;
            break;
        case 24:
            uiPSM = SCE_GS_PSMCT24;
            break;
        default:
            uiPSM = pkTextureData->GetPSM();
            break;
    }

    unsigned int uiDstWidth = pkPixelData->GetWidth();
    unsigned int uiDstHeight = pkPixelData->GetHeight();
    unsigned int uiSBP = pkTextureData->GetAddress();
    unsigned int uiSBW = uiSrcWidth / 64;
    unsigned char* pucPixels = pkPixelData->GetPixels();

    GetVRAM(uiLeft, uiTop, uiDstWidth, uiDstHeight, uiPSM, uiSBP, uiSBW,
        pucPixels);

    return pkPixelData;
}

enum
{
    MAX_DMA_QWC = 65535
};

//---------------------------------------------------------------------------
void NiPS2Renderer::GetVRAM(unsigned int uiLeft, unsigned int uiTop,
    unsigned int uiWidth, unsigned int uiHeight, unsigned int uiPSM,
    unsigned int uiSBP, unsigned int uiSBW, unsigned char* pucPixels)
{
    unsigned int uiQWC;
    unsigned int uiPixels = uiWidth * uiHeight;
    unsigned int uiBytesPerLine;

    if (uiPSM == SCE_GS_PSMCT32)
    {
        assert((uiPixels % 4) == 0);
        uiQWC = uiPixels / 4;
        uiBytesPerLine = 4 * uiWidth;
    }
    else if (uiPSM == SCE_GS_PSMCT24)
    {
        assert((uiPixels % 16) == 0);
        uiQWC = uiPixels * 3 / 16;
        uiBytesPerLine = 3 * uiWidth;
    }
    else
    {
        assert((uiPixels % 8) == 0);
        assert(uiPSM == SCE_GS_PSMCT16 || uiPSM == SCE_GS_PSMCT16S);
        uiQWC = uiPixels / 8;
        uiBytesPerLine = 2 * uiWidth;
    }

    if (uiQWC <= MAX_DMA_QWC)
    {
        GetVRAM(uiLeft, uiTop, uiWidth, uiHeight, uiPSM, uiSBP, uiSBW,
            pucPixels, uiQWC);
    }
    else
    {
        assert((uiBytesPerLine % 16) == 0);
        unsigned int uiQuadsPerLine = uiBytesPerLine / 16;
        assert(uiQuadsPerLine <= MAX_DMA_QWC);

        unsigned int uiPacketHeight = MAX_DMA_QWC / uiQuadsPerLine;
        unsigned int uiPacketTop = uiTop;
        unsigned int uiPacketQWC = uiQuadsPerLine * uiPacketHeight;

        while (uiQWC > 0)
        {
            if (uiQWC < uiPacketQWC)
            {
                uiPacketQWC = uiQWC;
                uiPacketHeight = uiHeight;
            }

            GetVRAM(uiLeft, uiPacketTop, uiWidth, uiPacketHeight, uiPSM,
                uiSBP, uiSBW, pucPixels, uiPacketQWC);

            uiQWC -= uiPacketQWC;
            pucPixels += 16 * uiPacketQWC;
            uiHeight -= uiPacketHeight;
            uiPacketTop += uiPacketHeight;
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::GetVRAM(unsigned int uiLeft, unsigned int uiTop,
    unsigned int uiWidth, unsigned int uiHeight, unsigned int uiPSM,
    unsigned int uiSBP, unsigned int uiSBW, unsigned char* pucPixels,
    unsigned int uiQWC)
{
    // This function is based on code from George Bain's store_vram sample
    // program.

    assert(uiQWC <= MAX_DMA_QWC);

    u_long128 auqData[7];

    auqData[0] = NiQuad(
        NiPS2VifCode::Direct(6),
        NiPS2VifCode::FlushA(),
        NiPS2VifCode::Nop(),
        NiPS2VifCode::Nop());

    auqData[1] = NiPS2GifTag(1, 5, SCE_GIF_PACKED, 1, SCE_GIF_PACKED_AD);

    unsigned long ulBitBltBuf =
        SCE_GS_SET_BITBLTBUF(uiSBP, uiSBW, uiPSM, 0, 0, 0);
    auqData[2] = NiPS2ADRegister(ulBitBltBuf, SCE_GS_BITBLTBUF);

    unsigned long ulTrxPos = SCE_GS_SET_TRXPOS(uiLeft, uiTop, 0, 0, 0);
    auqData[3] = NiPS2ADRegister(ulTrxPos, SCE_GS_TRXPOS);

    unsigned long ulTrxReg = SCE_GS_SET_TRXREG(uiWidth, uiHeight);
    auqData[4] = NiPS2ADRegister(ulTrxReg, SCE_GS_TRXREG);

    auqData[5] = NiPS2ADRegister(0, SCE_GS_FINISH);

    auqData[6] = NiPS2ADRegister(SCE_GS_SET_TRXDIR(1), SCE_GS_TRXDIR);

    // Mask FINISH event interrupts. Save IMR.
    unsigned long ulPrevIMR = sceGsPutIMR(sceGsGetIMR() | GS_IMR_FINISHMSK_M);

    // Enable FINISH event.
    DPUT_GS_CSR(GS_CSR_FINISH_M);

    FlushCache(WRITEBACK_DCACHE);

    NiPS2Dma::Wait1();
    NiPS2Dma::NormalSend1(7, auqData);
    asm __volatile__("sync.l");
    NiPS2Dma::Wait1();

    // Wait for FINISH event.
    while ((DGET_GS_CSR() & GS_CSR_FINISH_M) == 0)
    {
    }

    // Set VIF1 FIFO Direction: VIF1 -> memory
    *VIF1_STAT = VIF1_STAT_FDR_M;

    // Set GS bus direction: local -> host
    DPUT_GS_BUSDIR(GS_BUSDIR_DIR_M);

    FlushCache(WRITEBACK_DCACHE);

    assert(uiQWC <= MAX_DMA_QWC);

    // Start DMA transfer to memory
    NiPS2Dma::NormalSend1ToMem(uiQWC, pucPixels);
    
    // The bc0f method does not seem to work for DMA transfers to memory, so
    // use of this call assumes that Wait1 does not use that method:
    NiPS2Dma::Wait1();

    // Set VIF1 FIFO direction: memory -> VIF1
    *VIF1_STAT = 0;

    // Set GS  bus direction: host -> local
    DPUT_GS_BUSDIR(0);

    // Restore IMR.
    sceGsPutIMR(ulPrevIMR);
}