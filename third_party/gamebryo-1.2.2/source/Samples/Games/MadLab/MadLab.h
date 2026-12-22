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

#ifndef MADLAB_H
#define MADLAB_H

#include <NiApplication.h>
#include <NiParticle.h>
#include "Rooms/Room.h"
#include "Utilities/LogoSplashScreen.h"

class NiCameraController;
class NiCameraControllerUI;
class NiMenu;
class Menu_System;
class Menu_RoomSelect;
class Room_Hub;
class LogoSplashScreen;

NiSmartPointer(RoomManager);
NiSmartPointer(MadLab_StateMachine);

class MadLab : public NiApplication 
{
public:
    enum
    {
        MADLAB_INVALID_INDEX    = 0xFFFFFFFF
    };

    MadLab();

    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:

    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();
    virtual bool InitializeFrameRateDisplay();
    virtual void EnableFrameRateDisplay(bool bEnable);
    virtual void UpdateFrameRateDisplay();

    bool CreateCameraController();
    bool DestroyCameraController();


public:
    static MadLab* GetMadLab();
    NiRenderer* GetRenderer();
    NiCamera* GetCamera();
    NiScreenSpaceCamera* GetScreenSpaceCamera();
    NiCameraController* GetCameraController();
    NiCameraControllerUI* GetCameraControllerUI();
    RoomManager* GetRoomManager();

    bool ProcessingCameraController();
    void SetProcessCameraController(bool bProcess);

    NiFrameRate* GetFrameRateInstance();
    unsigned int GetFrameRate();
    unsigned int GetClicks();
    void ToggleFrameRateDisplay();

    float GetTimeSinceLastInput();
    void AdjustAccumTime(float fDiff);

protected:

    void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot);

    int m_iClicks;

    // MadLab-specific functions
    // Scene updating and rendering
    void Scene_Update(void);
    void Scene_Render(bool bSwap = true);

    // General input handling
    void ProcessInputEvents(void);

    // Menus
    bool CreateMenus(void);
    bool DestroyMenus(void);
    bool ProcessMenus(float fTime);

    bool CreateSystemMenu(void);
    bool DestroySystemMenu(void);
    bool CreateRoomSelectMenu(void);
    bool DestroyRoomSelectMenu(void);

    // Sound
    bool CreateSoundSystem();

    // Logo SplashScreen
    bool CreateLogoSplash(void);
    void DestroyLogoSplash(void);

    static MadLab* ms_pkMadLab;

    NiAlphaAccumulatorPtr m_spAccum;

    bool m_bProcessCameraController;
    NiCameraController* m_pkCameraController;
    NiCameraControllerUI* m_pkCameraControllerUI;

    float m_fFPSLastUpdate;
    float m_fFPSUpdateTime;

    float m_fLastInterationTime;

    NiWireframePropertyPtr m_spWire;

    Menu_System* m_pkMenu_System;
    Menu_RoomSelect* m_pkMenu_RoomSelect;

    SplashScreenPtr m_spLogoSplash;

    RoomManagerPtr m_spRoomManager;
    MadLab_StateMachinePtr m_spStateMachine;
};

#endif  //MADLAB_H
