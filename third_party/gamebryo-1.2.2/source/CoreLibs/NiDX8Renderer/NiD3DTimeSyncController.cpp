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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiD3DTimeSyncController.h"
#include <NiObjectNET.h>
#include "NiD3DShaderConstantMap.h"

NiImplementRTTI(NiD3DTimeSyncController,NiD3DController);

//---------------------------------------------------------------------------
NiD3DTimeSyncController::~NiD3DTimeSyncController()
{
    m_spExtraData = NULL;
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::Update (float fTime)
{
    if (!m_pTarget)
        return;

    if (!m_pTarget || !m_spExtraData || DontDoUpdate(fTime))
    {
        return;
    }

    m_spExtraData->SetValue(fTime);
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::GuaranteeKeysAtStartAndEnd(
    float fStartTime, float fEndTime)
{
    // There are no keys, so don't do anything.
}
//---------------------------------------------------------------------------
bool NiD3DTimeSyncController::IsStreamable() const
{
    return false;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiD3DTimeSyncController::CreateClone(
    NiCloningProcess& kCloning)
{
    NiD3DTimeSyncController* pkCtrl =
        new NiD3DTimeSyncController;
    CopyMembers(pkCtrl, kCloning);

    return pkCtrl;
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::CopyMembers(
    NiD3DTimeSyncController* pkDest,
    NiCloningProcess& kCloning)
{
    NiD3DController::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiD3DTimeSyncController::CreateObject()
{
    // This should never get called, since these objects are not streamable
    assert (false);
    return NULL;
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::LoadBinary(NiStream& kStream)
{
    // This should never get called, since these objects are not streamable
    assert (false);
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::LinkObject(NiStream& kStream)
{
    // This should never get called, since these objects are not streamable
    assert (false);
}
//---------------------------------------------------------------------------
bool NiD3DTimeSyncController::RegisterStreamables(
    NiStream& kStream)
{
    // Do *NOT* call NiD3DController::RegisterStreamables, since we
    // explicitly do not want to stream this object. Instead, continue 
    // on to the next NiTimeController on the list.

    if (m_spNext)
        m_spNext->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::SaveBinary(NiStream& kStream)
{
    // This should never get called, since these objects are not streamable
    assert (false);
}
//---------------------------------------------------------------------------
bool NiD3DTimeSyncController::IsEqual(NiObject* pObject)
{
    if (!NiD3DController::IsEqual(pObject))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::GetViewerStrings(
    NiTArray<char*>* pStrings)
{
    pStrings->Add(NiGetViewerString(
        NiD3DTimeSyncController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
void NiD3DTimeSyncController::SetTarget(NiObjectNET* pkTarget)
{
    NiD3DController::SetTarget(pkTarget);

    if (pkTarget != NULL)
    {
        NiExtraData* pkPrevED = pkTarget->GetExtraData(
            NiD3DShaderConstantMap::GetTimeExtraDataName());
        if (pkPrevED != NULL && NiIsKindOf(NiFloatExtraData, pkPrevED))
        {
            m_spExtraData = (NiFloatExtraData*) pkPrevED;
        }
        else
        {
            m_spExtraData = new NiFloatExtraData(0.0f);
            m_spExtraData->SetName(
                NiD3DShaderConstantMap::GetTimeExtraDataName());
            pkTarget->AddExtraData(m_spExtraData);
        }
    }
    
}
//---------------------------------------------------------------------------
bool NiD3DTimeSyncController::TargetIsRequiredType() const
{
    if (!NiIsKindOf(NiGeometry, m_pTarget))
    {
        return false;
    }
    
    return true;
}
//---------------------------------------------------------------------------
