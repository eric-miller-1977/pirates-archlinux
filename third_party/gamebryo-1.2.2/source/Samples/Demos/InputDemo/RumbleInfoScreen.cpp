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
#include "RumbleInfoScreen.h"
#include "InputDemo.h"
#include "RumbleInfoSubScreen.h"

//---------------------------------------------------------------------------
bool RumbleInfoScreen::Initialize(NiInputSystem* pkInputSystem, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    return InfoScreen::Initialize("Rumble", pkInputSystem, pkFont, 
        pkScreenSpaceCamera);
}
//---------------------------------------------------------------------------
bool RumbleInfoScreen::CreateKeyboardSubScreen(NiInputKeyboard* pkKeyboard)
{
    // No rumble support for keyboard
    unsigned int uiPort = pkKeyboard->GetPort();
    m_aspInfoScreens[uiPort] = 0;
    return true;
}
//---------------------------------------------------------------------------
bool RumbleInfoScreen::CreateMouseSubScreen(NiInputMouse* pkMouse)
{
    // No rumble support for keyboard
    unsigned int uiPort = pkMouse->GetPort();
    m_aspInfoScreens[uiPort] = 0;
    return true;
}
//---------------------------------------------------------------------------
bool RumbleInfoScreen::CreateGamePadSubScreen(NiInputGamePad* pkGamePad)
{
    unsigned int uiPort = pkGamePad->GetPort();
    int iPosX, iPosY;

    if (!GetSubScreenPosition(uiPort, iPosX, iPosY))
        return false;
    m_aspInfoScreens[uiPort] = RumbleInfoSubScreen::Create(
        iPosX, iPosY, pkGamePad, m_spFont, m_spScreenSpaceCamera);
    if (!m_aspInfoScreens[uiPort])
        return false;
    return true;
}
//---------------------------------------------------------------------------
