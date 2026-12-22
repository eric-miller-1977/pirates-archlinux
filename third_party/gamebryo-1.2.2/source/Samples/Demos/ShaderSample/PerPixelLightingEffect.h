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

#ifndef PERPIXELLIGHTINGEFFECT_H
#define PERPIXELLIGHTINGEFFECT_H

#include "ShaderEffect.h"

#if defined(_NI_FX_SHADER_FORMAT)

class NiShaderLibrary;

class PerPixelLightingEffect : public ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void UpdateScene(float fTime);

    virtual void ReloadShader();

protected:
    PerPixelLightingEffect();
    virtual ~PerPixelLightingEffect();

    virtual bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);

    NiAVObject* m_pkSun;

    static PerPixelLightingEffect* ms_pkPPLEffect;

    friend class PerPixelLightingEffectHelper;
};

class PerPixelLightingEffectHelper
{
public:
    PerPixelLightingEffectHelper();
};

#endif //#if defined(_NI_FX_SHADER_FORMAT)

#endif  //#ifndef PERPIXELLIGHTINGEFFECT_H
