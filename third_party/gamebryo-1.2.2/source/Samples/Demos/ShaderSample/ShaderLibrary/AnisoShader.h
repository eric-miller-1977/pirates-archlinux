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
#ifndef ANISOSHADER_H
#define ANISOSHADER_H

#include <NiD3DShader.h>
#include <NiShaderDesc.h>

class AnisoShader : public NiD3DShader
{
    NiDeclareRTTI;
public:
    AnisoShader();
    virtual ~AnisoShader();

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
    bool CreateStagesAndPasses();
    bool PresetAnisoStages(NiD3DPass* pkPass);
    bool CreateShaders();
    bool CreateTextures();

    NiD3DVertexShaderPtr m_spVertexShader;
    NiTexturePtr m_spShadeTexture;

    static NiShaderDescPtr ms_spShaderDesc;
};

typedef NiPointer<AnisoShader> AnisoShaderPtr;

#endif  //#ifndef ANISOSHADER_H
