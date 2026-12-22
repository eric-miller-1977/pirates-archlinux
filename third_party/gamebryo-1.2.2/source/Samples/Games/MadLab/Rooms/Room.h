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
#ifndef ROOM_H
#define ROOM_H

#include "MadLabUtils.h"

#include <NiMain.h>

NiSmartPointer(Room);
NiSmartPointer(RoomManager);
NiSmartPointer(MadLab_StateMachine);

class NiCameraController;

#if !defined(NO_SOUND)
#include <NiAudioSource.h>
#endif  //#if !defined(NO_SOUND)

class Room : public NiObject
{
public:
    enum RoomType
    {
        ROOM_TYPE_INVALID   = -1,
        ROOM_TYPE_HUB,              // Main (hub) room
        ROOM_TYPE_CEMETERY,         // Cemetery
        ROOM_TYPE_PARTICLES,        // Particle effects room
        ROOM_TYPE_MAXPOLY,          // Max Polygon room
        ROOM_TYPE_SOUND,            // 3D Sound room
        ROOM_TYPE_MIRROR,           // Mirror room
        ROOM_TYPE_BALCONY,          // Balcony
        ROOM_TYPE_FIREICE,          // Fire & Ice room
        ROOM_TYPE_CLONE,            // Clone room
#if defined(WIN32) || defined(_XBOX)
        ROOM_TYPE_SNAILCAVE,        // SnailCave (DX8/Xbox only)
#endif  //#if defined(WIN32) || defined(_XBOX)
        // New rooms go here
        ROOM_TYPE_COUNT
    };

protected:
    Room(RoomType eType);

public:
    virtual ~Room(void);

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);
    // Static load function
    static NiNodePtr LoadNifFile(RoomType eType);

    // Initialize and Shutdown functions allow for rooms to be 'shut-down' 
    // without completely destroying them. This will allow for them to free
    // up a maximum amount of their used resource, while still allowing
    // for quick 'reopening' of the room.
    virtual bool Initialize(NiRenderer* pkRenderer);
    virtual bool Shutdown(void);

    virtual bool PrePrecacheProcess(void);
    virtual bool PrecacheRoom(void);
    virtual bool PostPrecacheProcess(void);

    // Accessors
    RoomType GetType(void);
    void SetName(char* pszName);
    char* GetName(void);

    // Node retrieval
    NiNodePtr GetRootNode(void);
    NiNodePtr GetCenterNode(void);

    // Static functions - used to set static members
    static void SetCameraController(NiCameraController* pkCameraController);
    static void SetRoomManager(RoomManager* pkRoomManager);
    static void SetStateMachine(MadLab_StateMachine* pkStateMachine);

    // PreUpdate
    virtual int PreUpdateRoom(float fTime);
    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);
    // PreRender
    virtual int PreRenderRoom(float fTime);
    // RenderRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly rendering the current effect(s)
    // which require seperate rendering.
    virtual int RenderRoom(float fTime);

    // Input-handling overrides
    virtual void ProcessInput();

    virtual bool FindDoorNodes(void);

    virtual void OnEnterRoom(void);
    virtual void OnExitRoom(void);

    bool InRoom(void);

    virtual bool IsInitialized(void);

protected:
    virtual bool CheckTriggerNodes(float fTime);

    void ResetRootParent(NiAVObject* pkObject, NiAVObject* pkNewRootParent);
    void InitializeRoomCollision();

    virtual bool FindAnimationNodes(unsigned int uiNodeCount, 
        char** ppszNodeNames, bool bAppTime, bool bClamp, 
        bool bStart = false);

    // Sound Functions
    virtual void CreateSounds();
    virtual void DestroySounds();
    virtual void PlayAllSounds();
    virtual void StopAllSounds();
    virtual void PlaySound(unsigned int uiIndex);
    virtual void StopSound(unsigned int uiIndex);
#if !defined(NO_SOUND)
    virtual NiAudioSource::Status GetSoundStatus(unsigned int uiIndex);
    static NiAudioSource* CreateAndInitializeSound(unsigned int uiType,
        const char* pcFilename, NiNode* pkLinkNode, bool bStreaming,
        float fGain, float fMinDistance, float fMaxDistance,
        float fReferenceDistance, int iLoopCount, NiPoint3* pkTrans = 0);
#endif  //#if !defined(NO_SOUND)

    static NiCameraController* ms_pkCameraController;
    static RoomManagerPtr ms_spRoomManager;
    static MadLab_StateMachinePtr ms_spStateMachine;

    RoomType m_eType;
    char* m_pszName;
    bool m_bInitialized;
    NiRendererPtr m_spRenderer;

    // Some handy nodes to keep track of
    NiNodePtr m_spNode_Root;
    NiNodePtr m_spNode_Center;
    NiNodePtr m_spNode_BoundRoot;

    // Animation nodes
    unsigned int m_uiAnimNodeCount;
    NiNodePtr* m_pspAnimationNodes;

    // Room-room transition variables
    bool m_bInRoom;
    unsigned int m_uiEntranceDelay;

#if !defined(NO_SOUND)
    // Sounds
    // Number of sounds in the room instance
    unsigned int m_uiSoundCount;
    // Array of sound pointers
    NiAudioSource** m_ppkSounds;
#endif  //#if !defined(NO_SOUND)
};

#include "Room.inl"

#endif  //ROOM_H
