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
inline NiPS2VramTxfr* NiPS2SourceTextureData::SetIPU(bool bColumnMajor)
{
    assert(m_pkMip != NULL);

    m_pkMip[0].SetIPU(m_spRendPixelData->GetWidth(),
        m_spRendPixelData->GetHeight(), bColumnMajor);
    return &m_pkMip[0];
}

//---------------------------------------------------------------------------
inline bool NiPS2SourceTextureData::IsLoaded() const
{
    assert(m_pkMip != NULL);

    return m_pkMip[0].GetAddress() != 0;
}

//---------------------------------------------------------------------------
inline NiPixelData* NiPS2SourceTextureData::GetPixelData() const
{
    return m_spRendPixelData;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2SourceTextureData::GetWidth() const
{
    if (m_spRendPixelData)
        return m_spRendPixelData->GetWidth();
    else
        return 0;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2SourceTextureData::GetHeight() const
{
    if (m_spRendPixelData)
        return m_spRendPixelData->GetHeight();
    else
        return 0;
}

//---------------------------------------------------------------------------
inline const NiPixelFormat* NiPS2SourceTextureData::GetPixelFormat() const
{
    if (m_spRendPixelData)
        return &(m_spRendPixelData->GetPixelFormat());
    else
        return 0;
}

//---------------------------------------------------------------------------
inline bool NiPS2SourceTextureData::IsMipMapped() const
{
    return (m_uiNumMipMapLevels > 0 && m_ucFilterFlag > SCE_GS_LINEAR);
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2SourceTextureData::GetStamp() const
{
    return m_uiStamp;
}

//---------------------------------------------------------------------------
inline void NiPS2SourceTextureData::SetStamp(unsigned int uiStamp)
{
    m_uiStamp = uiStamp;
}

//---------------------------------------------------------------------------
inline unsigned char NiPS2SourceTextureData::GetPaletteOffset(bool bMip) const
{
    return m_aucPaletteOffset[bMip];
}

//---------------------------------------------------------------------------
inline void NiPS2SourceTextureData::SetPaletteOffset(bool bMip,
    unsigned char ucPaletteOffset)
{
    m_aucPaletteOffset[bMip] = ucPaletteOffset;
}

//---------------------------------------------------------------------------
inline bool NiPS2SourceTextureData::CompareMipLevel(unsigned int uiMipSkip)
    const
{
    return uiMipSkip < m_uiMipSkip;
}