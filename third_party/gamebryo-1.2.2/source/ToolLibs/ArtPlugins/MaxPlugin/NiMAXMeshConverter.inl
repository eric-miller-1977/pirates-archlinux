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
//  NiMAXMeshConverter inline functions
//---------------------------------------------------------------------------
inline void NiMAXMeshConverter::SetExportVertWeights(bool bSaveVertWeights)
{
    ms_bExportVertWeights = false;//bSaveVertWeights;
}
//---------------------------------------------------------------------------
inline bool NiMAXMeshConverter::GetExportVertWeights()
{
    return ms_bExportVertWeights;
}
//---------------------------------------------------------------------------
inline bool NiMAXMeshConverter::FaceUsesOtherMaterial(Mesh* pMesh, int iFace,
    const int iMaxAttr, const int iAttrId)
{
    MtlID mID = pMesh->getFaceMtlIndex(iFace) % iMaxAttr;
        
    return (iAttrId != -1 && mID != iAttrId);
}
//---------------------------------------------------------------------------

