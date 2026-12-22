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
#include "LUPEnterRightPressCallbackObject.h"

//---------------------------------------------------------------------------
NiInputErr LUPEnterRightPressCallbackObject::AddToActionMap(
    NiActionMap* pkActionMap)
{
    assert(pkActionMap);

    NiInputErr eErr = NIIERR_OK;

    // GamePad
    if (!pkActionMap->AddAction(
        "LUPEnterRight_GP",                     // Name
        (unsigned int)this,                     // AppData
        NiAction::GP_BUTTON_LUP,                // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    // Keyboard
    if (!pkActionMap->AddAction(
        "LUPEnterRight_KB",                     // Name
        (unsigned int)this,                     // AppData
        KEY_MAP(NiInputKeyboard::KEY_RETURN),   // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    // Mouse
    if (!pkActionMap->AddAction(
        "LUPEnterRight_M",                      // Name
        (unsigned int)this,                     // AppData
        NiAction::MOUSE_BUTTON_RIGHT,           // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    return eErr;
}
//---------------------------------------------------------------------------
bool LUPEnterRightPressCallbackObject::ExecuteAction(
    NiActionData* pkActionData)
{
    // Check the boolean return value - we only want to add the string
    // if a press has occured, not a release.
    if (pkActionData->GetDataValue())
        return AddStringToSubScreen(m_acString, pkActionData);
    return true;
}
//---------------------------------------------------------------------------
void LUPEnterRightPressCallbackObject::SetString(char* pszFmt, ...)
{
    va_list args;
    va_start(args, pszFmt);
    vsprintf(m_acString, pszFmt, args);
    va_end(args);
}
//---------------------------------------------------------------------------
