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

//---------------------------------------------------------------------------
inline NiPS2VifDma::NiPS2VifDma(unsigned int uiBlockSize) : 
    NiPS2DmaPacket(uiBlockSize)
{
#ifndef NDEBUG
    m_puiFlush = NULL;
#endif
    m_puqLastBlt = NULL;
}

//---------------------------------------------------------------------------
inline void NiPS2VifDma::SaveFlushPointer()
{
    assert(m_eState == GIF);
    m_puiFlush = &((unsigned int*) m_puqOpenGifADPacket)[2];
}

//---------------------------------------------------------------------------
inline void NiPS2VifDma::RequestInterrupt()
{
    assert(m_puiFlush != NULL);

    *m_puiFlush = NiPS2VifCode::FlushA() | 0x80000000;

#ifndef NDEBUG
    m_puiFlush = NULL;
#endif
}