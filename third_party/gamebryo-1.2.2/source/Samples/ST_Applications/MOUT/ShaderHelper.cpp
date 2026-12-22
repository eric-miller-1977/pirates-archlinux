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
#include "ShaderHelper.h"
#include <NiApplication.h>

// We will trigger lib vs dll builds based on the NIMAIN_IMPORT define.
#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.
    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
        #include <NiD3DXEffectShaderLib.h>
    #undef _LIB

    #if defined(_DX9)
        #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
        #pragma comment(lib, "NSBShaderLibDX9.lib")
        #pragma comment(lib, "NSFParserLibDX9.lib")
        #pragma comment(lib, "NiD3DXEffectShaderLibDX9.lib")
    #endif
#endif  //#if !defined(NIMAIN_IMPORT)

// Setup the library and parser files we will be using
#if defined(_DX9)
    #if defined(_DEBUG)
        char* ShaderHelper::ms_apacShaderParsers[] = 
            {
                "NSFParserLib.dp9", 
                ""
            };

        char* ShaderHelper::ms_apacShaderLibraries[] = 
            {
                "NSBShaderLib.dl9", 
                "NiD3DXEffectShaderLib.dl9",
                ""
            };
    #else   //#if defined(_DEBUG)
        char* ShaderHelper::ms_apacShaderParsers[] = 
            {
                "NSFParserLib.np9", 
                ""
            };
        
        char* ShaderHelper::ms_apacShaderLibraries[] = 
            {
                "NSBShaderLib.nl9", 
                "NiD3DXEffectShaderLib.nl9",
                ""
            };
    #endif  //#if defined(_DEBUG)
#endif

//---------------------------------------------------------------------------
bool ShaderHelper::SetupShaderSystem(const char* pacProgramDirectory)
{
    assert (NiD3DShaderProgramFactory::GetInstance());
    NiD3DShaderProgramFactory::GetInstance()->AddProgramDirectory(
        pacProgramDirectory);

    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers())
    {
        NiMessageBox("Failed to run shader parsers!", "ERROR");
        return false;
    }

    if (!RegisterShaderLibraries())
    {
        NiMessageBox("Failed to register shader libraries!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool ShaderHelper::RunShaderParsers()
{
    NiShaderFactory::RegisterRunParserCallback(RunParser);

    int iIndex = 0;
    char* pacLibName = ms_apacShaderParsers[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            pacLibName, NiApplication::ConvertMediaFilename("DesertTown"), 
            true);

        char szTemp[256];
        sprintf(szTemp, "Parsed %d shaders from %s!\n", uiCount, pacLibName);
        NiOutputDebugString(szTemp);

        iIndex++;
        pacLibName = ms_apacShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool ShaderHelper::RegisterShaderLibraries()
{
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);

    unsigned int uiCount = 1;
    char* apacDirectories[1];
    apacDirectories[0] = 
        (char*)NiApplication::ConvertMediaFilename("DesertTown");

    int iIndex = 0;
    char* pacLibName = ms_apacShaderLibraries[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pacLibName, 
            uiCount, apacDirectories, true))
        {
            // No need to report an error if a shader library did not
            // load any shaders, though if an application reaches here,
            // then it should not be trying to use this shader library.
            //NiMessageBox("Failed to load shader library!", "ERROR");
            //return false;
        }

        iIndex++;
        pacLibName = ms_apacShaderLibraries[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool ShaderHelper::CleanupShaderLibraries()
{
    // Note that we don't have to do anything here. The scene will clean up
    // the shader instances, and the renderer shutdown code will take care
    // of the factory!
    return true;
}
//---------------------------------------------------------------------------
bool ShaderHelper::LibraryClassCreate(
    const char* pacLibFile, NiRenderer* pkRenderer, int iDirectoryCount, 
    char* pacDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    // In DLL-based builds, these functions won't be defined!
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pacLibFile);
    if (strstr(acTemp, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pacDirectories, bRecurseSubFolders, ppkLibrary);
    }
    else if (strstr(acTemp, "NiD3DXEffectShaderLib"))
    {
        // Create the Shader Library...
        return NiD3DXEffectShaderLib_LoadShaderLibrary(pkRenderer, 
            iDirectoryCount, pacDirectories, bRecurseSubFolders, ppkLibrary);
    }

    return false;
}
//---------------------------------------------------------------------------
unsigned int ShaderHelper::RunParser(const char* pacLibFile, 
    NiRenderer* pkRenderer, const char* pacDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pacLibFile);
    if (strstr(acTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pacDirectory, 
            bRecurseSubFolders);
    }

    return 0;
}
//---------------------------------------------------------------------------
