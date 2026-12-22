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
#include "ActionCallbackObject.h"
#include "ActionMapModeInfoSubScreen.h"

//---------------------------------------------------------------------------
NiInputErr ActionCallbackObject::AddToActionMap(NiActionMap* pkActionMap)
{
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
bool ActionCallbackObject::ExecuteAction(NiActionData* pkActionData)
{
    // The base implementation does nothing. It returns true to indicate
    // success - at doing nothing.
    return true;
}
//---------------------------------------------------------------------------
bool ActionCallbackObject::AddStringToSubScreen(const char* pacString, 
    NiActionData* pkActionData)
{
    if (!pkActionData)
        return false;

    // Determine which port generated the action
    unsigned int uiPort = NiInputSystem::DeviceIDPort(
        pkActionData->GetDeviceID());

    ActionMapModeInfoSubScreen* pkSubScreen = (ActionMapModeInfoSubScreen*)(
        m_spInfoScreen->GetSubScreen(uiPort));
    if (!pkSubScreen)
        return false;

    pkSubScreen->AddString(pacString);
    return true;
}
//---------------------------------------------------------------------------
