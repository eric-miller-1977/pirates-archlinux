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

#include <NiApplication.h>
#include <NiAVObject.h>
#include <NiD3DShaderFactory.h>

#include "GlobalPositionAttributeController.h"

NiImplementRTTI(GlobalPositionAttributeController,NiTimeController);
//---------------------------------------------------------------------------
bool GlobalPositionAttributeController::TargetIsRequiredType () const
{
    return NiIsKindOf(NiAVObject,m_pTarget);
}
//---------------------------------------------------------------------------
GlobalPositionAttributeController::GlobalPositionAttributeController(
    const char* pcAttributeString)
{
    unsigned int uiLength = strlen(pcAttributeString);
    m_pcAttributeString = new char[uiLength + 1];
    strcpy(m_pcAttributeString, pcAttributeString);
}
//---------------------------------------------------------------------------
GlobalPositionAttributeController::~GlobalPositionAttributeController()
{
    delete m_pcAttributeString;
}
//---------------------------------------------------------------------------
void GlobalPositionAttributeController::Update(float fTime)
{
    assert(m_pTarget);
    NiPoint3 kPoint = ((NiAVObject*)m_pTarget)->GetWorldTranslate();
    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        m_pcAttributeString, sizeof(NiPoint3), &kPoint);
}
