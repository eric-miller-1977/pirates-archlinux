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
#include "ShaderLibraryLibType.h"
#include "ShaderLibraryLib.h"
#include "ShaderLibraryLibSDM.h"
#include "ShaderLibrary.h"

#include <NiD3DShaderLibraryInterface.h>
#include <NiShaderAttributeDesc.h>
#include <NiShaderDesc.h>
#include <NiShaderLibraryDesc.h>

//---------------------------------------------------------------------------
#if defined(_USRDLL)
BOOL WINAPI DllMain(HINSTANCE hinstDLL, ULONG fdwReason, LPVOID lpvReserved)
{
    OutputDebugString("ShaderLibraryLib> DLLMain CALL - ");

    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        {
            //  Initialize anything needed here
            //  If failed, return FALSE
            OutputDebugString("PROCESS ATTACH!\n");
            ShaderLibraryLibSDM::Init();
        }
        break;
    case DLL_THREAD_ATTACH:
        {
            OutputDebugString("THREAD ATTACH!\n");
        }
        break;
    case DLL_PROCESS_DETACH:
        {
            //  Shutdown anything needed here
            OutputDebugString("PROCESS DETACH!\n");
            ShaderLibraryLibSDM::Shutdown();
            NiStaticDataManager::RemoveLibrary(ShaderLibraryLibSDM::Init, 
                ShaderLibraryLibSDM::Shutdown);
        }
        break;
    case DLL_THREAD_DETACH:
        {
            OutputDebugString("THREAD DETACH!\n");
        }
        break;
    }

    return (TRUE);
}
//---------------------------------------------------------------------------
SHADERLIBRARYLIB_ENTRY bool LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* apcDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    NiD3DShaderLibrary* pkLibrary = ShaderLibrary::Create(iDirectoryCount, 
        apcDirectories, bRecurseSubFolders);
    if (pkLibrary)
        pkLibrary->SetRenderer((NiD3DRenderer*)pkRenderer);

    *ppkLibrary = pkLibrary;
    return (pkLibrary != NULL);
}
//---------------------------------------------------------------------------
SHADERLIBRARYLIB_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
//---------------------------------------------------------------------------
#endif  //#if defined(_USRDLL)
//---------------------------------------------------------------------------
#if defined(_LIB) || defined(_XBOX)
//---------------------------------------------------------------------------
bool ShaderLibraryLib_LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* apcDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    NiD3DShaderLibrary* pkLibrary = ShaderLibrary::Create(iDirectoryCount, 
        apcDirectories, bRecurseSubFolders);
    if (pkLibrary)
        pkLibrary->SetRenderer((NiD3DRenderer*)pkRenderer);

    *ppkLibrary = pkLibrary;
    return (pkLibrary != NULL);
}
//---------------------------------------------------------------------------
#endif  //#if defined(_LIB) || defined(_XBOX)
//---------------------------------------------------------------------------
