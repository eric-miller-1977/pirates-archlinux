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

#ifndef GLOWEFFECT_H
#define GLOWEFFECT_H

#include "ShaderEffect.h"

#if defined(_NI_CG_SHADER_PROGRAM_FORMAT)

#include "ShaderOverrideSorter.h"

#include <NiScreenGeometry.h>
#include <NiScreenSpaceCamera.h>
#include <NiRenderedTexture.h>

class NiShaderLibrary;

class GlowEffect : public ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void RenderFrame();

    virtual void Enable();

    virtual void ReloadShader();

protected:
    GlowEffect();
    virtual ~GlowEffect();

    virtual bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int GlowEffect::RunParser(const char* pcLibFile, 
        NiRenderer* pkRenderer, const char* pcDirectory, 
        bool bRecurseSubFolders);

    void CreateScreenSpaceElements();
    void CreateGaussianBlur();
    void SetBlurConstants(unsigned int uiPass);

    // Render-to-texture fullscreen
    NiScreenGeometryPtr m_spRTScreenGeometry;
    NiScreenSpaceCameraPtr m_spRTScreenSpaceCamera;
    NiTexturingProperty* m_pkRTScreenGeomTexProp;

    // Render-to-backbuffer fullscreen
    NiScreenGeometryPtr m_spBBScreenGeometry;
    NiScreenSpaceCameraPtr m_spBBScreenSpaceCamera;

    const unsigned int m_uiRTWidth;
    const unsigned int m_uiRTHeight;
    NiRenderedTexturePtr m_spRenderedTexture0;
    NiRenderedTexturePtr m_spRenderedTexture1;

    ShaderOverrideSorterPtr m_spOverrideSorter;

    enum 
    {
        GAUSSIANSIZE = 27,
    };

    float m_afCoef[GAUSSIANSIZE];
    float m_afDU[GAUSSIANSIZE];
    float m_afDV[GAUSSIANSIZE];

    float m_fPerTexelWidth;
    float m_fPerTexelHeight;

    HMODULE m_hCgShaderLib;

    static GlowEffect* ms_pkGEffect;

    friend class GlowEffectHelper;
};

class GlowEffectHelper
{
public:
    GlowEffectHelper();
};

#endif //#if defined(_NI_CG_SHADER_PROGRAM_FORMAT)

#endif  //#ifndef GLOWEFFECT_H
