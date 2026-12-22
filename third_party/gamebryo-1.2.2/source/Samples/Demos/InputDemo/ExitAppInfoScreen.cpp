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
#include "ExitAppInfoScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool ExitAppInfoScreen::Initialize(NiInputSystem* pkInputSystem, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (!InfoScreen::Initialize("ExitScreen", pkInputSystem, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    m_spExitString = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 64, 
        "Press RUP+L1+R1 on any gamepad", 
        kColor, 320, 240);
    m_spExitString2 = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 64, 
        "or Q or ESC on the keyboard to exit the app", 
        kColor, 320, 252);
    if (!m_spExitString || !m_spExitString2)
        return false;

    return true;
}
//---------------------------------------------------------------------------
void ExitAppInfoScreen::Render(NiRenderer* pkRenderer)
{
    assert(pkRenderer);

    InfoScreen::Render(pkRenderer);

    assert(m_spExitString && m_spExitString2);

    pkRenderer->BeginPaint();
    m_spExitString->Draw(pkRenderer);
    m_spExitString2->Draw(pkRenderer);
    pkRenderer->EndPaint();
}
//---------------------------------------------------------------------------
bool ExitAppInfoScreen::CreateKeyboardSubScreen(NiInputKeyboard* pkKeyboard)
{
    return true;
}
//---------------------------------------------------------------------------
bool ExitAppInfoScreen::CreateMouseSubScreen(NiInputMouse* pkMouse)
{
    return true;
}
//---------------------------------------------------------------------------
bool ExitAppInfoScreen::CreateGamePadSubScreen(NiInputGamePad* pkGamePad)
{
    return true;
}
//---------------------------------------------------------------------------
