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
#ifndef ROOM_HUB_H
#define ROOM_HUB_H

#include "Room_SingleDoor.h"

class AnimMngr_RoomMain;
class NiCameraController;
class Trigger;


#ifndef NO_SOUND
class NiAudioSource;
#endif

// Room_Hub is a special case room, which has a nif file all to itself.
// For this reason, the class derives from Room as opposed to a specifc
// room sub-class, such as Room_Large.
class Room_Hub : public Room
{
public:
    enum Levels
    {
        HUB_LEVEL_INVALID = -1,
        HUB_LEVEL_ONE   = 0,
        HUB_LEVEL_TWO,
        HUB_LEVEL_THREE,
        HUB_LEVEL_COUNT,
        HUB_LEVEL_NONE
    };

    enum Doors
    {
        HUB_DOOR_INVALID = -1,
        HUB_DOOR_1  = 0,
        HUB_DOOR_2,
        HUB_DOOR_3,
        HUB_DOOR_4,
        HUB_DOOR_COUNT
    };

    enum AnimNodes
    {
        HUB_ANIM_FLOOR  = 0,
//      HUB_ANIM_SOLAR,
        HUB_ANIM_COUNT
    };

    enum Animations_Floor
    {
        HUB_ANIM_SOLAR_360  = 0,
        HUB_ANIM_FLOOR_1,
        HUB_ANIM_FLOOR_1TO2,
        HUB_ANIM_FLOOR_2,
        HUB_ANIM_FLOOR_2TO3,
        HUB_ANIM_FLOOR_3,
        HUB_ANIM_FLOOR_3TO2,
        HUB_ANIM_FLOOR_2TO1,
        HUB_ANIM_FLOOR_COUNT
    };

    enum Sounds
    {
        ROOMHUB_SOUNDS_MOBILE_BASE  = 0,
        ROOMHUB_SOUNDS_MOBILE_LOWER_HUB,
        ROOMHUB_SOUNDS_MOBILE_UPPER_HUB,
        ROOMHUB_SOUNDS_MOVING_FLOOR,
        ROOMHUB_SOUNDS_DOOR,
        ROOMHUB_SOUNDS_BELL,
        ROOMHUB_SOUNDS_MOVING_FLOOR_STOP,
        ROOMHUB_SOUNDS_EARTH_LIGHTNING,
        ROOMHUB_SOUNDS_URANUS_LIGHTNING,
        ROOMHUB_SOUNDS_COUNT
    };

protected:
    Room_Hub(RoomType eType);

public:
    virtual ~Room_Hub(void);

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    // Initialize and Shutdown functions allow for rooms to be 'shut-down' 
    // without completely destroying them. This will allow for them to free
    // up a maximum amount of their used resource, while still allowing
    // for quick 'reopening' of the room.
    virtual bool Initialize(NiRenderer* pkRenderer);
    virtual bool Shutdown(void);

    // Accessors
    NiNodePtr GetFloorRiseNode(void);
    NiNodePtr GetDoorNode(unsigned int uiLevel, unsigned int uiDoor);
    NiTransform* GetDoorTransform(unsigned int uiLevel, unsigned int uiDoor);
    NiPoint3* GetFloorPoint(unsigned int uiLevel);

    // PreUpdate
    virtual int PreUpdateRoom(float fTime);
    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);

    // Input-handling overrides
    virtual void ProcessInput();

    // Animation functions
    bool ActivateAnimation(Animations_Floor eFloorAnim, float fTime);
    bool DeactivateAnimation(Animations_Floor eFloorAnim);
    static void AnimClampCB(float fTime, void* pvContext, 
        unsigned int uiContext);

    static void SetScene(NiNode* pkSceneNode);

    static void SetStartingLevel(Levels eLevel);
    void SetCurrentLevel(Levels eLevel);
    Levels GetCurrentLevel();
    void SetPendingLevel(Levels eLevel, float fTime);
    Levels GetPendingLevel();
    void JumpToLevel(Levels eLevel);

    bool GetLastTrigger(unsigned int& uiLevel, unsigned int& uiRoom);
    bool ReportRoomTrigger(Room::RoomType eType, Room_SingleDoor* pkRoom);
    bool ReportRoomTriggerExit(Room::RoomType eType, 
        Room_SingleDoor* pkRoom);

    bool InHubRoom(void);
    virtual void GetEntryPoint(unsigned int uiRoom, unsigned int uiLevel, 
        NiPoint3& kEntryPoint);

protected:
    bool InitializeAnimationManager(void);
    bool ShutdownAnimationManager(void);
    
    virtual bool CheckTriggerNodes(float fTime);

    bool FindDoorNodes(void);
    bool AttachCameraController(void);
    bool LoadSolarMobile(void);

    // Sound Functions
    virtual void CreateSounds();
    virtual void PlayAllSounds();

    static NiNodePtr ms_spScene;

    Levels m_eJumpingLevel;
    Levels m_ePendingLevel;
    Levels m_eCurrentLevel;

    NiNodePtr m_aspNode_Doors[HUB_LEVEL_COUNT * HUB_DOOR_COUNT];
    NiNodePtr m_spFloorRiseNode;
    NiTransform m_akDoorTransforms[HUB_LEVEL_COUNT * HUB_DOOR_COUNT];
    NiPoint3 m_akFloorPoints[HUB_LEVEL_COUNT];

    static char* ms_pszSolarMobile;
    NiNodePtr m_spSolarMobile;
    NiNodePtr m_spSunNode;

    bool m_bIdleMode;

    bool m_bCompleteShutdown;

    Trigger* m_apkDoorTriggers[HUB_LEVEL_COUNT * HUB_DOOR_COUNT];
    unsigned int m_uiLastTrigger;
    unsigned int m_uiLastRoomTrigger;
    Room_SingleDoor* m_pkLastRoom;
    bool m_bInHubRoom;

    // Default entry points
    NiPoint3 m_akDefaultEntryPoint[HUB_LEVEL_COUNT * HUB_DOOR_COUNT];

    static char* ms_apszAnimationNodes[HUB_ANIM_COUNT];

    AnimMngr_RoomMain* m_pkAnimMngr;
    static char* ms_apszAnimFloor_SeqNames[HUB_ANIM_FLOOR_COUNT];

    static Levels ms_eStartingLevel;

#ifndef NO_SOUND
    // Sounds
    static char* ms_apszSoundFiles[ROOMHUB_SOUNDS_COUNT];
#endif
};

#include "Room_Hub.inl"

#endif  //ROOM_HUB_H
