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

#define _DX9
#if defined(_DEBUG)
    #define D3D_DEBUG_INFO
#endif //#if defined(_DEBUG)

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
    bool SetupShaderSystem(const char* pacProgramDirectory);
    bool RunShaderParsers();
    bool RegisterShaderLibraries();
    bool CleanupShaderLibraries();

    static bool LibraryClassCreate(const char* pacLibFile,
        NiRenderer* pkRenderer, int iDirectoryCount, char* pacDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int RunParser(const char* pacLibFile, 
        NiRenderer* pkRenderer, const char* pacDirectory, 
        bool bRecurseSubFolders);

protected:
    static char* ms_apacShaderParsers[];
    static char* ms_apacShaderLibraries[];
};
