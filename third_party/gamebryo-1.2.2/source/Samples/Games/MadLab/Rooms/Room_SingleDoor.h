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
#ifndef ROOM_SINGLEDOOR_H
#define ROOM_SINGLEDOOR_H

#include "Room.h"
#include "Utilities/SplashScreen.h"

class Room_Hub;
class Trigger;

class Room_SingleDoor : public Room
{
public:

protected:
    Room_SingleDoor(RoomType eType);

public:
    virtual ~Room_SingleDoor(void);

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PrePrecacheProcess(void);

    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);
    
    // Render the splash screen for the main room
    int RenderSplashScreen(float fTime);

    // Input-handling overrides
    virtual void ProcessInput();

    // Node retrieval
    NiNodePtr GetDoorNode(void);

    // Static functions - used to set static members
    static void SetCameraController(NiCameraController* pkCameraController);
    static void SetRoomHub(Room_Hub* pRoom_Hub);

    virtual bool FindDoorNodes(void);

    unsigned int GetRoomIndex(void);
    void SetRoomIndex(unsigned int uiIndex);
    unsigned int GetLevel(void);
    void SetLevel(unsigned int uiLevel);

    virtual void OnEnterRoom(void);

    bool InRoom(void);

    virtual bool IsInitialized(void);
    virtual void GetEntryPoint(NiPoint3& kEntryPoint);
    virtual void GetLookAtPoint(NiPoint3& kLookAtPoint);

protected:
    virtual bool CheckTriggerNodes(float fTime);

    static Room_Hub* ms_pRoom_Hub;

    unsigned int m_uiRoomIndex;
    unsigned int m_uiLevel;

    // Some handy nodes to keep track of
    NiNodePtr m_spNode_Door;

    // Trigger for the door
    Trigger* m_pkDoorTrigger;
    bool m_bInTrigger;
    bool m_bRoomExitDelayActive;
    unsigned int m_uiRoomExitDelay;

    // Default entry and look-at points
    NiPoint3 m_kDefaultEntryPoint;
    NiPoint3 m_kDefaultLookAtPoint;

    // SplashScreen info
    SplashScreen* m_pkMainSplashScreen;
    bool m_bShowingSplashScreen;
    unsigned int m_uiShowSplashScreenCount;

};

typedef NiPointer<Room_SingleDoor> Room_SingleDoorPtr;

#include "Room_SingleDoor.inl"

#endif  //ROOM_SINGLEDOOR_H
