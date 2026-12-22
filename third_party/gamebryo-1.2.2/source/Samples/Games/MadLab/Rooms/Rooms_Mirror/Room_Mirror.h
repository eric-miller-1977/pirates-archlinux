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
#ifndef ROOM_MIRROR_H
#define ROOM_MIRROR_H

#include "Room_SingleDoor.h"
#include "MirrorTexture.h"

class NiControllerManager;
class NiControllerSequence;

class Room_Mirror : public Room_SingleDoor
{
public:
    enum
    {
        RMMIRROR_ANIMNODE_INVALID = -1,
        RMMIRROR_ANIMNODE_STUB,
        RMMIRROR_ANIMNODE_COUNT,
        RMMIRROR_BOYANIM_COUNT = 1
    };

    enum Sounds
    {
        RMMIRROR_SOUNDS_FOOTSTEPS    = 0,
        RMMIRROR_SOUNDS_SCREAM,
        RMMIRROR_SOUNDS_SCREAM2,
        RMMIRROR_SOUNDS_RUN,
        RMMIRROR_SOUNDS_COUNT
    };

protected:
    Room_Mirror(RoomType eType);

public:
    virtual ~Room_Mirror();
    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PrePrecacheProcess(void);

    // Accessors

    // PreUpdate
    virtual int PreUpdateRoom(float fTime);
    virtual int UpdateRoom(float fTime);

    bool CreateMirror(void);
    bool CreateBoy(void);
    bool CreateGhost(void);

protected:
    // 
    void ActivateTimeControllers(NiAVObject* pkObj);

    virtual void CreateSounds();
    virtual void PlayAllSounds();
    void CheckPeriodSounds(float fTime);

    static char* ms_pBoyModelFilename;
    static char* ms_pGhostModelFilename;
    static char* m_apszBoyModelAnimationFilenames[RMMIRROR_BOYANIM_COUNT];
    static char* m_apszAnimationNodes[RMMIRROR_ANIMNODE_COUNT];

    NiNodePtr m_spMirror;
    MirrorTexture* m_pkMirror;

    NiControllerManager* m_pkManager;
    NiNodePtr m_spBoy;

    NiControllerSequence* m_apSequences[RMMIRROR_BOYANIM_COUNT];
    float m_afSequenceDurations[RMMIRROR_BOYANIM_COUNT];
    int m_iCurrentSequence;
    float m_fTimeSequenceStarted;

    NiNodePtr m_spGhost;

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[RMMIRROR_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)
    float m_fBoyNextPlayTime;
    float m_fGhostNextPlayTime;
};

#endif  //ROOM_MIRROR_H
