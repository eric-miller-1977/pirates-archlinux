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
#ifndef MADLAB_STATEMACHINE_H
#define MADLAB_STATEMACHINE_H

#include <NiSmartPointer.h>
#include "Rooms/RoomManager.h"

class MadLab_StateMachine : public NiRefObject
{
public:
    enum State
    {
        STATE_INVALID   = -1,
        STATE_STROLLING,
        STATE_INTRIGGER,
        STATE_JUMPING_ROOM,
        STATE_ROOMLOAD_DELAY,
        STATE_ROOMLOADING,
        STATE_INROOM,
        STATE_RELOAD_MAIN
    };

protected:
    MadLab_StateMachine(RoomManager* pkRoomManager);

public:
    ~MadLab_StateMachine(void);

    // Static creation function - must be used to create an instance of the
    // class
    static MadLab_StateMachine* Create(RoomManager* pkRoomManager);

    State GetCurrentState(void);
    void SetCurrentState(State eState);
    
    void HandleStateTransition_Strolling(void);
    void HandleStateTransition_InTrigger(void);
    void HandleStateTransition_JumpingRoom(void);
    void HandleStateTransition_RoomLoadDelay(void);
    void HandleStateTransition_RoomLoading(void);
    void HandleStateTransition_InRoom(void);
    void HandleStateTransition_ReloadMain(void);

    void ProcessState_Strolling(void);
    void ProcessState_InTrigger(void);
    void ProcessState_JumpingRoom(void);
    void ProcessState_RoomLoadDelay(void);
    void ProcessState_RoomLoading(void);
    void ProcessState_InRoom(void);
    void ProcessState_ReloadMain(void);

    void ProcessCurrentState(void);

    Room_Hub::Levels GetCurrentLevel(void);
    Room_Hub::Doors GetCurrentDoor(void);
    Room::RoomType GetCurrentRoom(void);

    void SetTrigger(Room::RoomType eType, Room_SingleDoor* pkRoomSD);
    void SetTrigger(Room_Hub::Levels eLevel, Room_Hub::Doors eDoor);
    void GetTrigger(Room_Hub::Levels& eLevel, Room_Hub::Doors& eDoor);
    void ClearTrigger(void);

    void JumpToRoom(Room::RoomType eType);

protected:
    State m_eState;

    // Values for jumping between levels and rooms
    unsigned int m_uiJumpingCount;
    Room_Hub::Doors m_eJumpingDoor;
    Room_Hub::Levels m_eJumpingLevel;
    // Current level and door
    Room_Hub::Levels m_eCurrentLevel;
    Room_Hub::Doors m_eCurrentDoor;
    // Reported triggers, and previous triggers
    Room_Hub::Levels m_eTriggerLevel;
    Room_Hub::Doors m_eTriggerDoor;
    // Default starting level - to allow for starting on different floors
    static Room_Hub::Levels ms_uiStartingLevel;

    RoomManagerPtr m_spRoomManager;
};

NiSmartPointer(MadLab_StateMachine);

#include "MadLab_StateMachine.inl"

#endif  //MADLAB_STATEMACHINE_H
