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
#include "RumbleInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool RumbleInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (pkInputDevice->GetType() != NiInputDevice::NIID_GAMEPAD)
        return false;

    m_spGamePad = (NiInputGamePad*)pkInputDevice;

    if (!ControllerInfoSubScreen::Initialize(iPosX, iPosY, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void RumbleInfoSubScreen::SetActive(bool bActive)
{
    // Turn off the rumble
    if (!bActive)
        m_spGamePad->StopRumble(true);
}
//---------------------------------------------------------------------------
void RumbleInfoSubScreen::Render(NiRenderer* pkRenderer)
{
    // All that is needed is to render the strings. This is accomplished
    // in the base class - this function was put here just to allow for
    // explaining this fact.
    ControllerInfoSubScreen::Render(pkRenderer);
}
//---------------------------------------------------------------------------
void RumbleInfoSubScreen::Update(float fTime)
{
    assert(m_spGamePad);

    // Update the rumble according to the triggers
    unsigned char ucPrimary;
    unsigned char ucSecondary;

    ucPrimary = m_spGamePad->ButtonState(NiInputGamePad::NIGP_L1);
    ucSecondary = m_spGamePad->ButtonState(NiInputGamePad::NIGP_R1);

    m_fPrimary = (ucPrimary / 255.0f);
    m_fSecondary = (ucSecondary / 255.0f);

    m_spGamePad->SetRumbleValue(0, m_fPrimary, false);    
    m_spGamePad->SetRumbleValue(1, m_fSecondary, true);
    
    // We will call the base class Update now, which in turn will call
    // the function to update the dynamic strings.
    ControllerInfoSubScreen::Update(fTime);
}
//---------------------------------------------------------------------------
bool RumbleInfoSubScreen::CreateStaticStrings()
{
    m_uiStaticStringCount = STRING_COUNT;
    m_pspStaticStrings = new NiString2DPtr[m_uiStaticStringCount];
    assert(m_pspStaticStrings);

    NiColorA kColor(0.0f, 0.2f, 1.0f, 1.0f);

    char acTemp[64];

    sprintf(acTemp, "PORT %d", m_spGamePad->GetPort());
    m_pspStaticStrings[STRING_LABEL] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + STATIC_LABEL_X, m_iPosY + STATIC_LABEL_Y);
    m_pspStaticStrings[STRING_TYPE] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, "GamePad", 
        kColor, 
        m_iPosX + STATIC_TYPE_X, m_iPosY + STATIC_TYPE_Y);

    m_pspStaticStrings[STRING_STATUS] = 0;

    m_pspStaticStrings[STRING_DIRECTIONS] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 64, 
        "Use triggers to alter rumble.\nLeft=Primary, Right=Secondary", 
        kColor, 
        m_iPosX + STATIC_DIRECTIONS_X, m_iPosY + STATIC_DIRECTIONS_Y);
    
    m_pspStaticStrings[STRING_VALUE_PRIMARY] = 0;
    m_pspStaticStrings[STRING_VALUE_SECONDARY] = 0;

    return true;
}
//---------------------------------------------------------------------------
bool RumbleInfoSubScreen::CreateDynamicStrings()
{
    m_uiDynamicStringCount = STRING_COUNT;
    m_pspDynamicStrings = new NiString2DPtr[m_uiDynamicStringCount];
    assert(m_pspDynamicStrings);

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    char acTemp[64];

    m_pspDynamicStrings[STRING_LABEL] = 0;
    m_pspDynamicStrings[STRING_TYPE] = 0;
    m_pspDynamicStrings[STRING_DIRECTIONS] = 0;

    m_pspDynamicStrings[STRING_STATUS] = new NiString2D(m_spFont, 
        NiFontString::COLORED | NiFontString::CENTERED, 64, "", kColor, 
        m_iPosX + DYNAMIC_STATUS_X, m_iPosY + DYNAMIC_STATUS_Y);

    sprintf(acTemp, "PRIMARY  : %4.1f%%", 0.0f);
    m_pspDynamicStrings[STRING_VALUE_PRIMARY] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_VALUE_PRIMARY_X, 
        m_iPosY + DYNAMIC_VALUE_PRIMARY_Y);
    sprintf(acTemp, "SECONDARY: %4.1f%%", 0.0f);
    m_pspDynamicStrings[STRING_VALUE_SECONDARY] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_VALUE_SECONDARY_X, 
        m_iPosY + DYNAMIC_VALUE_SECONDARY_Y);

    return true;
}
//---------------------------------------------------------------------------
bool RumbleInfoSubScreen::UpdateDynamicStrings(float fTime)
{
    if (!m_spGamePad)
        return false;

    // Set the status string
    InputDemo::SetDeviceStatusString(m_spGamePad, 
        m_pspDynamicStrings[STRING_STATUS]);

    // Set the rumble percentage strings
    m_pspDynamicStrings[STRING_VALUE_PRIMARY]->sprintf(
        "PRIMARY  : %d%%", (int) (100.0f * m_fPrimary));
    m_pspDynamicStrings[STRING_VALUE_SECONDARY]->sprintf(
        "SECONDARY: %d%%", (int) (100.0f * m_fSecondary));

    return true;
}
//---------------------------------------------------------------------------
