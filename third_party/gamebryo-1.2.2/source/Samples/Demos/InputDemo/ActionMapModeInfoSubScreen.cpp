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
#include "ActionMapModeInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool ActionMapModeInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    // Any device is valid for the action map mode info sub screen!
    m_spInputDevice = pkInputDevice;
    if (!ControllerInfoSubScreen::Initialize(iPosX, iPosY, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void ActionMapModeInfoSubScreen::SetActive(bool bActive)
{
    if (bActive)
        ClearStrings();
}
//---------------------------------------------------------------------------
void ActionMapModeInfoSubScreen::AddString(const char* pacString)
{
    // Copy all the strings up one level
    // There are six strings - 0..5
    for (unsigned int ui = STRING_0; ui < STRING_5; ui++)
    {
        m_pspDynamicStrings[ui]->SetText(
            m_pspDynamicStrings[ui + 1]->GetText());
    }

    m_pspDynamicStrings[STRING_5]->SetText(pacString);
}
//---------------------------------------------------------------------------
void ActionMapModeInfoSubScreen::ClearStrings()
{
    for (unsigned int ui = STRING_0; ui < STRING_COUNT; ui++)
        m_pspDynamicStrings[ui]->SetText("");
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoSubScreen::CreateStaticStrings()
{
    m_uiStaticStringCount = STRING_COUNT;
    m_pspStaticStrings = new NiString2DPtr[m_uiStaticStringCount];
    assert(m_pspStaticStrings);

    NiColorA kColor(0.0f, 0.2f, 1.0f, 1.0f);

    char acTemp[64];

    sprintf(acTemp, "PORT %d", m_spInputDevice->GetPort());
    m_pspStaticStrings[STRING_LABEL] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + STATIC_LABEL_X, m_iPosY + STATIC_LABEL_Y);

    if (m_spInputDevice->GetType() == NiInputDevice::NIID_GAMEPAD)
        strcpy(acTemp, "GamePad");
    else
    if (m_spInputDevice->GetType() == NiInputDevice::NIID_KEYBOARD)
        strcpy(acTemp, "Keyboard");
    else
    if (m_spInputDevice->GetType() == NiInputDevice::NIID_MOUSE)
        strcpy(acTemp, "Mouse");
    m_pspStaticStrings[STRING_TYPE] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, 
        kColor, 
        m_iPosX + STATIC_TYPE_X, m_iPosY + STATIC_TYPE_Y);

    m_pspStaticStrings[STRING_DIRECTIONS] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 64, 
        "", 
        kColor, 
        m_iPosX + STATIC_DIRECTIONS_X, m_iPosY + STATIC_DIRECTIONS_Y);
    
    m_pspStaticStrings[STRING_STATUS] = 0;
    m_pspStaticStrings[STRING_0] = 0;
    m_pspStaticStrings[STRING_1] = 0;
    m_pspStaticStrings[STRING_2] = 0;
    m_pspStaticStrings[STRING_3] = 0;
    m_pspStaticStrings[STRING_4] = 0;
    m_pspStaticStrings[STRING_5] = 0;

    return true;
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoSubScreen::CreateDynamicStrings()
{
    m_uiDynamicStringCount = STRING_COUNT;
    m_pspDynamicStrings = new NiString2DPtr[m_uiDynamicStringCount];
    assert(m_pspDynamicStrings);

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    m_pspDynamicStrings[STRING_LABEL] = 0;
    m_pspDynamicStrings[STRING_TYPE] = 0;
    m_pspDynamicStrings[STRING_DIRECTIONS] = 0;

    m_pspDynamicStrings[STRING_STATUS] =  new NiString2D(m_spFont, 
        NiFontString::COLORED | NiFontString::CENTERED, 64, "", kColor, 
        m_iPosX + DYNAMIC_STATUS_X, m_iPosY + DYNAMIC_STATUS_Y);

    m_pspDynamicStrings[STRING_0] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_0_X, 
        m_iPosY + DYNAMIC_0_Y);
    m_pspDynamicStrings[STRING_1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_1_X, 
        m_iPosY + DYNAMIC_1_Y);
    m_pspDynamicStrings[STRING_2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_2_X, 
        m_iPosY + DYNAMIC_2_Y);
    m_pspDynamicStrings[STRING_3] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_3_X, 
        m_iPosY + DYNAMIC_3_Y);
    m_pspDynamicStrings[STRING_4] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_4_X, 
        m_iPosY + DYNAMIC_4_Y);
    m_pspDynamicStrings[STRING_5] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 128, "", kColor, 
        m_iPosX + DYNAMIC_5_X, 
        m_iPosY + DYNAMIC_5_Y);

    return true;
}
//---------------------------------------------------------------------------
bool ActionMapModeInfoSubScreen::UpdateDynamicStrings(float fTime)
{
    // Set the status string
    InputDemo::SetDeviceStatusString(m_spInputDevice, 
        m_pspDynamicStrings[STRING_STATUS]);

    // The AddString function takes care of the rest.

    return true;
}
//---------------------------------------------------------------------------
