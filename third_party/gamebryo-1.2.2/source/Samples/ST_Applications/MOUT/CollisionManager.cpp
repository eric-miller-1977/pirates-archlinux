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

#include "CollisionManager.h"
#include "Soldier.h"
#include "WorldManager.h"

#include <NiCollision.h>

//---------------------------------------------------------------------------
CollisionManager::CollisionManager()
{
    m_kScenePick.SetPickType(NiPick::FIND_FIRST);
    m_kScenePick.SetSortType(NiPick::NO_SORT);
    m_kScenePick.SetIntersectType(NiPick::TRIANGLE_INTERSECT);
    m_kScenePick.SetCoordinateType(NiPick::WORLD_COORDINATES);
    m_kScenePick.SetFrontOnly(false);
    m_kScenePick.SetObserveAppCullFlag(false);
    m_kScenePick.SetReturnTexture(false);
    m_kScenePick.SetReturnNormal(false);
    m_kScenePick.SetReturnSmoothNormal(false);
    m_kScenePick.SetReturnColor(false);

    // Enable dynamic collision system
    NiCollisionData::SetEnableVelocity(true);
}
//---------------------------------------------------------------------------
CollisionManager::~CollisionManager()
{
    /* */
}
//---------------------------------------------------------------------------
bool CollisionManager::Initialize(NiNode* pkCollisionRoot, 
    NiNode* pkPickRoot, NiNode* pkCharacterABV)
{
    if (!pkCollisionRoot || !pkPickRoot || !pkCharacterABV)
    {
        WorldManager::Log("CollisionManager::Initialize -- Failure\n");
        return false;
    }

    m_kScenePick.SetTarget(pkPickRoot);
    m_spCharacterABV = pkCharacterABV;

    // The character must have an ABV defined at the NiNode passed
    // into pkCharacterABV
    NiCollisionData* pkData = NiDynamicCast(NiCollisionData, 
		m_spCharacterABV->GetCollisionObject());
    if (!pkData)
    {
        WorldManager::Log("CollisionManager::Initialize -- Failure\n");
        return false;
    }
    pkData->SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);
    pkData->SetCollisionMode(NiCollisionData::USE_ABV); 
    // The callback to execute and data to use when an intersection 
    // occurs when FindCollisions is used
    pkData->SetCollideCallback(CharacterCollisionsCallback);
    pkData->SetCollideCallbackData(WorldManager::GetSoldier());

    m_kCharacterCollisionGroup.AddCollider(m_spCharacterABV);

    m_kCharacterCollisionGroup.AddCollidee(pkCollisionRoot);
    // The world data (ABVs) for the collidees are only updated one time, 
    // right here
    m_kCharacterCollisionGroup.UpdateWorldData();

	return true;
}
//---------------------------------------------------------------------------
void CollisionManager::Reset()
{
    /* */
}
//---------------------------------------------------------------------------
void CollisionManager::FindCharacterCollisions(float fDelta)
{    
    NiCollisionData* pkData = NiGetCollisionData(m_spCharacterABV);
    assert(pkData);
    pkData->UpdateWorldData();

    // Accessing Soldier this way (rather than globally) will make 
    // it easier if there is later a need for multiple colliders...
    Soldier* pkSoldier = (Soldier*)pkData->GetCollideCallbackData();
    assert(pkSoldier);
    pkSoldier->ResetIntersectionRecord();

    m_kCharacterCollisionGroup.FindCollisions(fDelta);
}
//---------------------------------------------------------------------------
bool CollisionManager::TestCharacterCollisions(float fDelta)
{    
    NiCollisionData* pkData = NiGetCollisionData(m_spCharacterABV);
    assert(pkData);
    pkData->UpdateWorldData();

    return m_kCharacterCollisionGroup.TestCollisions(fDelta);
}
//---------------------------------------------------------------------------
bool CollisionManager::PickScene(const NiPoint3& kStart,
    const NiPoint3& kDir, bool bNormals, bool bFrontOnly, bool bFindFirst)
{
    // Reset picking modes if they were changed by a previous call
    m_kScenePick.SetReturnNormal(bNormals);
    m_kScenePick.SetFrontOnly(bFrontOnly);

    if (bFindFirst)
    {
        m_kScenePick.SetPickType(NiPick::FIND_FIRST);
        m_kScenePick.SetSortType(NiPick::NO_SORT);
    }
    else
    {
        m_kScenePick.SetPickType(NiPick::FIND_ALL);
        m_kScenePick.SetSortType(NiPick::SORT);
    }

    if (m_kScenePick.PickObjects(kStart, kDir))
	{
        // Any record indicates boolean true
		NiPick::Record* pkRecord = m_kScenePick.GetResults().GetAt(0);
        return pkRecord != 0;
	}

    return false;
}
//---------------------------------------------------------------------------
int CollisionManager::CharacterCollisionsCallback(
    NiCollisionGroup::Intersect& kIntersect)
{
    // NiCollisionGroup guarantees that the first object in the 
    // kIntersect object is a collider, so it is the Soldier.
    NiNode* pkSoldierABVNode = (NiNode*)kIntersect.pkRoot0;
    NiPoint3 kSoldierNormal = kIntersect.kNormal0;
    NiPoint3 kObjectNormal = kIntersect.kNormal1;

    // Accessing Soldier this way (rather than globally) will make 
    // it easier if there is later a need for multiple colliders...
    NiCollisionData* pkData = NiGetCollisionData(pkSoldierABVNode);
    Soldier* pkSoldier = (Soldier*)pkData->GetCollideCallbackData();
    assert(pkSoldier);

    CollisionManager::IntersectionRecord& kRecord = 
        pkSoldier->GetIntersectionRecord();

    kRecord.m_bInCollision = true;

    // Keep track of the minimum time at which the Soldier will collide
    // with another object.  Want first intersection only...
    if (kIntersect.fTime < kRecord.m_fTime)
    {
        kRecord.m_fTime = kIntersect.fTime;
        kRecord.m_kPoint = kIntersect.kPoint;
        kRecord.m_kSoldierNormal = kSoldierNormal;
        kRecord.m_kObjectNormal = kObjectNormal;
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
//---------------------------------------------------------------------------
