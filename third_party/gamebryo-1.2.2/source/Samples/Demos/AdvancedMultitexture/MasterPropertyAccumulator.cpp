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

#include <NiCamera.h>
#include <NiGeometry.h>
#include <NiRenderer.h>

#include "MasterPropertyAccumulator.h"

NiImplementRTTI(MasterPropertyAccumulator, NiAccumulator);
//---------------------------------------------------------------------------
MasterPropertyAccumulator::~MasterPropertyAccumulator ()
{
    while(!m_propertyList.IsEmpty())
        m_propertyList.RemoveHead();
}
//---------------------------------------------------------------------------
bool MasterPropertyAccumulator::RegisterObject (NiGeometry* pObject)
{
    m_kObjects.AddTail(pObject);

    return true;
}
//---------------------------------------------------------------------------
void MasterPropertyAccumulator::FinishAccumulating ()
{
    // error case - should change this
    NiRenderer* pkRend = m_pkCamera->GetRenderer();
    
    assert(pkRend);

    while(!m_kObjects.IsEmpty())
    {
        NiGeometry* pkGeom = m_kObjects.RemoveHead();

        // push the new properties
        pkGeom->GetPropertyState()->SwapProperties(m_propertyList);

        NiDynamicEffectStatePtr spEffects = pkGeom->GetEffectState();
        pkGeom->SetEffectState(NULL);

        // render - because sorting is now disabled, it will simply draw the
        // object to the backbuffer
        pkGeom->RenderImmediate(pkRend);

        pkGeom->SetEffectState(spEffects);

        // pop the properties
        pkGeom->GetPropertyState()->SwapProperties(m_propertyList);
    }

    NiAccumulator::FinishAccumulating();
}
//---------------------------------------------------------------------------
// Cloning support
//---------------------------------------------------------------------------
NiObject* MasterPropertyAccumulator::CreateClone (
        NiCloningProcess& kCloning)
{
    MasterPropertyAccumulator* pDest = new MasterPropertyAccumulator;
    assert(pDest);
    CopyMembers(pDest, kCloning);

    return pDest;
}
//---------------------------------------------------------------------------
void MasterPropertyAccumulator::CopyMembers (
    MasterPropertyAccumulator* pDest, NiCloningProcess& kCloning)
{
    NiAccumulator::CopyMembers(pDest, kCloning);

    // NiMasterPropertyAccumulator has no members that should be cloned...
}
//---------------------------------------------------------------------------
