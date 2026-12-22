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

#ifndef SHADERSAMPLE_H
#define SHADERSAMPLE_H

#include <NiApplication.h>

class ShaderEffect;

class ShaderSample : public NiApplication
{
public:
    ShaderSample();
    virtual ~ShaderSample();

    virtual void ProcessInput();
    virtual bool Initialize();
    virtual void Terminate();
    // idle processing
    virtual void OnIdle();

    static void RegisterEffect(ShaderEffect* pkEffect);

    static bool GetNSFParserRun();
    static void SetNSFParserRun(bool bRun);
    static bool GetNSBLoaderRun();
    static void SetNSBLoaderRun(bool bRun);
    static bool GetFXLoaderRun();
    static void SetFXLoaderRun(bool bRun);

protected:
    virtual bool CreateScene();

    void HandleKeyboard();
    void HandleGamePad();

    void NextEffect();

    void EnableCurrentEffect();
    void DisableCurrentEffect();

    void QuitShaderSample();

    unsigned int m_uiCurrentEffect;
    float m_fCurrentEffectInitTime;
    float m_fFrameTime;

    static NiTSet<ShaderEffect*>* ms_pkShaderEffects;

    static bool ms_bNSFParserRun;
    static bool ms_bNSBLoaderRun;
    static bool ms_bFXLoaderRun;
};

#endif  //#ifndef SHADERSAMPLE_H
