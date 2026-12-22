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

// NiInterpControllerPropertyWindowCreator.h

#ifndef NIINTERPCONTROLLERPROPERTYWINDOWCREATOR_H
#define NIINTERPCONTROLLERPROPERTYWINDOWCREATOR_H

#include "NiTimeControllerPropertyWindowCreator.h"

class CNiInterpControllerPropertyWindowCreator :
    public CNiTimeControllerPropertyWindowCreator
{
    public:
        virtual NiRTTI* GetTargetRTTI();
        virtual void AddPages(NiObject* pkObj, CNifPropertyWindow* pkWindow);
    protected:
        virtual int AddInterpControllerDialog(NiObject* pkObj,
            CNifPropertyWindow* pkWindow, bool bExpanded = false,
            int iIndex = -1);
};

#endif  // #ifndef NIINTERPCONTROLLERPROPERTYWINDOWCREATOR_H
