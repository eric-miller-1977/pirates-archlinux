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

#ifndef GLASSEFFECT_H
#define GLASSEFFECT_H

#include "ShaderEffect.h"

#if defined(_NI_HLSL_SHADER_PROGRAM_FORMAT)

class NiShaderLibrary;

class GlassEffect : public ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void UpdateScene(float fTime);

    virtual void ReloadShader();

protected:
    GlassEffect();
    virtual ~GlassEffect();

    virtual bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int GlassEffect::RunParser(const char* pcLibFile, 
        NiRenderer* pkRenderer, const char* pcDirectory, 
        bool bRecurseSubFolders);

    static GlassEffect* ms_pkGEffect;

    friend class GlassEffectHelper;
};

class GlassEffectHelper
{
public:
    GlassEffectHelper();
};

#endif //#if defined(_NI_HLSL_SHADER_PROGRAM_FORMAT)

#endif  //#ifndef GLASSEFFECT_H
