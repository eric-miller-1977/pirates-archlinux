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
inline NiPS2TextureData::NiPS2TextureData(NiTexture* pkTexture) :
    NiTexture::RendererData(pkTexture), m_ucIsThreePass(0)
{
    /* */
}

//---------------------------------------------------------------------------
inline bool NiPS2TextureData::GetIsThreePass() const
{
    return m_ucIsThreePass;
}

//---------------------------------------------------------------------------
inline void NiPS2TextureData::SetFilterFlag(
    NiTexturingProperty::FilterMode eFilterMode)
{
    m_ucFilterFlag = ms_auiNiFilterToSce[eFilterMode];
}

//---------------------------------------------------------------------------
inline unsigned char NiPS2TextureData::GetSceTexFunc(
    NiTexturingProperty::ApplyMode eApplyMode)
{
    return ms_aucNiApplyToSce[eApplyMode];
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2TextureData::GetWidthLog() const
{
    return m_uiLogWidth;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2TextureData::GetHeightLog() const
{
    return m_uiLogHeight;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2TextureData::GetPSM() const
{
    return m_ucPSM;
}
