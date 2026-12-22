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
inline NiSkinInstance::NiSkinInstance(NiSkinData* pkSkinData,
    NiAVObject* pkRootParent, NiAVObject** ppkBones)
    : m_spSkinData(pkSkinData), m_pkRootParent(pkRootParent), 
    m_ppkBones(ppkBones), m_uiFrameID(UINT_MAX)
{
    assert(pkSkinData != NULL);
    assert(pkRootParent != NULL);
    assert(ppkBones != NULL);
    m_pkBoneMatrices = NULL;
}

//---------------------------------------------------------------------------
inline NiSkinInstance::NiSkinInstance()
    : m_spSkinData(0), m_pkRootParent(0), m_ppkBones(0), m_uiFrameID(UINT_MAX)
{
    // Used for streaming: All members will be initialized by LoadBinary.
    // Used for cloning: All members will be initialized by CopyMembers and
    // ProcessClone.
    m_pkBoneMatrices = NULL;
}

//---------------------------------------------------------------------------
inline NiSkinData* NiSkinInstance::GetSkinData() const
{
    return m_spSkinData;
}

//---------------------------------------------------------------------------
inline NiAVObject* NiSkinInstance::GetRootParent() const
{
    return m_pkRootParent;
}

//---------------------------------------------------------------------------
inline NiAVObject*const* NiSkinInstance::GetBones() const
{
    return m_ppkBones;
}

//---------------------------------------------------------------------------
inline NiSkinPartition* NiSkinInstance::GetSkinPartition() const
{
    return m_spSkinPartition;
}

//---------------------------------------------------------------------------
inline void NiSkinInstance::Deform(const NiGeometryData* pkModelData,
    NiPoint3* pkDstVertex, NiPoint3* pkDstNormal, NiPoint3* pkDstBinormal,
    NiPoint3* pkDstTangent, unsigned int uiStride) const
{
    assert(pkDstBinormal == NULL);
    assert(pkDstTangent == NULL);

    Deform(pkModelData->GetVertices(), pkModelData->GetNormals(),
        pkModelData->GetVertexCount(), pkDstVertex, pkDstNormal, NULL, NULL,
        uiStride);
}

//---------------------------------------------------------------------------
inline void NiSkinInstance::SetRootParent(NiAVObject* pkRootParent)
{
    m_pkRootParent = pkRootParent;
}

//---------------------------------------------------------------------------
inline void NiSkinInstance::SetSkinData(NiSkinData* pkSkinData)
{
    m_spSkinData = pkSkinData;
}

//---------------------------------------------------------------------------
inline void NiSkinInstance::SetBone(unsigned int i, NiAVObject* pkBone)
{
    m_ppkBones[i] = pkBone;
}

//---------------------------------------------------------------------------
inline void NiSkinInstance::GetWorldToSkinTransform(
    NiTransform& kWorldToSkin) const
{
    NiTransform kWorldToRootParent;

    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kWorldToSkin = m_spSkinData->GetRootParentToSkin() * kWorldToRootParent;
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::ConcatWorldToSkinTransform(
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    NiTransform kWorldToRootParent;
    NiTransform kTemp;

    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kTemp = kSourceMat * m_spSkinData->GetRootParentToSkin();
    kDestMat = kTemp * kWorldToRootParent;
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::GetBoneWorldTransform(unsigned int uiBone, 
    NiTransform& kBoneWorld) const
{
    kBoneWorld = m_ppkBones[uiBone]->GetWorldTransform();
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::ConcatBoneWorldTransform(unsigned int uiBone, 
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    kDestMat = kSourceMat * m_ppkBones[uiBone]->GetWorldTransform();
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::GetSkinToBoneTransform(unsigned int uiBone, 
    NiTransform& kSkinToBone) const
{
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    kSkinToBone = pkBoneData[uiBone].m_kSkinToBone;
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::ConcatSkinToBoneTransform(unsigned int uiBone, 
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    kDestMat = kSourceMat * pkBoneData[uiBone].m_kSkinToBone;
}
//---------------------------------------------------------------------------
inline unsigned int NiSkinInstance::GetFrameID() const
{
    return m_uiFrameID;
}
//---------------------------------------------------------------------------
inline void NiSkinInstance::SetFrameID(unsigned int uiID)
{
    m_uiFrameID = uiID;
}

