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

// NifPropertyWindowFactory.h

#ifndef NIFPROPERTYWINDOWFACTORY_H
#define NIFPROPERTYWINDOWFACTORY_H

#include "NiObjectPropertyWindowCreator.h"

class CNifPropertyWindow;

class CNifPropertyWindowFactory
{
    public:
        static CNifPropertyWindow* CreatePropertyWindow(NiObject* pkObj,
            int iStartX, int iStartY, int iWidth, int iHeight);

        static void RegisterNiObjectPropertyCreator(
            CNiObjectPropertyWindowCreator* pkCreator);

        static void RemoveAllCreators();

    protected:
        static NiTMap<NiRTTI*, CNiObjectPropertyWindowCreatorPtr> ms_kCreatorMap; 
    
};

#endif  // #ifndef NIFPROPERTYWINDOWFACTORY_H
