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
#include "Room_Hub.h"
#include "MadLab.h"
#include "MadLabUtils.h"
#include "MadLab_StateMachine.h"
#include "Anim_Room_Main/AnimMngr_RoomMain.h"
#include "Utilities/Trigger.h"

#if defined (WIN32) && !defined(_XBOX)
#include "../Rooms_SnailCave/Room_SnailCave.h"
#endif

#include <NiCameraController.h>
#include <NiCameraControllerUI.h>
#include <NiTimeController.h>
#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)
#if defined(PS2)
#include <NiPS2Renderer.h>
#endif  //#if defined(PS2)

//---------------------------------------------------------------------------
char* Room_Hub::ms_apszAnimationNodes[HUB_ANIM_COUNT] = {
        "node_anim_floor_rising",   //HUB_ANIM_FLOOR
    };

char* Room_Hub::ms_apszAnimFloor_SeqNames[HUB_ANIM_FLOOR_COUNT] = {
        "solar360",         //HUB_ANIM_SOLAR_360
        "floor1",           //HUB_ANIM_FLOOR_1
        "floor1to2",        //HUB_ANIM_FLOOR_1TO2
        "floor2",           //HUB_ANIM_FLOOR_2
        "floor2to3",        //HUB_ANIM_FLOOR_2TO3
        "floor3",           //HUB_ANIM_FLOOR_3
        "floor3to2",        //HUB_ANIM_FLOOR_3TO2
        "floor2to1"         //HUB_ANIM_FLOOR_2TO1
    };

NiNodePtr Room_Hub::ms_spScene = 0;

char* Room_Hub::ms_pszSolarMobile = "MAIN\\MOBILE.NIF";
Room_Hub::Levels Room_Hub::ms_eStartingLevel = HUB_LEVEL_TWO;

//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
char* Room_Hub::ms_apszSoundFiles[ROOMHUB_SOUNDS_COUNT] = {
        "SOUNDS/MOBILE.WAV",        //ROOMHUB_SOUNDS_MOBILE_BASE
        "SOUNDS/MOBILE.WAV",        //ROOMHUB_SOUNDS_MOBILE_LOWER_HUB
        "SOUNDS/MOBILE.WAV",        //ROOMHUB_SOUNDS_MOBILE_UPPER_HUB
        "SOUNDS/MOVEUP3.WAV",       //ROOMHUB_SOUNDS_MOVING_FLOOR
        "SOUNDS/DOOR3.WAV",         //ROOMHUB_SOUNDS_DOOR
        "SOUNDS/ST_BELL.WAV",       //ROOMHUB_SOUNDS_BELL
        "SOUNDS/FLO_STOP.WAV",      //ROOMHUB_SOUNDS_MOVING_FLOOR_STOP
        "SOUNDS/ARC.WAV",           //ROOMHUB_SOUNDS_EARTH_LIGHTNING
        "SOUNDS/ARC.WAV"            //ROOMHUB_SOUNDS_URANUS_LIGHTNING
    };
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Hub::Room_Hub(RoomType eType) : 
    Room(Room::ROOM_TYPE_HUB)
{
    for (unsigned int uiLevel = 0; uiLevel < HUB_LEVEL_COUNT; uiLevel++)
    {
        for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
        {
            unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
            
            m_aspNode_Doors[uiIndex] = 0;
            m_apkDoorTriggers[uiIndex] = 0;
        }
    }
    
    m_uiLastTrigger = 0xFFFFFFFF;
    m_uiLastRoomTrigger = 0xFFFFFFFF;
    m_pkLastRoom = 0;
    
    m_spFloorRiseNode = 0;
    
    m_spSolarMobile = 0;
    
    m_spSunNode = 0;
    m_bIdleMode = false;
    
    m_bCompleteShutdown = false;
    
    m_bInHubRoom = true;
    
    ms_spStateMachine->SetCurrentState(MadLab_StateMachine::STATE_STROLLING);

    m_eJumpingLevel = HUB_LEVEL_INVALID;
    
#if !defined(NO_SOUND)
    // Sounds
    m_uiSoundCount = ROOMHUB_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Hub::~Room_Hub(void)
{
    m_bCompleteShutdown = true;
    
    Shutdown();
    
    // Delete the triggers
    for (unsigned int uiLevel = 0; uiLevel < HUB_LEVEL_COUNT; uiLevel++)
    {
        for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
        {
            unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
            delete m_apkDoorTriggers[uiIndex];
        }
    }
}
//---------------------------------------------------------------------------
Room* Room_Hub::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_HUB);
    
    Room* pkRoom = 0;
    
    Room_Hub* pkRoom_Hub = new Room_Hub(Room::ROOM_TYPE_HUB);
    if (pkRoom_Hub)
    {
        pkRoom_Hub->SetName(pszName);
        
        pkRoom = (Room*)pkRoom_Hub;
    }
    
    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Hub::Initialize(NiRenderer* pkRenderer)
{
    if (m_bInitialized)
    {
        return true;
    }
    
    m_ePendingLevel = ms_eStartingLevel;
    m_eCurrentLevel = ms_eStartingLevel;
    
    // Set the renderer
    m_spRenderer = 0;
    m_spRenderer = pkRenderer;
    
    // Initialize the room, loading the resources required to update and
    // render it.
    //  Load the room
    m_spNode_Root = LoadNifFile(m_eType);
    if (m_spNode_Root == 0)
        return false;
    
    m_spNode_Center = (NiNode*)m_spNode_Root->GetObjectByName("node_center");
    assert(m_spNode_Center);
    
    m_spNode_Root->Update(0.0f);
    
    ms_spRoomManager->EnableSkyDome(true);
    
    FindDoorNodes();
    
    AttachCameraController();
    
    // Grab the animation nodes...
    if (!FindAnimationNodes(HUB_ANIM_COUNT, ms_apszAnimationNodes, true, 
        false, false))
    {
        return false;
    }

    InitializeAnimationManager();
    
    InitializeRoomCollision();
    
    LoadSolarMobile();
        
    CreateSounds();
    
    m_spNode_Root->UpdateProperties();
    m_spNode_Root->UpdateEffects();
    m_spNode_Root->Update(0.0f);
    
    // Set the initialized flag so we don't do this agian
    m_bInitialized = true;
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::Shutdown(void)
{
    Room::Shutdown();
    ShutdownAnimationManager();
    
    if (m_bCompleteShutdown)
    {
        //  Shut down the room
        for (unsigned int uiLevel = 0; uiLevel < HUB_LEVEL_COUNT; uiLevel++)
        {
            for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
            {
                unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
                
                m_aspNode_Doors[uiIndex] = 0;
                if (m_apkDoorTriggers[uiIndex])
                    m_apkDoorTriggers[uiIndex]->Shutdown();
            }
        }
    }
    else
    {
        for (unsigned int uiLevel = 0; uiLevel < HUB_LEVEL_COUNT; uiLevel++)
        {
            for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
            {
                unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
                
                if (m_apkDoorTriggers[uiIndex])
                    m_apkDoorTriggers[uiIndex]->Shutdown();
                if (m_aspNode_Doors[uiIndex])
                {
                    m_akDoorTransforms[uiIndex] = 
                        m_aspNode_Doors[uiIndex]->GetLocalTransform();
                }
                m_aspNode_Doors[uiIndex] = 0;
            }
        }
    }
    
    if (ms_spScene)
    {
        ms_spScene->DetachChild(m_spNode_Root);
        ms_spScene->UpdateProperties();
        ms_spScene->UpdateEffects();
        ms_spScene->Update(0.0f);
    }
    
    ms_pkCameraController->AttachToNode(0);
    
    if (m_spSolarMobile)
        m_spSolarMobile->GetParent()->DetachChild(m_spSolarMobile);
    m_spSolarMobile = 0;
    m_spSunNode = 0;
    
    m_spNode_Root = 0;
    m_spNode_Center = 0;
    
    //  Release the renderer
    if (m_bCompleteShutdown)
        m_spRenderer = 0;
    
    m_bInitialized = false;
    
    return true;
}
//---------------------------------------------------------------------------
NiNodePtr Room_Hub::GetFloorRiseNode(void)
{
    return m_spFloorRiseNode;
}
//---------------------------------------------------------------------------
NiNodePtr Room_Hub::GetDoorNode(unsigned int uiLevel, unsigned int uiDoor)
{
    if (uiLevel >= HUB_LEVEL_COUNT)
        return 0;
    if (uiDoor >= HUB_DOOR_COUNT)
        return 0;
    
    unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
    
    return m_aspNode_Doors[uiIndex];
}
//---------------------------------------------------------------------------
NiTransform* Room_Hub::GetDoorTransform(unsigned int uiLevel, 
    unsigned int uiDoor)
{
    if (uiLevel >= HUB_LEVEL_COUNT)
        return 0;
    if (uiDoor >= HUB_DOOR_COUNT)
        return 0;
    
    unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
    
    return &m_akDoorTransforms[uiIndex];
}
//---------------------------------------------------------------------------
NiPoint3* Room_Hub::GetFloorPoint(unsigned int uiLevel)
{
    if (uiLevel >= HUB_LEVEL_COUNT)
        return 0;
    
    return &m_akFloorPoints[uiLevel];
}
//---------------------------------------------------------------------------
int Room_Hub::PreUpdateRoom(float fTime)
{
    // Preupdate the current level.
    if (m_spSolarMobile)
        m_spSolarMobile->Update(fTime);
    
    // Update the animation manager
    if (m_pkAnimMngr)
        m_pkAnimMngr->Update(fTime);
    
    return 0;
}
//---------------------------------------------------------------------------
int Room_Hub::UpdateRoom(float fTime)
{
    // Test against the trigger nodes...
    if (m_bInHubRoom)
        CheckTriggerNodes(fTime);
    
    if (m_spNode_Root)
        m_spNode_Root->Update(fTime);
    
    return 0;
}
//---------------------------------------------------------------------------
// Input-handling overrides
//---------------------------------------------------------------------------
void Room_Hub::ProcessInput()
{

    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
        {
            if (ms_spStateMachine->GetCurrentState() == 
                MadLab_StateMachine::STATE_INTRIGGER)
            {
                ms_spStateMachine->SetCurrentState(
                    MadLab_StateMachine::STATE_ROOMLOAD_DELAY);
            }
        }
    }

    NiInputKeyboard* pkKeyboard =NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // Check the gamepad exists
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_RETURN))
        {
            if (ms_spStateMachine->GetCurrentState() == 
                MadLab_StateMachine::STATE_INTRIGGER)
            {
                ms_spStateMachine->SetCurrentState(
                    MadLab_StateMachine::STATE_ROOMLOAD_DELAY);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool Room_Hub::ActivateAnimation(Animations_Floor eFloorAnim, float fTime)
{
    if (!m_pkAnimMngr)
        return false;
    
    if (eFloorAnim >= HUB_ANIM_FLOOR_COUNT)
        return false;
    
    return m_pkAnimMngr->ActivateSequence(
        ms_apszAnimFloor_SeqNames[eFloorAnim], fTime);
}
//---------------------------------------------------------------------------
bool Room_Hub::DeactivateAnimation(Animations_Floor eFloorAnim)
{
    if (!m_pkAnimMngr)
        return false;
    
    if (eFloorAnim >= HUB_ANIM_FLOOR_COUNT)
        return false;
    
    return m_pkAnimMngr->DeactivateSequence(
        ms_apszAnimFloor_SeqNames[eFloorAnim]);
}
//---------------------------------------------------------------------------
void Room_Hub::AnimClampCB(float fTime, void* pvContext, 
    unsigned int uiContext)
{
    MadLab* pkMadLab = MadLab::GetMadLab();
    Room_Hub* pkHub = (Room_Hub*)pvContext;
    
    assert(pkMadLab);
    
    switch (uiContext)
    {
    case HUB_ANIM_FLOOR_1TO2:
        {
        NiOutputDebugString("Move from 1 to 2 completed\n");
        pkHub->SetCurrentLevel(HUB_LEVEL_TWO);
        if (pkHub->m_ePendingLevel != HUB_LEVEL_TWO)
        {
            if (pkHub->m_ePendingLevel == HUB_LEVEL_THREE)
            {
                pkHub->ActivateAnimation(HUB_ANIM_FLOOR_2TO3, 
                    pkMadLab->GetAccumTime());
            }
        }
        break;
        }
    case HUB_ANIM_FLOOR_2TO3:
        {
        NiOutputDebugString("Move from 2 to 3 completed\n");
        pkHub->SetCurrentLevel(HUB_LEVEL_THREE);
        if (pkHub->m_ePendingLevel != HUB_LEVEL_THREE)
        {
            if (pkHub->m_ePendingLevel == HUB_LEVEL_TWO)
            {
                pkHub->ActivateAnimation(HUB_ANIM_FLOOR_3TO2, 
                    pkMadLab->GetAccumTime());
            }
        }
        break;
        }
    case HUB_ANIM_FLOOR_3TO2:
        {
        NiOutputDebugString("Move from 3 to 2 completed\n");
        pkHub->SetCurrentLevel(HUB_LEVEL_TWO);
        if (pkHub->m_ePendingLevel != HUB_LEVEL_TWO)
        {
            if (pkHub->m_ePendingLevel == HUB_LEVEL_ONE)
            {
                pkHub->ActivateAnimation(HUB_ANIM_FLOOR_2TO1, 
                    pkMadLab->GetAccumTime());
            }
        }
        break;
        }
    case HUB_ANIM_FLOOR_2TO1:
        {
        NiOutputDebugString("Move from 2 to 1 completed\n");
        pkHub->SetCurrentLevel(HUB_LEVEL_ONE);
        if (pkHub->m_ePendingLevel != HUB_LEVEL_ONE)
        {
            if (pkHub->m_ePendingLevel == HUB_LEVEL_TWO)
            {
                pkHub->ActivateAnimation(HUB_ANIM_FLOOR_1TO2, 
                    pkMadLab->GetAccumTime());
            }
        }
        break;
        }
    }
}
//---------------------------------------------------------------------------
void Room_Hub::SetScene(NiNode* pkSceneNode)
{
    ms_spScene = pkSceneNode;
}
//---------------------------------------------------------------------------
void Room_Hub::SetStartingLevel(Levels eLevel)
{
    ms_eStartingLevel = eLevel;
}
//---------------------------------------------------------------------------
void Room_Hub::SetCurrentLevel(Levels eLevel)
{
    m_eCurrentLevel = eLevel;
    
#if !defined(NO_SOUND)
    // Turn off the Moveing floor sound if we have arrived at the pending level
    if (m_eCurrentLevel == m_ePendingLevel)
    {
        StopSound(ROOMHUB_SOUNDS_MOVING_FLOOR);
        PlaySound(ROOMHUB_SOUNDS_MOVING_FLOOR_STOP);
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Hub::SetPendingLevel(Levels eLevel, float fTime)
{
    if (m_ePendingLevel != eLevel)
    {
        m_ePendingLevel = eLevel;
        if (m_ePendingLevel != m_eCurrentLevel)
        {
#if !defined(NO_SOUND)
            // Start the Sounds for changing levels
            PlaySound(ROOMHUB_SOUNDS_MOVING_FLOOR);
            PlaySound(ROOMHUB_SOUNDS_BELL);
#endif  //#if !defined(NO_SOUND)
            
            float fTimeStart = NiGetCurrentTimeInSec();
            
            float fTimeStop = NiGetCurrentTimeInSec();
            
            fTime += (fTimeStop - fTimeStart);
            
            switch (m_eCurrentLevel)
            {
            case HUB_LEVEL_ONE:
                ActivateAnimation(Room_Hub::HUB_ANIM_FLOOR_1TO2, fTime);
                break;
            case HUB_LEVEL_TWO:
                if (m_ePendingLevel == HUB_LEVEL_ONE)
                {
                    ActivateAnimation(Room_Hub::HUB_ANIM_FLOOR_2TO1, fTime);
                }
                else
                {
                    if (m_ePendingLevel == HUB_LEVEL_THREE)
                    {
                        ActivateAnimation(Room_Hub::HUB_ANIM_FLOOR_2TO3, 
                            fTime);
                    }
                }
                break;
            case HUB_LEVEL_THREE:
                ActivateAnimation(Room_Hub::HUB_ANIM_FLOOR_3TO2, fTime);
                break;
            }
        }
    }
}
//---------------------------------------------------------------------------
void Room_Hub::JumpToLevel(Levels eLevel)
{
    if (m_eCurrentLevel != eLevel)
    {
        m_ePendingLevel = eLevel;
        SetCurrentLevel(eLevel);
        
        Animations_Floor eAnim;
        switch (eLevel)
        {
        case HUB_LEVEL_ONE:
            eAnim = HUB_ANIM_FLOOR_1;
            break;
        case HUB_LEVEL_TWO:
            eAnim = HUB_ANIM_FLOOR_2;
            break;
        case HUB_LEVEL_THREE:
            eAnim = HUB_ANIM_FLOOR_3;
            break;
        default:
            assert(!"Illegal floor in JumpToLevel!");
            return;
        }
        ActivateAnimation(eAnim, MadLab::GetMadLab()->GetAccumTime());
        
        m_spNode_Root->Update(MadLab::GetMadLab()->GetAccumTime());
    }
}
//---------------------------------------------------------------------------
bool Room_Hub::GetLastTrigger(unsigned int& uiLevel, unsigned int& uiRoom)
{
    if (m_uiLastTrigger == 0xFFFFFFFF)
        return false;
    
    uiLevel = m_uiLastTrigger / HUB_DOOR_COUNT;
    uiRoom = m_uiLastTrigger % HUB_DOOR_COUNT;
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::ReportRoomTrigger(Room::RoomType eType, 
    Room_SingleDoor* pkRoom)
{
    unsigned int uiRoom;
    
    uiRoom = pkRoom->GetRoomIndex();
    {
        unsigned int uiLastRoom = uiRoom + m_eCurrentLevel * HUB_DOOR_COUNT;
        
        if (m_uiLastRoomTrigger != uiLastRoom)
        {
            MadLab::GetMadLab()->GetCameraControllerUI()->ResetTime();
            m_uiLastRoomTrigger = uiLastRoom;
            
            MadLabUtils::LogMessage("Last Room Trigger - Level %2d - "
                "Room %2d\n", m_eCurrentLevel, uiRoom);
            m_uiLastTrigger = 0xFFFFFFFF;
        }
        
        m_bInHubRoom = false;
        m_pkLastRoom = pkRoom;
    }
    
    
#if !defined(NO_SOUND)
    if(InHubRoom())
        PlayAllSounds();
    else
        StopAllSounds();
#endif  //#if !defined(NO_SOUND)
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::ReportRoomTriggerExit(Room::RoomType eType, 
    Room_SingleDoor* pkRoom)
{
    m_uiLastTrigger = 0xFFFFFFFF;
    m_uiLastRoomTrigger = 0xFFFFFFFF;
    return true;
}
//---------------------------------------------------------------------------
void Room_Hub::GetEntryPoint(unsigned int uiRoom, unsigned int uiLevel, 
    NiPoint3& kEntryPoint)
{
    if (uiRoom > HUB_DOOR_COUNT)
        return;
    if (uiLevel > HUB_LEVEL_COUNT)
        return;
    
    unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiRoom;
    
    kEntryPoint = m_akDefaultEntryPoint[uiIndex];
}
//---------------------------------------------------------------------------
bool Room_Hub::InitializeAnimationManager(void)
{
    if (m_pspAnimationNodes[HUB_ANIM_FLOOR] == 0)
        return false;
    
    m_pkAnimMngr = (AnimMngr_RoomMain*)AnimMngr_RoomMain::Create(
        m_pspAnimationNodes[HUB_ANIM_FLOOR]);
    if (!m_pkAnimMngr)
        return false;
    
    m_pkAnimMngr->SetSequenceCallbackAndContext(HUB_ANIM_FLOOR_1TO2, 
        AnimClampCB, this, HUB_ANIM_FLOOR_1TO2);
    m_pkAnimMngr->SetSequenceCallbackAndContext(HUB_ANIM_FLOOR_2TO3, 
        AnimClampCB, this, HUB_ANIM_FLOOR_2TO3);
    m_pkAnimMngr->SetSequenceCallbackAndContext(HUB_ANIM_FLOOR_3TO2, 
        AnimClampCB, this, HUB_ANIM_FLOOR_3TO2);
    m_pkAnimMngr->SetSequenceCallbackAndContext(HUB_ANIM_FLOOR_2TO1, 
        AnimClampCB, this, HUB_ANIM_FLOOR_2TO1);
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::ShutdownAnimationManager(void)
{
    // Shut it down
    delete m_pkAnimMngr;
    m_pkAnimMngr = 0;
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::CheckTriggerNodes(float fTime)
{
    NiNode* pkCamTransNode = ms_pkCameraController->GetTranslateNode();
    assert(pkCamTransNode);
    
    // See if the camera is in any of the trigger nodes
    NiPoint3 kPos = pkCamTransNode->GetWorldTranslate();
    
    // Only check the current level
    bool bInTrigger = false;
    unsigned int uiIndexBase = m_eCurrentLevel * HUB_DOOR_COUNT;
    unsigned int uiIndex;
    for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
    {
        uiIndex = uiIndexBase + uiDoor;
        if (m_apkDoorTriggers[uiIndex])
        {
#if defined (WIN32) && !defined(_XBOX)
            // Disable the room if the pix/vert shader version is too low
            if (uiDoor == 0 && m_eCurrentLevel == HUB_LEVEL_ONE &&
                !CardMatchesShaderVersion())
            {
                m_uiLastTrigger = 0xFFFFFFFF;
                ms_spStateMachine->ClearTrigger();
                return false;
            }
#endif
            if (m_apkDoorTriggers[uiIndex]->PointInTrigger(kPos))
            {
                m_uiLastTrigger = uiIndex;
                m_bInHubRoom = true;
                ms_spStateMachine->SetTrigger(m_eCurrentLevel,
                    (Doors)uiDoor);
                return true;
            }
        }
    }
    
    if (!bInTrigger)
    {
        m_uiLastTrigger = 0xFFFFFFFF;
        ms_spStateMachine->ClearTrigger();
    }
    
    return false;
}
//---------------------------------------------------------------------------
bool Room_Hub::FindDoorNodes(void)
{
    NiNode* pkNode_DoorTrigger;
    NiGeometry* pkGeom_DoorTrigger;
    
    for (unsigned int uiLevel = 0; uiLevel < HUB_LEVEL_COUNT; uiLevel++)
    {
        for (unsigned int uiDoor = 0; uiDoor < HUB_DOOR_COUNT; uiDoor++)
        {
            char szName[64];
            unsigned int uiIndex = uiLevel * HUB_DOOR_COUNT + uiDoor;
            
            // Grab the door nodes
            sprintf(szName, "node_door%d%d", uiLevel + 1, uiDoor + 1);
            m_aspNode_Doors[uiIndex] = 
                (NiNode*)m_spNode_Root->GetObjectByName(szName);
            assert(m_aspNode_Doors[uiIndex]);

            // Grab the door trigger nodes while we are here!
            sprintf(szName, "node_trigger_door%d%d", uiLevel + 1, 
                uiDoor + 1);
            
            pkNode_DoorTrigger = 
                (NiNode*)m_spNode_Root->GetObjectByName(szName);
            assert(pkNode_DoorTrigger);
            
            m_akDefaultEntryPoint[uiIndex] = 
                pkNode_DoorTrigger->GetWorldTranslate();
            
            // To keep from starting too close to the door, move the start 
            // point 30 inches closer to the center of the room
            NiPoint3 kMoveInVector = (m_spNode_Center->GetWorldTranslate() 
                - m_akDefaultEntryPoint[uiIndex]);
            kMoveInVector.Unitize();
            kMoveInVector *= 30.0f;
            m_akDefaultEntryPoint[uiIndex] += kMoveInVector;
            
            NiTransform kWorldTrans = m_spNode_Root->GetWorldTransform();
            
            NiTransform kDest;
            kWorldTrans.Invert(kDest);
            
            m_akDefaultEntryPoint[uiIndex] = kDest.m_fScale * 
                (kDest.m_Rotate * m_akDefaultEntryPoint[uiIndex]) + 
                kDest.m_Translate;
            
            pkGeom_DoorTrigger = 
                (NiGeometry*)pkNode_DoorTrigger->GetAt(0);
            assert(pkGeom_DoorTrigger);
            
            // Create the triggers
            if (!m_apkDoorTriggers[uiIndex])
            {
                m_apkDoorTriggers[uiIndex] = Trigger::Create(
                    pkGeom_DoorTrigger);
            }
            else
            {
                m_apkDoorTriggers[uiIndex]->Initialize(pkGeom_DoorTrigger);
            }

            m_akDoorTransforms[uiIndex] = 
                m_aspNode_Doors[uiIndex]->GetLocalTransform();
        }
    }
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::AttachCameraController(void)
{
    m_spFloorRiseNode = (NiNode*)m_spNode_Root->GetObjectByName(
        "floor rising");
    // Attach the camera controller to the floor node, so that it
    // moves w/ the floor.
    MadLab* pkMadLab = MadLab::GetMadLab();
    assert(pkMadLab);
    
    ms_pkCameraController = pkMadLab->GetCameraController();
    assert(ms_pkCameraController);
    
    ms_pkCameraController->AttachToNode(m_spFloorRiseNode);
    
    NiNode* pkFloor;
    
    //***       Level 1 was removed!        ***//
    //* That's why we are starting w/ floor02 *//
    pkFloor = (NiNode*)m_spNode_Root->GetObjectByName("floor02");
    assert(pkFloor);
    m_akFloorPoints[1] = pkFloor->GetWorldTranslate();
    pkFloor = (NiNode*)m_spNode_Root->GetObjectByName("floor03");
    assert(pkFloor);
    m_akFloorPoints[2] = pkFloor->GetWorldTranslate();
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Hub::LoadSolarMobile(void)
{
    NiNodePtr spNode = 0;
    NiNodePtr spNodeCenter = 0;
    
    NiStream kStream;
    
    kStream.Load(NiApplication::ConvertMediaFilename(ms_pszSolarMobile));
    
    int iCount = kStream.GetObjectCount();
    for (int i = 0; i < iCount; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);
        
        if (NiIsKindOf(NiNode, pkObject))
        {
            // Set first node as root
            spNode = (NiNode*)pkObject;
        }
    }
    
    if (spNode == 0)
        return false;
    
    spNodeCenter = (NiNode*)(spNode->GetObjectByName("node_center"));
    if (spNodeCenter == 0)
        return false;
    
    m_spSolarMobile = (NiNode*)(spNodeCenter->GetObjectByName(
        "node_anim_solar rotate"));
    if (m_spSolarMobile == 0)
    {
        return false;
    }
    else
    {
        spNode = (NiNode*)(m_spNode_Root->GetObjectByName(
            "floor rising"));
        if (spNode == 0)
            return false;
        
        m_spSunNode = (NiNode*)(spNodeCenter->GetObjectByName("P_Sun"));
        if (m_spSunNode == 0)
            return false;
        
        spNode->AttachChild(m_spSolarMobile);
        
        MadLabUtils::ResetAnimation(m_spSolarMobile, false, false);
        NiTimeController::StartAnimations(m_spSolarMobile, 
            MadLab::GetMadLab()->GetAccumTime());
    }
    
    return true;
}
//---------------------------------------------------------------------------
void Room_Hub::CreateSounds()
{
#if !defined(NO_SOUND)
    // Allocate the pointer array
    Room::CreateSounds();
    
    if (!m_ppkSounds)
        return;
    
    NiNode* pkNode;
    
    unsigned int uiType = NiAudioSource::TYPE_3D;
    int iLoopCount = NiAudioSource::LOOP_INFINITE;
    float fGain;
    float fMinDistance;
    float fMaxDistance;
    float fReferenceDistance;
    NiPoint3* pkTrans;
    NiPoint3 kTrans(0.0f, 0.0f, -300.0f);
    
    for (unsigned int ui = 0; ui < ROOMHUB_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
        case ROOMHUB_SOUNDS_MOBILE_BASE:
            pkNode = m_spSolarMobile;
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 100.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_MOBILE_LOWER_HUB:
            pkNode = (NiNode*)m_spSolarMobile->GetObjectByName(
                "Mobile hub Venus");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 500.0f;
            fReferenceDistance = 50.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_MOBILE_UPPER_HUB:
            pkNode = (NiNode*)m_spSolarMobile->GetObjectByName(
                "Mobile hub Satern");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 500.0f;
            fReferenceDistance = 50.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_MOVING_FLOOR:
            pkNode = m_spSolarMobile;
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 1000.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1000.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_DOOR:
            pkNode = m_spSolarMobile;
            iLoopCount = NiAudioSource::LOOP_SINGLE;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 100.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_BELL:
            pkNode = m_spSolarMobile;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 100.0f;
            iLoopCount = 3;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_MOVING_FLOOR_STOP:
            pkNode = m_spSolarMobile;
            iLoopCount = NiAudioSource::LOOP_SINGLE;
            fGain = 1.0f;
            fMinDistance = 1000.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1000.0f;
            pkTrans = 0;
            break;
        case ROOMHUB_SOUNDS_EARTH_LIGHTNING:
            pkNode = (NiNode*)m_spSolarMobile->GetObjectByName(
                "P_Sparks Earth");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 50.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 50.0f;
            pkTrans = &kTrans;
            break;
        case ROOMHUB_SOUNDS_URANUS_LIGHTNING:
            pkNode = (NiNode*)m_spSolarMobile->GetObjectByName(
                "P_Sparks Uranus");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 50.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 50.0f;
            pkTrans = &kTrans;
            break;
        }
        
        m_ppkSounds[ui] = Room::CreateAndInitializeSound(uiType,
            ms_apszSoundFiles[ui], pkNode, false, fGain, fMinDistance, 
            fMaxDistance, fReferenceDistance, iLoopCount, pkTrans);
        if (m_ppkSounds[ui] == 0)
        {
            // missing/failed sound
        }
    }
    
    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
    
    PlayAllSounds();
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Hub::PlayAllSounds()
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds || 
        (GetSoundStatus(ROOMHUB_SOUNDS_MOBILE_BASE) == NiAudioSource::PLAYING))
        return;
    
    PlaySound(ROOMHUB_SOUNDS_MOBILE_BASE);
    PlaySound(ROOMHUB_SOUNDS_MOBILE_LOWER_HUB);
    PlaySound(ROOMHUB_SOUNDS_MOBILE_UPPER_HUB);
    PlaySound(ROOMHUB_SOUNDS_EARTH_LIGHTNING);
    PlaySound(ROOMHUB_SOUNDS_URANUS_LIGHTNING);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
