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
#include "StartEscLeftPressCallbackObject.h"

//---------------------------------------------------------------------------
NiInputErr StartEscLeftPressCallbackObject::AddToActionMap(
    NiActionMap* pkActionMap)
{
    assert(pkActionMap);

    NiInputErr eErr = NIIERR_OK;

    // GamePad
    if (!pkActionMap->AddAction(
        "StartEscLeft_GP",                      // Name
        (unsigned int)this,                     // AppData
        NiAction::GP_BUTTON_START,              // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    // Keyboard
    if (!pkActionMap->AddAction(
        "StartEscLeft_KB",                      // Name
        (unsigned int)this,                     // AppData
        KEY_MAP(NiInputKeyboard::KEY_ESCAPE),   // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    // Mouse
    if (!pkActionMap->AddAction(
        "StartEscLeft_M",                       // Name
        (unsigned int)this,                     // AppData
        NiAction::MOUSE_BUTTON_LEFT,            // Semantic
        NiAction::RETURN_BOOLEAN                // Flags
        ))
    {
        eErr = NIIERR_MAPPINGFAILED;
    }

    return eErr;
}
//---------------------------------------------------------------------------
bool StartEscLeftPressCallbackObject::ExecuteAction(
    NiActionData* pkActionData)
{
    // Check the boolean return value - we only want to add the string
    // if a press has occured, not a release.
    if (pkActionData->GetDataValue())
    {
        return AddStringToSubScreen("START/ESC/LEFT button pressed!", 
           pkActionData);
    }
    return true;
}
//---------------------------------------------------------------------------
