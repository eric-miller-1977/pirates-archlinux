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
#include "MadLabUtils.h"
#include "Room_Cemetery.h"
#include "ShadowObject.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>
#include <NiTransformController.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
// Animation node names
char* Room_Cemetery::m_apszAnimationNodes[RMCEMETERY_ANIMNODE_COUNT] = {
        "node_skeleton01",
        "node_skeleton02",
    };

//---------------------------------------------------------------------------
// Sound file names
#if !defined(NO_SOUND)
char* Room_Cemetery::ms_apszSoundFiles[RMCEMETERY_SOUNDS_COUNT] = {
        "SOUNDS/VOODOO.WAV"
    };
#endif  //#if !defined(NO_SOUND)
//---------------------------------------------------------------------------
Room_Cemetery::Room_Cemetery(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_CEMETERY)
{
    for (unsigned int uiShadow = 0; uiShadow < RMCEMETERY_NUM_SHADOWOBJECTS;
        uiShadow++)
    {
        m_apkShadowObject[uiShadow] = 0;
    }

#if !defined(NO_SOUND)
    m_uiSoundCount = RMCEMETERY_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Cemetery::~Room_Cemetery()
{
    DestroyShadows();
}
//---------------------------------------------------------------------------
Room* Room_Cemetery::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_CEMETERY);

    // Bring up the sky dome
    ms_spRoomManager->EnableSkyDome(true);

    Room* pkRoom = 0;

    Room_Cemetery* pkRoom_Cemetery = new Room_Cemetery(
        Room::ROOM_TYPE_CEMETERY);
    if (!pkRoom_Cemetery)
        return 0;

    pkRoom_Cemetery->SetName(pszName);

    pkRoom = (Room*)pkRoom_Cemetery;

    return pkRoom;
}
//---------------------------------------------------------------------------
void Room_Cemetery::RemoveAppCulledGeom(NiAVObject* pkObject)
{
    if (NiIsKindOf(NiGeometry, pkObject) && pkObject->GetAppCulled())
    {
        pkObject->GetParent()->DetachChild(pkObject);
    }
    else
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
        if (pkNode)
        {
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if (pkChild)
                    RemoveAppCulledGeom(pkChild);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool Room_Cemetery::Initialize(NiRenderer* pkRenderer)
{
    if (!Room_SingleDoor::Initialize(pkRenderer))
        return false;

    // Grab the animation nodes...
    if (!FindAnimationNodes(RMCEMETERY_ANIMNODE_COUNT, m_apszAnimationNodes,
        false, true))
    {
        return false;
    }

    // Determine the length of the skeleton animation
    if (m_pspAnimationNodes[RMCEMETERY_ANIMNODE_SKELETON_01])
    {
        m_pkKFCtrl = GetKFCtrl(
            m_pspAnimationNodes[RMCEMETERY_ANIMNODE_SKELETON_01]);

        m_fAnimLength = m_pkKFCtrl->GetEndKeyTime() - 
            m_pkKFCtrl->GetBeginKeyTime();
    }

    CreateSounds();

    // Remove appculled geometry from skeletons
    for (unsigned int ui = 0; ui < RMCEMETERY_ANIMNODE_COUNT; ui++)
    {
        if (m_pspAnimationNodes[ui])
        {
            RemoveAppCulledGeom(m_pspAnimationNodes[ui]);
            m_pspAnimationNodes[ui]->Update(0.0f, false);
        }
    }

    // Setup shadows
    CreateShadows();

    return true;
}
//---------------------------------------------------------------------------
int Room_Cemetery::UpdateRoom(float fTime)
{
    // manually loop the sounds and the animations
    if (fTime >= (m_pkKFCtrl->GetStartTime() + m_fAnimLength))
    {
        // Restart the animations
        unsigned int ui;
        for (ui = 0; ui < RMCEMETERY_ANIMNODE_COUNT; ui++)
        {
            if (m_pspAnimationNodes[ui])
                NiTimeController::StartAnimations(m_pspAnimationNodes[ui]);
        }

#if !defined(NO_SOUND)
        // Restart the sounds
        PlaySound(RMCEMETERY_SOUNDS_SKELETON);
#endif  //#if !defined(NO_SOUND)
            
    }
    int iRetValue = Room_SingleDoor::UpdateRoom(fTime);

    // set background color to white for rendering shadows
    m_spRenderer->SetBackgroundColor(NiColor(1.0f, 1.0f, 1.0f));

    // render shadows
    for (unsigned int uiShadow = 0; uiShadow < RMCEMETERY_NUM_SHADOWOBJECTS;
        uiShadow++)
    {
        m_apkShadowObject[uiShadow]->ClickAndStuff(fTime);
    }
    // restore default background color 
    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    return iRetValue;
}
//---------------------------------------------------------------------------
NiTransformController* Room_Cemetery::GetKFCtrl(NiAVObject* pkObject)
{
    NiTransformController* pkKFCtrl = 
        NiGetController(NiTransformController, pkObject);

    if (pkKFCtrl)
    {
        return pkKFCtrl;
    }
    else
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
        if (pkNode)
        {
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if (pkChild)
                {
                    NiTransformController* pkChildKFCtrl =
                        GetKFCtrl(pkChild);
                    if (pkChildKFCtrl)
                        return pkChildKFCtrl;
                }
            }
        }
    }
    return 0;
}
//---------------------------------------------------------------------------
void Room_Cemetery::OnEnterRoom(void)
{
    Room_SingleDoor::OnEnterRoom();

    // Start the animations
    unsigned int ui;
    for (ui = 0; ui < RMCEMETERY_ANIMNODE_COUNT; ui++)
    {
        if (m_pspAnimationNodes[ui])
            NiTimeController::StartAnimations(m_pspAnimationNodes[ui]);
    }

    PlayAllSounds();
}
//---------------------------------------------------------------------------
void Room_Cemetery::CreateShadows()
{
    // use moon light direction as shadow direction
    NiAVObject* pkLightObject = GetCenterNode()->
        GetObjectByName("Moon Light");
    if (NiIsKindOf(NiNode, pkLightObject))
        pkLightObject = ((NiNode*)pkLightObject)->GetAt(0);
    assert (NiIsKindOf(NiDirectionalLight, pkLightObject));
    NiDirectionalLight* pkDirLight = (NiDirectionalLight*)pkLightObject;

    // light direction is slightly off from cast shadows, so rotate it
    NiMatrix3 kRot;
    kRot.MakeZRotation(NI_HALF_PI * 0.55f );

    NiPoint3 kLightDir = kRot * pkDirLight->GetWorldDirection();
    
    // find subtree which shadows will be cast upon
    NiNode* pkShadowNode = (NiNode*)GetCenterNode()->
        GetObjectByName("node_Shadows");

    for (unsigned int uiShadow = 0; uiShadow < RMCEMETERY_NUM_SHADOWOBJECTS;
        uiShadow++)
    {
        ShadowObject* pkShadow =  ShadowObject::Create(m_spRenderer, 7);

        pkShadow->SetLightDirection(kLightDir); 

        char acName[20];
        sprintf(acName, "node_skeleton0%d", uiShadow+1);

        pkShadow->SetCaster(GetCenterNode()->GetObjectByName(acName));

        pkShadow->GetShadowEffect()->AttachAffectedNode(pkShadowNode);
        m_apkShadowObject[uiShadow] = pkShadow;
    }

    GetCenterNode()->UpdateEffects();
}
//---------------------------------------------------------------------------
void Room_Cemetery::DestroyShadows()
{
    for (unsigned int uiShadow = 0; uiShadow < RMCEMETERY_NUM_SHADOWOBJECTS;
        uiShadow++)
    {
        delete  m_apkShadowObject[uiShadow];
        m_apkShadowObject[uiShadow] = 0; 
    }
}
//---------------------------------------------------------------------------
void Room_Cemetery::CreateSounds()
{
#if !defined(NO_SOUND)
    // Initialize the sound pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    NiNode* pkNode = (NiNode*)GetCenterNode()->GetObjectByName("fence");

    m_ppkSounds[RMCEMETERY_SOUNDS_SKELETON] = 
        Room_SingleDoor::CreateAndInitializeSound(
            NiAudioSource::TYPE_AMBIENT, 
            ms_apszSoundFiles[RMCEMETERY_SOUNDS_SKELETON], 
            pkNode, false, 0.5f, 500.0f, 3000.0f, 500.0f, 
            NiAudioSource::LOOP_INFINITE);
    if (m_ppkSounds[RMCEMETERY_SOUNDS_SKELETON] == 0)
    {
        // missing/failed sound
    }

    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------

