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

// NiPARTICLESSYSTEMPropertyWindowCreator.h

#ifndef NIPARTICLESSYSTEMPROPERTYWINDOWCREATOR_H
#define NIPARTICLESSYSTEMPROPERTYWINDOWCREATOR_H

#include "NiGeometryPropertyWindowCreator.h"

class CNiParticleSystemPropertyWindowCreator :
    public CNiGeometryPropertyWindowCreator
{
    public:
        virtual NiRTTI* GetTargetRTTI();
        virtual void AddPages(NiObject* pkObj, CNifPropertyWindow* pkWindow);

    protected:
        virtual int AddParticleSystemDialog(NiObject* pkObj,
            CNifPropertyWindow* pkWindow, bool bExpanded = false,
            int iIndex = -1);
};

#endif  // #ifndef NIPARTICLESSYSTEMPROPERTYWINDOWCREATOR_H
