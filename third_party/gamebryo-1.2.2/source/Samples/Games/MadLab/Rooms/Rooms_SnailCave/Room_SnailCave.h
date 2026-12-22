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
#ifndef ROOM_SNAILCAVE_H
#define ROOM_SNAILCAVE_H

#include "Room_SingleDoor.h"

bool CardMatchesShaderVersion();

class NiCameraController;

class Room_SnailCave : public Room_SingleDoor
{
public:
    enum
    {
        RMSNAILCAVE_ANIMNODE_INVALID = -1,
        RMSNAILCAVE_ANIMNODE_COUNT
    };

    enum Sounds
    {
        RMSNAILCAVE_SOUNDS_COUNT = 1
    };

protected:
    Room_SnailCave(RoomType eType);

public:
    virtual ~Room_SnailCave();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PrePrecacheProcess(void);
    virtual bool PrecacheRoom(void) {return true;};

    // Accessors

    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);

    virtual void OnEnterRoom(void);

protected:
    // Sound Functions
    virtual void CreateSounds();
    virtual void PlayAllSounds();

    virtual void AttachPixelAndVertexShaders(NiNode* pkRoot);
    virtual NiNodePtr LoadNif(char* pcFilename);

    char* m_pszShaderPath;
#if 0
    static char* m_apszAnimationNodes[RMSNAILCAVE_ANIMNODE_COUNT];
#endif

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMSNAILCAVE_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)
};

#endif  //ROOM_SNAILCAVE_H
