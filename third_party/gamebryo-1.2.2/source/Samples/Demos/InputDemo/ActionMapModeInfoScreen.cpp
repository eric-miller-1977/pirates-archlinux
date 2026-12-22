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
//---------------------------------------------------------------------------
#include "ActionEnum.h"
#include "ActionMapModeInfoScreen.h"
#include "ActionMapModeInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool ActionMapModeInfoScreen::Initialize(NiInputSystem* pkInputSystem, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    return InfoScreen::Initialize("ActionMapMode", pkInputSystem, pkFont, 
        pkScreenSpaceCamera);
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoScreen::HandleActionData(NiActionData* pkActionData)
{
    if (!pkActionData)
        return false;

    char acTemp[128];

    unsigned int uiPort = NiInputSystem::DeviceIDPort(
        pkActionData->GetDeviceID());

    ActionMapModeInfoSubScreen* pkAMMISScren = NiSmartPointerCast(
        ActionMapModeInfoSubScreen, m_aspInfoScreens[uiPort]);
    assert(pkAMMISScren);

    switch (pkActionData->GetAppData())
    {
        // GamePad-specific actions
    case ActionEnum::ACTION_GP_BTN_START:
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("START action");
        break;
    case ActionEnum::ACTION_GP_BTN_SELECT_WITH_R1:
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("SELECT + R1 action");
        break;
    case ActionEnum::ACTION_GP_LEFT_H_RANGE_0: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("LeftHorz Range0 action");
        break;
    case ActionEnum::ACTION_GP_LEFT_H_RANGE_1: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("LeftHorz Range1 action");
        break;
    case ActionEnum::ACTION_GP_LEFT_V_RANGE_0: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("LeftVert Range0 action");
        break;
    case ActionEnum::ACTION_GP_LEFT_V_RANGE_1: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("LeftVert Range1 action");
        break;
    case ActionEnum::ACTION_GP_RIGHT_H_RANGE_0: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("RightHorz Range0 action");
        break;
    case ActionEnum::ACTION_GP_RIGHT_H_RANGE_1: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("RightHorz Range1 action");
        break;
    case ActionEnum::ACTION_GP_RIGHT_V_RANGE_0: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("RightVert Range0 action");
        break;
    case ActionEnum::ACTION_GP_RIGHT_V_RANGE_1: 
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("RightVert Range1 action");
        break;

        // Keyboard-specific actions
    case ActionEnum::ACTION_KB_ESCAPE:
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("ESCAPE action");
        break;
    case ActionEnum::ACTION_KB_ENTER:
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("ENTER action");
        break;
    case ActionEnum::ACTION_KB_S_WITH_LALT:
        // Tagged RETURN_BOOLEAN, so we can just check the value for
        // 0 or 1. If 1, then we add the string.
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("S + LALT action");
        break;
        // Mouse-specific actions
    case ActionEnum::ACTION_M_AXIS_X:
        if (pkActionData->GetDataValue())
        {
            sprintf(acTemp, "X AXIS: %3d", pkActionData->GetDataValue());
            pkAMMISScren->AddString(acTemp);
        }
        break;
    case ActionEnum::ACTION_M_AXIS_Y:
        if (pkActionData->GetDataValue())
        {
            sprintf(acTemp, "Y AXIS: %3d", pkActionData->GetDataValue());
            pkAMMISScren->AddString(acTemp);
        }
        break;
    case ActionEnum::ACTION_M_AXIS_Z:
        if (pkActionData->GetDataValue())
        {
            sprintf(acTemp, "Z AXIS: %3d", pkActionData->GetDataValue());
            pkAMMISScren->AddString(acTemp);
        }
        break;
    case ActionEnum::ACTION_M_BUTTON_RIGHT:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Right");
        break;
    case ActionEnum::ACTION_M_BUTTON_MIDDLE_WITH_LEFT:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Middle w/ Left");
        break;
    case ActionEnum::ACTION_M_BUTTON_LEFT_WITH_LCTRL:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Left w/ LCTRL");
        break;

        // Generic 'cross-device' actions
    case ActionEnum::ACTION_CROSS_DEVICE_0:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Cross-device action 0");
        break;
    case ActionEnum::ACTION_CROSS_DEVICE_1:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Cross-device action 1");
        break;
        // Device-specific actions
    case ActionEnum::ACTION_DEVICE_SPECIFIC_0:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Device-specific action 0");
        break;
    case ActionEnum::ACTION_DEVICE_SPECIFIC_1:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Device-specific action 1");
        break;
    case ActionEnum::ACTION_DEVICE_SPECIFIC_2:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Device-specific action 2");
        break;
    case ActionEnum::ACTION_DEVICE_SPECIFIC_3:
        // Tagged RETURN_BOOLEAN, so just check the value
        if (pkActionData->GetDataValue())
            pkAMMISScren->AddString("Device-specific action 3");
        break;
    default:
        // This is bad - there is an unknown action occuring!
        pkAMMISScren->AddString("UNKNOWN action");
        break;
    }

    return true;
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoScreen::CreateKeyboardSubScreen(
    NiInputKeyboard* pkKeyboard)
{
    unsigned int uiPort = pkKeyboard->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = ActionMapModeInfoSubScreen::Create(
        iPosX, iPosY, pkKeyboard, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoScreen::CreateMouseSubScreen(NiInputMouse* pkMouse)
{
    unsigned int uiPort = pkMouse->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = ActionMapModeInfoSubScreen::Create(
        iPosX, iPosY, pkMouse, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoScreen::CreateGamePadSubScreen(
    NiInputGamePad* pkGamePad)
{
    unsigned int uiPort = pkGamePad->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = ActionMapModeInfoSubScreen::Create(
        iPosX, iPosY, pkGamePad, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
