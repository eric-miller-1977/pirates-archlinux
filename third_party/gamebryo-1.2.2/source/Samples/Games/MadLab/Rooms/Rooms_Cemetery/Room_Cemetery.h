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
#ifndef ROOM_CEMETERY_H
#define ROOM_CEMETERY_H

#include "Room_SingleDoor.h"
class ShadowObject;
class NiTransformController;

class Room_Cemetery : public Room_SingleDoor
{
public:
    enum
    {
        RMCEMETERY_ANIMNODE_INVALID = -1,
        RMCEMETERY_ANIMNODE_SKELETON_01,
        RMCEMETERY_ANIMNODE_SKELETON_02,
        RMCEMETERY_ANIMNODE_COUNT
    };

    enum Sounds
    {
        RMCEMETERY_SOUNDS_SKELETON  = 0,
        RMCEMETERY_SOUNDS_COUNT
    };

protected:
    Room_Cemetery(RoomType eType);

public:
    virtual ~Room_Cemetery();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    // Accessors

    // UpdateRoom
    virtual int UpdateRoom(float fTime);

    virtual void OnEnterRoom(void);

protected:
    // 
    void RemoveAppCulledGeom(NiAVObject* pkObject);

    // Sound Functions
    virtual void CreateSounds();

    // For synchronizing sound/animations
    NiTransformController* GetKFCtrl(NiAVObject* pkObject);
    NiTransformController* m_pkKFCtrl;
    float m_fAnimLength;

    // Shadow Functions
    void CreateShadows();
    void DestroyShadows();
    enum
    {
        RMCEMETERY_NUM_SHADOWOBJECTS = 2
    };
    ShadowObject* m_apkShadowObject[RMCEMETERY_NUM_SHADOWOBJECTS];

    static char* m_apszAnimationNodes[RMCEMETERY_ANIMNODE_COUNT];

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMCEMETERY_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)

};

#endif  //ROOM_CEMETERY_H
