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
#ifndef ROOMMANAGER_H
#define ROOMMANAGER_H

#include <NiSmartPointer.h>
#include "Room_SingleDoor.h"
#include "RoomHeaders.h"
#include "Utilities/RoomSplashScreen.h"
#include <NiCameraController.h>

NiSmartPointer(MadLab_StateMachine);

class RoomManager : public NiRefObject
{
protected:
    RoomManager(NiRenderer* pkRenderer);

public:
    ~RoomManager(void);

    // Static creation function - must be used to create an instance of the
    // class
    static RoomManager* Create(NiRenderer* pkRenderer);

    // Fetch room name
    // NOTE: This function assumes you are passing in an array of characters
    // which will be large enough to hold the file name! 
    // NO ERROR CHECKING IS PERFORMED!
    bool GetRoomNifFileName(Room::RoomType eType, char* pszName);

    // Current room setting
    Room::RoomType GetCurrentRoomType(void);
    bool SetCurrentRoom(Room::RoomType eType);
    bool SetCurrentRoom(Room_Hub::Levels eLevel, Room_Hub::Doors eDoor);
    bool GetRoomLevelAndDoor(Room::RoomType eType, Room_Hub::Levels& eLevel, 
        Room_Hub::Doors& eDoor);
    bool OnEnterRoom(void);

    // Level setting - for moving the floor in the hub
    void SetPendingLevel(Room_Hub::Levels eLevel, float fTime);

    // Skydome functions
    void EnableSkyDome(bool bEnable);
    NiNodePtr GetSkyDome(void);

    // Splashscreen functions
    bool SetRoomSplashScreen(Room::RoomType eType);
    bool SetRoomSplashScreen(Room_Hub::Levels eLevel, Room_Hub::Doors eDoor);
    bool SetSplashScreenState(bool bLoading);
    void KillRoomSplashScreen(void);

    // PreUpdate
    int PreUpdate(float fTime);
    // Update - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    int Update(float fTime);
    // PreRender
    int PreRender(float fTime);
    // Render - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly rendering the current effect(s)
    // which require seperate rendering.
    int Render(float fTime);

    // Render the room splash screens
    int RenderSplashScreen(float fTime);

    // Input-handling overrides
    void ProcessInput();

    // Camera Controller
    static void SetCameraController(NiCameraController* pkCameraController);
    // State machine
    static void SetStateMachine(MadLab_StateMachine* pkStateMachine);

protected:
    typedef Room* (*RoomCreationFunction)(Room::RoomType eType, 
        char* pszName);

    class RoomInfo
    {
    public:
        RoomInfo();
        RoomInfo(Room::RoomType eType, char* pszDirectory, char* pszNifFile,
            Room_Hub::Levels eLevel, Room_Hub::Doors eDoor, float fRotation,
            char* pszRoomName, RoomCreationFunction pfnCreate);

        Room::RoomType m_eType;             // Type of room
        char* m_pszDirectory;               // Directory for room data files
        char* m_pszNifFile;                 // Nif file for the room
        Room_Hub::Levels m_eLevel;          // Floor of the hub room
        Room_Hub::Doors m_eDoor;            // Door of the hub room
        float m_fRotation;                  // Amt to rotate the room
        char* m_pszRoomName;                // Name of room
        RoomCreationFunction m_pfnCreate;   // Room creation function
    };

    // This function is used since the order may not be the same
    // as the order of enumeration
    RoomInfo* GetRoomInfo(Room::RoomType eType);
    RoomInfo* GetRoomInfo(Room_Hub::Levels eLevel, Room_Hub::Doors eDoor);

    bool PositionRoom(Room_SingleDoor* pkRoom);
    bool LoadHubDoorTransforms(Room_Hub* pkRoom_Hub);
    bool CreateRoomSplashScreen(char* pszDirectory);
    bool CreateSkyDome(void);

    // Variables
    static RoomInfo ms_akRoomInfo[Room::ROOM_TYPE_COUNT];

    NiRendererPtr m_spRenderer;
    Room::RoomType m_eCurrentRoomType;
    RoomPtr m_spCurrentRoom;

    static char* ms_pszSkyDome;
    bool m_bSkyDomeEnabled;
    NiNodePtr m_spNode_SkyDome;

    Room_Hub::Levels m_eSplashScreenLevel;
    Room_Hub::Doors m_eSplashScreenDoor;
    SplashScreenPtr m_spSplashScreen;

    // Transforms of the Room_Hub door nodes.
    // These are used for positioning the rooms
    bool m_bHubDoorTransformsLoaded;
    NiTransform m_akDoorTransforms[Room_Hub::HUB_LEVEL_COUNT * 
        Room_Hub::HUB_DOOR_COUNT];
    NiPoint3 m_akFloorPoints[Room_Hub::HUB_LEVEL_COUNT];

    static NiCameraController* ms_pkCameraController;
    static MadLab_StateMachinePtr ms_spMadLab_StateMachine;

    // Current level
    Room_Hub::Levels m_eCurrentLevel;
    // Previous room
    Room::RoomType m_ePreviousRoom;
    // Default starting level - to allow for starting on different floors
    static Room_Hub::Levels ms_eStartingLevel;
};

NiSmartPointer(RoomManager);

#include "RoomManager.inl"

#endif  //ROOMMANAGER_H
