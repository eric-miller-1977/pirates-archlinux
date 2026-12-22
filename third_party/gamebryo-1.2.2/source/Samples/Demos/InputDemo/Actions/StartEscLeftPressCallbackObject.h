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

#ifndef STARTESCLEFTPRESSCALLBACKOBJECT_H
#define STARTESCLEFTPRESSCALLBACKOBJECT_H

#include "ActionCallbackObject.h"

//
class StartEscLeftPressCallbackObject : public ActionCallbackObject
{
public:
    StartEscLeftPressCallbackObject(
        CallbackActionMapInfoScreen* pkInfoScreen);
    virtual ~StartEscLeftPressCallbackObject();

    virtual NiInputErr AddToActionMap(NiActionMap* pkActionMap);
    virtual bool ExecuteAction(NiActionData* pkActionData);
};

NiSmartPointer(StartEscLeftPressCallbackObject);

#include "StartEscLeftPressCallbackObject.inl"

#endif  //#ifndef STARTESCLEFTPRESSCALLBACKOBJECT_H
