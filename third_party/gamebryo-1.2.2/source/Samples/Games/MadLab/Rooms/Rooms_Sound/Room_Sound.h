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
#ifndef ROOM_SOUNDS_H
#define ROOM_SOUNDS_H

#include "Room_SingleDoor.h"

class Room_Sound : public Room_SingleDoor
{
public:
    enum
    {
        RMSOUND_ANIMNODE_INVALID = -1,
        RMSOUND_ANIMNODE_BOGGIELIGHT,
        RMSOUND_ANIMNODE_SPARK,
        RMSOUND_ANIMNODE_PHONOGRAPH,
        RMSOUND_ANIMNODE_COUNT
    };

    enum Sounds
    {
        RMSOUND_SOUNDS_WINDOW = 0,
        RMSOUND_SOUNDS_JACOBSLADDER,
        RMSOUND_SOUNDS_PHONOGRAPH,
        RMSOUND_SOUNDS_COUNT
    };

protected:
    Room_Sound(RoomType eType);

public:
    virtual ~Room_Sound();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

protected:
    // Sound Functions
    virtual void CreateSounds();

    static char* m_apszAnimationNodes[RMSOUND_ANIMNODE_COUNT];

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMSOUND_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)

};

#endif  //ROOM_SOUNDS_H
