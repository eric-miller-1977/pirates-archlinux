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
#ifndef ROOM_FIREANDICE_H
#define ROOM_FIREANDICE_H

#include "Room_SingleDoor.h"

class Flocking;
class NiTriBasedGeomColorizer;
class NiSkinParticleLinkup;
class NiTriBasedGeomConnectivity;

class Room_FireAndIce : public Room_SingleDoor
{
public:
    enum Sounds
    {
        FIREANDICE_SOUNDS_FIRE   = 0,
        FIREANDICE_SOUNDS_ICE,
        FIREANDICE_SOUNDS_FORMING,
        FIREANDICE_SOUNDS_BURST,
        FIREANDICE_SOUNDS_COUNT
    };

protected:
    Room_FireAndIce(RoomType eType);

public:
    virtual ~Room_FireAndIce();
    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    // Accessors

    // RenderRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly rendering the current effect(s)
    // which require seperate rendering.
    virtual int RenderRoom(float fTime);

protected:
    void CreateEnvMap();
    void CreateLinkupParticles();
    void CreateFlock();
    void ResetFlock();
    void TriggerParticleExplosion();
    void UpdateParticleExplosion();

    static void FindPrepSkinObjs(NiAVObject* pkRoot, 
        NiTriBasedGeom** ppkSkins, unsigned int& uiSkinCount, 
        const unsigned int uiMaxCount);
    static void PrepCharacter(NiAVObject* pObj, 
        NiTArray<NiTexturingPropertyPtr>& kProps);
    static void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot);

    virtual void CreateSounds();
    virtual void PlayAllSounds();

    NiNodePtr m_spRoot;
    NiNodePtr m_spGirl;
    NiNodePtr m_spParticlesRoot;

    NiAlphaPropertyPtr m_spAlpha;
    NiAlphaPropertyPtr m_spInvAlpha;
    NiTexturePtr m_spBlack;

    NiTArray<NiTexturingPropertyPtr> m_kTextures;
    NiTArray<NiTexturePtr> m_kOriginalTextures;

    NiTriBasedGeomConnectivity* m_pkSkinConnect;
    NiTriBasedGeomColorizer* m_pkColorizer;
    NiSkinParticleLinkup* m_pkParticleLink;
    Flocking* m_pkFireflies;
    NiMaterialPropertyPtr m_spFireflyMat;

    NiPoint3* m_pkVels;

    int m_iClicks;

    NiTextureEffectPtr m_spEnvMap;
    NiDynamicEffectStatePtr m_spEnvMapState;
    NiDynamicEffectStatePtr m_spLightState;

    unsigned int m_uiPhase;
    float m_fPhaseTime;

    float m_fLastTime;

    bool m_bOrbit;

    static const char* ms_pFilename;

#ifndef NO_SOUND
    static char* ms_apszSoundFiles[FIREANDICE_SOUNDS_COUNT];
#endif
};

#endif  //ROOM_FIREANDICE_H
