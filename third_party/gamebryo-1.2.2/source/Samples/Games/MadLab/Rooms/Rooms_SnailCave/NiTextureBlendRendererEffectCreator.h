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

#ifndef NITEXTUREBLENDRENDEREREFFECTCREATOR_H
#define NITEXTUREBLENDRENDEREREFFECTCREATOR_H

#include "NiD3DRendererEffectCreator.h"
#include <NiD3DShaderDeclaration.h>
#include <NiTexturingProperty.h>

class NiTextureBlendRendererEffectCreator : 
    public NiD3DRendererEffectCreator
{
public:
    NiTextureBlendRendererEffectCreator(NiRenderer* pkRenderer);
    
    void ResetSharedObjects();
    virtual ~NiTextureBlendRendererEffectCreator();

protected:
    virtual bool IsValidTarget(NiAVObject* pkObject);
    
    virtual NiRendererSpecificProperty* CreateRendererSpecificProperty(
        NiAVObject* pkObject, bool bCreateUnique);
    
    virtual NiRendererSpecificProperty::RendererData* CreateRendererData(
        NiAVObject* pkObject, bool bCreateUnique);

    virtual CreationResult PerformAttachment(NiAVObject* pkObject, 
        bool bCreateUnique);
    
    virtual NiD3DShader* CreateShader(NiAVObject* pkObject, 
        NiD3DShaderDeclaration* pkDecl, bool bCreateUnique);
    
#if defined(_DX8)
    virtual NiDX8ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_DX9)
    virtual NiDX9ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_XBOX)
    virtual NiXBoxShaderDeclaration* CreateShaderDeclaration(
#endif
        NiAVObject* pkObject, bool bCreateUnique);
    
    bool ContainsStringExtraData(char* pcStr, NiAVObject* pkObj);

    NiD3DShaderDeclaration::ShaderParameter GetShaderParam(
        NiTexturingProperty::Map* pkMap);
};

#endif
