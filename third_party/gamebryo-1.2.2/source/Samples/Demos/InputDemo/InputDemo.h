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

#ifndef INPUTDEMO_H
#define INPUTDEMO_H

#include <NiApplication.h>
#include <NiFont.h>
#include <NiString2D.h>

#include "InfoScreen.h"
// Action enumerations for the ActionMap mode.
#include "ActionEnum.h"

NiSmartPointer(StartEscLeftPressCallbackObject);
NiSmartPointer(LUPEnterRightPressCallbackObject);

class InputDemo : public NiApplication 
{
public:
    InputDemo();

    static InputDemo* GetInputDemo();
    NiInputKeyboard* GetKeyboard();
    NiInputMouse* GetMouse();
    NiInputGamePad* GetGamePad(unsigned int uiPort);

    virtual bool Initialize();
    virtual void OnIdle();
    virtual void UpdateInput();
    virtual void ProcessInput();
    virtual void Terminate();

    // Helper function... to reduce duplicated code.
    static void SetDeviceStatusString(NiInputDevice* pkInputDevice,
        NiString2D* pkString);

protected:
    void HandleKeyboard();
    void HandleGamePad();

    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();
    virtual bool CreateInputSystem();
    virtual void ProcessActionMapMode();
    virtual void ProcessCallbackActionMapMode();

    // The following two functions need to be filled in per-platform
    NiInputSystem::CreateParams* GetInputCreationParameters();
    NiActionMap* CreateNewActionMap(const char* pacName);

    NiActionMap* CreateActionMap(bool bEmpty);
    bool CreateCallbackActionMap();

    bool CreateFont();
    bool CreateInfoScreens();

    static InputDemo* ms_pkInputDemo;

    NiInputKeyboardPtr m_spKeyboard;
    NiInputMousePtr m_spMouse;
    NiInputGamePadPtr m_aspGamePad[NiInputSystem::MAX_GAMEPADS];

    NiFontPtr m_spFont;

    enum
    {
        INFO_SCREEN_IMMEDIATE = 0,
        INFO_SCREEN_RUMBLE,
        INFO_SCREEN_ACTIONMAP,
        INFO_SCREEN_CALLBACK_ACTIONMAP,
        // Make sure this is the last one in the list
        // before the COUNT.
        INFO_SCREEN_EXIT_APP,
        INFO_SCREEN_COUNT
    };

    unsigned int m_uiCurrentScreen;
    InfoScreen* m_pkCurrentScreen;
    InfoScreenPtr m_aspInfoScreen[INFO_SCREEN_COUNT];

    NiActionMapPtr m_spEmptyActionMap;
    NiActionMapPtr m_spActionMap;
    NiActionMapPtr m_spCallbackActionMap;

    StartEscLeftPressCallbackObjectPtr m_spSELPCallback;
    LUPEnterRightPressCallbackObjectPtr m_spLERCallback;
};

#endif  //INPUTDEMO_H
