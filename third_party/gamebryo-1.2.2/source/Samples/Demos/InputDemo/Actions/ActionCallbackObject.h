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

#ifndef ACTIONCALLBACKOBJECT_H
#define ACTIONCALLBACKOBJECT_H

#include <NiMain.h>
#include <NiInput.h>
#include "CallbackActionMapInfoScreen.h"

//
class ActionCallbackObject : public NiRefObject
{
public:
    ActionCallbackObject(CallbackActionMapInfoScreen* pkInfoScreen);
    virtual ~ActionCallbackObject();

    // This function will be used by the InputDemo to easily add the
    // callback object to the given action map.
    virtual NiInputErr AddToActionMap(NiActionMap* pkActionMap);

    // This function will be called by the processing of the input system
    // in the InputDemo::ProcessInput function while the 
    // CallbackActionMapScreen is being displayed.
    virtual bool ExecuteAction(NiActionData* pkActionData);

protected:
    bool AddStringToSubScreen(const char* pacString, 
        NiActionData* pkActionData);

    CallbackActionMapInfoScreenPtr m_spInfoScreen;
};

NiSmartPointer(ActionCallbackObject);

#include "ActionCallbackObject.inl"

#endif  //#ifndef ACTIONCALLBACKOBJECT_H
