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
inline NiPS2PrePackedPass *NiPS2PrePackedBuffers::GetPasses(bool bClip) const
{
    return m_pkPass[bClip];
}

//---------------------------------------------------------------------------
inline NiPS2PrePackedPass *NiPS2PrePackedBuffers::GetPass(
    unsigned int uiTexture, bool bClip) const
{
    assert(uiTexture < m_ucPassCount);
    return &m_pkPass[bClip][uiTexture];
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PrePackedBuffers::GetMaxStripLengthSum() const
{
    return m_uiMaxStripLengthSum;
}

//---------------------------------------------------------------------------
inline unsigned short NiPS2PrePackedBuffers::GetPassCount() const
{
    return m_ucPassCount;
}

//---------------------------------------------------------------------------
inline bool NiPS2PrePackedBuffers::TagsAreValid(bool bClip) const
{
    return m_aucValid[bClip];
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedBuffers::ValidateTags(bool bClip)
{
    m_aucValid[bClip] = true;
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedBuffers::InvalidateTags()
{
    m_aucValid[0] = m_aucValid[1] = false;
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedBuffers::SetStamp(unsigned int uiStamp)
{
    m_uiFrameStamp = uiStamp;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PrePackedBuffers::GetStamp() const
{
    return m_uiFrameStamp;
}

//---------------------------------------------------------------------------
inline const NiPS2VertexFormat& NiPS2PrePackedBuffers::GetVertexFormat() const
{
    return m_kVertexFormat;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PrePackedBuffers::GetBase(bool bClip) const
{
    return m_auiBase[bClip];
}

//---------------------------------------------------------------------------
inline bool NiPS2PrePackedBuffers::Matches(bool bClip, unsigned int uiBase)
    const
{
    return m_auiBase[bClip] >= uiBase;
}