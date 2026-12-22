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

#ifndef NID3DRENDEREREFFECTCREATOR_H
#define NID3DRENDEREREFFECTCREATOR_H

// For D3D version
#include <NiApplication.h>

#include "NiRendererEffectCreator.h"
#include <NiD3DDefines.h>
#include <NiD3DRendererHeaders.h>
#include <NiD3DShader.h>
#include <NiD3DShaderDeclaration.h>
#include <NiExtraData.h>

class NiD3DRendererEffectCreator : public NiRendererEffectCreator
{
public:
    NiD3DRendererEffectCreator(NiRenderer* pkRenderer);
    virtual ~NiD3DRendererEffectCreator();
protected:
    virtual NiD3DShader* CreateShader(NiAVObject* pkObject, 
        NiD3DShaderDeclaration* pkDecl, bool bCreateUnique);

#if defined(_DX8)
    virtual NiDX8ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_DX9)
    virtual NiDX9ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_XBOX)
    virtual NiXBoxShaderDeclaration* CreateShaderDeclaration(
#endif
        NiAVObject* pkObject, 
        bool bCreateUnique);

    virtual NiRendererExtraData* CreateRendererExtraData(NiAVObject* pkObject);

    virtual NiRendererSpecificProperty::RendererData* CreateRendererData(
        NiAVObject* pkObject, bool bCreateUnique);

    NiD3DRenderer* m_pkD3DRenderer;
};

#endif