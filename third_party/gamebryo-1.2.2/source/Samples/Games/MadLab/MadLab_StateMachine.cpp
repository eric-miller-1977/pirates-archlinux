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
// MadLab_StateMachine Inline Functions
//---------------------------------------------------------------------------
#include "MadLab_StateMachine.h"
#include "MadLab.h"

Room_Hub::Levels MadLab_StateMachine::ms_uiStartingLevel = 
    Room_Hub::HUB_LEVEL_TWO;
//---------------------------------------------------------------------------
MadLab_StateMachine::MadLab_StateMachine(RoomManager* pkRoomManager)
{
    m_spRoomManager = pkRoomManager;

    SetCurrentState(STATE_STROLLING);
    
    m_uiJumpingCount = 0;
    m_eJumpingLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eJumpingDoor = Room_Hub::HUB_DOOR_INVALID;
    m_eCurrentLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eCurrentDoor = Room_Hub::HUB_DOOR_INVALID;
}
//---------------------------------------------------------------------------
MadLab_StateMachine::~MadLab_StateMachine(void)
{
    m_spRoomManager = 0;
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::SetCurrentState(State eState)
{
    if (m_eState == eState)
        return;
    
    switch (eState)
    {
    case STATE_STROLLING:
        HandleStateTransition_Strolling();
        break;
    case STATE_INTRIGGER:
        HandleStateTransition_InTrigger();
        break;
    case STATE_JUMPING_ROOM:
        HandleStateTransition_JumpingRoom();
        break;
    case STATE_ROOMLOAD_DELAY:
        HandleStateTransition_RoomLoadDelay();
        break;
    case STATE_ROOMLOADING:
        HandleStateTransition_RoomLoading();
        break;
    case STATE_INROOM:
        HandleStateTransition_InRoom();
        break;
    case STATE_RELOAD_MAIN:
        HandleStateTransition_ReloadMain();
        break;
    case STATE_INVALID:
    default:
        // This is bad
        return;
    }
    
    m_eState = eState;
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_Strolling(void)
{
    // We are walking around a room, not in a trigger, so kill the
    // splash screen if we have one showing.
    m_spRoomManager->KillRoomSplashScreen();
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_InTrigger(void)
{
    // We are in a trigger, so set the splash screen for the room we could
    // enter.
    if (m_spRoomManager->GetCurrentRoomType() == Room::ROOM_TYPE_HUB)
    {
        m_spRoomManager->SetRoomSplashScreen(m_eTriggerLevel, 
            m_eTriggerDoor);
    }
    else
    {
        m_spRoomManager->SetRoomSplashScreen(Room::ROOM_TYPE_HUB);
    }
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_JumpingRoom(void)
{
    // Reset the jumping count
    m_uiJumpingCount = 0;
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_RoomLoadDelay(void)
{
    // We are transitioning into a room load, so we want to set the current
    // splash screen to show the loading image.
    m_spRoomManager->SetSplashScreenState(true);

    // Jumping does NOT use this state, so 'clear' it
    m_eJumpingLevel = Room_Hub::HUB_LEVEL_INVALID;

    // Reset the jumping count
    m_uiJumpingCount = 0;
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_RoomLoading(void)
{
    // Tell the room manager to load the room we are about to enter
    m_spRoomManager->SetCurrentRoom(m_eTriggerLevel, m_eTriggerDoor);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_InRoom(void)
{
    // We are in the room, so drop the loading splash screen
    m_spRoomManager->KillRoomSplashScreen();
    // Tell the room manager to trigger the EnterRoom message
    m_spRoomManager->OnEnterRoom();
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::HandleStateTransition_ReloadMain(void)
{
    // No transition action required.
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_Strolling(void)
{
    // No process action required.
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_InTrigger(void)
{
    // No process action required.
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_JumpingRoom(void)
{
    // Delay a few frames to show the splash screen on delayed-rendering
    // platforms
    m_uiJumpingCount++;
    if (m_uiJumpingCount < 3)
        return;
    
    // Now, enter the room
    if (m_spRoomManager->SetCurrentRoom(m_eJumpingLevel, m_eJumpingDoor))
    {
        m_eCurrentLevel = m_eJumpingLevel;
        m_eCurrentDoor = m_eJumpingDoor;

        SetCurrentState(STATE_INROOM);
    }
    else
    {
        assert(0);
    }
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_RoomLoadDelay(void)
{
    // Delay a few frames to show the splash screen on delayed-rendering
    // platforms
    m_uiJumpingCount++;
    if (m_uiJumpingCount > 3)
        SetCurrentState(STATE_ROOMLOADING);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_RoomLoading(void)
{
    // Since we jump right to a room after loading it... 
    SetCurrentState(STATE_INROOM);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_InRoom(void)
{
    // Nothing do to, we are in the room, so just continue updating it
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessState_ReloadMain(void)
{
    m_spRoomManager->SetCurrentRoom(Room::ROOM_TYPE_HUB);

    m_eCurrentLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eCurrentDoor = Room_Hub::HUB_DOOR_INVALID;

    SetCurrentState(STATE_STROLLING);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ProcessCurrentState(void)
{
    switch (m_eState)
    {
    case STATE_STROLLING:
        ProcessState_Strolling();
        break;
    case STATE_INTRIGGER:
        ProcessState_InTrigger();
        break;
    case STATE_JUMPING_ROOM:
        ProcessState_JumpingRoom();
        break;
    case STATE_ROOMLOAD_DELAY:
        ProcessState_RoomLoadDelay();
        break;
    case STATE_ROOMLOADING:
        ProcessState_RoomLoading();
        break;
    case STATE_INROOM:
        ProcessState_InRoom();
        break;
    case STATE_RELOAD_MAIN:
        ProcessState_ReloadMain();
        break;
    case STATE_INVALID:
    default:
        // This is bad
        return;
    }
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::SetTrigger(Room::RoomType eType, 
    Room_SingleDoor* pkRoomSD)
{
    if (pkRoomSD)
    {
        SetTrigger((Room_Hub::Levels)pkRoomSD->GetLevel(), 
            (Room_Hub::Doors)pkRoomSD->GetRoomIndex());
    }
    else
    {
        // We are assuming in this case it is the hub room
        assert(Room::ROOM_TYPE_HUB == eType);
        SetTrigger(Room_Hub::HUB_LEVEL_INVALID, Room_Hub::HUB_DOOR_INVALID);
    }
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::SetTrigger(Room_Hub::Levels eLevel, 
    Room_Hub::Doors eDoor)
{
    if ((m_eTriggerLevel == eLevel) && (m_eTriggerDoor == eDoor) &&
        (m_eTriggerLevel != Room_Hub::HUB_LEVEL_INVALID) && 
        (m_eTriggerDoor != Room_Hub::HUB_DOOR_INVALID))
    {
        return;
    }

    m_eTriggerLevel = eLevel;
    m_eTriggerDoor = eDoor;

    SetCurrentState(STATE_INTRIGGER);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::ClearTrigger(void)
{
    if ((m_eTriggerLevel == Room_Hub::HUB_LEVEL_INVALID) &&
        (m_eTriggerDoor = Room_Hub::HUB_DOOR_INVALID))
    {
        return;
    }
        
    m_eTriggerLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eTriggerDoor = Room_Hub::HUB_DOOR_INVALID;

    SetCurrentState(STATE_STROLLING);
}
//---------------------------------------------------------------------------
void MadLab_StateMachine::JumpToRoom(Room::RoomType eType)
{
    // We need to find the room...
    Room_Hub::Levels eLevel;
    Room_Hub::Doors eDoor;

    if (!m_spRoomManager->GetRoomLevelAndDoor(eType, eLevel, eDoor))
    {
        NiOutputDebugString("JumpToRoom> Failed to find room!");
        return;
    }
    
    // First determine the level it is on
    if ((eLevel == m_eCurrentLevel) && (eDoor == m_eCurrentDoor))
    {
        // Already there
        NiOutputDebugString("JumpToRoom> Already there!");
        return;
    }
    
    m_eJumpingDoor = eDoor;
    m_eJumpingLevel = eLevel;
    
    m_spRoomManager->SetRoomSplashScreen(eType);
    m_spRoomManager->SetSplashScreenState(true);

    // Make sure we are on that level
    if (eLevel != m_eCurrentLevel)
        m_uiJumpingCount = 0;
    else
        m_uiJumpingCount = 4;
    
    SetCurrentState(STATE_JUMPING_ROOM);
}
//---------------------------------------------------------------------------
