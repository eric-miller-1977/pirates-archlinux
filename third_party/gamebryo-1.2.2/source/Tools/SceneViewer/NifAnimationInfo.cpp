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

// NifAnimationInfo.cpp

#include "stdafx.h"
#include "NifAnimationInfo.h"

//---------------------------------------------------------------------------
CNifAnimationInfo::CNifAnimationInfo()
{
    m_fMinTime = UNINITIALIZED_FLOAT;
    m_fMaxTime = 0.0f;
    m_uiKeyframeCount = 0;
    m_uiControllerCount = 0;
}
//---------------------------------------------------------------------------
CNifAnimationInfo::~CNifAnimationInfo()
{

}
//---------------------------------------------------------------------------
void CNifAnimationInfo::CollectData(NiNode* pkRoot)
{
    m_fMinTime = UNINITIALIZED_FLOAT;
    m_fMaxTime = 0.0f;
    m_uiKeyframeCount = 0;
    FindAndAdd(pkRoot);
    char acString[256];
    NiOutputDebugString("CNifAnimationInfo::CollectData returns:\n");
    sprintf(acString, "\tNumber of Controllers: %d\n", m_uiControllerCount);
    NiOutputDebugString(acString);
    sprintf(acString, "\tNumber of Keyframes: %d\n", m_uiKeyframeCount);
    NiOutputDebugString(acString);
    sprintf(acString, "\tMin Time: %f\n", m_fMinTime);
    NiOutputDebugString(acString);
    sprintf(acString, "\tMax Time: %f\n", m_fMaxTime);
    NiOutputDebugString(acString);
}
//---------------------------------------------------------------------------
unsigned int CNifAnimationInfo::GetNumberOfControllers()
{
    return m_uiControllerCount;
}
//---------------------------------------------------------------------------
unsigned int CNifAnimationInfo::GetNumberOfKeyframes()
{
    return m_uiKeyframeCount;
}
//---------------------------------------------------------------------------
float CNifAnimationInfo::GetMinTime()
{
    if(m_fMinTime == UNINITIALIZED_FLOAT)
        return 0.0f;
    return m_fMinTime;
}
//---------------------------------------------------------------------------
float CNifAnimationInfo::GetMaxTime()
{
    return m_fMaxTime;
}
//---------------------------------------------------------------------------
void CNifAnimationInfo::Add(NiTimeController* pkController)
{
    if(pkController == NULL)
        return;

    AddInfo(pkController);

    if(pkController->GetBeginKeyTime() < m_fMinTime)
        m_fMinTime = pkController->GetBeginKeyTime();
    if(pkController->GetEndKeyTime() > m_fMaxTime)
        m_fMaxTime = pkController->GetEndKeyTime();

    m_uiControllerCount++;

    if(NiIsKindOf(NiInterpController, pkController))
        AddInterpInfo((NiInterpController*) pkController);
    else if(NiIsKindOf(NiUVController, pkController))
        AddUVInfo((NiUVController*) pkController);
    
}
//---------------------------------------------------------------------------
void CNifAnimationInfo::FindAndAdd(NiObjectNET* pkRoot)
{
   if(pkRoot == NULL)
        return;

   
   NiTimeController* pkController = pkRoot->GetControllers();

   // Gather all time controllers from this object
   while(pkController != NULL)
   {
       Add(pkController);
       pkController = pkController->GetNext();
   }

   if(NiIsKindOf(NiAVObject, pkRoot))
   {
       // NiProperties can have time controllers, so search them too
       NiAVObject* pkObj = (NiAVObject*) pkRoot;
       NiPropertyList* pkPropList = &(pkObj->GetPropertyList());
       NiTListIterator kIter = pkPropList->GetHeadPos();
       while(pkPropList != NULL && !pkPropList->IsEmpty()&& kIter)
       {
           NiProperty* pkProperty = pkPropList->GetNext(kIter);
           if(pkProperty)
               FindAndAdd(pkProperty);
       }
   }
   if(NiIsKindOf(NiNode, pkRoot))
   {
        NiNode* pkNode = (NiNode*) pkRoot;
        // Search all of the children
        for(unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkObj = pkNode->GetAt(ui);
            FindAndAdd(pkObj);
        }
        // NiDynamicEffects can have time controllers, so search them too
        const NiDynamicEffectList* pkEffectList= &(pkNode->GetEffectList());

        NiTListIterator kIter = pkEffectList->GetHeadPos();
        while(pkEffectList != NULL && !pkEffectList->IsEmpty() && kIter)
        {
           NiDynamicEffect* pkEffect = pkEffectList->GetNext(kIter);
           if(pkEffect)
               FindAndAdd(pkEffect);
        }
        
   }
}
//---------------------------------------------------------------------------
void CNifAnimationInfo::AddInfo(NiTimeController* pkController)
{
}
//---------------------------------------------------------------------------
void CNifAnimationInfo::AddInterpInfo(NiInterpController* pkController)
{
    for (unsigned int us = 0; us <  pkController->
        GetInterpolatorCount(); us++)
    {
        NiInterpolator* pkInterp = pkController->GetInterpolator(us);
        if (NiIsKindOf(NiKeyBasedInterpolator, pkInterp))
        {
            NiKeyBasedInterpolator* pkKeyInterp =
                (NiKeyBasedInterpolator*) pkInterp;
            for (unsigned short usc = 0; usc < pkKeyInterp->
                GetKeyChannelCount(); usc++)
            {
                m_uiKeyframeCount += pkKeyInterp->GetKeyCount(usc);
            }
        }
    }
}
//---------------------------------------------------------------------------
void CNifAnimationInfo::AddUVInfo(NiUVController* pkController)
{
    m_uiKeyframeCount += pkController->GetNumUOffsetKeys () +
                        pkController->GetNumVOffsetKeys () + 
                        pkController->GetNumUTilingKeys () +
                        pkController->GetNumVTilingKeys ();
    
}
//---------------------------------------------------------------------------
