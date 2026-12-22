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
//---------------------------------------------------------------------------
#ifndef TEXTUREBLENDSHADER_H
#define TEXTUREBLENDSHADER_H

#include "BaseShader.h"
#include <NiAlphaProperty.h>

class NiShaderDeclaration;

class TextureBlendShader : public BaseShader
{
    NiDeclareRTTI;
public:
    TextureBlendShader(NiD3DRenderer* pkRenderer, 
        NiD3DShaderDeclaration* pkShaderDecl);
    virtual ~TextureBlendShader();

    unsigned int PreProcessPipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);
    virtual unsigned int UpdatePipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);

    virtual void DestroyRendererData();
    virtual void RecreateRendererData();

protected:
    virtual bool CreateStagesAndPasses();
    virtual bool PresetStages(NiD3DPass* pkPass);
    virtual bool CreateShaders(NiD3DRenderer* pkRenderer);
    virtual bool CreateTextures();

    virtual void SetTextureMode(NiTexturingProperty::Map* pkMap, 
        NiD3DTextureStage* pkStage);

    NiD3DPixelShaderPtr m_spPixelShader;
    NiD3DPixelShaderPtr m_spPixelShaderDarkMap;
    NiD3DVertexShaderPtr m_spVertexShader;

    NiD3DTextureStagePtr m_spDarkStage;
};

typedef NiPointer<TextureBlendShader> TextureBlendShaderPtr;

#endif  //#ifndef TEXTUREBLENDSHADER_H
