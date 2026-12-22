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
#include "NiMenuItemIntData.h"
#include "NiApplication.h"
#include "NiScreenText.h"


//---------------------------------------------------------------------------
NiMenuItemIntData::NiMenuItemIntData(
    NiMenuItemIntData::InitStruct kInit)
{
    m_pcText = NULL;

    m_iIntData = kInit.m_iIntData;
    m_iMultiplier = kInit.m_iMultiplier;
    m_iMinValue = kInit.m_iMinValue;
    m_iMaxValue = kInit.m_iMaxValue;
    m_iIncrementValue = kInit.m_iIncrementValue;

    m_eKeyboardIncrement = kInit.m_eKeyboardIncrement;
    m_eKeyboardDecrement = kInit.m_eKeyboardDecrement;
    m_eKeyboardMultiplier = kInit.m_eKeyboardMultiplier;

    m_eGamePadIncrement = kInit.m_eGamePadIncrement;
    m_eGamePadDecrement = kInit.m_eGamePadDecrement;
    m_eGamePadMultiplier = kInit.m_eGamePadMultiplier;

    Initialize(kInit.m_iIdentifier, kInit.m_bSelectable, 
        kInit.m_iCharacterIndent, kInit.m_pvData, kInit.m_pcText, 
        kInit.m_kColor, kInit.m_pCamera);

}
//---------------------------------------------------------------------------
NiMenuItemIntData::~NiMenuItemIntData()
{
    delete[] m_pcText;
}
//---------------------------------------------------------------------------
const char* NiMenuItemIntData::GetText()
{
    return m_pcText;
}
//---------------------------------------------------------------------------
void NiMenuItemIntData::SetText(const char* pcText)
{
    // Save the Text Internally 
    delete[] m_pcText;

    m_pcText = new char[strlen(pcText) + 1];

    strcpy(m_pcText, pcText);

    // Rebuild the Screen Text
    char* pcTemp = new char[strlen(m_pcText) + 64];
    sprintf(pcTemp, "%s : %d", m_pcText, m_iIntData);

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
}
//---------------------------------------------------------------------------
int NiMenuItemIntData::GetIntData()
{
    return m_iIntData;
}
//---------------------------------------------------------------------------
void NiMenuItemIntData::SetIntData(int iNewData)
{
    // Check for no changes
    if (iNewData == m_iIntData)
        return;

    m_iIntData = iNewData;

    // Rebuild the Screen Text
    char* pcTemp = new char[strlen(m_pcText) + 64];
    sprintf(pcTemp, "%s : %d", m_pcText, m_iIntData);

    m_pkScreenText->SetString(pcTemp);

    delete[] pcTemp;
    
}
//---------------------------------------------------------------------------
int NiMenuItemIntData::Update(float fAccumTime)
{
    int iMultiplier = 1;

    
    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // Check for the keyboard exists
    if (pkKeyboard)
    {
        // Set the Multiplier if the Multiplier button is down
        if (pkKeyboard->KeyIsDown(m_eKeyboardMultiplier))
        {
            iMultiplier = m_iMultiplier;
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkKeyboard->KeyWasPressed(m_eKeyboardIncrement))
        {
            if ((m_iIntData + (m_iIncrementValue * iMultiplier)) <= 
                m_iMaxValue)
            {
                SetIntData(m_iIntData + (m_iIncrementValue * iMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkKeyboard->KeyWasPressed(m_eKeyboardDecrement))
        {
            if ((m_iIntData - (m_iIncrementValue * iMultiplier)) >= 
                m_iMinValue)
            {
                SetIntData(m_iIntData - (m_iIncrementValue * iMultiplier));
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
            iMultiplier = m_iMultiplier;
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkGamePad->ButtonWasPressed(m_eGamePadIncrement))
        {
            if ((m_iIntData + (m_iIncrementValue * iMultiplier)) <= 
                m_iMaxValue)
            {
                SetIntData(m_iIntData + (m_iIncrementValue * iMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
        
        // Check if the button is down and we won't exceed our bounds
        if (pkGamePad->ButtonWasPressed(m_eGamePadDecrement))
        {
            if ((m_iIntData - (m_iIncrementValue * iMultiplier)) >= 
                m_iMinValue)
            {
                SetIntData(m_iIntData - (m_iIncrementValue * iMultiplier));
                return NiMenu::RETURN_ITEM_SELECTED;
            }
        }
    }
    return NiMenu::RETURN_NONE;
}
//---------------------------------------------------------------------------
