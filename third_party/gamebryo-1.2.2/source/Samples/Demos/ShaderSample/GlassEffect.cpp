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

#include "GlassEffect.h"

#if defined(_NI_HLSL_SHADER_PROGRAM_FORMAT)

#include "ShaderSample.h"

#include <NiD3DShaderFactory.h>
#include <NiD3DShader.h>

#if defined(_LIB_BUILD) || defined(_XBOX)

    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
#undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
        #pragma comment(lib, "NSBShaderLibDX8.lib")
        #pragma comment(lib, "NSFParserLibDX8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
        #pragma comment(lib, "NSBShaderLibDX9.lib")
        #pragma comment(lib, "NSFParserLibDX9.lib")
    #elif defined(_XBOX)
        #pragma comment(lib, "NiBinaryShaderLib.lib")
        #pragma comment(lib, "NSBShaderLib.lib")
        #pragma comment(lib, "NSFParserLib.lib")
    #endif
#endif  //#if defined(_LIB_BUILD)

GlassEffect* GlassEffect::ms_pkGEffect = NULL;
GlassEffectHelper g_kHelper;

//---------------------------------------------------------------------------
GlassEffectHelper::GlassEffectHelper()
{
    GlassEffect::ms_pkGEffect = new GlassEffect;
}
//---------------------------------------------------------------------------
GlassEffect::GlassEffect() : 
    ShaderEffect()
{
    ShaderSample::RegisterEffect(this);
}
//---------------------------------------------------------------------------
GlassEffect::~GlassEffect()
{ /* */ }
//---------------------------------------------------------------------------
bool GlassEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    if (!ShaderEffect::Init(pkRenderer, pkCamera))
        return false;

    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("Glass.NIF"));
    m_spScene = (NiNode*)kStream.GetObjectAt(0);
    m_spCamera = (NiCamera*)kStream.GetObjectAt(1);

    // Remove camera from scene graph
    m_spCamera->GetParent()->DetachChild(m_spCamera);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    m_spCamera->SetScene(m_spScene);
    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->Update(0.0f);

    m_pkTransformTarget = m_spScene;

    NiAVObject* pkObject = m_spScene->GetObjectByName("Teapot01");
    if (pkObject && NiIsKindOf(NiGeometry, pkObject) &&
        NiIsKindOf(NiD3DShader, ((NiGeometry*)pkObject)->GetShader()))
    {
        m_spText->sprintf("Glass Shader\n"
            "NSF shader using HLSL VS 1.1 and PS 2.0.");
    }
    else
    {
        return false;
    }

    m_bInitialized = true;
    return true;
}
//---------------------------------------------------------------------------
void GlassEffect::Shutdown()
{
    ShaderEffect::Shutdown();

    delete ms_pkGEffect;
    ms_pkGEffect = NULL;
}
//---------------------------------------------------------------------------
void GlassEffect::UpdateScene(float fTime)
{
    m_spScene->Update(fTime);
}
//---------------------------------------------------------------------------
void GlassEffect::ReloadShader()
{
    // Do stuff here!
}
//---------------------------------------------------------------------------
bool GlassEffect::RegisterShaderLibrary()
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // Register callbacks
    NiShaderFactory::RegisterRunParserCallback(RunParser);
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    char* pcLibPath = (char*)NiApplication::ConvertMediaFilename("Shaders");
    if (!ShaderSample::GetNSFParserRun())
    {
        // Parse all NSF files in Data directory
        const char* const acParserLibName = "NSFParserLib"

#if !defined(_XBOX)
    #if defined(_DX8)
            "DX8"
    #elif defined(_DX9)
            "DX9"
    #endif

            "12"

    #if (_MSC_VER == 1200) //VC6.0
            "VC60"
    #elif (_MSC_VER == 1300) //VC7.0
            "VC70"
    #elif (_MSC_VER == 1310) //VC7.1
            "VC71"
    #endif //_MSC_VER
#endif //#if defined(_XBOX)

#if defined(_DEBUG)
            ".dp"
#else //#if defined(_DEBUG)
            ".np"
#endif //#if defined(_DEBUG)

#if defined(_DX8)
            "8"
#elif defined(_DX9)
            "9"
#elif defined(_XBOX)
            "x"
#endif
            ;

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            acParserLibName, pcLibPath, true);

        if (uiCount == 0)
        {
            NiMessageBox("Failed to any parse NSF files!", "ERROR");
            return false;
        }

        ShaderSample::SetNSFParserRun(true);
    }

    if (!ShaderSample::GetNSBLoaderRun())
    {
        // Load all NSB files in Data directory
        const char* const acShaderLibName = "NSBShaderLib"

#if !defined(_XBOX)
    #if defined(_DX8)
            "DX8"
    #elif defined(_DX9)
            "DX9"
    #endif

            "12"

    #if (_MSC_VER == 1200) //VC6.0
            "VC60"
    #elif (_MSC_VER == 1300) //VC7.0
            "VC70"
    #elif (_MSC_VER == 1310) //VC7.1
            "VC71"
    #endif //_MSC_VER
#endif //#if defined(_XBOX)

#if defined(_DEBUG)
            ".dl"
#else //#if defined(_DEBUG)
            ".nl"
#endif //#if defined(_DEBUG)

#if defined(_DX8)
            "8"
#elif defined(_DX9)
            "9"
#elif defined(_XBOX)
            "x"
#endif
            ;

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(
            acShaderLibName, 1, &pcLibPath, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        ShaderSample::SetNSBLoaderRun(true);
    }

    return true;
}
//---------------------------------------------------------------------------
bool GlassEffect::LibraryClassCreate(const char* pcLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "NSBShaderLib"))
    {
        // Create the Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            apcDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return false;
}
//---------------------------------------------------------------------------
unsigned int GlassEffect::RunParser(const char* pcLibFile, 
    NiRenderer* pkRenderer, const char* pcDirectory, bool bRecurseSubFolders)
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pcDirectory, bRecurseSubFolders);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return 0;
}
//---------------------------------------------------------------------------

#endif //#if defined(_NI_HLSL_SHADER_PROGRAM_FORMAT)
