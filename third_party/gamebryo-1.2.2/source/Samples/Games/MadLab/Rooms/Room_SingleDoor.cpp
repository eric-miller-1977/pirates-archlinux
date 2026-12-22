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
#include "Room_SingleDoor.h"

#include "MadLabUtils.h"
#include "Utilities/Trigger.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "RoomManager.h"
#include "MadLab_StateMachine.h"

#include <NiCameraController.h>
#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Hub* Room_SingleDoor::ms_pRoom_Hub = 0;
//---------------------------------------------------------------------------
Room_SingleDoor::Room_SingleDoor(RoomType eType) :
    Room(eType), m_spNode_Door(0), m_pkDoorTrigger(0), m_bInTrigger(false),
    m_bRoomExitDelayActive(false), m_uiRoomExitDelay(0), m_uiRoomIndex(0), 
    m_uiLevel(0), m_pkMainSplashScreen(0), m_bShowingSplashScreen(false) 
{
}
//---------------------------------------------------------------------------
Room_SingleDoor::~Room_SingleDoor(void)
{
    MadLab::GetMadLab()->GetCameraController()->
        ResetCollisionCollidees();

    StopAllSounds();
    DestroySounds();

    // Release the animation nodes
    if (m_pspAnimationNodes)
    {
        for (unsigned int ui = 0; ui < m_uiAnimNodeCount; ui++)
            m_pspAnimationNodes[ui] = 0;
        delete [] m_pspAnimationNodes;
    }
    m_uiAnimNodeCount = 0;
    m_pspAnimationNodes = 0;

    // Release all resources possible, BUT maintain the general information
    // about the room...
    m_spNode_Root = 0;
    m_spNode_Door = 0;
    m_spNode_Center = 0;
    m_spNode_BoundRoot = 0;

    if (m_pkDoorTrigger)
        m_pkDoorTrigger->Shutdown();

    // Flip the initialized flag so it will initialize the next time it's
    // needed
    m_bInitialized = false;

    delete [] m_pszName;
    m_pszName = 0;
    
    delete m_pkDoorTrigger;
    m_pkDoorTrigger = 0;

    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
// Static creation function - all derived classes should
// provide a similar function... one which returns
// a pointer to the base class (NiSampleEffect)
//---------------------------------------------------------------------------
Room* Room_SingleDoor::Create(RoomType eType, char* pszName)
{
    assert(!"Room_SingleDoor::Create - This should never be called!");

    Room_SingleDoor* pkRoom = new Room_SingleDoor(eType);
    if (pkRoom)
        pkRoom->SetName(pszName);

    return (Room*)pkRoom;
}
//---------------------------------------------------------------------------
// Initialize
// This function will load the actual room nif file, locating all the 
// relevant nodes required for it's operation. It also sets up the collision
// detection.
//---------------------------------------------------------------------------
bool Room_SingleDoor::Initialize(NiRenderer* pkRenderer)
{
    if (m_bInitialized)
    {
        return true;
    }

    // Set the renderer
    m_spRenderer = 0;
    m_spRenderer = pkRenderer;

    // Initialize the room, loading the resources required to update and
    // render it.
    //  Load the room
    m_spNode_Root = LoadNifFile(m_eType);
    if (m_spNode_Root == 0)
        return false;

    // Find the center node of the room. All nif files representing rooms
    // are required to have a node at the 'center' named "node_center".
    // ('center' is a bit of a misnomer here, as the node may not actually
    // be in the center of the room. It is lined up with the door node to
    // provide positioning information.)
    m_spNode_Center = (NiNode*)m_spNode_Root->GetObjectByName("node_center");
    assert(m_spNode_Center);

    // Find the door node for the room. Again, all nif fgiles representing
    // rooms are required to have a node at the door to the room named
    // "node_door1".
    m_spNode_Door = (NiNode*)m_spNode_Root->GetObjectByName("node_door1");
    assert(m_spNode_Door);

    // Reset all geometric objects in the to have the center node be their
    // parent.
    ResetRootParent(m_spNode_Root, m_spNode_Center);

    m_spNode_Root->UpdateProperties();
    m_spNode_Root->UpdateEffects();
    m_spNode_Root->Update(0.0f);

    InitializeRoomCollision();

    // Set the initialized flag so we don't do this agian
    m_bInitialized = true;

    return true;
}
//---------------------------------------------------------------------------
bool Room_SingleDoor::PrePrecacheProcess(void)
{
    // Set the default look at here, as the room will be positioned by now.
    // We add some height, so we aren't looking at the floor
    m_kDefaultLookAtPoint = m_spNode_Center->GetWorldTranslate() 
        + 150.0f * NiPoint3::UNIT_Z;

    return Room::PrePrecacheProcess();
}
//---------------------------------------------------------------------------
int Room_SingleDoor::UpdateRoom(float fTime)
{
    if (!m_bInRoom)
        return 0;

    Room::UpdateRoom(fTime);

    // Check the splash screen status...
    if (m_bInTrigger && m_bRoomExitDelayActive)
    {
        if (m_uiRoomExitDelay > 3)
        {
            // Reload the main room
            ms_spStateMachine->SetCurrentState(
                MadLab_StateMachine::STATE_RELOAD_MAIN);
        }
        else
        {
            m_uiRoomExitDelay++;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
int Room_SingleDoor::RenderSplashScreen(float fTime)
{
    // If the Room_Hub splash screen is active, draw it
    if (m_bShowingSplashScreen && m_pkMainSplashScreen)
    {
        m_pkMainSplashScreen->Draw();
        return 0;
    }

    return -1;
}
//---------------------------------------------------------------------------
// Input-handling overrides
//---------------------------------------------------------------------------
void Room_SingleDoor::ProcessInput()
{
    if (!m_bInTrigger)
        return;


    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        // RDOWN is 'A' button on Xbox and Gamecube.
        // It is the 'X' button on the PS2
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_RETURN))
        {
            // They want to go back to the main room!
            MadLabUtils::LogMessage("Return to MAIN room!\n");

            m_bRoomExitDelayActive = true;
            m_uiRoomExitDelay = 0;
            ms_spRoomManager->SetSplashScreenState(true);
        }
    }


    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
        {
            // They want to go back to the main room!
            MadLabUtils::LogMessage("Return to MAIN room!\n");

            m_bRoomExitDelayActive = true;
            m_uiRoomExitDelay = 0;
            ms_spRoomManager->SetSplashScreenState(true);
        }
    }
}
//---------------------------------------------------------------------------
bool Room_SingleDoor::FindDoorNodes(void)
{
    // Grab the door trigger nodes while we are here!
    NiNode* pkNode_DoorTrigger = (NiNode*)m_spNode_Root->GetObjectByName(
        "node_trigger_door1");
    assert(pkNode_DoorTrigger);

    // Use the trigger node as the offset point
    m_kDefaultEntryPoint = pkNode_DoorTrigger->GetWorldTranslate();

    // To keep from starting too close to the door, move the start point
    // 30 inches closer to the center of the room
    NiPoint3 kMoveInVector = 
        (m_spNode_Center->GetWorldTranslate() - m_kDefaultEntryPoint);
    kMoveInVector.Unitize();
    kMoveInVector *= 30.0f;
    m_kDefaultEntryPoint += kMoveInVector;

    // Tranform the initial position into local space of the room
    NiTransform kWorldTrans = m_spNode_Root->GetWorldTransform();
    
    NiTransform kDest;
    kWorldTrans.Invert(kDest);

    m_kDefaultEntryPoint = kDest.m_fScale * 
        (kDest.m_Rotate * m_kDefaultEntryPoint) + kDest.m_Translate;

    NiGeometry* pkGeom_DoorTrigger = (NiGeometry*)pkNode_DoorTrigger->GetAt(0);
    if (!pkGeom_DoorTrigger)
    {
        NiOutputDebugString("Failed to find door trigger!");
        assert(!"Failed to find door trigger!");
    }

    pkGeom_DoorTrigger->SetAppCulled(true);

    // Create the trigger
    if (!m_pkDoorTrigger)
    {
        m_pkDoorTrigger = Trigger::Create(pkGeom_DoorTrigger);
        if (!m_pkDoorTrigger)
            return false;
    }
    else
    {
        if (!m_pkDoorTrigger->Initialize(pkGeom_DoorTrigger))
            return false;
    }
    
    if (!m_pkDoorTrigger)
        return false;
    
    return true;
}
//---------------------------------------------------------------------------
unsigned int Room_SingleDoor::GetRoomIndex(void)
{
    return m_uiRoomIndex;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::SetRoomIndex(unsigned int uiIndex)
{
    m_uiRoomIndex = uiIndex;
}
//---------------------------------------------------------------------------
unsigned int Room_SingleDoor::GetLevel(void)
{
    return m_uiLevel;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::SetLevel(unsigned int uiLevel)
{
    m_uiLevel = uiLevel;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::OnEnterRoom(void)
{
    if (!m_bInRoom)
    {
        MadLabUtils::LogMessage("On Enter Room!\n");
        m_bInRoom = true;
        m_uiEntranceDelay = 0;

        NiPoint3 kTurnTo;

        GetLookAtPoint(kTurnTo);

        ms_pkCameraController->TurnTo(kTurnTo);

        PlayAllSounds();
    }
}
//---------------------------------------------------------------------------
bool Room_SingleDoor::InRoom(void)
{
    return m_bInRoom;
}
//---------------------------------------------------------------------------
bool Room_SingleDoor::IsInitialized(void)
{
    return m_bInitialized;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::GetEntryPoint(NiPoint3& kEntryPoint)
{
    kEntryPoint = m_kDefaultEntryPoint;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::GetLookAtPoint(NiPoint3& kLookAtPoint)
{
    kLookAtPoint = m_kDefaultLookAtPoint;
}
//---------------------------------------------------------------------------
bool Room_SingleDoor::CheckTriggerNodes(float fTime)
{
    assert(ms_pkCameraController);

    if (!m_pkDoorTrigger)
        return false;

    NiNode* pkCamTransNode = ms_pkCameraController->GetTranslateNode();
    assert(pkCamTransNode);

    // See if the camera is in any of the trigger nodes
    NiPoint3 kPos = pkCamTransNode->GetWorldTranslate();

    if (m_pkDoorTrigger->PointInTrigger(kPos))
    {
        if (!m_bInTrigger)
        {
            m_bInTrigger = true;
            // In trigger
            ms_spStateMachine->SetTrigger(Room_Hub::HUB_LEVEL_NONE, 
                Room_Hub::HUB_DOOR_INVALID);
        }
        return true;
    }

    // Clear the trigger
    m_bInTrigger = false;
    ms_spStateMachine->ClearTrigger();

    return false;
}
//---------------------------------------------------------------------------
void Room_SingleDoor::SetRoomHub(Room_Hub* pRoom_Hub)
{
    ms_pRoom_Hub = pRoom_Hub;
}
//---------------------------------------------------------------------------
