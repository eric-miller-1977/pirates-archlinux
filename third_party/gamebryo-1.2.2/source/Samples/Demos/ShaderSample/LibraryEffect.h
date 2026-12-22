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

#ifndef LIBRARYEFFECT_H
#define LIBRARYEFFECT_H

#include "ShaderEffect.h"

#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

class NiShaderLibrary;

class LibraryEffect : public ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void UpdateScene(float fTime);

    virtual void Enable();

    virtual void ReloadShader();

protected:
    LibraryEffect();
    virtual ~LibraryEffect();

    virtual bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);

    static LibraryEffect* ms_pkLEffect;

    friend class LibraryEffectHelper;
};

class LibraryEffectHelper
{
public:
    LibraryEffectHelper();
};

#endif //#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

#endif  //#ifndef LIBRARYEFFECT_H
