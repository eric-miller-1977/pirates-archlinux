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

#ifndef SOLDIER_H
#define SOLDIER_H

#include "BipedCharacter.h"
#include "CollisionManager.h"

/* 
 * Soldier provides specialized, more MOUT-specific behavior to the 
 * BipedCharacter base class, including input-based transform updating,
 * drawing, and code to determine if the Soldier is obscured in the
 * camera view by buildings.
*/

class Soldier : public BipedCharacter
{
public:
    Soldier();
    virtual ~Soldier();

    bool Initialize(const NiTransform& kSpawn);
    void Reset();

    // Update functions
    virtual void Update(float fTime);

    // Rendering functions
    virtual void Draw(NiCamera* pkCamera);

    // Accessors
    CollisionManager::IntersectionRecord& GetIntersectionRecord();
    void ResetIntersectionRecord();
    float GetSpawnHeadingZ();
    NiNode* GetABVRoot();

protected:
    virtual void InitializeRandomIdle();

    virtual void UpdateBipedRootTransforms(float fTime);
    virtual void InterpretInput(float fTime);
    bool CheckForBlockedCameraView(NiCamera* pkCamera);
    void UpdateCollisionBasedPosition(float fDelta, 
        const NiMatrix3& kDesiredRot, const NiPoint3& kLocVelocity);

    // Look at related data
    NiNodePtr m_spTorsoBone;
    NiNodePtr m_spNeckBone;    
    NiMatrix3 m_kBaseTorsoRotate;
    NiMatrix3 m_kBaseNeckRotate;
    float m_fHeadHorizontal;
    float m_fHeadVertical;

    // Filled by CollisionManager::CharacterCollisionsCallback
    CollisionManager::IntersectionRecord m_kIntersectionRecord;
    
    float m_fLastUpdate;
    NiPoint2 m_kDesiredDir;

    // Collision root object -- this is the NiNode where the NiCapsuleABV
    // is attached in the art package
    NiNodePtr m_spABVRoot;

    // Spawn location
    NiPoint3 m_kSpawnTranslate;
    NiMatrix3 m_kSpawnRotate;
};

typedef NiPointer<Soldier> SoldierPtr;

#include "Soldier.inl"

#endif  //#ifndef SOLDIER_H
