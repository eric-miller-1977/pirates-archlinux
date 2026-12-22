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
#include "ShaderLibrary.h"
#include "ShaderLibraryLibSDM.h"
#include <NiShaderLibraryDesc.h>
#include <NiD3DUtility.h>

// Include the shader files
#include "AnisoShader.h"
#include "HaloShader.h"

static ShaderLibraryLibSDM ShaderLibraryLibSDMObject;

#if defined(_DX8)
    #if defined(_DEBUG)
        #pragma comment(lib, "D3DX8dt.lib")
    #else //#if defined(_DEBUG)
        #pragma comment(lib, "D3DX8.lib")
    #endif //#if defined(_DEBUG)
#elif defined(_DX9)
    #if defined(_DEBUG)
        // In February 2005 SDK update, D3DX9dt.lib no longer exists
        #if D3DX_SDK_VERSION >= 24
            #pragma comment(lib, "D3DX9d.lib")
        #else //#if D3DX_SDK_VERSION >= 24
            #pragma comment(lib, "D3DX9dt.lib")
        #endif //#if D3DX_SDK_VERSION >= 24
    #else //#if defined(_DEBUG)
        #pragma comment(lib, "D3DX9.lib")
    #endif //#if defined(_DEBUG)
#endif 


//---------------------------------------------------------------------------
ShaderLibrary::ShaderLibrary() :
    NiD3DShaderLibrary("ShaderLibraryExample")
{ /* */ }
//---------------------------------------------------------------------------
ShaderLibrary::~ShaderLibrary()
{ /* */ }
//---------------------------------------------------------------------------
NiD3DShaderLibrary* ShaderLibrary::Create(int iDirectoryCount, 
    char* pcDirectories[], bool bRecurseSubFolders) 
{
    ShaderLibrary* pkShaderLibrary = new ShaderLibrary();
    if (pkShaderLibrary)
    {
        //...
    }

    return pkShaderLibrary;
}
//---------------------------------------------------------------------------
void ShaderLibrary::Shutdown()
{
    AnisoShader::DestroyShaderDesc();
    HaloShader::DestroyShaderDesc();
}
//---------------------------------------------------------------------------
ShaderLibrary* ShaderLibrary::GetLibrary()
{
    assert(!"Who is calling this???");
    return 0;
}
//---------------------------------------------------------------------------
NiShaderLibraryDesc* ShaderLibrary::GetShaderLibraryDesc()
{
    // Set it up if it isn't???
    if (m_spShaderLibraryDesc == 0)
    {
        // Create a lib description and fill it in here.
        m_spShaderLibraryDesc = new NiShaderLibraryDesc();
        assert(m_spShaderLibraryDesc);

        // Set the name and desctiption
        m_spShaderLibraryDesc->SetName("ShaderSample Shader Library");
        m_spShaderLibraryDesc->SetDescription("Library of shader effects\n"
            "utilized in the Gamebryo\nsample ShaderSample.");
        // Set the versioning information
        m_spShaderLibraryDesc->AddPixelShaderVersion(D3DPS_VERSION(0,0));
        m_spShaderLibraryDesc->AddVertexShaderVersion(D3DVS_VERSION(1,1));
        m_spShaderLibraryDesc->AddUserDefinedVersion(D3DVS_VERSION(0,0));
        // Works on all platforms (but Xbox at the moment)
        m_spShaderLibraryDesc->SetPlatformDX8(true);
        m_spShaderLibraryDesc->SetPlatformDX9(true);
        m_spShaderLibraryDesc->SetPlatformXbox(false);
        // No matrix palette skinned objects
        m_spShaderLibraryDesc->SetBonesPerPartition(0);
        // No tangent space data required
        m_spShaderLibraryDesc->SetBinormalTangentMethod(
            NiGeometryData::NBT_METHOD_NONE);

        // Now, add a description for each of the shaders exposed
        NiShaderDesc* pkShaderDesc;
        bool bResult;

        // Aniso
        pkShaderDesc = AnisoShader::GetShaderDesc();
        if (pkShaderDesc)
        {
            bResult = m_spShaderLibraryDesc->AddShaderDesc(pkShaderDesc);
            if (!bResult)
            {
                NiOutputDebugString("Failed to add shader description: "
                    "ANISO\n");
                delete pkShaderDesc;
            }
        }
        else
        {
            NiOutputDebugString("Failed to get shader description: "
                "Aniso\n");
        }

        pkShaderDesc = HaloShader::GetShaderDesc();
        if (pkShaderDesc)
        {
            bResult = m_spShaderLibraryDesc->AddShaderDesc(pkShaderDesc);
            if (!bResult)
            {
                NiOutputDebugString("Failed to add shader description: "
                    "Halo\n");
                delete pkShaderDesc;
            }
        }
        else
        {
            NiOutputDebugString("Failed to get shader description: "
                "Halo\n");
        }
    }
    return m_spShaderLibraryDesc;
}
//---------------------------------------------------------------------------
NiShader* ShaderLibrary::GetShader(NiRenderer* pkRenderer, 
    const char* pcName, unsigned int uiImplementation)
{
    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)pkRenderer;

    if (!pcName || (strcmp(pcName, "") == 0))
        return 0;

    // Both renderers require VS 1.1.
    NiD3DShaderLibraryVersion* pkSLVersion = 
        ((NiD3DRenderer*)pkRenderer)->GetShaderLibraryVersion();
    assert(pkSLVersion);

    unsigned int uiHWVSSupport = 
        pkSLVersion->GetSystemVertexShaderVersion();
    if (uiHWVSSupport < D3DVS_VERSION(1,1))
    {
        NiD3DRenderer::Warning("ShaderLibrary::GetShader - %s - "
            "Requested shader invalid on operating "
            "hardware.\n", pcName);
        return NULL;
    }
    if (strcmp(pcName, "Aniso") == 0)
    {
        AnisoShader* pkShader = new AnisoShader();
        return pkShader;
    }
    else if (strcmp(pcName, "Halo") == 0)
    {
        HaloShader* pkShader = new HaloShader();
        return pkShader;
    }

    // Didn't exist? 
    return NULL;
}
//---------------------------------------------------------------------------
