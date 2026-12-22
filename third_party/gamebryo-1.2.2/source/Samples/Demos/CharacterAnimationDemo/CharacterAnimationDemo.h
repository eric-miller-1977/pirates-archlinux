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

#ifndef CHARACTERANIMATIONDEMO_H
#define CHARACTERANIMATIONDEMO_H

#include <NiApplication.h>
#include <NiAnimation.h>

class NiScreenText;

class CharacterAnimationDemo : public NiApplication
{
public:
    CharacterAnimationDemo();

    virtual void OnIdle ();
    virtual void ProcessInput();
    virtual void Terminate();

protected:

    void HandleKeyboard();
    void HandleGamePad();

    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();
    void QuitCharacterAnimationDemo();
    void InitializeRandomIdle();
    void InitializeCallbacks();
    NiNode* CreateFootprintQuads();
    NiActorManager::EventCode 
        InterpretInput(const NiPoint2& kDir, float fTime);
    void PollGamepadAnalog();

    bool ReadAnalogStick(NiInputGamePad::Sticks eStick, NiPoint2& kDir);

    class MommaCallbackObject : public NiActorManager::CallbackObject
    {
    public:
        // NiActorManager::CallbackObject overrides
        virtual void TextKeyEvent(NiActorManager* pkManager,
            NiActorManager::EventCode eEventCode, const char* pcTextKey,
            float fCurrentTime, float fEventTime);
        virtual ~MommaCallbackObject();

        NiTriShapePtr m_spLeftFootprint;
        NiTriShapePtr m_spRightFootprint;
    };

    NiTArray<NiActorManager::EventCode> m_kRandomIdle;
    NiWireframePropertyPtr m_spWireframe;
    NiActorManagerPtr m_spAM;
    NiBoneLODController* m_pkBoneLOD;
    int m_iLOD;
    float m_fTime;
    float m_fLastTime;
    bool m_bIsIdling;
    NiPoint2 m_kSpeed;
    MommaCallbackObject* m_pkMommaCallback;
    NiScreenText* m_pkText;
};

#endif  
