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

#include <NiAVObject.h>
#include <NiBoxBV.h>
#include <NiCollisionData.h>
#include <NiMath.h>
#include <NiNode.h>
#include <NiRTLib.h>
#include "NiCameraCollisionManager.h"

const char* NiCameraCollisionManager::ms_pcColliderName = 0;

//---------------------------------------------------------------------------
NiCameraCollisionManager::NiCameraCollisionManager()
{
    m_pkCollider = 0;

    m_pkCollisionGroup = new NiCollisionGroup;
    assert(m_pkCollisionGroup);
}
//---------------------------------------------------------------------------
NiCameraCollisionManager::~NiCameraCollisionManager()
{
    delete m_pkCollisionGroup;
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::SetCollider(NiAVObject* pkCollider)
{
    assert(pkCollider);
    m_pkCollider = pkCollider;

    m_ColliderRec.bCollided = false;
    m_ColliderRec.uiNumCollisions = 0;

    // initialize for collision detection
    m_pkCollisionGroup->AddCollider(m_pkCollider);

    NiCollisionData* pkCollisionData = NiGetCollisionData(pkCollider);
    pkCollisionData->SetCollideCallback(Callback);
    pkCollisionData->SetCollideCallbackData(this);

    ms_pcColliderName = m_pkCollider->GetName();
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::AddCollidee(NiAVObject* pkCollidee)
{
    m_pkCollisionGroup->AddCollidee(pkCollidee);
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::ClearCollidees()
{
    // RemoveAll removes both colliders and collidees
    m_pkCollisionGroup->RemoveAll();
    m_pkCollisionGroup->AddCollider(m_pkCollider);
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::ClearAll()
{
    // RemoveAll removes both colliders and collidees
    m_pkCollisionGroup->RemoveAll();
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::UpdateCollisions(const NiPoint3& kDelta, 
    NiNode* pkTransNode)
{
    assert(m_pkCollider);
      
    NiPoint3 kLocalSafeTrans = pkTransNode->GetTranslate();
#ifdef DEBUG_COLLISIONS 
    m_pkCollider->ResetWorldABV();
    assert(!m_pkCollisionGroup->TestCollisions(0.0f));
#endif
    if (kDelta == NiPoint3::ZERO)
    {
        return;
    }
    
    pkTransNode->SetTranslate(kLocalSafeTrans + kDelta);
    pkTransNode->Update(0.0f);

    //
    // Reset so that the collision callback can set
    // valid status on next pass
    //
    ResetCollisionState();

    m_pkCollisionGroup->FindCollisions(0.0f);

    NiCollisionData* pkCollisionData = NiGetCollisionData(m_pkCollider);
    NiCameraCollisionManager* pkManager = 
        (NiCameraCollisionManager*)(
            pkCollisionData->GetCollideCallbackData());
    ColliderRecord& record = pkManager->m_ColliderRec;

    if (record.uiNumCollisions > 1)
    {
        pkTransNode->SetTranslate(kLocalSafeTrans);
    }
    else if (record.uiNumCollisions == 1)
    {
        pkTransNode->SetTranslate(kLocalSafeTrans);

        NiPoint3& kCollideeNorm = record.collideeNormal;

        if (pkTransNode->GetParent())
        {
            kCollideeNorm = kCollideeNorm * 
                pkTransNode->GetParent()->GetWorldRotate();
        }

        if ((kDelta * kCollideeNorm) > 0)
        {
            kCollideeNorm = -kCollideeNorm;
        }
        
        NiPoint3 kProjDir = kDelta - kCollideeNorm * (kCollideeNorm * kDelta);
        pkTransNode->SetTranslate(kProjDir + kLocalSafeTrans);
        pkTransNode->Update(0.0f);

        if (m_pkCollisionGroup->TestCollisions(0.0f))
        {
            pkTransNode->SetTranslate(kLocalSafeTrans);
            pkTransNode->Update(0.0f);
        }
    }
}
//---------------------------------------------------------------------------
void NiCameraCollisionManager::ResetCollisionState()
{
    m_ColliderRec.bCollided = false;
    m_ColliderRec.uiNumCollisions = 0;
}
//---------------------------------------------------------------------------
int NiCameraCollisionManager::Callback(NiCollisionGroup::Intersect& intersect)
{
    //
    // This is the callback from the Collision system
    // Determine which of the two colliding objects is the collider 
    //
    NiNode*     pkCollider;
    NiAVObject* pkCollidee;

    const char* pName = intersect.pkRoot0->GetName();
    if (pName && (!strcmp(pName, ms_pcColliderName)))
    {
        pkCollider = (NiNode*) intersect.pkRoot0;
        pkCollidee = intersect.pkRoot1;
    }
    else
    {
        pkCollider = (NiNode*)intersect.pkRoot1;
        pkCollidee = intersect.pkRoot0;
    }

    NiCollisionData* pkCollisionData = NiGetCollisionData(pkCollider);
    NiCameraCollisionManager* pThis = 
        (NiCameraCollisionManager*) pkCollisionData->GetCollideCallbackData();
    
    ColliderRecord& record = pThis->m_ColliderRec;
    record.bCollided = true;
    record.uiNumCollisions++;

    // Assumes use of NiBoxBV
    pkCollisionData = NiGetCollisionData(pkCollidee);
    NiBoundingVolume* pkBV = pkCollisionData->GetWorldSpaceABV();
  
    if (pkBV->Type() == NiBoundingVolume::BOX_BV)
    {
        NiBoxBV* pkBox = (NiBoxBV*)pkBV;

        unsigned int iMin = 0;

        if (pkBox->GetExtent(1) < pkBox->GetExtent(0))
            iMin = 1;
        if (pkBox->GetExtent(2) < pkBox->GetExtent(iMin))
            iMin = 2;

        NiPoint3 kAxis = pkBox->GetAxis(iMin);
        record.collideeNormal = kAxis;
    }
    else
    { 
        record.collideeNormal = NiPoint3::ZERO;
    }

    if (record.uiNumCollisions > 1)
        return NiCollisionGroup::TERMINATE_COLLISIONS;

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
//---------------------------------------------------------------------------
