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
#include "ImmediateModeInfoScreen.h"
#include "InputDemo.h"
#include "GamePadImmediateInfoSubScreen.h"
#include "KeyboardImmediateInfoSubScreen.h"
#include "MouseImmediateInfoSubScreen.h"

//---------------------------------------------------------------------------
bool ImmediateModeInfoScreen::Initialize(NiInputSystem* pkInputSystem, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    return InfoScreen::Initialize("Immediate Mode", pkInputSystem, pkFont, 
        pkScreenSpaceCamera);
}
//---------------------------------------------------------------------------
bool ImmediateModeInfoScreen::CreateKeyboardSubScreen(
    NiInputKeyboard* pkKeyboard)
{
    unsigned int uiPort = pkKeyboard->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = KeyboardImmediateInfoSubScreen::Create(
        iPosX, iPosY, pkKeyboard, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool ImmediateModeInfoScreen::CreateMouseSubScreen(NiInputMouse* pkMouse)
{
    unsigned int uiPort = pkMouse->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = MouseImmediateInfoSubScreen::Create(
        iPosX, iPosY, pkMouse, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool ImmediateModeInfoScreen::CreateGamePadSubScreen(
    NiInputGamePad* pkGamePad)
{
    unsigned int uiPort = pkGamePad->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = GamePadImmediateInfoSubScreen::Create(
        iPosX, iPosY, pkGamePad, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
