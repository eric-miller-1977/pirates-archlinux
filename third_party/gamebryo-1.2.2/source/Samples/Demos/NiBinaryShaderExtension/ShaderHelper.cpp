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

// Define this to include support for .fx shader files.
//#define _FX_SHADER_SUPPORT_
// Define this to include support for .cg shader files.
//#define _CG_SHADER_SUPPORT_

// We will trigger lib vs dll builds based on the NIMAIN_IMPORT define.
#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.
    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
        #if defined(_FX_SHADER_SUPPORT_)
            #include <NiD3DXEffectShaderLib.h>
        #endif  //#if defined(_FX_SHADER_SUPPORT_)
    #undef _LIB

    #if defined(_DX8)
        #pragma message("DX8 Build!")
        // Include the 'Gamebryo' NSF and NSB shader libraries
        #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
        #pragma comment(lib, "NSBShaderLibDX8.lib")
        #pragma comment(lib, "NSFParserLibDX8.lib")
        #if defined(_FX_SHADER_SUPPORT_)
            // Include the D3D fx shader library
            #pragma comment(lib, "NiD3DXEffectShaderLibDX8.lib")
        #endif  //#if defined(_FX_SHADER_SUPPORT_)
        #if defined(_CG_SHADER_SUPPORT_)
            // Include the nVidia Cg shader libraries
            #pragma comment(lib, "cg.lib")
            #pragma comment(lib, "NiCgShaderLibDX8.lib")
            #if defined(_DEBUG)
                #pragma comment(lib, "cgD3D8d.lib")
            #else //#if defined(_DEBUG)
                #pragma comment(lib, "cgD3D8.lib")
            #endif //#if defined(_DEBUG)
        #endif  //#if defined(_CG_SHADER_SUPPORT_)
    #elif defined(_DX9)
        #pragma message("DX9 Build!")
        #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
        #pragma comment(lib, "NSBShaderLibDX9.lib")
        #pragma comment(lib, "NSFParserLibDX9.lib")
        #if defined(_FX_SHADER_SUPPORT_)
            #pragma comment(lib, "NiD3DXEffectShaderLibDX9.lib")
        #endif  //#if defined(_FX_SHADER_SUPPORT_)
        #if defined(_CG_SHADER_SUPPORT_)
            #pragma comment(lib, "cg.lib")
            #pragma comment(lib, "NiCgShaderLibDX9.lib")
            #if defined(_DEBUG)
                #pragma comment(lib, "cgD3D9d.lib")
            #else //#if defined(_DEBUG)
                #pragma comment(lib, "cgD3D9.lib")
            #endif //#if defined(_DEBUG)
        #endif  //#if defined(_CG_SHADER_SUPPORT_)
    #elif defined(_XBOX)
        #pragma message("XBOX Build!")
        // Xbox only supports the NSF and NSB shaders...
        #pragma comment(lib, "NiBinaryShaderLib.lib")
        #pragma comment(lib, "NSBShaderLib.lib")
        #pragma comment(lib, "NSFParserLib.lib")
    #endif
#else   //#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.

    // We have to include NiBinaryShaderLib, as we are 
    #define _LIB
        #include <NiBinaryShaderLib.h>
    #undef _LIB

    #if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            #if defined(_DX8)
                #pragma message("DX8 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX812VC60D.lib")
            #elif defined(_DX9)
                #pragma message("DX9 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX912VC60D.lib")
            #endif  //#if defined(_DX8)
        #elif (_MSC_VER == 1310) //VC7.1
            #if defined(_DX8)
                #pragma message("DX8 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX812VC71D.lib")
            #elif defined(_DX9)
                #pragma message("DX9 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX912VC71D.lib")
            #endif  //#if defined(_DX8)
        #endif  //#if (_MSC_VER == 1200) //VC6.0
    #else   //#if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            #if defined(_DX8)
                #pragma message("DX8 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX812VC60.lib")
            #elif defined(_DX9)
                #pragma message("DX9 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX912VC60.lib")
            #endif  //#if defined(_DX8)
        #elif (_MSC_VER == 1310) //VC7.1
            #if defined(_DX8)
                #pragma message("DX8 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX812VC71.lib")
            #elif defined(_DX9)
                #pragma message("DX9 Build!")
                #pragma comment(lib, "NiBinaryShaderLibDX912VC71.lib")
            #endif  //#if defined(_DX8)
        #endif  //#if (_MSC_VER == 1200) //VC6.0
    #endif  //#if defined(_DEBUG)
#endif  //#if !defined(NIMAIN_IMPORT)

// Setup the library and parser files we will be using
#if defined(_DEBUG)
    #if defined(_DX8)
        #define PARSER_EXT  "dp8"
        #define LIBRARY_EXT "dl8"
    #elif defined(_DX9)
        #define PARSER_EXT  "dp9"
        #define LIBRARY_EXT "dl9"
    #elif defined(_XBOX)
        #define PARSER_EXT  "npx"
        #define LIBRARY_EXT "nlx"
    #endif  //
#else   //#if defined(_DEBUG)
    #if defined(_DX8)
        #define PARSER_EXT  "np8"
        #define LIBRARY_EXT "nl8"
    #elif defined(_DX9)
        #define PARSER_EXT  "np9"
        #define LIBRARY_EXT "nl9"
    #elif defined(_XBOX)
        #define PARSER_EXT  "npx"
        #define LIBRARY_EXT "nlx"
    #endif  //
#endif  //#if defined(_DEBUG)

#if defined(_XBOX)
    char* ShaderHelper::ms_apacShaderParsers[] = 
        {
            "NSFParserLib.",
            ""
        };

    char* ShaderHelper::ms_apacShaderLibraries[] = 
        {
            "NSBShaderLib.", 
            ""
        };
#else   //#if defined(_XBOX)
    #if defined(NIMAIN_IMPORT)
        #if defined(_DX8)
            char* ShaderHelper::ms_apacShaderParsers[] = 
                {
                #if (_MSC_VER == 1200) //VC6.0
                    "NSFParserLibDX812VC60.",
                #elif (_MSC_VER == 1310) //VC7.1
                    "NSFParserLibDX812VC71.",
                #endif  //#if (_MSC_VER == 1200) //VC6.0
                    ""
                };

            char* ShaderHelper::ms_apacShaderLibraries[] = 
                {
                #if (_MSC_VER == 1200) //VC6.0
                    "NSBShaderLibDX812VC60.",
                #elif (_MSC_VER == 1310) //VC7.1
                    "NSBShaderLibDX812VC71.", 
                #endif  //#if (_MSC_VER == 1200) //VC6.0
                #if defined(_FX_SHADER_SUPPORT_)
                    "NiD3DXEffectShaderLib.",
                #endif  //#if defined(_FX_SHADER_SUPPORT_)
                    ""
                };
        #elif defined(_DX9)
            char* ShaderHelper::ms_apacShaderParsers[] = 
                {
                #if (_MSC_VER == 1200) //VC6.0
                    "NSFParserLibDX912VC60.",
                #elif (_MSC_VER == 1310) //VC7.1
                    "NSFParserLibDX912VC71.",
                #endif  //#if (_MSC_VER == 1200) //VC6.0
                    ""
                };

            char* ShaderHelper::ms_apacShaderLibraries[] = 
                {
                #if (_MSC_VER == 1200) //VC6.0
                    "NSBShaderLibDX912VC60.",
                #elif (_MSC_VER == 1310) //VC7.1
                    "NSBShaderLibDX912VC71.", 
                #endif  //#if (_MSC_VER == 1200) //VC6.0
                #if defined(_FX_SHADER_SUPPORT_)
                    "NiD3DXEffectShaderLib.",
                #endif  //#if defined(_FX_SHADER_SUPPORT_)
                    ""
                };
        #endif  //#if defined(_DX8)
    #else   //#if !defined(NIMAIN_IMPORT)
            char* ShaderHelper::ms_apacShaderParsers[] = 
            {
                "NSFParserLib.",
                ""
            };

        char* ShaderHelper::ms_apacShaderLibraries[] = 
            {
                "NSBShaderLib.", 
            #if defined(_FX_SHADER_SUPPORT_)
                "NiD3DXEffectShaderLib.",
            #endif  //#if defined(_FX_SHADER_SUPPORT_)
                ""
            };
    #endif  //#if !defined(NIMAIN_IMPORT)
#endif  //#else   //#if defined(_XBOX)

//---------------------------------------------------------------------------
bool ShaderHelper::SetupShaderSystem(
    int iDirectoryCount, char* pacDirectories[], 
    int iProgramDirectoryCount, char* pacProgramDirectories[])
{
    for (int ii = 0; ii < iProgramDirectoryCount; ii++)
    {
        assert (NiD3DShaderProgramFactory::GetInstance());
        NiD3DShaderProgramFactory::GetInstance()->AddProgramDirectory(
            pacProgramDirectories[ii]);
    }

    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers(iDirectoryCount, pacDirectories))
    {
        NiMessageBox("Failed to run shader parsers!", "ERROR");
        return false;
    }

    if (!RegisterShaderLibraries(iDirectoryCount, pacDirectories))
    {
        NiMessageBox("Failed to register shader libraries!", "ERROR");
        return false;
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
bool ShaderHelper::RunShaderParsers(
    int iDirectoryCount, char* pacDirectories[])
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    int iIndex = 0;
    char* pacLibName = ms_apacShaderParsers[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        char acFullLibName[NI_MAX_PATH];
        sprintf(acFullLibName, "%s%s", pacLibName, PARSER_EXT);

        for (int ii = 0; ii < iDirectoryCount; ii++)
        {
            unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
                acFullLibName, pacDirectories[ii], true);

            char szTemp[256];
            sprintf(szTemp, "Parsed %d shaders from %s with %s!\n", 
                uiCount, pacDirectories[ii], acFullLibName);
            NiOutputDebugString(szTemp);
        }

        iIndex++;
        pacLibName = ms_apacShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool ShaderHelper::RegisterShaderLibraries(
    int iDirectoryCount, char* pacDirectories[])
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    int iIndex = 0;
    char* pacLibName = ms_apacShaderLibraries[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        char acFullLibName[NI_MAX_PATH];
        sprintf(acFullLibName, "%s%s", pacLibName, LIBRARY_EXT);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(acFullLibName, 
            iDirectoryCount, pacDirectories, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        iIndex++;
        pacLibName = ms_apacShaderLibraries[iIndex];
    }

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
#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pacLibFile);
    if (strstr(acTemp, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pacDirectories, bRecurseSubFolders, ppkLibrary);
    }
#if !defined(_XBOX)
#if defined(_FX_SHADER_SUPPORT_)
    else
    if (strstr(acTemp, "NiD3DXEffectShaderLib"))
    {
        // Create the Shader Library...
        return NiD3DXEffectShaderLib_LoadShaderLibrary(pkRenderer, 
            iDirectoryCount, pacDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_FX_SHADER_SUPPORT_)
#endif  //#if !defined(_XBOX)
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return false;
}
//---------------------------------------------------------------------------
unsigned int ShaderHelper::RunParser(const char* pacLibFile, 
    NiRenderer* pkRenderer, const char* pacDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pacLibFile);
    if (strstr(acTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pacDirectory, 
            bRecurseSubFolders);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return 0;
}
//---------------------------------------------------------------------------
