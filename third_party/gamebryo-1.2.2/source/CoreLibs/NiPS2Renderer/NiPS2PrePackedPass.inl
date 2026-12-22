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
inline u_long128* NiPS2PrePackedPass::GetDmaData() const
{
    return m_puqData;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PrePackedPass::GetPointPacketSize(bool bPackRGBA)
{
    return 6 + bPackRGBA;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PrePackedPass::GetLinesPacketSize(bool bPackRGBA,
    bool bPackTex)
{
    return 5 + bPackRGBA + bPackTex;
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedPass::SetTexRangeInv(const NiPoint2& kTexRangeInv)
{
    m_kTexRangeInv = kTexRangeInv;
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedPass::GetTexRangeInv(NiPoint2& kTexRangeInv) const
{
    kTexRangeInv = m_kTexRangeInv;
}

//---------------------------------------------------------------------------
inline void NiPS2PrePackedPass::CopyTexRangeInv(
    const NiPS2PrePackedPass* pkSrc)
{
    m_kTexRangeInv = pkSrc->m_kTexRangeInv;
}