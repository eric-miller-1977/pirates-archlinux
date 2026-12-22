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

#ifndef NO_CSTUDIO
//---------------------------------------------------------------------------
inline NiMAXGeomConverter::NiBoneList::NtBoneEle* 
    NiMAXGeomConverter::NiBoneList::GetBoneEle(NtBoneData* pBoneData)
{
    NtBoneEle* pBoneEle = m_ppBones[pBoneData->uiBoneIndex];
    assert(pBoneEle);
    INode* pListNode = pBoneEle->pNode;
    while (pListNode != pBoneData->pBone)
    {
        pBoneEle = pBoneEle->pNext;
        assert(pBoneEle);
        pListNode = pBoneEle->pNode;
    }
    return pBoneEle;
}
//---------------------------------------------------------------------------
inline unsigned int
NiMAXGeomConverter::NiBoneList::GetNumBones()
{
    return m_uiNumBones;
}
//---------------------------------------------------------------------------
#endif
