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

// NiGeometryDataPropertyWindowCreator.h

#ifndef NIGEOMETRYDATAPROPERTYWINDOWCREATOR_H
#define NIGEOMETRYDATAPROPERTYWINDOWCREATOR_H

#include "NiObjectPropertyWindowCreator.h"

class CNiGeometryDataPropertyWindowCreator :
    public CNiObjectPropertyWindowCreator
{
public:
    virtual NiRTTI* GetTargetRTTI();
    virtual void AddPages(NiObject* pkObj, CNifPropertyWindow* pkWindow);

protected:
    int AddGeometryDataAttributesDialog( NiObject* pkObj, 
        CNifPropertyWindow* pkWindow, bool bExpanded = false,
        int iIndex = -1);

};

#endif  // #ifndef NIGEOMETRYDATAPROPERTYWINDOWCREATOR_H
