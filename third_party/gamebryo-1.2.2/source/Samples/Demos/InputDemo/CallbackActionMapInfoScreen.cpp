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
#include "CallbackActionMapInfoScreen.h"
#include "InputDemo.h"
// We are just going to use the sub screen from the ActionMapMode...
#include "ActionMapModeInfoSubScreen.h"

//---------------------------------------------------------------------------
bool CallbackActionMapInfoScreen::Initialize(NiInputSystem* pkInputSystem, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    return InfoScreen::Initialize("CallbackActionMap", pkInputSystem, pkFont, 
        pkScreenSpaceCamera);
}
//---------------------------------------------------------------------------
bool CallbackActionMapInfoScreen::CreateKeyboardSubScreen(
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
bool CallbackActionMapInfoScreen::CreateMouseSubScreen(NiInputMouse* pkMouse)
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
bool CallbackActionMapInfoScreen::CreateGamePadSubScreen(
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
