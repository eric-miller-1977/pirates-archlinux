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

#include "GlobalLightColorAttributeController.h"

NiImplementRTTI(GlobalLightColorAttributeController,NiTimeController);
//---------------------------------------------------------------------------
bool GlobalLightColorAttributeController::TargetIsRequiredType () const
{
    return NiIsKindOf(NiLight,m_pTarget);
}
//---------------------------------------------------------------------------
GlobalLightColorAttributeController::GlobalLightColorAttributeController(
    const char* pcAttributeString)
{
    unsigned int uiLength = strlen(pcAttributeString);
    m_pcAttributeString = new char[uiLength + 1];
    strcpy(m_pcAttributeString, pcAttributeString);
}
//---------------------------------------------------------------------------
GlobalLightColorAttributeController::~GlobalLightColorAttributeController()
{
    delete m_pcAttributeString;
}
//---------------------------------------------------------------------------
void GlobalLightColorAttributeController::Update(float fTime)
{
    assert(m_pTarget);
    NiColor kColor = ((NiLight*)m_pTarget)->GetDiffuseColor();
    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        m_pcAttributeString, sizeof(NiColor), &kColor);
}
