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

#include "LibraryEffect.h"

#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

#include "ShaderSample.h"

#include <NiD3DShaderFactory.h>
#include <NiD3DShader.h>

#if defined(_LIB_BUILD) || defined(_XBOX)

    #define _LIB
        #include <ShaderLibraryLib.h>
    #undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "ShaderLibraryDX8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "ShaderLibraryDX9.lib")
    #elif defined(_XBOX)
        #pragma comment(lib, "ShaderLibrary.lib")
    #endif
#endif  //#if defined(_LIB_BUILD)

LibraryEffect* LibraryEffect::ms_pkLEffect = NULL;
LibraryEffectHelper g_kHelper;

//---------------------------------------------------------------------------
LibraryEffectHelper::LibraryEffectHelper()
{
    LibraryEffect::ms_pkLEffect = new LibraryEffect;
}
//---------------------------------------------------------------------------
LibraryEffect::LibraryEffect() : 
    ShaderEffect()
{
    ShaderSample::RegisterEffect(this);
}
//---------------------------------------------------------------------------
LibraryEffect::~LibraryEffect()
{ /* */ }
//---------------------------------------------------------------------------
bool LibraryEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    if (!ShaderEffect::Init(pkRenderer, pkCamera))
        return false;

    m_spScene = new NiNode;

    // Load files
    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("BigShipAniso.NIF"));
    NiNode* pkAniso = (NiNode*)kStream.GetObjectAt(0);
    pkAniso->SetTranslate(8.66f, -5.0f, 0.0f);

    m_spScene->AttachChild(pkAniso);

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("BigShipToon.NIF"));
    NiNode* pkToon = (NiNode*)kStream.GetObjectAt(0);
    pkToon->SetTranslate(-8.66f, -5.0f, 0.0f);

    m_spScene->AttachChild(pkToon);

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("BigShipHalo.NIF"));
    NiNode* pkHalo = (NiNode*)kStream.GetObjectAt(0);
    pkHalo->SetTranslate(0.0f, 10.0f, 0.0f);

    m_spScene->AttachChild(pkHalo);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    m_spCamera = pkCamera;

    m_spCamera->SetScene(m_spScene);
    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->Update(0.0f);

    m_pkTransformTarget = m_spScene;

    NiAVObject* pkObject = m_spScene->GetObjectByName("mat_0");
    if (pkObject && NiIsKindOf(NiGeometry, pkObject) &&
        NiIsKindOf(NiD3DShader, ((NiGeometry*)pkObject)->GetShader()))
    {
        m_spText->sprintf("Library Shaders\n"
            "Programmatic shaders stored in a library\n"
            "  using assembly VS 1.1.");
    }
    else
    {
        return false;
    }

    m_bInitialized = true;
    return true;
}
//---------------------------------------------------------------------------
void LibraryEffect::Shutdown()
{
    ShaderEffect::Shutdown();

    delete ms_pkLEffect;
    ms_pkLEffect = NULL;
}
//---------------------------------------------------------------------------
void LibraryEffect::UpdateScene(float fTime)
{
    m_spScene->Update(fTime);
}
//---------------------------------------------------------------------------
void LibraryEffect::Enable()
{
    m_spRenderer->SetBackgroundColor(NiColor(0.3f,0.7f,1.0f));

    float fRadius = m_spScene->GetWorldBound().GetRadius();

    // Set camera parameters
    m_spCamera->SetTranslate(0.0f, 1.0f, -fRadius * 3.0f);
    NiMatrix3 kRotY;
    kRotY.MakeYRotation(NI_HALF_PI);
    m_spCamera->SetRotate(kRotY);
    m_spCamera->Update(0.0f);

    ShaderEffect::Enable();
}
//---------------------------------------------------------------------------
void LibraryEffect::ReloadShader()
{
    // Do stuff here!
}
//---------------------------------------------------------------------------
bool LibraryEffect::RegisterShaderLibrary()
{
    // Load the shader library
#if defined(_LIB_BUILD) || defined(_XBOX)
    // Register callback
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    const char* const acShaderLibName = "ShaderLibrary"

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

    char* pcLibPath = (char*)NiApplication::ConvertMediaFilename("Shaders");

    if (!NiShaderFactory::LoadAndRegisterShaderLibrary(
        acShaderLibName, 1, &pcLibPath, true))
    {
        NiMessageBox("Failed to load shader library!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool LibraryEffect::LibraryClassCreate(const char* pcLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

#if defined(_LIB_BUILD) || defined(_XBOX)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "ShaderLibrary"))
    {
        // Create the Shader Library...
        return ShaderLibraryLib_LoadShaderLibrary(pkRenderer, 
            iDirectoryCount, apcDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return false;
}
//---------------------------------------------------------------------------

#endif //#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)
