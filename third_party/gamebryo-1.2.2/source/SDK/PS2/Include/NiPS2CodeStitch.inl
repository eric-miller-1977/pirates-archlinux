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
inline void NiPS2CodeStitch::AddCode(NiPS2DmaTag *pkTag, NiPS2DmaPacket& kDma)
{
    // pkTag points to a NEXT tag. Create a REF tag that transfers the same
    // data. Since we use TTE mode, we have to copy the upper 64 bits of 
    // pkTag.

    u_long128 uqTag = NiQuad(((unsigned long *) pkTag)[1],
        NiPS2DmaTag(pkTag->GetQWC(), NiPS2DmaTag::REF, &pkTag[1]));
    kDma.AddTag(uqTag);
}

//---------------------------------------------------------------------------
inline void NiPS2CodeStitch::BeginPrimitive(bool bClipBuffer,
    NiPS2DmaPacket& kDma)
{
    if (m_bClipBuffer != bClipBuffer)
    {
        AddCode((&g_pkCalcDataAddrTag)[bClipBuffer], kDma);
        m_bClipBuffer = bClipBuffer;
    }
}

//---------------------------------------------------------------------------
inline void NiPS2CodeStitch::PatchLightCode(bool bUseSource,
    NiPS2DmaPacket& kDma)
{
    if (m_bUseSource != bUseSource)
    {
        NiPS2DmaTag *pkTag;

        pkTag = (&g_pkPatchLightTags)[bUseSource];
        AddCode(pkTag, kDma);
        m_bUseSource = bUseSource;
    }
}

//---------------------------------------------------------------------------
inline void NiPS2CodeStitch::PatchSkinCode(bool bCompressedNormals,
    NiPS2DmaPacket& kDma)
{
    if (m_bSkinCompressedNormals != bCompressedNormals)
    {
        NiPS2DmaTag *pkTag = (&g_pkPatchSkinTags)[bCompressedNormals];
        AddCode(pkTag, kDma);
        m_bSkinCompressedNormals = bCompressedNormals;
    }
}

//---------------------------------------------------------------------------
inline void NiPS2CodeStitch::PatchProjectFogCode(bool bTex,
    NiPS2DmaPacket& kDma)
{
    if (bTex != m_bFogTex)
    {
        m_bFogTex = bTex;
        AddCode(m_bFogTex ? &g_kProjScale128Tag : &g_kProjScale255Tag, kDma);
    }
}
