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

#include "TerrainManager.h"
#include "WorldManager.h"

//---------------------------------------------------------------------------
TerrainManager::TerrainManager()
{
    m_kGroundPick.SetPickType(NiPick::FIND_FIRST);
    m_kGroundPick.SetSortType(NiPick::NO_SORT);
    m_kGroundPick.SetIntersectType(NiPick::TRIANGLE_INTERSECT);
    // Assumes model coordinates have already been transformed to world
    m_kGroundPick.SetCoordinateType(NiPick::MODEL_COORDINATES);
    m_kGroundPick.SetFrontOnly(false);
    m_kGroundPick.SetObserveAppCullFlag(true);
    m_kGroundPick.SetReturnTexture(false);
    m_kGroundPick.SetReturnNormal(false);
    m_kGroundPick.SetReturnSmoothNormal(false);
    m_kGroundPick.SetReturnColor(false);
}
//---------------------------------------------------------------------------
TerrainManager::~TerrainManager()
{
    /* */
}
//---------------------------------------------------------------------------
bool TerrainManager::Initialize(const char* pcPickFilename)
{
    assert(pcPickFilename);

    m_spTerrainGraph = WorldManager::OpenNif(pcPickFilename);
    if (!m_spTerrainGraph)
    {
        WorldManager::Log("TerrainManager: Pick File Load Failure\n");
        return false;
    }

    m_spTerrainGraph->Update(0.0f);

    // This code will transform the model space verts of this object
    // into world space -- this graph is not rendered, but is used during
    // picking and shadow geometry creation
    TransformModelToWorldInPlace(m_spTerrainGraph, false);

    m_kGroundPick.SetTarget(m_spTerrainGraph);

	return true;
}
//---------------------------------------------------------------------------
void TerrainManager::Reset()
{
    /* */
}
//---------------------------------------------------------------------------
bool TerrainManager::GetHeight(float fX, float fY, float &fHeight) 
{
    if (m_kGroundPick.PickObjects(NiPoint3(fX, fY, 500.0f),
        -NiPoint3::UNIT_Z))
    {
        NiPick::Record* pkRecord = m_kGroundPick.GetResults().GetAt(0);
        
        if (pkRecord)
        {
            fHeight = pkRecord->GetIntersection().z;
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool TerrainManager::GetHeightAndNormal(float fX, float fY, 
    float &fHeight, NiPoint3& kNormal)
{    
    m_kGroundPick.SetReturnNormal(true);

    if (m_kGroundPick.PickObjects(NiPoint3(fX, fY, 500.0f),
        -NiPoint3::UNIT_Z))
    {
        NiPick::Record* pkRecord = m_kGroundPick.GetResults().GetAt(0);
        
        if (pkRecord)
        {
            fHeight = pkRecord->GetIntersection().z;
            kNormal = pkRecord->GetNormal();

            m_kGroundPick.SetReturnNormal(false);
            return true;
        }
    }

    m_kGroundPick.SetReturnNormal(false);

    return false;
}
//---------------------------------------------------------------------------
bool TerrainManager::GetIntersection(const NiPoint3& kStart, 
    const NiPoint3& kDir, NiPoint3& kLoc)
{
    if (m_kGroundPick.PickObjects(kStart, kDir))
    {
        NiPick::Record* pkRecord = m_kGroundPick.GetResults().GetAt(0);
        
        if (pkRecord)
        {
            kLoc = pkRecord->GetIntersection();
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
void TerrainManager::TransformModelToWorldInPlace(NiAVObject* pkObj, 
    bool bNormals)
{
    if (NiIsKindOf(NiGeometry, pkObj))
    {
        NiGeometry* pkGeom = (NiGeometry*)pkObj;

        unsigned int uiVerts = pkGeom->GetVertexCount();
        NiPoint3* pkVerts = pkGeom->GetVertices();
        TransformPointsBasicInPlace(uiVerts, (float*)pkVerts, 
            &(pkGeom->GetWorldTransform()));

        if (bNormals)
        {
            NiPoint3* pkNormals = pkGeom->GetNormals();
            TransformVectorsBasicInPlace(uiVerts, (float*)pkNormals, 
                &(pkGeom->GetWorldTransform()));
        }
    }
    else if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);

            if (pkChild)
                TransformModelToWorldInPlace(pkChild, bNormals);
        }
    }
}
//---------------------------------------------------------------------------
void TerrainManager::TransformPointsBasicInPlace(unsigned short uiVerts,
    float* pModel, const NiTransform* pXform)
{
    // WARNING.  This typecast is valid because NiMatrix3 on the PC stores
    // the matrix in row-major order as float[3][3].  Any change to the
    // data representation in NiMatrix3 could invalidate this code.
    float* pFMatrix = (float*) &pXform->m_Rotate;

    float fX, fY, fZ;

    for (unsigned int i = 0; i < uiVerts; i++, pModel += 3)
    {
        fX = *pModel;
        fY = *(pModel + 1);
        fZ = *(pModel + 2);

        // wn = wr*n
        *pModel = 
            (pFMatrix[0] * fX + pFMatrix[1] * fY + pFMatrix[2] * fZ) * 
            pXform->m_fScale + pXform->m_Translate.x;

        *(pModel + 1) = 
            (pFMatrix[3] * fX + pFMatrix[4] * fY + pFMatrix[5] * fZ) * 
            pXform->m_fScale + pXform->m_Translate.y;

        *(pModel + 2) = 
            (pFMatrix[6] * fX + pFMatrix[7] * fY + pFMatrix[8] * fZ) * 
            pXform->m_fScale + pXform->m_Translate.z;
    }
}
//---------------------------------------------------------------------------
void TerrainManager::TransformVectorsBasicInPlace(unsigned short uiVerts,
    float* pModel, const NiTransform* pXform)
{
    // WARNING.  This typecast is valid because NiMatrix3 on the PC stores
    // the matrix in row-major order as float[3][3].  Any change to the
    // data representation in NiMatrix3 could invalidate this code.
    float* pFMatrix = (float*) &pXform->m_Rotate;

    float fX, fY, fZ;

    for (unsigned int i = 0; i < uiVerts; i++, pModel += 3)
    {
        fX = *pModel;
        fY = *(pModel + 1);
        fZ = *(pModel + 2);

        // wn = wr*n
        *pModel = 
            (pFMatrix[0] * fX + pFMatrix[1] * fY + pFMatrix[2] * fZ);

        *(pModel + 1) = 
            (pFMatrix[3] * fX + pFMatrix[4] * fY + pFMatrix[5] * fZ);

        *(pModel + 2) = 
            (pFMatrix[6] * fX + pFMatrix[7] * fY + pFMatrix[8] * fZ);
    }
}
//---------------------------------------------------------------------------

