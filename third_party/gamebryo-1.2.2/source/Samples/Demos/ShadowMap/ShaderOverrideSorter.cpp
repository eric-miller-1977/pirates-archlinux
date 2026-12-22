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

#include "ShaderOverrideSorter.h"

#include <NiCamera.h>
#include <NiGeometry.h>
#include <NiShaderFactory.h>

NiImplementRTTI(ShaderOverrideSorter,NiAccumulator);

//---------------------------------------------------------------------------
ShaderOverrideSorter::ShaderOverrideSorter() : NiAccumulator()
{ /* */ }
//---------------------------------------------------------------------------
void ShaderOverrideSorter::SetShader(NiShader* pkShader)
{
    m_spOverrideShader = pkShader;
}
//---------------------------------------------------------------------------
void ShaderOverrideSorter::SetSkinnedShader(NiShader* pkSkinnedShader)
{
    m_spOverrideSkinnedShader = pkSkinnedShader;
}
//---------------------------------------------------------------------------
bool ShaderOverrideSorter::RegisterObject(NiGeometry* pkObject)
{
    NiShaderPtr spShader = pkObject->GetShader();
    if (pkObject->GetSkinInstance())
        NiShaderFactory::AttachShader(pkObject, m_spOverrideSkinnedShader);
    else
        NiShaderFactory::AttachShader(pkObject, m_spOverrideShader);

    NiRenderer* pkRenderer = m_pkCamera->GetRenderer();
    assert(pkRenderer);

    pkObject->RenderImmediate(pkRenderer);

    NiShaderFactory::DetachShader(pkObject);
    NiShaderFactory::AttachShader(pkObject, spShader);

    return true;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void ShaderOverrideSorter::CopyMembers(ShaderOverrideSorter* pkDest,
    NiCloningProcess& kCloning)
{
    NiAccumulator::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void ShaderOverrideSorter::LoadBinary(NiStream& kStream)
{
    NiAccumulator::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void ShaderOverrideSorter::LinkObject(NiStream& kStream)
{
    NiAccumulator::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool ShaderOverrideSorter::RegisterStreamables(NiStream& kStream)
{
    return NiAccumulator::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void ShaderOverrideSorter::SaveBinary(NiStream& kStream)
{
    NiAccumulator::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool ShaderOverrideSorter::IsEqual(NiObject* pkObject)
{
    return NiAccumulator::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
