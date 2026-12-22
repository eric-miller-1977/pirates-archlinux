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
#include "KeyboardImmediateInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool KeyboardImmediateInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (pkInputDevice->GetType() != NiInputDevice::NIID_KEYBOARD)
        return false;

    m_spKeyboard = (NiInputKeyboard*)pkInputDevice;

    if (!ControllerInfoSubScreen::Initialize(iPosX, iPosY, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    // Determine the size of a character. This is ok, as we are using a
    // fixed width font for this demo. Otherwise, we would want to get
    // the LARGEST characters width, and use that.
    float fWidth;
    float fHeight;
    m_spFont->GetTextExtent("W", fWidth, fHeight);
    m_iCharWidth = (int)fWidth;

    return true;
}
//---------------------------------------------------------------------------
void KeyboardImmediateInfoSubScreen::SetActive(bool bActive)
{
    // Nothing to do for this sub-screen
}
//---------------------------------------------------------------------------
bool KeyboardImmediateInfoSubScreen::CreateStaticStrings()
{
    // Only have 2 static strings. The label and the type
    m_uiStaticStringCount = KI_STRING_COUNT;
    m_pspStaticStrings = new NiString2DPtr[m_uiStaticStringCount];
    assert(m_pspStaticStrings);

    NiColorA kColor(0.0f, 0.2f, 1.0f, 1.0f);

    char acTemp[64];

    sprintf(acTemp, "PORT %d", m_spKeyboard->GetPort());
    m_pspStaticStrings[KI_STATIC_LABEL] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + STATIC_LABEL_X, m_iPosY + STATIC_LABEL_Y);
    m_pspStaticStrings[KI_STATIC_TYPE] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, "Keyboard", 
        kColor, 
        m_iPosX + STATIC_TYPE_X, m_iPosY + STATIC_TYPE_Y);

    m_pspStaticStrings[KI_STRING_STATUS] = 0;
    m_pspStaticStrings[KI_STRING_LINE_0] = 0;
    m_pspStaticStrings[KI_STRING_LINE_1] = 0;
    m_pspStaticStrings[KI_STRING_LINE_2] = 0;
    m_pspStaticStrings[KI_STRING_LINE_3] = 0;
    m_pspStaticStrings[KI_STRING_LINE_4] = 0;
    m_pspStaticStrings[KI_STRING_LINE_5] = 0;
    m_pspStaticStrings[KI_STRING_LINE_6] = 0;

    return true;
}
//---------------------------------------------------------------------------
bool KeyboardImmediateInfoSubScreen::CreateDynamicStrings()
{
    m_uiDynamicStringCount = KI_STRING_COUNT;
    m_pspDynamicStrings = new NiString2DPtr[m_uiDynamicStringCount];
    assert(m_pspDynamicStrings);

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    m_pspDynamicStrings[KI_STATIC_LABEL] = 0;
    m_pspDynamicStrings[KI_STATIC_TYPE] = 0;

    m_pspDynamicStrings[KI_STRING_STATUS] = new NiString2D(m_spFont, 
        NiFontString::COLORED | NiFontString::CENTERED, 16, "", kColor, 
        m_iPosX + DYNAMIC_STATUS_X, m_iPosY + DYNAMIC_STATUS_Y);

    m_pspDynamicStrings[KI_STRING_LINE_0] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_0_X, m_iPosY + DYNAMIC_LINE_0_Y);
    m_pspDynamicStrings[KI_STRING_LINE_1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_1_X, m_iPosY + DYNAMIC_LINE_1_Y);
    m_pspDynamicStrings[KI_STRING_LINE_2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_2_X, m_iPosY + DYNAMIC_LINE_2_Y);
    m_pspDynamicStrings[KI_STRING_LINE_3] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_3_X, m_iPosY + DYNAMIC_LINE_3_Y);
    m_pspDynamicStrings[KI_STRING_LINE_4] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_4_X, m_iPosY + DYNAMIC_LINE_4_Y);
    m_pspDynamicStrings[KI_STRING_LINE_5] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_5_X, m_iPosY + DYNAMIC_LINE_5_Y);
    m_pspDynamicStrings[KI_STRING_LINE_6] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, "", kColor, 
        m_iPosX + DYNAMIC_LINE_6_X, m_iPosY + DYNAMIC_LINE_6_Y);

    return true;
}
//---------------------------------------------------------------------------
bool KeyboardImmediateInfoSubScreen::UpdateDynamicStrings(float fTime)
{
    if (!m_spKeyboard)
        return false;

    // Set the status string
    InputDemo::SetDeviceStatusString(m_spKeyboard, 
        m_pspDynamicStrings[KI_STRING_STATUS]);

    // Reset the current string
    strcpy(m_acTemp, "");
    m_iCurrWidth = 0;
    m_uiCurrString = KI_STRING_LINE_0;

    // Clear all strings
    for (unsigned int ui = KI_STRING_LINE_0; ui < KI_STRING_LINE_6; ui++)
        m_pspDynamicStrings[ui]->SetText("");


    // We aren't going to check EVERY possible key. We will just check a few
    // to demonstrate how to poll the keyboard in immediate mode.
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
        AddStringToCurrentDynamicString("ESC ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RETURN))
        AddStringToCurrentDynamicString("ENTER ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_1))
        AddStringToCurrentDynamicString("1 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_2))
        AddStringToCurrentDynamicString("2 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_3))
        AddStringToCurrentDynamicString("3 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_4))
        AddStringToCurrentDynamicString("4 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_5))
        AddStringToCurrentDynamicString("5 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_6))
        AddStringToCurrentDynamicString("6 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_7))
        AddStringToCurrentDynamicString("7 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_8))
        AddStringToCurrentDynamicString("8 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_9))
        AddStringToCurrentDynamicString("9 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_0))
        AddStringToCurrentDynamicString("0 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_MINUS))
        AddStringToCurrentDynamicString("- ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_EQUALS))
        AddStringToCurrentDynamicString("= ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q))
        AddStringToCurrentDynamicString("Q ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_W))
        AddStringToCurrentDynamicString("W ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_E))
        AddStringToCurrentDynamicString("E ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_R))
        AddStringToCurrentDynamicString("R ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_T))
        AddStringToCurrentDynamicString("T ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_Y))
        AddStringToCurrentDynamicString("Y ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_U))
        AddStringToCurrentDynamicString("U ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_I))
        AddStringToCurrentDynamicString("I ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_O))
        AddStringToCurrentDynamicString("O ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_P))
        AddStringToCurrentDynamicString("P ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LBRACKET))
        AddStringToCurrentDynamicString("[ ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RBRACKET))
        AddStringToCurrentDynamicString("] ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_A))
        AddStringToCurrentDynamicString("A ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_S))
        AddStringToCurrentDynamicString("S ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_D))
        AddStringToCurrentDynamicString("D ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F))
        AddStringToCurrentDynamicString("F ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_G))
        AddStringToCurrentDynamicString("G ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_H))
        AddStringToCurrentDynamicString("H ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_J))
        AddStringToCurrentDynamicString("J ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_K))
        AddStringToCurrentDynamicString("K ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_L))
        AddStringToCurrentDynamicString("L ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_SEMICOLON))
        AddStringToCurrentDynamicString("; ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_APOSTROPHE))
        AddStringToCurrentDynamicString("' ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_BACKSLASH))
        AddStringToCurrentDynamicString("\\ ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_Z))
        AddStringToCurrentDynamicString("Z ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_X))
        AddStringToCurrentDynamicString("X ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_C))
        AddStringToCurrentDynamicString("C ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_V))
        AddStringToCurrentDynamicString("V ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_B))
        AddStringToCurrentDynamicString("B ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_N))
        AddStringToCurrentDynamicString("N ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_M))
        AddStringToCurrentDynamicString("M ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_COMMA))
        AddStringToCurrentDynamicString(", ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_PERIOD))
        AddStringToCurrentDynamicString(". ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_SLASH))
        AddStringToCurrentDynamicString("/ ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_MULTIPLY))
        AddStringToCurrentDynamicString("* ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_SPACE))
        AddStringToCurrentDynamicString("  ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F1))
        AddStringToCurrentDynamicString("F1 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F2))
        AddStringToCurrentDynamicString("F2 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F3))
        AddStringToCurrentDynamicString("F3 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F4))
        AddStringToCurrentDynamicString("F4 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F5))
        AddStringToCurrentDynamicString("F5 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F6))
        AddStringToCurrentDynamicString("F6 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F7))
        AddStringToCurrentDynamicString("F7 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F8))
        AddStringToCurrentDynamicString("F8 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F9))
        AddStringToCurrentDynamicString("F9 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F10))
        AddStringToCurrentDynamicString("F10 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD7))
        AddStringToCurrentDynamicString("NP7 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD8))
        AddStringToCurrentDynamicString("NP8 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD9))
        AddStringToCurrentDynamicString("NP9 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_SUBTRACT))
        AddStringToCurrentDynamicString("NP- ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD4))
        AddStringToCurrentDynamicString("NP4 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD5))
        AddStringToCurrentDynamicString("NP5 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD6))
        AddStringToCurrentDynamicString("NP6 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_ADD))
        AddStringToCurrentDynamicString("NP+ ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD1))
        AddStringToCurrentDynamicString("NP1 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD2))
        AddStringToCurrentDynamicString("NP2 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD3))
        AddStringToCurrentDynamicString("NP3 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD0))
        AddStringToCurrentDynamicString("NP0 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_DECIMAL))
        AddStringToCurrentDynamicString("NP. ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F11))
        AddStringToCurrentDynamicString("F11 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_F12))
        AddStringToCurrentDynamicString("F12 ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPADEQUALS))
        AddStringToCurrentDynamicString("NP= ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPADCOMMA))
        AddStringToCurrentDynamicString("NP, ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_DIVIDE))
        AddStringToCurrentDynamicString("NP/ ");

    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LCONTROL))
        AddStringToCurrentDynamicString("LCTRL ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RCONTROL))
        AddStringToCurrentDynamicString("RCTRL ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT))
        AddStringToCurrentDynamicString("LSHIFT ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        AddStringToCurrentDynamicString("RSHIFT ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LMENU))
        AddStringToCurrentDynamicString("LMENU ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RMENU))
        AddStringToCurrentDynamicString("RMENU ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_CAPITAL))
        AddStringToCurrentDynamicString("CAP ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMLOCK))
        AddStringToCurrentDynamicString("NUML ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_SCROLL))
        AddStringToCurrentDynamicString("SCROLL ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_HOME))
        AddStringToCurrentDynamicString("HOME ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_UP))
        AddStringToCurrentDynamicString("UP ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_PRIOR))
        AddStringToCurrentDynamicString("UP ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LEFT))
        AddStringToCurrentDynamicString("LEFT ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RIGHT))
        AddStringToCurrentDynamicString("RIGHT ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_END))
        AddStringToCurrentDynamicString("END ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_DOWN))
        AddStringToCurrentDynamicString("DOWN ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_NEXT))
        AddStringToCurrentDynamicString("PGUP ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_INSERT))
        AddStringToCurrentDynamicString("INS ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_DELETE))
        AddStringToCurrentDynamicString("DEL ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_LWIN))
        AddStringToCurrentDynamicString("LWIN ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_RWIN))
        AddStringToCurrentDynamicString("RWIN ");
    if (m_spKeyboard->KeyIsDown(NiInputKeyboard::KEY_APPS))
        AddStringToCurrentDynamicString("APPS ");

    // Close final string...
    if (m_uiCurrString <= KI_STRING_LINE_6)
        m_pspDynamicStrings[m_uiCurrString]->sprintf("%s", m_acTemp);

    return true;
}
//---------------------------------------------------------------------------
void KeyboardImmediateInfoSubScreen::AddStringToCurrentDynamicString(
    char* pacSrc)
{
    if (!pacSrc || !strcmp(pacSrc, ""))
        return;

    unsigned int uiCharCount = strlen(pacSrc);
    unsigned int uiSrcWidth = m_iCharWidth * uiCharCount;
    if (m_iCurrWidth + uiSrcWidth >= 200)
    {
        if (m_uiCurrString == KI_STRING_LINE_6)
        {
            // We can't add any more - we are out of strings!
            return;
        }

        // Set the current line, and wrap to the next
        m_pspDynamicStrings[m_uiCurrString]->sprintf("%s", m_acTemp);
        strcpy(m_acTemp, "");
        m_uiCurrString++;
        m_iCurrWidth = 0;
    }

    strcat(m_acTemp, pacSrc);
    m_iCurrWidth += uiSrcWidth;
}
//---------------------------------------------------------------------------
