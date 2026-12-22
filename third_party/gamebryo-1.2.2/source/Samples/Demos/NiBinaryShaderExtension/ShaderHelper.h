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

#if defined(WIN32) && !defined(_XBOX)
    // We must include this so the system knows whether it is being
    // compiled for DX8 or DX9
    #include <NiDirectXVersion.h>
#endif  //#if defined(WIN32) && !defined(_XBOX)

#include <NiD3DDefines.h>

#include <NiShader.h>
#include <NiShaderFactory.h>
#include <NiShaderLibrary.h>
#include <NiShaderLibraryDesc.h>
#include <NiD3DShaderProgramFactory.h>
#include <NiD3DRendererHeaders.h>

class ShaderHelper
{
public:
    bool SetupShaderSystem(int iDirectoryCount, char* pacDirectories[], 
        int iProgramDirectoryCount, char* pacProgramDirectories[]);
    bool CleanupShaderLibraries();

protected:
    bool RunShaderParsers(int iDirectoryCount, char* pacDirectories[]);
    bool RegisterShaderLibraries(int iDirectoryCount, char* pacDirectories[]);

    static bool LibraryClassCreate(const char* pacLibFile,
        NiRenderer* pkRenderer, int iDirectoryCount, char* pacDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int RunParser(const char* pacLibFile, 
        NiRenderer* pkRenderer, const char* pacDirectory, 
        bool bRecurseSubFolders);

    static char* ms_apacShaderParsers[];
    static char* ms_apacShaderLibraries[];
};
