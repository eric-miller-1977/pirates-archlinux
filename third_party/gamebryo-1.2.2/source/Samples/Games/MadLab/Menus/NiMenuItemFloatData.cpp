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
#include "NiMenu.h"
#include "NiMenuItemFloatData.h"
#include "NiApplication.h"
#include "NiScreenText.h"


//---------------------------------------------------------------------------
NiMenuItemFloatData::NiMenuItemFloatData(
    NiMenuItemFloatData::InitStruct kInit)
{
    m_pcText = NULL;

    m_fFloatData = kInit.m_fFloatData;
    m_fMultiplier = kInit.m_fMultiplier;
    m_fMinValue = kInit.m_fMinValue;
    m_fMaxValue = kInit.m_fMaxValue;
    m_fIncrementValue = kInit.m_fIncrementValue;

    m_eKeyboardIncrement = kInit.m_eKeyboardIncrement;
    m_eKeyboardDecrement = kInit.m_eKeyboardDecrement;
    m_eKeyboardMultiplier = kInit.m_eKeyboardMultiplier;
    m_uiPrecision = kInit.m_uiPrecision;

    m_eGamePadIncrement = kInit.m_eGamePadIncrement;
    m_eGamePadDecrement = kInit.m_eGamePadDecrement;
    m_eGamePadMultiplier = kInit.m_eGamePadMultiplier;

    Initialize(kInit.m_iIdentifier, kInit.m_bSelectable, 
        kInit.m_iCharacterIndent, kInit.m_pvData, kInit.m_pcText, 
        kInit.m_kColor, kInit.m_pCamera);

}
//---------------------------------------------------------------------------
NiMenuItemFloatData::~NiMenuItemFloatData()
{
    delete[] m_pcText;
}
//---------------------------------------------------------------------------
const char* NiMenuItemFloatData::GetText()
{
    return m_pcText;
}
//---------------------------------------------------------------------------
void NiMenuItemFloatData::SetText(const char* pcText)
{
    // Save the Text Internally 
    delete[] m_pcText;

    m_pcText = new char[strlen(pcText) + 1];

    strcpy(m_pcText, pcText);

    // Rebuild the Screen Text
    char acString[256];
    char* pcTemp = new char[strlen(m_pcText) + 64];
    sprintf(acString, "%s%df", "%s : %.", m_uiPrecision);
    sprintf(pcTemp, acString, m_pcText, m_fFloatData);

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
}
//---------------------------------------------------------------------------
float NiMenuItemFloatData::GetFloatData()
{
    return m_fFloatData;
}
//---------------------------------------------------------------------------
void NiMenuItemFloatData::SetFloatData(float fNewData)
{
    // Check for no changes
    if (fNewData == m_fFloatData)
        return;

    m_fFloatData = fNewData;

    // Rebuild the Screen Text
    char* pcTemp = new char[strlen(m_pcText) + 64];
    char acString[256];
    sprintf(acString, "%s%df", "%s : %.", m_uiPrecision);
    sprintf(pcTemp, acString, m_pcText, m_fFloatData);

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
    
}
//---------------------------------------------------------------------------
int NiMenuItemFloatData::Update(float fAccumTime)
{
    float fMultiplier = 1.0f;


    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // Check for the keyboard exists
    if (pkKeyboard)
    {
        // Set the Multiplier if the Multiplier button is down
        if (pkKeyboard->KeyIsDown(m_eKeyboardMultiplier))
        {
            fMultiplier = m_fMultiplier;
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkKeyboard->KeyWasPressed(m_eKeyboardIncrement))
        {
            if ((m_fFloatData + (m_fIncrementValue * fMultiplier)) <= 
                m_fMaxValue)
            {
                SetFloatData(m_fFloatData + (m_fIncrementValue * fMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkKeyboard->KeyWasPressed(m_eKeyboardDecrement))
        {
            if ((m_fFloatData - (m_fIncrementValue * fMultiplier)) >= 
                m_fMinValue)
            {
                SetFloatData(m_fFloatData - (m_fIncrementValue * fMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
    }
    
    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        // Set the Multiplier if the Multiplier button is down
        if (pkGamePad->ButtonIsDown(m_eGamePadMultiplier))
        {
            fMultiplier = m_fMultiplier;
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkGamePad->ButtonWasPressed(m_eGamePadIncrement))
        {
            if ((m_fFloatData + (m_fIncrementValue * fMultiplier)) <= 
                m_fMaxValue)
            {
                SetFloatData(m_fFloatData + (m_fIncrementValue * fMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkGamePad->ButtonWasPressed(m_eGamePadDecrement))
        {
            if ((m_fFloatData - (m_fIncrementValue * fMultiplier)) >= 
                m_fMinValue)
            {
                SetFloatData(m_fFloatData - (m_fIncrementValue * fMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
    }

    return NiMenu::RETURN_NONE;
}
