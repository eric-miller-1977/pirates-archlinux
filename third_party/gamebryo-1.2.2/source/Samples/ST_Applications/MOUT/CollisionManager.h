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

#ifndef COLLISIONMANAGER_H
#define COLLISIONMANAGER_H

#include <NiCollisionGroup.h>
#include <NiPick.h>

NiSmartPointer(NiNode);

/* 
 * CollisionManager handles scene level picking and collision interactions
*/

class CollisionManager
{
public:
    CollisionManager();
    ~CollisionManager();

    // Takes a pointer for the roots of scene graphs that are items of concern
    // for:
    // Collision -- this is the root of the scene that has been defined
    // with ABV objects by the art tool.  In the case of MOUT this is a
    // proxy collision tree that is NOT visible but mirrors the building
    // geometry with ABVs.
    // Pick -- this is the scene graph that is used for picking to determine
    // if there are buildings occluding the view of the character.  In the
    // MOUT demo this is the actual visible scene graph sub-tree that contains
    // only the buildings.  
    // Character -- this is the root of the scene graph for the character; it
    // has the ABV defined for it in the art package.
    bool Initialize(NiNode* pkCollisionRoot, NiNode* pkPickRoot, 
        NiNode* pkCharacterRoot);
    void Reset();

    // Character to scene collision detection using ABVs
    // Scene is all objects at or below the pkCollisionRoot fed to Initialize.
    // Scene is currently assumed to be static and does not require
    // per-frame collision data to be updated.  Character is updated.
    void FindCharacterCollisions(float fDelta);
    bool TestCharacterCollisions(float fDelta);

    // Ray to scene intersection testing -- if return is non-zero an 
    // intersection occurred.  Scene is all objects at or below the 
    // pkPickRoot fed to Initialize.
    // Scene is currently assumed to be static and does not require
    // per-frame collision data to be updated.  Character is updated.
    bool PickScene(const NiPoint3& kStart, const NiPoint3& kDir, 
        bool bNormals = false, bool bFrontOnly = true, bool bFindFirst = true);
    NiPick::Results& CollisionManager::GetPickResults();

    // For FindCharacterCollisions data 
    class IntersectionRecord
    {
    public:
        bool m_bInCollision;
        float m_fTime;
        NiPoint3 m_kPoint;
        NiPoint3 m_kSoldierNormal;
        NiPoint3 m_kObjectNormal;
    };

    static int CharacterCollisionsCallback(
        NiCollisionGroup::Intersect& kIntersect);

protected:
    NiPick m_kScenePick;
    NiNodePtr m_spCharacterABV;
    NiCollisionGroup m_kCharacterCollisionGroup;
};

#include "CollisionManager.inl"

#endif // #ifdef COLLISIONMANAGER_H
