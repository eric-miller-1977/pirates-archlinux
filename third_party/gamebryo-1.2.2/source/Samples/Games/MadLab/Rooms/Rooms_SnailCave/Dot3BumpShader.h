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
#ifndef DOT3BUMPSHADER_H
#define DOT3BUMPSHADER_H

#include "BaseShader.h"
#include <NiAlphaProperty.h>
#include <NiTriShapeData.h>
#include <NiAmbientLight.h>
#include <NiDirectionalLight.h>
#include <NiPointLight.h>

class NiVertexShader;
class NiShaderDeclaration;

class Dot3BumpShader : public BaseShader
{
    NiDeclareRTTI;
public:
    Dot3BumpShader(NiD3DRenderer* pkRenderer,
        NiD3DShaderDeclaration* pkShaderDecl);
    virtual ~Dot3BumpShader();

    virtual unsigned int PreProcessPipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);
    virtual unsigned int UpdatePipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);

    virtual bool SetupGeometry(NiGeometry* pkGeometry);

    virtual void DestroyRendererData();
    virtual void RecreateRendererData();

    static bool ConvertBumpToNormalMap(NiSourceTexture* pkTexture);

    void SetPointLight(NiPointLight* pkLight);
    NiPointLight* GetPointLight();

    void SetBaseTexture(NiTexture* pkTexture);
    NiTexture* GetBaseTexture();

    void SetBumpTexture(NiTexture* pkTexture, bool bConvertToNormal);
    NiTexture* GetBumpTexture();

protected:
    unsigned int ConvertColorToInt(NiColor kColor);
    virtual bool CreateStagesAndPasses();
    virtual bool CreateShaders(NiD3DRenderer* pkRenderer);
    virtual bool CreateTextures();

    bool PresetPointStages(NiD3DPass* pkPass);
    bool PresetBaseStages(NiD3DPass* pkPass);
    bool CreateNormalizationCubeMap(unsigned int uiSize);

    NiD3DVertexShaderPtr m_spVertexShader;
    NiTexturePtr m_spBaseTexture;
    NiTexturePtr m_spBumpTexture;
    NiTexturePtr m_spCubeMap;

    NiPoint3 m_kDefaultPtLightPos;

    //  We can have up to 2 passes in this example...
    NiD3DPassPtr m_spPointLightPass;
    NiD3DPassPtr m_spBaseMapPass;

    NiPointLightPtr m_spPtLight;

    // Constants
    NiD3DGlobalConstantEntry* m_pkPtLightPosition;
};

NiSmartPointer(Dot3BumpShader);

#endif  //#ifndef DOT3BUMPSHADER_H
