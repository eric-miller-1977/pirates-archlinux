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
inline MadLab_StateMachine* MadLab_StateMachine::Create(
    RoomManager* pkRoomManager)
{
    MadLab_StateMachine* pkStateMachine = new MadLab_StateMachine(
        pkRoomManager);
    if (pkStateMachine)
    {
    }

    return pkStateMachine;
}
//---------------------------------------------------------------------------
inline MadLab_StateMachine::State MadLab_StateMachine::GetCurrentState(void)
{
    return m_eState;
}
//---------------------------------------------------------------------------
inline Room_Hub::Levels MadLab_StateMachine::GetCurrentLevel(void)
{
    return m_eCurrentLevel;
}
//---------------------------------------------------------------------------
inline Room_Hub::Doors MadLab_StateMachine::GetCurrentDoor(void)
{
    return m_eCurrentDoor;
}
//---------------------------------------------------------------------------
inline void MadLab_StateMachine::GetTrigger(Room_Hub::Levels& eLevel, 
    Room_Hub::Doors& eDoor)
{
    eLevel = m_eTriggerLevel;
    eDoor = m_eTriggerDoor;
}
//---------------------------------------------------------------------------
