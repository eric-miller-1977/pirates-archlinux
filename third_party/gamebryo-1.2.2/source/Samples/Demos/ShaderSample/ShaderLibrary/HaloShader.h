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
#ifndef HALOSHADER_H
#define HALOSHADER_H

#include <NiD3DShader.h>
#include <NiShaderDesc.h>

class NiShaderDeclaration;

class HaloShader : public NiD3DShader
{
    NiDeclareRTTI;
public:
    HaloShader();
    virtual ~HaloShader();

    // Initialize function
    virtual bool Initialize(NiD3DRenderer* pkRenderer);
    virtual bool SetupGeometry(NiGeometry* pkGeometry);

    virtual unsigned int UpdatePipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);

    virtual void DestroyRendererData();
    virtual void RecreateRendererData();

    static NiShaderDesc* GetShaderDesc();
    static void DestroyShaderDesc();

protected:
    enum Method
    {
        HALOSHADER_HALO,
        HALOSHADER_TOON
    };

    bool CreateStagesAndPasses();
    bool PresetHaloStages(NiD3DPass* pkPass);
    bool PresetNormStages(NiD3DPass* pkPass);
    bool PresetToonStages(NiD3DPass* pkPass);
    bool CreateShaders();
    bool CreateTextures();

    Method m_eMethod;

    NiD3DVertexShaderPtr m_spHaloVertexShader;
    NiD3DVertexShaderPtr m_spNormVertexShader;
    NiD3DVertexShaderPtr m_spToonVertexShader;

    NiTexturePtr m_spShadeTexture;

    NiD3DPassPtr m_spNormPass;
    NiD3DPassPtr m_spToonPass;

    // Globals... 
    float m_fEdgeSize;
    float m_fPulse;

    D3DXVECTOR4 m_kColor;
    D3DXVECTOR4 m_kScaling;

    static const char* const ms_pcAttributeName;

    static NiShaderDescPtr ms_spShaderDesc;
};

typedef NiPointer<HaloShader> HaloShaderPtr;

#endif  //#ifndef HALOSHADER_H
