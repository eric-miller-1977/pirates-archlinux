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
inline unsigned int NiPS2BltSourceData::GetWidth() const
{
    assert(m_spRendPixelData != NULL);
    return m_spRendPixelData->GetWidth();
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2BltSourceData::GetHeight() const
{
    assert(m_spRendPixelData != NULL);
    return m_spRendPixelData->GetHeight();
}

//---------------------------------------------------------------------------
inline NiPS2VramTxfr* NiPS2BltSourceData::SetIPU(bool bColumnMajor)
{
    m_kTxfrData.SetIPU(m_spRendPixelData->GetWidth(),
        m_spRendPixelData->GetHeight(), bColumnMajor);
    return &m_kTxfrData;
}

//---------------------------------------------------------------------------
inline void NiPS2BltSourceData::DoBlt(NiPS2GifDma& kGifDma,
    unsigned int uiDestX, unsigned int uiDestY, unsigned int uiFBP,
    unsigned int uiFBW)
{
    unsigned long ulBitBltBuf = 
        SCE_GS_SET_BITBLTBUF(0, 0, 0, 32 * uiFBP, uiFBW, m_ucPSM);
    m_kTxfrData.Blt(kGifDma, ulBitBltBuf, uiDestX, uiDestY,
        GetWidth(), GetHeight());
}

