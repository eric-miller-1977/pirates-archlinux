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
#include "NiApplication.h"
#include "NiMenu.h"
#include "NiMenuItemBooleanData.h"
#include "NiScreenText.h"

//---------------------------------------------------------------------------
NiMenuItemBooleanData::NiMenuItemBooleanData(
    NiMenuItemBooleanData::InitStruct kInit)
{
    m_pcText = NULL;

    m_eControlMethod = kInit.m_eControlMethod;

    m_bBooleanData = kInit.m_bBooleanData;
    m_eKeyboardToggle = kInit.m_eKeyboardToggle;
    m_eGamePadToggle = kInit.m_eGamePadToggle;

    // Save the True/False Test
    m_pcTrueText = new char[ strlen(kInit.m_pcTrueText) + 1];
    strcpy(m_pcTrueText, kInit.m_pcTrueText);

    m_pcFalseText = new char[ strlen(kInit.m_pcFalseText) + 1];
    strcpy(m_pcFalseText, kInit.m_pcFalseText);

    Initialize(kInit.m_iIdentifier, kInit.m_bSelectable, 
        kInit.m_iCharacterIndent, kInit.m_pvData, kInit.m_pcText, 
        kInit.m_kColor, kInit.m_pCamera);

}
//---------------------------------------------------------------------------
NiMenuItemBooleanData::~NiMenuItemBooleanData()
{
    delete[] m_pcText;
    delete[] m_pcTrueText;
    delete[] m_pcFalseText;
}
//---------------------------------------------------------------------------
const char* NiMenuItemBooleanData::GetText()
{
    return m_pcText;
}
//---------------------------------------------------------------------------
void NiMenuItemBooleanData::SetText(const char* pcText)
{
    // Save the Text Internally 
    delete[] m_pcText;

    m_pcText = new char[strlen(pcText) + 1];

    strcpy(m_pcText, pcText);

    // Rebuild the Screen Text
    char* pcTemp = NULL;
    char pcSeparator[10] = " : ";

    // Create the True / False String
    if (m_bBooleanData)
    {
        pcTemp = new char[strlen(m_pcText) + strlen(m_pcTrueText) + 
            strlen(pcSeparator) + 1];
        sprintf(pcTemp, "%s%s%s", m_pcText, pcSeparator, m_pcTrueText);
    }
    else
    {
        pcTemp = new char[strlen(m_pcText) + strlen(m_pcFalseText) + 
            strlen(pcSeparator) + 1];
        sprintf(pcTemp, "%s%s%s", m_pcText, pcSeparator, m_pcFalseText);
    }

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
}
//---------------------------------------------------------------------------
bool NiMenuItemBooleanData::GetBooleanData()
{
    return m_bBooleanData;
}
//---------------------------------------------------------------------------
void NiMenuItemBooleanData::SetBooleanData(bool bNewData)
{
    // Check for no changes
    if (bNewData == m_bBooleanData)
        return;

    m_bBooleanData = bNewData;

    // Rebuild the Screen Text
    char* pcTemp = NULL;
    char pcSeparator[10] = " : ";

    // Create the True / False String
    if (m_bBooleanData)
    {
        pcTemp = new char[strlen(m_pcText) + strlen(m_pcTrueText) + 
            strlen(pcSeparator) + 1];
        sprintf(pcTemp, "%s%s%s", m_pcText, pcSeparator, m_pcTrueText);
    }
    else
    {
        pcTemp = new char[strlen(m_pcText) + strlen(m_pcFalseText) + 
            strlen(pcSeparator) + 1];
        sprintf(pcTemp, "%s%s%s", m_pcText, pcSeparator, m_pcFalseText);
    }

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
    
}
//---------------------------------------------------------------------------
int NiMenuItemBooleanData::Update(float fAccumTime)
{

    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // Check for the keyboard exists
    if (pkKeyboard)
    {
        // Check if the button is down
        if (pkKeyboard->KeyWasPressed(m_eKeyboardToggle))
        {
            SetBooleanData(!GetBooleanData());
            return NiMenu::RETURN_ITEM_SELECTED;
        }
    }

    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        // Check if the button is down
        if (pkGamePad->ButtonWasPressed(m_eGamePadToggle))
        {
            SetBooleanData(!GetBooleanData());
            return NiMenu::RETURN_ITEM_SELECTED;
        }
    }

    return NiMenu::RETURN_NONE;
}
//---------------------------------------------------------------------------
