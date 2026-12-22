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

#include "NiPS2VifDma.h"

#include "NiPS2Dma.h"
#include "NiPS2DmaTag.h"
#include "NiPS2GifTag.h"
#include "NiPS2Macros.h"

u_long128 NiPS2VifDma::ms_auqNop[24] =
{
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0
};

//---------------------------------------------------------------------------
void NiPS2VifDma::OpenGifADPacket()
{
#ifndef NDEBUG
    assert(m_eState == DMA);
    m_eState = GIF;
#endif

    m_puqOpenGifADPacket = m_puqCurrentQuad;

    // Skip two quadwords:
    // One for vif codes (NOP,NOP,FLUSH,DIRECT).
    // One for giftag.
    m_puqCurrentQuad += 2;
    m_uiAvailQWC -= 2;
}

//---------------------------------------------------------------------------
void NiPS2VifDma::CloseGifADPacket(unsigned int uiFlush)
{
#ifndef NDEBUG
    assert(m_eState == GIF);
    m_eState = DMA;
#endif

    unsigned int uiQuads = m_puqCurrentQuad - m_puqOpenGifADPacket;

    m_puqOpenGifADPacket[0] = NiQuad(
        NiPS2VifCode::Direct(uiQuads - 1),
        uiFlush,
        NiPS2VifCode::Nop(), 
        NiPS2VifCode::Nop());
    
    m_puqOpenGifADPacket[1] = NiPS2GifTag(1, uiQuads - 2, SCE_GIF_PACKED, 1,
        SCE_GIF_PACKED_AD);
}

//---------------------------------------------------------------------------
void NiPS2VifDma::RequestBlt()
{
    Need(2);

    if (m_puqCurrentQuad == m_puqLastBlt)
    {
        // This interrupt starts the Blt.
        *m_puiFlush = NiPS2VifCode::FlushA() | 0x80000000;
    }
    else
    {
        // Don't use m_puiFlush to request the interrupt
        // because unlike texture transfers, ImageBlt cannot be done in 
        // parallel with the previous rendering operation. We have to make
        // sure the previous rendering operation completes before the
        // ImageBlt starts.

        AddQuad(NiQuad(
            NiPS2VifCode::Nop(),
            NiPS2VifCode::FlushA() | 0x80000000,
            NiPS2DmaTag(24, NiPS2DmaTag::REF, ms_auqNop)));
    }


    AddQuad(NiQuad(
        NiPS2VifCode::Nop(),
        NiPS2VifCode::Nop(),        
        NiPS2DmaTag(24, NiPS2DmaTag::REF, ms_auqNop)));

    m_puqLastBlt = m_puqCurrentQuad;
    m_puiFlush = &((unsigned int *) m_puqCurrentQuad)[-2];
}

//---------------------------------------------------------------------------
void NiPS2VifDma::InsertPurgeStall()
{
    AddRefTag(24, ms_auqNop);
    m_puiFlush = &((unsigned int *) m_puqCurrentQuad)[-2];
}

//---------------------------------------------------------------------------
void NiPS2VifDma::Send()
{
    NiPS2Dma::ChainSendTTE1(m_apkHead[m_ucWhich]->m_puqData);
    StartNewTransfer(true);
#ifndef NDEBUG
    m_puiFlush = NULL;
#endif
    m_puqLastBlt = NULL;
}

//---------------------------------------------------------------------------
void NiPS2VifDma::Reset()
{
    StartNewTransfer(false);
#ifndef NDEBUG
    m_puiFlush = NULL;
#endif
    m_puqLastBlt = NULL;
}
