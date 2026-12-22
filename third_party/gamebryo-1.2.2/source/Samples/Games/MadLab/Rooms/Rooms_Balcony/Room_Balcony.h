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
#ifndef ROOM_BALCONY_H
#define ROOM_BALCONY_H

#include "Room_SingleDoor.h"


class NiCameraController;

class Room_Balcony : public Room_SingleDoor
{
public:
    enum
    {
        RMBALCONY_ANIMNODE_INVALID = -1,
        RMBALCONY_ANIMNODE_WEATHERMACHINE,
        RMBALCONY_ANIMNODE_COUNT
    };

    enum Sounds
    {
        RMBALCONY_SOUNDS_WIND_INSIDE    = 0,
        RMBALCONY_SOUNDS_WIND_LEFT,
        RMBALCONY_SOUNDS_WIND_RIGHT,
        RMBALCONY_SOUNDS_THUNDER,
        RMBALCONY_SOUNDS_RAIN_LEFT,
        RMBALCONY_SOUNDS_RAIN_RIGHT,
        RMBALCONY_SOUNDS_COUNT
    };

protected:
    Room_Balcony(RoomType eType);

public:
    virtual ~Room_Balcony();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PrePrecacheProcess(void);

    // Accessors

    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);

    virtual void OnEnterRoom(void);

protected:
    // 
    bool CreateFog(void);

    // Sound Functions
    virtual void CreateSounds();
    virtual void PlayAllSounds();
    void CheckBalconyWindSound();
    void CheckPeriodSounds(float fTime);

    // Fog...
    float m_fFogDepth;
    NiFogProperty::FogFunction m_eFogFcn;
    NiFogPropertyPtr m_spFog;

    float m_fSqrDistanceToBalcony;
    NiNode* m_pkCameraControllerTranslate;

    static char* m_apszAnimationNodes[RMBALCONY_ANIMNODE_COUNT];

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMBALCONY_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)
    float m_fNextThunderTime;

};

#endif  //ROOM_BALCONY_H
