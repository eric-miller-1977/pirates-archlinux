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

#include <NiZBufferProperty.h>
#include <NiColor.h>
#include <NiStream.h>
#include <NiApplication.h>
#include <NiCollisionData.h>
#include "CTScene.h"

static char acSceneName[32] = "Scene Root";
static char acColliderName[32] = "Colliders";
static char acCollideeName[32] = "Collidees";

//---------------------------------------------------------------------------
NiNode* GetCollisionNode(NiNode* pkNode)
{
    const char* pcName = pkNode->GetName();

    NiNode* pkTmpNode = NULL;

    if (strcmp(pcName,"Soldier01")==0)
        pkTmpNode = (NiNode*)(pkNode->GetObjectByName("Bip01 Pelvis"));
    else if (strcmp(pcName,"Soldier02")==0)
        pkTmpNode = (NiNode*)(pkNode->GetObjectByName("Bip02 Pelvis"));
    else pkTmpNode = pkNode;

    assert(pkTmpNode);
    return pkTmpNode;
}
//---------------------------------------------------------------------------
CTScene::CTScene()
{
    // We assign spTmp as a temporary handle to our scene.
    // During the AddCollsionObject phase, we move
    // collision objects to m_spRootNode
    m_spRootNode = LoadScene("Collides.nif"); 

    SetAnimationsToLoop(m_spRootNode);

    NiNode* pkColliders = (NiNode*)(
        m_spRootNode->GetObjectByName(acColliderName));
    unsigned int uiColliders = pkColliders->GetChildCount();

    NiNode* pkCollidees = (NiNode*)(
        m_spRootNode->GetObjectByName(acCollideeName));
    unsigned int uiCollidees = pkCollidees->GetChildCount();

    // Initialize to create wireframe objects, structures, etc.
    m_kWireframe.Initialize(m_spRootNode, uiColliders, uiCollidees);

    // create the collisiongroup
    m_pkCollisionGroup = new NiCollisionGroup;
    assert(m_pkCollisionGroup);

    // Add the Colliders to the Collision Group
    // and attach to m_spRootNode (via AddCollisionObject)

    unsigned int uiI;
    for (uiI = 0; uiI < uiColliders; uiI++)
        AddCollisionObject((NiNode*)(pkColliders->GetAt(uiI))); 

    // Add the Collidees to the Collision Group
    // and attach to m_spRootNode (via AddCollisionObject)
    for (uiI = 0; uiI < uiCollidees; uiI++)
        AddCollisionObject((NiNode*)(pkCollidees->GetAt(uiI))); 

    // For quick updating
    m_pSoldier1= (NiNode*)(m_spRootNode->GetObjectByName("MoveSoldier01"));
    m_pSoldier2= (NiNode*)(m_spRootNode->GetObjectByName("Bip02 Pelvis"));
}
//---------------------------------------------------------------------------
CTScene::~CTScene()
{ 
    m_pkCollisionGroup->RemoveAll();
    delete m_pkCollisionGroup;

    m_spRootNode = 0;
}
//---------------------------------------------------------------------------
void CTScene::Update(float fTime, float fCollisionFreq)
{
    static float sfAccumDeltaTime = 0.0f;
    static float sfPrevTime = fTime;

    m_pSoldier1->UpdateSelected(fTime);
    m_pSoldier2->UpdateSelected(fTime);

    if (m_kWireframe.GetNumModels()==0)
        return;

    float fDelta = fTime - sfPrevTime;
    sfPrevTime = fTime;

    sfAccumDeltaTime +=  fDelta;
    if (sfAccumDeltaTime <  fCollisionFreq)
    {
        // Not time for a full update,
        // though, we still have some Updates to do
        m_kWireframe.UpdateWireSelect(fTime);
        return;
    }

    sfAccumDeltaTime = 0;

    // Collsion Update
    m_pkCollisionGroup->FindCollisions(fTime);

    // Update Wireframe Flashes, etc.
    // based on results of the callback, keypresses, etc.
    m_kWireframe.Update();
}
//---------------------------------------------------------------------------
int CTScene::Callback(NiCollisionGroup::Intersect& kIntersect)
{
    // This is the function called when a collision is found between two
    // objects.  Within the kIntersect class, pkNode0 will be the collider, 
    // but either pkObj0 or pkObj1 could be pkNode's ancester, so don't rely
    // on any particular relationship.  This demo only indicates when static 
    // collisions occur, so fTime, kNormal and kPoint are not useful.

    // First retrieve the record used to store the collisions   
    NiCollisionData* pkData = NiGetCollisionData(kIntersect.pkRoot0);
    assert(pkData);

    CTScene* pkScene = 
        (CTScene*)pkData->GetCollideCallbackData();


    CTWireframe::CollisionRecord& kRecord = 
        pkScene->m_kWireframe.m_kCollideRec;
 
    CTWireframe::FlashRec* pkRec0 = NULL;
    CTWireframe::FlashRec* pkRec1 = NULL;

    // retrieve the FlashRecs stored in the hash table
    kRecord.m_pkFlashMap->GetAt((NiNode*)kIntersect.pkObj0, pkRec0);
    kRecord.m_pkFlashMap->GetAt((NiNode*)kIntersect.pkObj1, pkRec1);

    // now change from OFF or ON_OLD to ON_NEW
    pkRec0->m_eState = pkRec1->m_eState = CTWireframe::FlashRec::ON_NEW;

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
//---------------------------------------------------------------------------
void CTScene::SaveScene(const char* pcName)
{
    // save stream 
    NiStream kStream;
    kStream.InsertObject(m_spRootNode);
    kStream.Save(pcName);
}
//---------------------------------------------------------------------------
NiNodePtr CTScene::LoadScene(const char* pcFileName)
{
    NiNodePtr spTmp;

    // load file 
    NiStream kStream;
    bool bLoaded = kStream.Load(
        NiApplication::ConvertMediaFilename(pcFileName));
    assert(bLoaded);

    // assumes the nif file does not have any camera or lights defined
    assert(kStream.GetObjectCount() == 1);
    int iNumObjects = kStream.GetObjectCount();
    spTmp = NiDynamicCast(NiNode, kStream.GetObjectAt(iNumObjects-1));
    spTmp = (NiNode*)spTmp->GetObjectByName(acSceneName);
    assert(spTmp);
    spTmp->Update(0.0f); // ensure world bounds are calculated 

    return spTmp;
}
//---------------------------------------------------------------------------
void CTScene::AddCollisionObject(NiNode* pkNode)
{
    const char* pcParentName = pkNode->GetParent()->GetName();

    // Collision Node to add to group is different if
    // object is skinned.
    NiNode* pkCollisionNode = GetCollisionNode(pkNode);

    NiCollisionData* pkCollideData = NiGetCollisionData(pkCollisionNode);
    assert(pkCollideData);

    pkCollideData->SetCollideCallback(Callback);
    pkCollideData->SetCollideCallbackData(this);

    pkCollisionNode->Update(0.0f); // so ABV calculation is correct

    if (strcmp(pcParentName,acColliderName)==0)
        m_pkCollisionGroup->AddCollider(pkCollisionNode,false);
    else if (strcmp(pcParentName,acCollideeName)==0)
        m_pkCollisionGroup->AddCollidee(pkCollisionNode,false);
    else assert(0);
}
//---------------------------------------------------------------------------
void CTScene::SetAnimationsToLoop(NiAVObject* pkObject)
{
    // process any controllers to set them to LOOP and be APP_TIMEd
    NiTimeController* pkControl = pkObject->GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
    {
        pkControl->SetCycleType(NiTimeController::LOOP);
        pkControl->SetAnimType(NiTimeController::APP_TIME);
    }

    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {        
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                SetAnimationsToLoop(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
