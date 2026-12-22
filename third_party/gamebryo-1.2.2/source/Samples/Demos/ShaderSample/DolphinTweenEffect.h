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

#ifndef DOLPHINTWEENEFFECT_H
#define DOLPHINTWEENEFFECT_H

#include "ShaderEffect.h"

#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

#include <NiFloatsExtraData.h>

class NiShaderLibrary;

class DolphinTweenEffect : public ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void UpdateScene(float fTime);

    virtual void Enable();

    virtual void ReloadShader();

protected:
    DolphinTweenEffect();
    virtual ~DolphinTweenEffect();

    virtual bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);

    static unsigned int RunParser(const char* pcLibFile, 
        NiRenderer* pkRenderer, const char* pcDirectory, 
        bool bRecurseSubFolders);

    static DolphinTweenEffect* ms_pkDTEffect;

    NiFloatsExtraDataPtr m_spWeightsExtraData;
    NiGeometry* m_pkDolphin;
    NiGeometry* m_pkSeaFloor;

    enum 
    {
        TextureCount = 32
    };

    NiTexturePtr m_aspCausticTextures[TextureCount];
    NiTexturingProperty* m_pkDolphinTexProp;
    NiTexturingProperty* m_pkSeaFloorTexProp;


    friend class DolphinTweenEffectHelper;
};

class DolphinTweenEffectHelper
{
public:
    DolphinTweenEffectHelper();
};

#endif //#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

#endif  //#ifndef DOLPHINTWEENEFFECT_H
