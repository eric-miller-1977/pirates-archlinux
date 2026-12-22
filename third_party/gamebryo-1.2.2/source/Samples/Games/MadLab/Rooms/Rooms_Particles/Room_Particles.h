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
#ifndef ROOM_PARTICLE_H
#define ROOM_PARTICLE_H

#include "Room_SingleDoor.h"

NiSmartPointer(NiPSysEmitterCtlr);

class NiControllerManager;

class Room_Particles : public Room_SingleDoor
{
public:
    enum ParticleEffect
    {
        PTROOM_EMITTER_NONE = -1,
        PTROOM_EMITTER_SPARK1,
        PTROOM_EMITTER_SPARK2,
        PTROOM_EMITTER_STEAM,
        PTROOM_EMITTER_COMPUTER1,
        PTROOM_EMITTER_COMPUTER2,
        PTROOM_EMITTER_BUTTERFLY,
        PTROOM_EMITTER_BRAIN,
        PTROOM_EMITTER_BRAIN2,
        // New emitters go here!
        PTROOM_EMITTER_COUNT
    };

    enum Sounds
    {
        PTROOM_SOUNDS_SPARK = 0,
        PTROOM_SOUNDS_STEAM,
        PTROOM_SOUNDS_COMPUTER,
        PTROOM_SOUNDS_BRAIN,
        PTROOM_SOUNDS_COUNT
    };


protected:
    Room_Particles(RoomType eType);

public:
    virtual ~Room_Particles();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    virtual bool PostPrecacheProcess(void);

    // Accessors

    // PreUpdate
    virtual int PreUpdateRoom(float fTime);

    bool StartEmitter(ParticleEffect eEffect, float fTime);
    bool StopEmitter(ParticleEffect eEffect);
    bool StartAllEmitters(float fTime);
    bool StopAllEmitters(void);

protected:
    bool FindEmitterPlacementNodes(void);
    bool FindEmitters(void);

    bool ActivateJar(void);

    virtual void CreateSounds();
    virtual void PlayAllSounds();
    void CheckPeriodSounds(float fTime);

    static char* m_apszAnimationNodes[PTROOM_EMITTER_COUNT];
    static char* m_apszEmitterPlacementNodes[PTROOM_EMITTER_COUNT];
    static char* m_apszEmitterControllerNodes[PTROOM_EMITTER_COUNT];
    NiNodePtr m_aspEmitterPlacementNodes[PTROOM_EMITTER_COUNT];
    NiPSysEmitterCtlrPtr 
        m_aspEmitterControllers[PTROOM_EMITTER_COUNT];

    NiControllerManager* m_pkJarController;
    static char* ms_pkJarSequenceFile;

#if !defined(NO_SOUND)
    static char* ms_apszSoundFiles[PTROOM_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)
    float m_fNextSparkTime;

};

#endif  //ROOM_PARTICLE_H
