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

#include "PerPixelLightingEffect.h"

#if defined(_NI_FX_SHADER_FORMAT)

#include "ShaderSample.h"

#include <NiD3DShaderFactory.h>
#include <NiD3DShader.h>

#if defined(_LIB_BUILD) || defined(_XBOX)

    #define _LIB
        #include <NiD3DXEffectShaderLib.h>
    #undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "NiD3DXEffectShaderLibDX8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "NiD3DXEffectShaderLibDX9.lib")
    #elif defined(_XBOX)
        #pragma comment(lib, "NiD3DXEffectShaderLib.lib")
    #endif
#endif  //#if defined(_LIB_BUILD)

PerPixelLightingEffect* PerPixelLightingEffect::ms_pkPPLEffect = NULL;
PerPixelLightingEffectHelper g_kHelper;

//---------------------------------------------------------------------------
PerPixelLightingEffectHelper::PerPixelLightingEffectHelper()
{
    PerPixelLightingEffect::ms_pkPPLEffect = new PerPixelLightingEffect;
}
//---------------------------------------------------------------------------
PerPixelLightingEffect::PerPixelLightingEffect() : 
    ShaderEffect()
{
    ShaderSample::RegisterEffect(this);
}
//---------------------------------------------------------------------------
PerPixelLightingEffect::~PerPixelLightingEffect()
{ /* */ }
//---------------------------------------------------------------------------
bool PerPixelLightingEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    if (!ShaderEffect::Init(pkRenderer, pkCamera))
        return false;

    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("PerPixelLighting.NIF"));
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

    // Grab light object, set it in the shader
    m_pkSun = m_spScene->GetObjectByName("Sun");

    NiAVObject* pkObject = m_spScene->GetObjectByName("Earth");
    if (pkObject && NiIsKindOf(NiGeometry, pkObject) &&
        NiIsKindOf(NiD3DShader, ((NiGeometry*)pkObject)->GetShader()))
    {
        m_spText->sprintf("PerPixelLighting Shader\n"
            "FX shader using HLSL VS 1.1 and PS 1.1.");
    }
    else
    {
        return false;
    }

    m_bInitialized = true;
    return true;
}
//---------------------------------------------------------------------------
void PerPixelLightingEffect::Shutdown()
{
    ShaderEffect::Shutdown();

    delete ms_pkPPLEffect;
    ms_pkPPLEffect = NULL;
}
//---------------------------------------------------------------------------
void PerPixelLightingEffect::UpdateScene(float fTime)
{
    m_spScene->Update(fTime);

    // Update location of light object in the shader
    NiPoint3 kWSLightPos = m_pkSun->GetWorldTranslate();
    NiD3DShaderFactory::UpdateGlobalShaderConstant("WSLightPos",
        sizeof(NiPoint3), &kWSLightPos);
}
//---------------------------------------------------------------------------
void PerPixelLightingEffect::ReloadShader()
{
    // Do stuff here!
}
//---------------------------------------------------------------------------
bool PerPixelLightingEffect::RegisterShaderLibrary()
{
    // Load the shader library
#if defined(_LIB_BUILD) || defined(_XBOX)
    // Register callback
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    if (!ShaderSample::GetFXLoaderRun())
    {
        const char* const acShaderLibName = "NiD3DXEffectShaderLib"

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

        char* pcLibPath = 
            (char*)NiApplication::ConvertMediaFilename("Shaders");

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(
            acShaderLibName, 1, &pcLibPath, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        ShaderSample::SetFXLoaderRun(true);
    }

    return true;
}
//---------------------------------------------------------------------------
bool PerPixelLightingEffect::LibraryClassCreate(const char* pcLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "NiD3DXEffectShaderLib"))
    {
        // Create the Shader Library...
        return NiD3DXEffectShaderLib_LoadShaderLibrary(pkRenderer, 
            iDirectoryCount, apcDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return false;
}
//---------------------------------------------------------------------------

#endif //#if defined(_NI_FX_SHADER_FORMAT)
