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

#include "InputDemo.h"
#include <NiInputSystem.h>

#include "ActionMapModeInfoScreen.h"
#include "CallbackActionMapInfoScreen.h"
#include "ImmediateModeInfoScreen.h"
#include "RumbleInfoScreen.h"
#include "ExitAppInfoScreen.h"

// Callback objects...
#include "ActionCallbackObject.h"
#include "StartEscLeftPressCallbackObject.h"
#include "LUPEnterRightPressCallbackObject.h"

//---------------------------------------------------------------------------
InputDemo* InputDemo::ms_pkInputDemo = 0;
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
#if defined(_XBOX)
    SetMediaPath("D:/DATA/WIN32/");
#elif defined(WIN32)
    SetMediaPath("../../DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("../DATA/PS2/");
#endif

    return new InputDemo;    
}
//---------------------------------------------------------------------------
InputDemo::InputDemo() : 
    NiApplication("InputDemo",640,480), 
    m_pkCurrentScreen(0)
{
    ms_pkInputDemo = this;
}
//---------------------------------------------------------------------------
InputDemo* InputDemo::GetInputDemo()
{
    return ms_pkInputDemo;
}
//---------------------------------------------------------------------------
NiInputKeyboard* InputDemo::GetKeyboard()
{
    return m_spKeyboard;
}
//---------------------------------------------------------------------------
NiInputMouse* InputDemo::GetMouse()
{
    return m_spMouse;
}
//---------------------------------------------------------------------------
NiInputGamePad* InputDemo::GetGamePad(unsigned int uiPort)
{
    if (uiPort >= NiInputSystem::MAX_GAMEPADS)
        return 0;
    return m_aspGamePad[uiPort];
}
//---------------------------------------------------------------------------
bool InputDemo::Initialize()
{
    if (!CreateRenderer())
        return false;

    if (!CreateCamera())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    if (!CreateInputSystem())
        return false;

    if (!CreateFont())
        return false;

    if (!CreateScene())
        return false;

    if (!CreateInfoScreens())
        return false;

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);
    m_spCamera->Update(0.0f);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void InputDemo::OnIdle()
{
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();
    // Handle User Input
    ProcessInput();

    // If the current screen is the callback action map, we will update
    // the data in the LUPEnterRightPressCallbackObject.
    if (m_uiCurrentScreen == INFO_SCREEN_CALLBACK_ACTIONMAP)
    {
        if (m_spLERCallback)
            m_spLERCallback->SetString("Clicks = %d", m_iClicks);
    }

    // Update the current screen
    if (m_pkCurrentScreen)
        m_pkCurrentScreen->Update(0.0f);

    // Render
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);

    m_spCamera->Click();

    if (m_spScreenSpaceCamera)
        m_spScreenSpaceCamera->Click();

    if (m_pkCurrentScreen)
        m_pkCurrentScreen->Render(m_spRenderer);

    m_spCamera->SwapBuffers();

    // Check for the START+SELECT to advance to the next screen.
    bool bSwitchScreen = false;
    for (unsigned int ui = 0; ui < NiInputSystem::MAX_GAMEPADS; ui++)
    {
        NiInputGamePad* pkGamePad = m_aspGamePad[ui];
        if (pkGamePad)
        {
            // Check for START press
            if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_START) &&
                pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
            {
                bSwitchScreen = true;
            }
        }
    }
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_TAB))
        {
            bSwitchScreen = true;
        }
    }

    if (bSwitchScreen)
    {
        m_pkCurrentScreen->SetActive(false);
        m_uiCurrentScreen++;
        if (m_uiCurrentScreen == INFO_SCREEN_COUNT)
            m_uiCurrentScreen = 0;

        // The rumble screen is not going to be present
        // on Win32, so make sure we skip it.
        if (m_aspInfoScreen[m_uiCurrentScreen] == 0)
        {
            m_uiCurrentScreen++;
            if (m_uiCurrentScreen == INFO_SCREEN_COUNT)
                m_uiCurrentScreen = 0;
        }

        m_pkCurrentScreen = m_aspInfoScreen[m_uiCurrentScreen];
        assert(m_pkCurrentScreen);
        if (m_uiCurrentScreen == INFO_SCREEN_ACTIONMAP)
        {
            // 'Hot-swap' the ActionMap in.
            m_spInputSystem->SetActionMap(m_spActionMap);
        }
        else
        if (m_uiCurrentScreen == INFO_SCREEN_CALLBACK_ACTIONMAP)
        {
            // 'Hot-swap' the CallbackActionMap in.
            m_spInputSystem->SetActionMap(m_spCallbackActionMap);
        }
        else
        {
            // 'Hot-swap' the empty ActionMap in.
            m_spInputSystem->SetActionMap(m_spEmptyActionMap);
        }
        m_pkCurrentScreen->SetActive(true);
    }

    if (m_uiCurrentScreen == INFO_SCREEN_EXIT_APP)
    {
        for (unsigned int ui = 0; ui < NiInputSystem::MAX_GAMEPADS; ui++)
        {
            NiInputGamePad* pkGamePad = m_aspGamePad[ui];
            if (pkGamePad)
            {
                // Check for RUP+L1+R1
                if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP) &&
                    pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1) &&
                    pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                {
                    QuitApplication();
                }
            }
        }
        if (pkKeyboard)
        {
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
                pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
            {
                QuitApplication();
            }
        }
    }

    m_iClicks++;
}
//---------------------------------------------------------------------------
void InputDemo::UpdateInput()
{
    if (!m_spInputSystem)
        return;

    // If there are action maps defined the update with action maps
    // if not then just update all of the devices
    NiInputErr eErr;

    if (m_spInputSystem->GetMode() == NiInputSystem::MAPPED)
        eErr = m_spInputSystem->UpdateActionMap();
    else
        eErr = m_spInputSystem->UpdateAllDevices();
    
    if (eErr == NIIERR_DEVICELOST)
    {
        // A device has been lost. This typically means that one type of
        // device has been removed, and a different one has been inserted.
        NiOutputDebugString("A device has been LOST!\n");
    }
    else
    if (eErr == NIIERR_DEVICECHANGE)
    {
        // A device change has occured. This typically means that a device
        // has either been removed or inserted.
        NiOutputDebugString("A device CHANGE has occured!\n");
    }

    char acTemp[256];
    NiInputDevice::Description* pkNiDesc;

    // If there was an error, dump what each device is out to the
    // debug output window.
    if (eErr != NIIERR_OK)
    {
        pkNiDesc = m_spInputSystem->GetFirstDeviceDesc();
        while (pkNiDesc)
        {
            sprintf(acTemp, "    *** Device in Port %d is a ", 
                pkNiDesc->GetPort());
            switch (pkNiDesc->GetType())
            {
            case NiInputDevice::NIID_GAMEPAD:
                strcat(acTemp, "GAMEPAD");
                {
                    NiInputGamePad* pkGamePad = m_spInputSystem->OpenGamePad(
                        pkNiDesc->GetPort(), 0);
                    if (pkGamePad)
                    {
                        switch (pkGamePad->GetStatus())
                        {
                        case NiInputDevice::READY:
                            strcat(acTemp, " - READY");
                            break;
                        case NiInputDevice::BUSY:
                            strcat(acTemp, " - BUSY");
                            break;
                        case NiInputDevice::REMOVED:
                            strcat(acTemp, " - REMOVED");
                            break;
                        case NiInputDevice::LOST:
                            strcat(acTemp, " - LOST");
                            break;
                        default:
                            strcat(acTemp, " - UNKNOWN");
                            break;
                        }
                    }
                    else
                    {
                        strcat(acTemp, " - No device found!");
                    }
                    strcat(acTemp, "\n");
                }
                break;
            case NiInputDevice::NIID_KEYBOARD:
                strcat(acTemp, "KEYBOARD");
                break;
            case NiInputDevice::NIID_MOUSE:
                strcat(acTemp, "MOUSE");
                break;
            default:
                strcat(acTemp, "UNKNOWN");
                break;
            }

            NiOutputDebugString(acTemp);

            pkNiDesc = m_spInputSystem->GetNextDeviceDesc();
        }
    }

    // 
    unsigned int uiChangedPortMask = 0;
    if (eErr != NIIERR_OK)
    {
        // Walk the available devices, and determine if we have any
        // devices that are different than what was in that port
        // previously.
        unsigned int uiGP;

        pkNiDesc = m_spInputSystem->GetFirstDeviceDesc();
        while (pkNiDesc)
        {
            // Grab the port this description is associated with
            unsigned int uiPort = pkNiDesc->GetPort();
            // 
            switch (pkNiDesc->GetType())
            {
                // If the description is that of a gamepad, then we do 
                // the following:
                // 1. If we think there is a keyboard in that port, we 
                //    release the keyboard and flag the port as changed.
                // 2. Ditto for a mouse in that port.
                // 3. If there is no gamepad at that port, we also flag the
                //    port as changed.
            case NiInputDevice::NIID_GAMEPAD:
                if (m_spKeyboard && (m_spKeyboard->GetPort() == uiPort))
                {
                    m_spKeyboard = 0;
                    uiChangedPortMask |= (1 << uiPort);
                }
                if (m_spMouse && (m_spMouse->GetPort() == uiPort))
                {
                    m_spMouse = 0;
                    uiChangedPortMask |= (1 << uiPort);
                }
                if (m_aspGamePad[uiPort] == 0)
                    uiChangedPortMask |= (1 << uiPort);
                break;

                // If the description is that of a keyboard, then we do 
                // the following:
                // 1. If we have a keyboard, and it is not in that port, we 
                //    release the keyboard and flag the port as changed.
                // 2. If there is no keyboard, we flag the port as changed.
                // 3. If we think there is a mouse in that port, we 
                //    release the mouse and flag the port as changed.
                // 4. Ditto for a gamepad in that port.
            case NiInputDevice::NIID_KEYBOARD:
                if (m_spKeyboard)
                {
                    if (m_spKeyboard->GetPort() != uiPort)
                    {
                        m_spKeyboard = 0;
                        uiChangedPortMask |= (1 << uiPort);
                    }
                }
                else
                {
                    uiChangedPortMask |= (1 << uiPort);
                }
                if (m_spMouse && (m_spMouse->GetPort() == uiPort))
                {
                    m_spMouse = 0;
                    uiChangedPortMask |= (1 << uiPort);
                }
                for (uiGP = 0; uiGP < 4; uiGP++)
                {
                    if (m_aspGamePad[uiGP] && 
                        (m_aspGamePad[uiGP]->GetPort() == uiPort))
                    {
                        m_aspGamePad[uiGP] = 0;
                        uiChangedPortMask |= (1 << uiPort);
                    }
                }
                break;
                // If the description is that of a keyboard, then we do 
                // the following:
                // 1. If we think there is a keyboard in that port, we 
                //    release the keyboard and flag the port as changed.
                // 1. If we have a mouse, and it is not in that port, we 
                //    release the mouse and flag the port as changed.
                // 2. If there is no mouse, we flag the port as changed.
                // 4. Ditto #1 for a gamepad in that port.
            case NiInputDevice::NIID_MOUSE:
                if (m_spKeyboard && (m_spKeyboard->GetPort() == uiPort))
                {
                    m_spKeyboard = 0;
                    uiChangedPortMask |= (1 << uiPort);
                }
                if (m_spMouse)
                {
                    if (m_spMouse->GetPort() != uiPort)
                    {
                        m_spMouse = 0;
                        uiChangedPortMask |= (1 << uiPort);
                    }
                }
                else
                {
                    uiChangedPortMask |= (1 << uiPort);
                }
                for (uiGP = 0; uiGP < 4; uiGP++)
                {
                    if (m_aspGamePad[uiGP] && 
                        (m_aspGamePad[uiGP]->GetPort() == uiPort))
                    {
                        m_aspGamePad[uiGP] = 0;
                        uiChangedPortMask |= (1 << uiPort);
                    }
                }
                break;
            default:
                break;
            }
            pkNiDesc = m_spInputSystem->GetNextDeviceDesc();
        }
    }

    // If the uiChangedPortMask is not zero, we have had at least one
    // device change.
    if (uiChangedPortMask != 0)
    {
        sprintf(acTemp, "    *** Port changed mask = 0x%08x\n", 
            uiChangedPortMask);
        NiOutputDebugString(acTemp);

        // For each port
        for (unsigned int uiPort = 0; uiPort < 4; uiPort++)
        {
            // Was there a change on this one?
            if (uiChangedPortMask & (1 << uiPort))
            {
                NiInputDevice* pkNewDevice = 0;

                // Grab the description at the changed port
                pkNiDesc = m_spInputSystem->GetDeviceDesc(uiPort, 0);

                // Attempt to open the new device at that port.
                switch (pkNiDesc->GetType())
                {
                case NiInputDevice::NIID_GAMEPAD:
                    // We need to release the gamepad before acquiring a
                    // new one...
                    m_aspGamePad[uiPort] = 0;
                    m_aspGamePad[uiPort] = m_spInputSystem->OpenGamePad(
                        uiPort, 0);
                    if (m_aspGamePad[uiPort])
                        pkNewDevice = m_aspGamePad[uiPort];
                    break;
                case NiInputDevice::NIID_KEYBOARD:
                    // We need to release the keyboard before acquiring a
                    // new one...
                    m_spKeyboard = 0;
                    m_spKeyboard = m_spInputSystem->OpenKeyboard();
                    if (m_spKeyboard)
                        pkNewDevice = m_spKeyboard;
                    break;
                case NiInputDevice::NIID_MOUSE:
                    // We need to release the mouse before acquiring a
                    // new one...
                    m_spMouse = 0;
                    m_spMouse = m_spInputSystem->OpenMouse();
                    if (m_spMouse)
                        pkNewDevice = m_spMouse;
                    break;
                default:
                    strcat(acTemp, "UNKNOWN\n");
                    break;
                }

                // If we have gotten a new device, update all the 
                // info screens.
                if (pkNewDevice)
                {
                    // Inform each screen of a new device
                    if (m_aspInfoScreen[INFO_SCREEN_IMMEDIATE])
                    {
                        m_aspInfoScreen[INFO_SCREEN_IMMEDIATE]->SetActive(
                            false);
                        m_aspInfoScreen[INFO_SCREEN_IMMEDIATE]->
                            HandleNewDevice(pkNewDevice);
                    }
                    if (m_aspInfoScreen[INFO_SCREEN_RUMBLE])
                    {
                        m_aspInfoScreen[INFO_SCREEN_RUMBLE]->SetActive(
                            false);
                        m_aspInfoScreen[INFO_SCREEN_RUMBLE]->
                            HandleNewDevice(pkNewDevice);
                    }
                    if (m_aspInfoScreen[INFO_SCREEN_ACTIONMAP])
                    {
                        m_aspInfoScreen[INFO_SCREEN_ACTIONMAP]->SetActive(
                            false);
                        m_aspInfoScreen[INFO_SCREEN_ACTIONMAP]->
                            HandleNewDevice(pkNewDevice);
                    }
                    if (m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP])
                    {
                        m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP]->
                            SetActive(false);
                        m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP]->
                            HandleNewDevice(pkNewDevice);
                    }

                    m_pkCurrentScreen->SetActive(true);
                }

                // Output the information to the debug spew
                sprintf(acTemp, "    *** Port %d --> ", uiPort);
                switch (pkNiDesc->GetType())
                {
                case NiInputDevice::NIID_GAMEPAD:
                    strcat(acTemp, "GAMEPAD\n");
                    break;
                case NiInputDevice::NIID_KEYBOARD:
                    strcat(acTemp, "KEYBOARD\n");
                    break;
                case NiInputDevice::NIID_MOUSE:
                    strcat(acTemp, "MOUSE\n");
                    break;
                default:
                    strcat(acTemp, "UNKNOWN\n");
                    break;
                }
                NiOutputDebugString(acTemp);
            }
        }
    }
}
//---------------------------------------------------------------------------
void InputDemo::ProcessInput()
{
    if (m_uiCurrentScreen == INFO_SCREEN_ACTIONMAP)
    {
        // Broken out into its own function to reduce the confusion in
        // this function!
        ProcessActionMapMode();
    }
    else
    if (m_uiCurrentScreen == INFO_SCREEN_CALLBACK_ACTIONMAP)
    {
        // Broken out into its own function to reduce the confusion in
        // this function!
        ProcessCallbackActionMapMode();
    }
    else
    {
        // These are empty, so there is no need to call them.
        // All the 'input handling' is done in the sub-screens when
        // using immediate data.
        //HandleKeyboard();
        //HandleGamePad();
    }
}
//---------------------------------------------------------------------------
void InputDemo::Terminate()
{
    m_spLERCallback = 0;
    m_spSELPCallback = 0;

    for (unsigned int ui = 0; ui < INFO_SCREEN_COUNT; ui++)
        m_aspInfoScreen[ui] = 0;
    m_spFont = 0;

    // Since NiApplication::Terminate releases the input system, applications
    // should ensure that they release any action maps they created prior to
    // calling it.
    m_spEmptyActionMap = 0;
    m_spActionMap = 0;
    m_spCallbackActionMap = 0;

    NiApplication::Terminate();

#if !defined(PS2)
    // display frame rate
    char pStr[256];
    m_fFrameRate = m_iClicks/m_fAccumTime;
    sprintf(pStr,"%d Frames, %f Secs, %f FPS\n",
        m_iClicks, m_fAccumTime, m_fFrameRate);
#if (defined(WIN32) && !defined(_XBOX))
    NiMessageBox(pStr, "InputDemo Stats");
#else
    NiOutputDebugString("InputDemo Stats: ");
    NiOutputDebugString(pStr);
    NiOutputDebugString("\n");
#endif
#endif
}
//---------------------------------------------------------------------------
void InputDemo::SetDeviceStatusString(NiInputDevice* pkInputDevice,
    NiString2D* pkString)
{
    assert(pkInputDevice && pkString);

    // Set the status string
    NiInputDevice::Status eStatus = pkInputDevice->GetStatus();
    switch (eStatus)
    {
    case NiInputDevice::READY:
        pkString->sprintf("READY");
        break;
    case NiInputDevice::BUSY:
        pkString->sprintf("BUSY");
        break;
    case NiInputDevice::REMOVED:
        pkString->sprintf("REMOVED");
        break;
    case NiInputDevice::LOST:
        pkString->sprintf("LOST");
        break;
    default:
        pkString->sprintf("UNKNOWN");
        break;
    }
}
//---------------------------------------------------------------------------
bool InputDemo::CreateScene()
{
    m_spScene = new NiNode;

    return true;
}
//---------------------------------------------------------------------------
bool InputDemo::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void InputDemo::HandleKeyboard()
{
}
//---------------------------------------------------------------------------
void InputDemo::HandleGamePad()
{
}
//---------------------------------------------------------------------------
bool InputDemo::CreateInputSystem()
{
    // Create and initialize parameters for the input system
    NiInputSystem::CreateParams* pkParams = GetInputCreationParameters();
    assert(pkParams);

    pkParams->SetRenderer(m_spRenderer);
    pkParams->SetKeyboardUsage(
        NiInputSystem::FOREGROUND | NiInputSystem::NONEXCLUSIVE);
    pkParams->SetMouseUsage(
        NiInputSystem::FOREGROUND | NiInputSystem::EXCLUSIVE);
    pkParams->SetGamePadCount(4);
    // Set the range to -30..+30
    pkParams->SetAxisRange(-30, +30);

    // Create the ActionMap for the ActionMapMode part fo the demo.
    m_spActionMap = CreateActionMap(false);
    if (!m_spActionMap)
        return false;
    // Also, create an empty ActionMap to swap in when we are NOT 
    // doing the ActionMapMode part of the demo. This will work because
    // the input system will update the immediate mode data while it
    // updates the action map. We will set the empty ActionMap active 
    // so that the system doesn't collect/report actions having had 
    // occured.
    m_spEmptyActionMap = CreateActionMap(true);
    if (!m_spEmptyActionMap)
        return false;

    // Set the empty action map in the params to have the system setup
    // for using action maps, but to avoid mapping any actions at this
    // time. Since the first screen is the Immediate mode screen, we
    // will not need actions.
    pkParams->SetActionMap(m_spEmptyActionMap);

    // Create the input system
    m_spInputSystem = NiInputSystem::Create(pkParams);
    delete pkParams;
    if (!m_spInputSystem)
        return false;

    // Sleep to give the system time to init.
    NiSleep(750);

    // We are just going to stall here...
    bool bGotDevices = false;
    while (!bGotDevices)
    {
        NiInputErr eErr = m_spInputSystem->CheckEnumerationStatus();
        switch (eErr)
        {
        case NIIERR_ENUM_NOTRUNNING:
            assert(!"EnumerateDevices failed?");
            return false;
        case NIIERR_ENUM_FAILED:
            assert(!"CheckEnumerationStatus> FAILED!");
            return false;
        case NIIERR_ENUM_COMPLETE:
            bGotDevices = true;
            break;
        case NIIERR_ENUM_NOTCOMPLETE:
        default:
            break;
        }
    }

    // Dump the available devices
    char acTemp[256];
    NiOutputDebugString("Devices found:\n");

    NiInputDevice::Description* pkNiDesc = 
        m_spInputSystem->GetFirstDeviceDesc();
    while (pkNiDesc)
    {
        sprintf(acTemp, "    Port %d - %s\n", pkNiDesc->GetPort(),
            pkNiDesc->GetName());
        NiOutputDebugString(acTemp);

        pkNiDesc = m_spInputSystem->GetNextDeviceDesc();
    }

    // Open the mouse, keyboard, and and game pads
    m_spKeyboard = m_spInputSystem->OpenKeyboard();
    m_spMouse = m_spInputSystem->OpenMouse();
    // Not all game pads are guarenteed to be there...
    unsigned int ui;
    for (ui = 0; ui < NiInputSystem::MAX_GAMEPADS; ui++)
        m_aspGamePad[ui] = m_spInputSystem->OpenGamePad(ui, 0);

    bool bGood = false;

    if (m_spKeyboard || m_spMouse)
        bGood = true;
    for (ui = 0; ui < NiInputSystem::MAX_GAMEPADS; ui++)
    {
        if (m_aspGamePad[ui])
            bGood = true;
    }

    // This line of code will cause the DirectInput configuration screen
    // to pop-up on Win32.
//    m_spInputSystem->ConfigureDevices();

    return bGood;
}
//---------------------------------------------------------------------------
void InputDemo::ProcessActionMapMode()
{
    // Make sure we are on the correct screen!
    assert(m_uiCurrentScreen == INFO_SCREEN_ACTIONMAP);

    // Make sure there are some actions to process...
    if (m_spInputSystem->GetActionDataCount() == 0)
        return;

    // Cast the current screen pointer to the ActionMapModeInfoScreen
    ActionMapModeInfoScreen* pkAMMIScreen = 
        (ActionMapModeInfoScreen*)m_pkCurrentScreen;

    // Pop each ActionData instance off the stack, and pass them to the
    // ActionMapModeInfoScreen for handling.
    NiActionData* pkActionData = m_spInputSystem->PopActionData();
    while (pkActionData)
    {
        pkAMMIScreen->HandleActionData(pkActionData);
        pkActionData = m_spInputSystem->PopActionData();
    }
}
//---------------------------------------------------------------------------
void InputDemo::ProcessCallbackActionMapMode()
{
    // Make sure we are on the correct screen!
    assert(m_uiCurrentScreen == INFO_SCREEN_CALLBACK_ACTIONMAP);

    // Make sure there are some actions to process...
    if (m_spInputSystem->GetActionDataCount() == 0)
        return;

    // Pop each ActionData instance off the stack, and pass them to the
    // ActionMapModeInfoScreen for handling.
    NiActionData* pkActionData = m_spInputSystem->PopActionData();
    while (pkActionData)
    {
        ActionCallbackObject* pkCallbackObject = 
            (ActionCallbackObject*)(pkActionData->GetAppData());
        pkCallbackObject->ExecuteAction(pkActionData);
        pkActionData = m_spInputSystem->PopActionData();
    }
}
//---------------------------------------------------------------------------
NiActionMap* InputDemo::CreateActionMap(bool bEmpty)
{
    char* pacName;

    if (bEmpty)
        pacName = "EmptyMap";
    else
        pacName = "InputDemo";

    NiActionMap* pkActionMap = CreateNewActionMap(pacName);
    if (!pkActionMap)
        return 0;
    
    // Nothing to do in the empty one. It's a stub to effectively turn off
    // action mapping.
    if (bEmpty)
        return pkActionMap;

    // Fill in the actions...
    // This function is pretty long, but it is intended to demonstrate the
    // wide variety of scenarios action mapping supports.
    // This makes things a little difficult, as there are only so many
    // buttons/axes that actions can be assigned to.

    // GamePad-specific actions
    // As the first action being demonstrated, we will include all the
    // parameters possible. For most actions, this is not necessary.
    pkActionMap->AddAction(
        "StartButton",                      // Name
        ActionEnum::ACTION_GP_BTN_START,    // AppData
        NiAction::GP_BUTTON_START,          // Semantic
        NiAction::RETURN_BOOLEAN,           // Flags
        0 /* Not device-specific */,        // DeviceID
        0,                                  // RangeLow
        0,                                  // RangeHigh
        0,                                  // Context
        0,                                  // KeyModifiers
        0,                                  // MouseModifiers
        0                                   // PadModifiers
        );

    // This action uses a modifier...
    pkActionMap->AddAction("SelectWithR1",
        ActionEnum::ACTION_GP_BTN_SELECT_WITH_R1,
        NiAction::GP_BUTTON_SELECT,
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS,
        0, 0, 0, 0, 0, 0, NiInputGamePad::NIGP_MASK_R1);

    // The following actions map ranges on a given axis 
    // For the left horizontal, we will map range 0 to -30..-10,
    // and range 1 to 10..30. (Remeber, the demo sets the analog
    // stick range to -30..30).
    pkActionMap->AddAction("LeftHRange0", 
        ActionEnum::ACTION_GP_LEFT_H_RANGE_0, 
        NiAction::GP_AXIS_LEFT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -30, -10);
    pkActionMap->AddAction("LeftHRange1", 
        ActionEnum::ACTION_GP_LEFT_H_RANGE_1, 
        NiAction::GP_AXIS_LEFT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 10, 30);

    // For the left vertical, we will map the same ranges at the horizontal
    pkActionMap->AddAction("LeftVRange0", 
        ActionEnum::ACTION_GP_LEFT_V_RANGE_0, 
        NiAction::GP_AXIS_LEFT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -30, -10);
    pkActionMap->AddAction("LeftVRange1", 
        ActionEnum::ACTION_GP_LEFT_V_RANGE_1, 
        NiAction::GP_AXIS_LEFT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 10, 30);

    // For the right horizontal, we will map range 0 to both -20..-10 AND 
    // 20..10. Range 1 will be mapped to both -30..-21 AND 21..30. This will 
    // require setting the given action enumeration 2 separate times.
    pkActionMap->AddAction("RightHRange0_Neg", 
        ActionEnum::ACTION_GP_RIGHT_H_RANGE_0, 
        NiAction::GP_AXIS_RIGHT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -20, -10);
    pkActionMap->AddAction("RightHRange0_Pos", 
        ActionEnum::ACTION_GP_RIGHT_H_RANGE_0, 
        NiAction::GP_AXIS_RIGHT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 10, 20);
    pkActionMap->AddAction("RightHRange1_Neg", 
        ActionEnum::ACTION_GP_RIGHT_H_RANGE_1, 
        NiAction::GP_AXIS_RIGHT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -30, -21);
    pkActionMap->AddAction("RightHRange1_Pos", 
        ActionEnum::ACTION_GP_RIGHT_H_RANGE_1, 
        NiAction::GP_AXIS_RIGHT_H, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 21, 30);

    // Ditto for the right vertical.
    pkActionMap->AddAction("RightVRange0_Neg", 
        ActionEnum::ACTION_GP_RIGHT_V_RANGE_0, 
        NiAction::GP_AXIS_RIGHT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -20, -10);
    pkActionMap->AddAction("RightVRange0_Pos", 
        ActionEnum::ACTION_GP_RIGHT_V_RANGE_0, 
        NiAction::GP_AXIS_RIGHT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 10, 20);
    pkActionMap->AddAction("RightVRange1_Neg", 
        ActionEnum::ACTION_GP_RIGHT_V_RANGE_1, 
        NiAction::GP_AXIS_RIGHT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, -30, -21);
    pkActionMap->AddAction("RightVRange1_Pos", 
        ActionEnum::ACTION_GP_RIGHT_V_RANGE_1, 
        NiAction::GP_AXIS_RIGHT_V, 
        NiAction::RETURN_BOOLEAN | NiAction::GAMEBRYORANGE,
        0, 21, 30);

    // Keyboard-specific actions
    // Just a couple of keyboard-specific examples should give you the idea.
    pkActionMap->AddAction("Escape", 
        ActionEnum::ACTION_KB_ESCAPE, 
        KEY_MAP(NiInputKeyboard::KEY_ESCAPE), 
        NiAction::RETURN_BOOLEAN);
    pkActionMap->AddAction("Enter", 
        ActionEnum::ACTION_KB_ENTER, 
        KEY_MAP(NiInputKeyboard::KEY_RETURN), 
        NiAction::RETURN_BOOLEAN);
    // This one uses the S key with the Left ALT key for a modifier
    pkActionMap->AddAction("SWithLAlt", 
        ActionEnum::ACTION_KB_S_WITH_LALT, 
        KEY_MAP(NiInputKeyboard::KEY_S), 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS,
        0, 0, 0, 0, NiInputKeyboard::KMOD_LMENU);

    // Mouse-specific actions
    // For the mouse axes, we won't be using the boolean return.
    // We will use the actual data.
    pkActionMap->AddAction("MouseAxisX", 
        ActionEnum::ACTION_M_AXIS_X, 
        NiAction::MOUSE_AXIS_X, 0);
    pkActionMap->AddAction("MouseAxisY", 
        ActionEnum::ACTION_M_AXIS_Y, 
        NiAction::MOUSE_AXIS_Y, 0);
    pkActionMap->AddAction("MouseAxisZ", 
        ActionEnum::ACTION_M_AXIS_Z, 
        NiAction::MOUSE_AXIS_Z, 0);
    // For the buttons, we will go back to the boolean return value
    // for ease of analyzing the action data.
    pkActionMap->AddAction("MouseRight", 
        ActionEnum::ACTION_M_BUTTON_RIGHT, 
        NiAction::MOUSE_BUTTON_RIGHT, NiAction::RETURN_BOOLEAN);
    // For the middle mouse button test action, we will use the left mouse
    // button as the modifier
    pkActionMap->AddAction("MouseMidWithLeft", 
        ActionEnum::ACTION_M_BUTTON_MIDDLE_WITH_LEFT,
        NiAction::MOUSE_BUTTON_MIDDLE, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS,
        0, 0, 0, 0, 0, NiInputMouse::MMOD_LEFT);
    // For the right mouse button, we will use a modifier from the keyboard.
    // Of course, this action will never trigger if there is not both 
    // present
    pkActionMap->AddAction("MouseLeftWithLCtrl", 
        ActionEnum::ACTION_M_BUTTON_LEFT_WITH_LCTRL, 
        NiAction::MOUSE_BUTTON_LEFT, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS,
        0, 0, 0, 0, 0, NiInputMouse::MMOD_LCONTROL);

    // Generic 'cross-device' actions
    // These will be mapped to multiple inputs
    // CROSS_DEVICE_0 will be mapped to the following:
    //      GamePad:    RLEFT (X on Xbox, B on NGC, Square on PS2)
    //      Mouse:      LEFT button
    //      Keyboard:   '0' key
    pkActionMap->AddAction("CrossDevice0_GamePad", 
        ActionEnum::ACTION_CROSS_DEVICE_0, 
        NiAction::GP_BUTTON_RLEFT, 
        NiAction::RETURN_BOOLEAN);
    pkActionMap->AddAction("CrossDevice0_Mouse", 
        ActionEnum::ACTION_CROSS_DEVICE_0, 
        NiAction::MOUSE_BUTTON_LEFT, 
        NiAction::RETURN_BOOLEAN);
    pkActionMap->AddAction("CrossDevice0_Keyboard", 
        ActionEnum::ACTION_CROSS_DEVICE_0, 
        KEY_MAP(NiInputKeyboard::KEY_0), 
        NiAction::RETURN_BOOLEAN);
    // CROSS_DEVICE_1 will be mapped to the following:
    //      GamePad:    RRIGHT (B on Xbox, X on NGC, Circle on PS2)
    //      Mouse:      MIDDLE button (no modifier)
    //      Keyboard:   '0' key
    pkActionMap->AddAction("CrossDevice1_GamePad", 
        ActionEnum::ACTION_CROSS_DEVICE_1, 
        NiAction::GP_BUTTON_RRIGHT, 
        NiAction::RETURN_BOOLEAN);
    pkActionMap->AddAction("CrossDevice1_Mouse", 
        ActionEnum::ACTION_CROSS_DEVICE_1, 
        NiAction::MOUSE_BUTTON_MIDDLE, 
        NiAction::RETURN_BOOLEAN);
    pkActionMap->AddAction("CrossDevice1_Keyboard", 
        ActionEnum::ACTION_CROSS_DEVICE_1, 
        KEY_MAP(NiInputKeyboard::KEY_1), 
        NiAction::RETURN_BOOLEAN);

    // Device-specific actions
    // These will be mapped just to the device in their respective ports 
    // ACTION_DEVSPECIFIC_<PORT>. We will have to add multiple entries,
    // however, as the device could be a keyboard, mouse, or gamepad.
    // At this point, we are pretty much out of buttons on the mouse,
    // so we will use the Left ALT key as the modifier on some of them,
    // and the Left WIN key on others.
    //
    // Note the use of NiInputSystem::MakeDeviceID(Port,Slot) to mux the
    // proper device ID.
    //
    pkActionMap->AddAction("DeviceSpecific0_GamePad", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_0,
        NiAction::GP_BUTTON_LLEFT, 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(0,0));
    pkActionMap->AddAction("DeviceSpecific0_Mouse", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_0,
        NiAction::MOUSE_BUTTON_LEFT, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS | 
            NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(0,0), 
        0, 0, 0, 0, NiInputMouse::MMOD_LMENU);
    pkActionMap->AddAction("DeviceSpecific0_Keyboard", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_0,
        KEY_MAP(NiInputKeyboard::KEY_W), 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(0,0));

    pkActionMap->AddAction("DeviceSpecific1_GamePad", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_1,
        NiAction::GP_BUTTON_LRIGHT, 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(1,0));
    pkActionMap->AddAction("DeviceSpecific1_Mouse", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_1,
        NiAction::MOUSE_BUTTON_RIGHT, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS | 
            NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(1,0), 
        0, 0, 0, 0, NiInputMouse::MMOD_LMENU);
    pkActionMap->AddAction("DeviceSpecific1_Keyboard", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_1,
        KEY_MAP(NiInputKeyboard::KEY_E), 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(1,0));

    pkActionMap->AddAction("DeviceSpecific2_GamePad", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_2,
        NiAction::GP_BUTTON_LUP, 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(2,0));
    pkActionMap->AddAction("DeviceSpecific2_Mouse", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_2,
        NiAction::MOUSE_BUTTON_LEFT, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS | 
            NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(2,0), 
        0, 0, 0, 0, NiInputMouse::MMOD_LWIN);
    pkActionMap->AddAction("DeviceSpecific2_Keyboard", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_2,
        KEY_MAP(NiInputKeyboard::KEY_R), 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(2,0));

    pkActionMap->AddAction("DeviceSpecific3_GamePad", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_3,
        NiAction::GP_BUTTON_LDOWN, 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(3,0));
    pkActionMap->AddAction("DeviceSpecific3_Mouse", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_3,
        NiAction::MOUSE_BUTTON_RIGHT, 
        NiAction::RETURN_BOOLEAN | NiAction::USE_MODIFIERS | 
            NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(3,0), 
        0, 0, 0, 0, NiInputMouse::MMOD_LWIN);
    pkActionMap->AddAction("DeviceSpecific3_Keyboard", 
        ActionEnum::ACTION_DEVICE_SPECIFIC_3,
        KEY_MAP(NiInputKeyboard::KEY_T), 
        NiAction::RETURN_BOOLEAN | NiAction::DEVICE_SPECIFIC,
        NiInputSystem::MakeDeviceID(3,0));

    return pkActionMap;
}
//---------------------------------------------------------------------------
bool InputDemo::CreateCallbackActionMap()
{
    m_spCallbackActionMap = CreateNewActionMap("CallbackActionMap");
    if (!m_spCallbackActionMap)
        return false;
    
    // Need to fill in the actions...
    
    m_spSELPCallback = new StartEscLeftPressCallbackObject(
        NiSmartPointerCast(CallbackActionMapInfoScreen, 
            m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP]));
    if (!m_spSELPCallback)
        return false;
    if (m_spSELPCallback->AddToActionMap(m_spCallbackActionMap) != NIIERR_OK)
        return false;

    m_spLERCallback = new LUPEnterRightPressCallbackObject(
        NiSmartPointerCast(CallbackActionMapInfoScreen, 
            m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP]));
    if (!m_spLERCallback)
        return false;
    if (m_spLERCallback->AddToActionMap(m_spCallbackActionMap) != NIIERR_OK)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool InputDemo::CreateFont()
{
    m_spFont = NiFont::Create(m_spRenderer, 
        ConvertMediaFilename("CourierNew10.NFF"));
    if (!m_spFont)
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool InputDemo::CreateInfoScreens()
{
    m_aspInfoScreen[INFO_SCREEN_IMMEDIATE] = ImmediateModeInfoScreen::Create(
        m_spInputSystem, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreen[INFO_SCREEN_IMMEDIATE])
        return false;

#if defined(WIN32) && !defined(_XBOX)
    // No rumble screen on Win32!
    m_aspInfoScreen[INFO_SCREEN_RUMBLE] = 0;
#else   //#if defined(WIN32) && !defined(_XBOX)
    m_aspInfoScreen[INFO_SCREEN_RUMBLE] = RumbleInfoScreen::Create(
        m_spInputSystem, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreen[INFO_SCREEN_RUMBLE])
        return false;
#endif  //#if defined(WIN32) && !defined(_XBOX)

    m_aspInfoScreen[INFO_SCREEN_ACTIONMAP] = ActionMapModeInfoScreen::Create(
        m_spInputSystem, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreen[INFO_SCREEN_ACTIONMAP])
        return false;

    m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP] = 
        CallbackActionMapInfoScreen::Create(m_spInputSystem, m_spFont, 
            m_spScreenSpaceCamera);
    if (!m_aspInfoScreen[INFO_SCREEN_CALLBACK_ACTIONMAP])
        return false;
    if (!CreateCallbackActionMap())
        return false;

    m_aspInfoScreen[INFO_SCREEN_EXIT_APP] = 
        ExitAppInfoScreen::Create(m_spInputSystem, m_spFont, 
            m_spScreenSpaceCamera);
    if (!m_aspInfoScreen[INFO_SCREEN_EXIT_APP])
        return false;

    m_uiCurrentScreen = INFO_SCREEN_IMMEDIATE;
    m_pkCurrentScreen = m_aspInfoScreen[m_uiCurrentScreen];
    m_pkCurrentScreen->SetActive(true);

    return true;
}
//---------------------------------------------------------------------------
