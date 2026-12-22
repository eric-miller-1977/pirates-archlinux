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
#include "MouseImmediateInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool MouseImmediateInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (pkInputDevice->GetType() != NiInputDevice::NIID_MOUSE)
        return false;

    m_spMouse = (NiInputMouse*)pkInputDevice;

    if (!ControllerInfoSubScreen::Initialize(iPosX, iPosY, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void MouseImmediateInfoSubScreen::SetActive(bool bActive)
{
    // Nothing to do for this sub-screen
}
//---------------------------------------------------------------------------
bool MouseImmediateInfoSubScreen::CreateStaticStrings()
{
    // Only have 2 static strings. The label and the type
    m_uiStaticStringCount = MI_STRING_COUNT;
    m_pspStaticStrings = new NiString2DPtr[m_uiStaticStringCount];
    assert(m_pspStaticStrings);

    NiColorA kColor(0.0f, 0.2f, 1.0f, 1.0f);

    char acTemp[64];

    sprintf(acTemp, "PORT %d", m_spMouse->GetPort());
    m_pspStaticStrings[MI_STRING_LABEL] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + STATIC_LABEL_X, m_iPosY + STATIC_LABEL_Y);
    m_pspStaticStrings[MI_STRING_TYPE] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, "Mouse", 
        kColor, 
        m_iPosX + STATIC_TYPE_X, m_iPosY + STATIC_TYPE_Y);

    m_pspStaticStrings[MI_STRING_STATUS] = 0;

    m_pspStaticStrings[MI_STRING_AXIS_X] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X :", kColor, 
        m_iPosX + STATIC_AXIS_X_X, m_iPosY + STATIC_AXIS_X_Y);
    m_pspStaticStrings[MI_STRING_AXIS_Y] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "Y :", kColor, 
        m_iPosX + STATIC_AXIS_Y_X, m_iPosY + STATIC_AXIS_Y_Y);
    m_pspStaticStrings[MI_STRING_AXIS_Z] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "Z :", kColor, 
        m_iPosX + STATIC_AXIS_Z_X, m_iPosY + STATIC_AXIS_Z_Y);
    m_pspStaticStrings[MI_STRING_LEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "L :", kColor, 
        m_iPosX + STATIC_LEFT_X, m_iPosY + STATIC_LEFT_Y);
    m_pspStaticStrings[MI_STRING_RIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "R :", kColor, 
        m_iPosX + STATIC_RIGHT_X, m_iPosY + STATIC_RIGHT_Y);
    m_pspStaticStrings[MI_STRING_MIDDLE] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "M :", kColor, 
        m_iPosX + STATIC_MIDDLE_X, m_iPosY + STATIC_MIDDLE_Y);
    m_pspStaticStrings[MI_STRING_X1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X1:", kColor, 
        m_iPosX + STATIC_X1_X, m_iPosY + STATIC_X1_Y);
    m_pspStaticStrings[MI_STRING_X2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X2:", kColor, 
        m_iPosX + STATIC_X2_X, m_iPosY + STATIC_X2_Y);
    m_pspStaticStrings[MI_STRING_X3] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X3:", kColor, 
        m_iPosX + STATIC_X3_X, m_iPosY + STATIC_X3_Y);
    m_pspStaticStrings[MI_STRING_X4] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X4:", kColor, 
        m_iPosX + STATIC_X4_X, m_iPosY + STATIC_X4_Y);
    m_pspStaticStrings[MI_STRING_X5] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "X5:", kColor, 
        m_iPosX + STATIC_X5_X, m_iPosY + STATIC_X5_Y);

    return true;
}
//---------------------------------------------------------------------------
bool MouseImmediateInfoSubScreen::CreateDynamicStrings()
{
    m_uiDynamicStringCount = MI_STRING_COUNT;
    m_pspDynamicStrings = new NiString2DPtr[m_uiDynamicStringCount];
    assert(m_pspDynamicStrings);

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    m_pspDynamicStrings[MI_STRING_LABEL] = 0;
    m_pspDynamicStrings[MI_STRING_TYPE] = 0;

    char acTemp[16];

    acTemp[0] = 0;
    m_pspDynamicStrings[MI_STRING_STATUS] = new NiString2D(m_spFont, 
        NiFontString::COLORED | NiFontString::CENTERED, 16, 
        acTemp, kColor, 
        m_iPosX + DYNAMIC_STATUS_X, m_iPosY + DYNAMIC_STATUS_Y);

    sprintf(acTemp, "%3d", 0);
    m_pspDynamicStrings[MI_STRING_AXIS_X] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + DYNAMIC_AXIS_X_X, m_iPosY + DYNAMIC_AXIS_X_Y);
    m_pspDynamicStrings[MI_STRING_AXIS_Y] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + DYNAMIC_AXIS_Y_X, m_iPosY + DYNAMIC_AXIS_Y_Y);
    m_pspDynamicStrings[MI_STRING_AXIS_Z] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + DYNAMIC_AXIS_Z_X, m_iPosY + DYNAMIC_AXIS_Z_Y);
    m_pspDynamicStrings[MI_STRING_LEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_LEFT_X, m_iPosY + DYNAMIC_LEFT_Y);
    m_pspDynamicStrings[MI_STRING_RIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_RIGHT_X, m_iPosY + DYNAMIC_RIGHT_Y);
    m_pspDynamicStrings[MI_STRING_MIDDLE] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_MIDDLE_X, m_iPosY + DYNAMIC_MIDDLE_Y);
    m_pspDynamicStrings[MI_STRING_X1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_X1_X, m_iPosY + DYNAMIC_X1_Y);
    m_pspDynamicStrings[MI_STRING_X2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_X2_X, m_iPosY + DYNAMIC_X2_Y);
    m_pspDynamicStrings[MI_STRING_X3] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_X3_X, m_iPosY + DYNAMIC_X3_Y);
    m_pspDynamicStrings[MI_STRING_X4] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_X4_X, m_iPosY + DYNAMIC_X4_Y);
    m_pspDynamicStrings[MI_STRING_X5] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "O", kColor, 
        m_iPosX + DYNAMIC_X5_X, m_iPosY + DYNAMIC_X5_Y);

    return true;
}
//---------------------------------------------------------------------------
bool MouseImmediateInfoSubScreen::UpdateDynamicStrings(float fTime)
{
    if (!m_spMouse)
        return false;

    // Set the status string
    InputDemo::SetDeviceStatusString(m_spMouse, 
        m_pspDynamicStrings[MI_STRING_STATUS]);

    // Poll the axis positions
    int iX;
    int iY;
    int iZ;

    m_spMouse->GetPositionDelta(iX, iY, iZ);

    // Update their strings
    m_pspDynamicStrings[MI_STRING_AXIS_X]->sprintf("%3d", iX);
    m_pspDynamicStrings[MI_STRING_AXIS_Y]->sprintf("%3d", iY);
    m_pspDynamicStrings[MI_STRING_AXIS_Z]->sprintf("%3d", iZ);

    // Poll each button and update its string.
    unsigned int ui;
    unsigned int uiString = MI_STRING_LEFT;
    for (ui = NiInputMouse::NIM_LEFT; 
        ui < NiInputMouse::NIM_NUM_BUTTONS; ui++)
    {
        bool bIsDown = m_spMouse->ButtonIsDown((NiInputMouse::Button)ui);
        m_pspDynamicStrings[uiString++]->sprintf("%c", 
            bIsDown ? 'X' : 'O');
    }

    return true;
}
//---------------------------------------------------------------------------
