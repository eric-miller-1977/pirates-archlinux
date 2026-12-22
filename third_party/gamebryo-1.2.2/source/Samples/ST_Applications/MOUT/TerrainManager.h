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

#ifndef TERRAINMANAGER_H
#define TERRAINMANAGER_H

#include <NiPick.h>
#include <NiSmartPointer.h>

NiSmartPointer(NiAVObject);

/* 
 * TerrainManager loads and manages a separate NIF file that is assumed to
 * contain only a single object that represents just the ground plane that
 * should be picked against to determine height placement for objects
 * above the terrain.  
*/

class TerrainManager
{
public:
    TerrainManager();
    ~TerrainManager();

    // Initialize with the name of a NIF file that contains the height mesh,
    // In order to save space, it converts the mesh to hold world space
    // vertices (and normals, if appropriate) in place of model space ones.
    bool Initialize(const char* pcPickFilename);
    void Reset();

    // Given world x, y, return a Z
    bool GetHeight(float fX, float fY, float& fHeight);
    // Given world x, y, return a Z and normal -- unused in Soldier currently
    // but here for future use
    bool GetHeightAndNormal(float fX, float fY, float& fHeight, 
        NiPoint3& kNormal);
    // Given a starting position and direction, determine the point of 
    // intersection with the terrain mesh in world space
    bool GetIntersection(const NiPoint3& kStart, const NiPoint3& kDir, 
        NiPoint3& kLoc);

	NiAVObject* GetGroundSceneGraph() const;

protected:
    static void TransformModelToWorldInPlace(NiAVObject* pkObj, 
        bool bNormals);
    static void TransformPointsBasicInPlace(unsigned short uiVerts,
        float* pModel, const NiTransform* pXform);
    static void TransformVectorsBasicInPlace(unsigned short uiVerts,
        float* pModel, const NiTransform* pXform);

    NiAVObjectPtr m_spTerrainGraph;
    NiPick m_kGroundPick;
};

#include "TerrainManager.inl"

#endif // #ifdef TERRAINMANAGER_H
