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

#include "NiD3DRendererEffectCreator.h"

#if defined(_DX8)
#include <NiDX8PropertyData.h>
#elif defined(_DX9)
#include <NiDX9PropertyData.h>
#elif defined(_XBOX)
#include <NiXBoxPropertyData.h>
#endif
//---------------------------------------------------------------------------
NiD3DRendererEffectCreator::NiD3DRendererEffectCreator(NiRenderer* pkRenderer)
    : NiRendererEffectCreator(pkRenderer)
{
    if (NiIsKindOf(NiD3DRenderer, pkRenderer))
    {
        m_pkD3DRenderer = (NiD3DRenderer*) pkRenderer;
    }

    assert(m_pkD3DRenderer);
}
//---------------------------------------------------------------------------
NiD3DRendererEffectCreator::~NiD3DRendererEffectCreator()
{
    // Do not delete m_pkD3DRenderer
}
//---------------------------------------------------------------------------
NiD3DShader* NiD3DRendererEffectCreator::CreateShader(NiAVObject* pkObject, 
    NiD3DShaderDeclaration* pkDecl, bool bCreateUnique)
{
    return NULL;
}
//---------------------------------------------------------------------------
#if defined(_DX8)
NiDX8ShaderDeclaration* NiD3DRendererEffectCreator::CreateShaderDeclaration(
#elif defined(_DX9)
NiDX9ShaderDeclaration* NiD3DRendererEffectCreator::CreateShaderDeclaration(
#elif defined(_XBOX)
NiXBoxShaderDeclaration* NiD3DRendererEffectCreator::CreateShaderDeclaration(
#endif
    NiAVObject* pkObject, bool bCreateUnique)
{
    return NULL;
}
//---------------------------------------------------------------------------
NiRendererExtraData* NiD3DRendererEffectCreator::CreateRendererExtraData(
    NiAVObject* pkObject)
{
    return NULL;
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::RendererData* 
NiD3DRendererEffectCreator::CreateRendererData(NiAVObject* pkObject, 
    bool bCreateUnique)
{
#if defined(_DX8)
    return new NiDX8PropertyData;
#elif defined(_DX9)
    return new NiDX9PropertyData;
#elif defined(_XBOX)
    return new NiXBoxPropertyData;
#endif
}
//---------------------------------------------------------------------------
