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

#ifndef ADVANCEDMULTITEXTURE_H
#define ADVANCEDMULTITEXTURE_H

#include <NiApplication.h>

#define SHADOW

class ShadowObject;

class AdvancedMultitexture : public NiApplication 
{
public:
    AdvancedMultitexture();

    virtual bool Initialize();
    virtual void OnIdle();
    virtual void ProcessInput();
    virtual void Terminate();

protected:

    void HandleKeyboard();
    void HandleGamePad();

    void ToggleSpot();
    void ToggleFog();
    void ToggleEnv();
    void ToggleClouds();
    void ToggleShadow();
    void ToggleDetail();
    void ToggleBump();
    void ToggleGlow();
    void ToggleGloss();

    virtual bool CreateScene();
    NiNodePtr CreateRoom();

    void CreateDynamicMultitextureEffects();
    void UpdateDynamicMultitextureEffects();

    static void RemoveLights(NiAVObject* pObj);
    static void ResetAnimation(NiObjectNET *pObject);
    static void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot);

    NiNodePtr m_spClown;

    NiTexturingPropertyPtr m_spTex;
    NiTexturePtr m_spGlow[5];
    NiTexturePtr m_spBump;
    NiTexturePtr m_spGloss;
    NiTexturePtr m_spDetail;

#ifdef SHADOW
    ShadowObject* m_pShadow;
#endif

    int m_iClicks;

    NiTextureEffectPtr m_spClouds;
    NiTextureEffectPtr m_spSpot;
    NiTextureEffectPtr m_spEnvMap;
    NiTextureEffectPtr m_spFogMap;

    NiNodePtr m_spCameraNode;
    NiNodePtr m_spCameraFollowNode;
    bool m_bZoomMode;

    static const char* ms_pFilename;
};

#endif
