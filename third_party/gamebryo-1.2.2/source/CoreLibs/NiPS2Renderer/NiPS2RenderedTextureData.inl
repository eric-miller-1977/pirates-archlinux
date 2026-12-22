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
inline bool NiPS2RenderedTextureData::IsLoaded() const
{
    return m_kTxfrData.GetAddress() != 0;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderedTextureData::GetWidth() const
{
    return m_pkTexture->GetWidth();
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderedTextureData::GetHeight() const
{
    return m_pkTexture->GetHeight();
}

//---------------------------------------------------------------------------
inline const NiPixelFormat* NiPS2RenderedTextureData::GetPixelFormat() const
{
    return &m_kPixelFormat;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderedTextureData::GetAddress() const
{
    return m_kTxfrData.GetAddress();
}
