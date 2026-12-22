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

// NifPropertyWindowFactory.cpp

#include "stdafx.h"
#include "NifPropertyWindowFactory.h"
#include "NifPropertyWindow.h"
#include "NiObjectPropertyWindowCreator.h"

NiTMap<NiRTTI*, CNiObjectPropertyWindowCreatorPtr> 
    CNifPropertyWindowFactory::ms_kCreatorMap(151);

//---------------------------------------------------------------------------
CNifPropertyWindow* CNifPropertyWindowFactory::CreatePropertyWindow(
    NiObject* pkObj, int iStartX, int iStartY, int iWidth, int iHeight)
{
    assert(pkObj != NULL);
    if(pkObj == NULL)
        return NULL;
    
    CNifPropertyWindow* pkWindow = NULL;
    CNiObjectPropertyWindowCreatorPtr spCreator = NULL;
    bool bFoundItem = false;
    NiRTTI* pkRTTI = (NiRTTI*)pkObj->GetRTTI();

    while(!bFoundItem && pkRTTI != NULL)
    {
        bFoundItem = ms_kCreatorMap.GetAt(pkRTTI, spCreator);
        if(bFoundItem && spCreator != NULL)
        {
            pkWindow = spCreator->CreatePropertyWindow(pkObj,
                iStartX, iStartY, iWidth, iHeight);
            assert(pkWindow != NULL);
        }
        else
        {
            pkRTTI = (NiRTTI*) pkRTTI->GetBaseRTTI();
        }
    }
    
    return pkWindow;
}
//---------------------------------------------------------------------------
void CNifPropertyWindowFactory::RegisterNiObjectPropertyCreator(
    CNiObjectPropertyWindowCreator* pkCreator)
{
    if(pkCreator == NULL)
        return;

    ms_kCreatorMap.SetAt(pkCreator->GetTargetRTTI(), pkCreator);
}
//---------------------------------------------------------------------------
void CNifPropertyWindowFactory::RemoveAllCreators()
{
    ms_kCreatorMap.RemoveAll();
}
//---------------------------------------------------------------------------
