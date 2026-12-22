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

#ifndef NIDOTPRODUCT3RENDEREREFFECTCREATOR_H
#define NIDOTPRODUCT3RENDEREREFFECTCREATOR_H

#include "NiD3DRendererEffectCreator.h"
#include "Dot3BumpShader.h"

class NiDot3RendererEffectCreator : public NiD3DRendererEffectCreator
{
public:
    NiDot3RendererEffectCreator(NiRenderer* pkRenderer);
    
    void ResetSharedObjects();
    virtual ~NiDot3RendererEffectCreator();

protected:
    NiAVObject* GetRoot(NiAVObject* pkObj);
    NiLight* FindLight(NiAVObject* pkObj);
    virtual bool IsValidTarget(NiAVObject* pkObject);
    
    virtual NiRendererSpecificProperty* CreateRendererSpecificProperty(
        NiAVObject* pkObject, bool bCreateUnique);
    
    virtual NiRendererSpecificProperty::RendererData* CreateRendererData(
        NiAVObject* pkObject, bool bCreateUnique);

    virtual NiRendererExtraData* CreateRendererExtraData(
        NiAVObject* pkObject);

    virtual CreationResult PerformAttachment(NiAVObject* pkObject, 
        bool bCreateUnique);
    
    virtual NiD3DShader* CreateShader(NiAVObject* pkObject, 
        NiD3DShaderDeclaration* pkDecl, bool bCreateUnique,
        NiPointLight* pkPtLight);
    
#if defined(_DX8)
    virtual NiDX8ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_DX9)
    virtual NiDX9ShaderDeclaration* CreateShaderDeclaration(
#elif defined(_XBOX)
    virtual NiXBoxShaderDeclaration* CreateShaderDeclaration(
#endif
        NiAVObject* pkObject, bool bCreateUnique);
    
    bool ContainsStringExtraData(char* pcStr, NiAVObject* pkObj);

    NiRendererSpecificPropertyPtr m_spDot3Property;
    Dot3BumpShaderPtr m_spDot3Shader;
    NiRendererSpecificProperty::RendererData* m_pkPropData;

    char* m_pcLightName;
    bool m_bSameLight;
};

#endif
