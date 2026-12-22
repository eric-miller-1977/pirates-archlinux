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
#include "InfoScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool InfoScreen::Initialize(const char* pacLabel, 
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    m_spInputSystem = pkInputSystem;
    m_spScreenSpaceCamera = pkScreenSpaceCamera;
    m_spFont = pkFont;
    m_kColor = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
    // By default, we will put the label in the upper-left corner of the
    // screen.
    m_iLabelPosX = 40;
    m_iLabel2PosX = 140;
    m_iLabelPosY = 20;
    m_iLabel2PosY = 32;

    if (!CreateLabelString(pacLabel))
        return false;

    if (!CreateInfoSubScreens())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void InfoScreen::SetActive(bool bActive)
{
    for (unsigned int ui = 0; ui < 4; ui++)
    {
        if (m_aspInfoScreens[ui])
            m_aspInfoScreens[ui]->SetActive(bActive);
    }
}
//---------------------------------------------------------------------------
void InfoScreen::Render(NiRenderer* pkRenderer)
{
    assert(pkRenderer);

    pkRenderer->BeginPaint();

    if (m_spLabel)
        m_spLabel->Draw(pkRenderer);

    if (m_spLabel2)
        m_spLabel2->Draw(pkRenderer);

    for (unsigned int ui = 0; ui < 4; ui++)
    {
        if (m_aspInfoScreens[ui])
            m_aspInfoScreens[ui]->Render(pkRenderer);
    }

    pkRenderer->EndPaint();
}
//---------------------------------------------------------------------------
void InfoScreen::Update(float fTime)
{
    for (unsigned int ui = 0; ui < 4; ui++)
    {
        if (m_aspInfoScreens[ui])
            m_aspInfoScreens[ui]->Update(fTime);
    }
}
//---------------------------------------------------------------------------
ControllerInfoSubScreen* InfoScreen::GetSubScreen(unsigned int uiPort)
{
    if (uiPort < 4)
        return m_aspInfoScreens[uiPort];
    return 0;
}
//---------------------------------------------------------------------------
bool InfoScreen::HandleNewDevice(NiInputDevice* pkNewDevice)
{
    if (!pkNewDevice)
        return false;

    switch (pkNewDevice->GetType())
    {
    case NiInputDevice::NIID_KEYBOARD:
        return CreateKeyboardSubScreen((NiInputKeyboard*)pkNewDevice);
    case NiInputDevice::NIID_MOUSE:
        return CreateMouseSubScreen((NiInputMouse*)pkNewDevice);
    case NiInputDevice::NIID_GAMEPAD:
        return CreateGamePadSubScreen((NiInputGamePad*)pkNewDevice);
    }
    return false;
}
//---------------------------------------------------------------------------
bool InfoScreen::CreateLabelString(const char* pacLabel)
{
    assert(m_spFont);

    char acNewLabel[128];
    char acNewLabel2[128];

    sprintf(acNewLabel, "%s - Hold SELECT and press START on any gamepad", 
        pacLabel);

    strcpy(acNewLabel2, "or press TAB on the keyboard for next screen");

    m_spLabel = new NiString2D(m_spFont, NiFontString::COLORED, 
        128, acNewLabel, m_kColor, m_iLabelPosX, m_iLabelPosY);

    m_spLabel2 = new NiString2D(m_spFont, NiFontString::COLORED,
        128, acNewLabel2, m_kColor, m_iLabel2PosX, m_iLabel2PosY);

    if (!m_spLabel || !m_spLabel2)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool InfoScreen::GetSubScreenPosition(unsigned int uiPort, int& iX, int& iY)
{
    if (uiPort > 4)
        return false;

    // Create a sub-screen for it.
    iX = 40 + (uiPort % 2) * 280;
    iY = 60;
    if (uiPort > 1)
        iY += 200;

    return true;
}
//---------------------------------------------------------------------------
bool InfoScreen::CreateInfoSubScreens()
{
    // Check each of the devices, and create the appropriate sub=screen.
    InputDemo* pkInputDemo = InputDemo::GetInputDemo();
    // Keyboard
    NiInputKeyboard* pkKeyboard = pkInputDemo->GetKeyboard();
    if (pkKeyboard)
    {
        if (!CreateKeyboardSubScreen(pkKeyboard))
            NiOutputDebugString("Failed to create Keyboard sub-screen\n");
    }

    // Mouse
    NiInputMouse* pkMouse = pkInputDemo->GetMouse();
    if (pkMouse)
    {
        if (!CreateMouseSubScreen(pkMouse))
            NiOutputDebugString("Failed to create Mouse sub-screen\n");
    }

    // Game pads
    NiInputGamePad* pkGamePad;
    // Check each port.
    unsigned int uiPort;
    for (uiPort = 0; uiPort < NiInputSystem::MAX_GAMEPADS; uiPort++)
    {
        pkGamePad = pkInputDemo->GetGamePad(uiPort);
        if (pkGamePad)
        {
            if (!CreateGamePadSubScreen(pkGamePad))
                NiOutputDebugString("Failed to create GamePad sub-screen\n");
        }
    }

    return true;
}
//---------------------------------------------------------------------------
