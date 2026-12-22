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

#include "GlowEffect.h"

#if defined(_NI_CG_SHADER_PROGRAM_FORMAT)

#include "ShaderSample.h"

#include <NiD3DShaderFactory.h>
#include <NiD3DShader.h>
#include <NiScreenTexture.h>

#if defined(_LIB_BUILD) || defined(_XBOX)

    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
        #include <NiCgShaderLib.h>
    #undef _LIB

    #pragma comment(lib, "cg.lib")
    #if defined(_DX8)
        #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
        #pragma comment(lib, "NSBShaderLibDX8.lib")
        #pragma comment(lib, "NSFParserLibDX8.lib")
        #pragma comment(lib, "NiCgShaderLibDX8.lib")
        #pragma comment(lib, "cgD3D8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
        #pragma comment(lib, "NSBShaderLibDX9.lib")
        #pragma comment(lib, "NSFParserLibDX9.lib")
        #pragma comment(lib, "NiCgShaderLibDX9.lib")
        #pragma comment(lib, "cgD3D9.lib")
    #elif defined(_XBOX)
        #pragma comment(lib, "NiBinaryShaderLib.lib")
        #pragma comment(lib, "NSBShaderLib.lib")
        #pragma comment(lib, "NSFParserLib.lib")
        #pragma comment(lib, "NiCgShaderLib.lib")
    #endif
#endif  //#if defined(_LIB_BUILD)

GlowEffect* GlowEffect::ms_pkGEffect = NULL;
GlowEffectHelper g_kHelper;

//---------------------------------------------------------------------------
GlowEffectHelper::GlowEffectHelper()
{
    GlowEffect::ms_pkGEffect = new GlowEffect;
}
//---------------------------------------------------------------------------
GlowEffect::GlowEffect() : 
    ShaderEffect(),
    m_pkRTScreenGeomTexProp(NULL),
    m_uiRTWidth(128),
    m_uiRTHeight(128),
    m_hCgShaderLib(NULL)
{
    ShaderSample::RegisterEffect(this);
}
//---------------------------------------------------------------------------
GlowEffect::~GlowEffect()
{
    if (m_hCgShaderLib)
        FreeLibrary(m_hCgShaderLib);
}
//---------------------------------------------------------------------------
bool GlowEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    if (!ShaderEffect::Init(pkRenderer, pkCamera))
        return false;

    // Load UFO model
    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("UFO.NIF"));
    m_spScene = (NiNode*)kStream.GetObjectAt(0);
    m_spScene->SetScale(0.1f);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    m_spCamera = pkCamera;

    m_spCamera->SetScene(m_spScene);
    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->Update(0.0f);

    m_pkTransformTarget = m_spScene;

    // Create rendered textures
    m_spRenderedTexture0 = 
        NiRenderedTexture::Create(m_uiRTWidth, m_uiRTHeight, pkRenderer);
    m_spRenderedTexture1 = 
        NiRenderedTexture::Create(m_uiRTWidth, m_uiRTHeight, pkRenderer);

    m_fPerTexelWidth = 1.0f / (float)m_uiRTWidth;
    m_fPerTexelHeight = 1.0f / (float)m_uiRTHeight;

    CreateScreenSpaceElements();

    // Create Glow Sorter to automatically override shaders
    NiShaderFactory* pkShaderFactory = NiShaderFactory::GetInstance();
    assert (pkShaderFactory);
    m_spOverrideSorter = new ShaderOverrideSorter();
    NiShader* pkGlowShader = 
        pkShaderFactory->RetrieveShader("GlowElements", 0);
    m_spOverrideSorter->SetShader(pkGlowShader);

    CreateGaussianBlur();

    NiShader* pkShader = m_spRTScreenGeometry->GetShader();
    if (NiIsKindOf(NiD3DShader, pkShader))
    {
        m_spText->sprintf("Glow Shader\n"
            "NSF shader using Cg VS 1.1 and PS 1.1.");
    }
    else
    {
        return false;
    }

    m_bInitialized = true;
    return true;
}
//---------------------------------------------------------------------------
void GlowEffect::CreateScreenSpaceElements()
{
    // Create render-to-texture NiScreenGeometry object
    NiScreenGeometryData* pkScreenGeometryData = new NiScreenGeometryData;

    NiPoint2* pkTexCoords = new NiPoint2[4];
    pkTexCoords[0] = NiPoint2(0.0f, 0.0f);
    pkTexCoords[1] = NiPoint2(0.0f, 1.0f);
    pkTexCoords[2] = NiPoint2(1.0f, 1.0f);
    pkTexCoords[3] = NiPoint2(1.0f, 0.0f);

    pkScreenGeometryData->AddScreenElementRect(0.0f, 0.0f, 
        (float)m_uiRTWidth, (float)m_uiRTHeight, NULL, pkTexCoords, 1);

    m_spRTScreenGeometry = new NiScreenGeometry(pkScreenGeometryData);
    m_spRTScreenGeometry->SetPixelAccurate(true);
    m_spRTScreenGeometry->UpdateGeometryData();
    NiShaderFactory::AttachShader(m_spRTScreenGeometry, "Blur", 0);

    // Screen Geometry texturing property
    m_pkRTScreenGeomTexProp = new NiTexturingProperty;
    m_pkRTScreenGeomTexProp->SetBaseTexture(m_spRenderedTexture0);
    m_pkRTScreenGeomTexProp->SetBaseFilterMode(
        NiTexturingProperty::FILTER_NEAREST);
    m_pkRTScreenGeomTexProp->SetApplyMode(
        NiTexturingProperty::APPLY_REPLACE);
    m_spRTScreenGeometry->AttachProperty(m_pkRTScreenGeomTexProp);

    // Create render-to-texture NiScreenSpaceCamera object
    m_spRTScreenSpaceCamera = new NiScreenSpaceCamera;
    m_spRTScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spRenderer->SetRenderTarget(m_spRenderedTexture0);
    m_spRTScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spRenderer->SetRenderTarget();
    m_spRTScreenSpaceCamera->Update(0.0f);

    m_spRTScreenSpaceCamera->AttachScreenGeometry(m_spRTScreenGeometry);
    m_spRTScreenSpaceCamera->GetScene()->Update(0.0f);

    // Create render-to-backbuffer NiScreenGeometry object
    pkScreenGeometryData = new NiScreenGeometryData;

    pkTexCoords = new NiPoint2[4];
    pkTexCoords[0] = NiPoint2(0.0f, 0.0f);
    pkTexCoords[1] = NiPoint2(0.0f, 1.0f);
    pkTexCoords[2] = NiPoint2(1.0f, 1.0f);
    pkTexCoords[3] = NiPoint2(1.0f, 0.0f);

    pkScreenGeometryData->AddScreenElementRect(0.0f, 0.0f, 
        (float)m_spRenderer->GetBackbufferWidth(), 
        (float)m_spRenderer->GetBackbufferHeight(), 
        NULL, pkTexCoords, 1);

    m_spBBScreenGeometry = new NiScreenGeometry(pkScreenGeometryData);
    m_spBBScreenGeometry->SetPixelAccurate(true);
    m_spBBScreenGeometry->UpdateGeometryData();

    // Screen Geometry texturing property
    NiTexturingProperty* pkTexProp = new NiTexturingProperty;
    pkTexProp->SetBaseTexture(m_spRenderedTexture0);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spBBScreenGeometry->AttachProperty(pkTexProp);

    // Screen Geometry alpha property
    NiAlphaProperty* pkAlphaProp = new NiAlphaProperty;
    pkAlphaProp->SetAlphaBlending(true);
    pkAlphaProp->SetSrcBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkAlphaProp->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    m_spBBScreenGeometry->AttachProperty(pkAlphaProp);

    // Create render-to-texture NiScreenSpaceCamera object
    m_spBBScreenSpaceCamera = new NiScreenSpaceCamera;
    m_spBBScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spBBScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spBBScreenSpaceCamera->Update(0.0f);

    m_spBBScreenSpaceCamera->AttachScreenGeometry(m_spBBScreenGeometry);
    m_spBBScreenSpaceCamera->GetScene()->Update(0.0f);
}
//---------------------------------------------------------------------------
void GlowEffect::CreateGaussianBlur()
{
    const unsigned int uiNumGaussiansInSingleBlur = 2;
    const float afRadiusScale[uiNumGaussiansInSingleBlur] = {0.18f, 4.5f};
    const float afAmplitude[uiNumGaussiansInSingleBlur] = {0.06f, 0.11f};

    float m_fTemp = -0.1f;

    const float fCenter = (((float)GAUSSIANSIZE) - 1.0f ) / 2.0f;

    // Create 1D Gaussian to use in creating 2D blur 

    unsigned int i = 0;
    for (; i < GAUSSIANSIZE; i++ )
    {
        m_afDU[i] =  (float)i - fCenter + m_fTemp;
        m_afDV[i] =  0.0f;

        float fRadius = m_afDU[i] * m_afDU[i] / (fCenter * fCenter);

        // do a regular gaussian type function
        m_afCoef[i] = 0.0f;
        for(unsigned int j = 0; j < uiNumGaussiansInSingleBlur; j++ )
        {
            float fCoef = fRadius * afRadiusScale[j];
            fCoef = (1.0f / exp(fCoef));
            m_afCoef[i] += fCoef * afAmplitude[j];
        }
    }
}
//---------------------------------------------------------------------------
void GlowEffect::Shutdown()
{
    if (m_spRTScreenSpaceCamera)
        m_spRTScreenSpaceCamera->DetachScreenGeometry(m_spRTScreenGeometry);
    m_spRTScreenGeometry = 0;
    m_spRTScreenSpaceCamera = 0;

    if (m_spBBScreenSpaceCamera)
        m_spBBScreenSpaceCamera->DetachScreenGeometry(m_spBBScreenGeometry);
    m_spBBScreenGeometry = 0;
    m_spBBScreenSpaceCamera = 0;

    m_spRenderedTexture0 = 0;
    m_spRenderedTexture1 = 0;

    m_spOverrideSorter = 0;

    ShaderEffect::Shutdown();

    delete ms_pkGEffect;
    ms_pkGEffect = NULL;
}
//---------------------------------------------------------------------------
void GlowEffect::RenderFrame()
{
    assert (m_bActive);

    if (m_bShadersLoaded)
    {
        // Generate glow texture

        // First render glow sources to a texture
        m_spRenderer->SetRenderTarget(m_spRenderedTexture0);
        m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
            NiRenderer::CLEAR_ZBUFFER);
        m_spRenderer->SetSorter(m_spOverrideSorter);
        m_spCamera->Click();
        m_spRenderer->SetSorter(NULL);

        // Then blur the result in U direction
        m_spRenderer->SetRenderTarget(m_spRenderedTexture1);
        SetBlurConstants(0);
        m_pkRTScreenGeomTexProp->SetBaseTexture(m_spRenderedTexture0);
        m_spRTScreenSpaceCamera->Click();

        // Then blur the result V direction
        m_spRenderer->SetRenderTarget(m_spRenderedTexture0);
        SetBlurConstants(1);
        m_pkRTScreenGeomTexProp->SetBaseTexture(m_spRenderedTexture1);
        m_spRTScreenSpaceCamera->Click();

        // Render result to screen

        // Render regular scene
        m_spRenderer->SetRenderTarget();
        m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
            NiRenderer::CLEAR_ZBUFFER);
        m_spCamera->Click();

        // Render glow overlay
        m_spBBScreenSpaceCamera->Click();
    }

    m_spRenderer->BeginPaint();
    m_spText->Draw(m_spRenderer);
    m_spRenderer->EndPaint();

    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void GlowEffect::Enable()
{
    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    float fRadius = m_spScene->GetWorldBound().GetRadius();

    // Set camera parameters
    m_spCamera->SetTranslate(-fRadius * 4.0f, 0.0f, 0.0f);
    NiMatrix3 kRot;
    kRot.MakeIdentity();
    m_spCamera->SetRotate(kRot);
    m_spCamera->Update(0.0f);

    ShaderEffect::Enable();
}
//---------------------------------------------------------------------------
void GlowEffect::SetBlurConstants(unsigned int uiPass)
{
    const unsigned int uiNumPasses = (GAUSSIANSIZE + 3) / 4;
    char acBuf[32];
    float afTexOffsets[4];
    float afPixWeights[4];

    afTexOffsets[2] = 0.0f;
    afTexOffsets[3] = 0.0f;

    for (unsigned int i = 0; i < uiNumPasses; i++)
    {
        for (unsigned int j = 0; j < 4; j++)
        {
            unsigned int k = i * 4 + j;
            if (k < GAUSSIANSIZE)
            {
                assert (m_afDV[k] == 0.0f);
                if (uiPass == 0)
                {
                    afTexOffsets[0] = m_fPerTexelWidth * m_afDU[k];
                    afTexOffsets[1] = m_fPerTexelHeight * m_afDV[k];
                }
                else
                {
                    afTexOffsets[0] = m_fPerTexelWidth * m_afDV[k];
                    afTexOffsets[1] = m_fPerTexelHeight * m_afDU[k];
                }

                afPixWeights[0] = afPixWeights[1] = afPixWeights[2] = 
                    afPixWeights[3] = m_afCoef[k];
            }
            else
            {
                afTexOffsets[0] = afTexOffsets[1] = afTexOffsets[2] = 
                    afTexOffsets[3] = 0.0f;
                afPixWeights[0] = afPixWeights[1] = afPixWeights[2] = 
                    afPixWeights[3] = 0.0f;
            }

            sprintf(acBuf, "T%d_Offset%d", j, i);
            NiD3DShaderFactory::UpdateGlobalShaderConstant(acBuf,
                sizeof(afTexOffsets), &afTexOffsets);

            sprintf(acBuf, "Weight%d%d", j, i);
            NiD3DShaderFactory::UpdateGlobalShaderConstant(acBuf,
                sizeof(afPixWeights), &afPixWeights);
        }
    }
}
//---------------------------------------------------------------------------
void GlowEffect::ReloadShader()
{
    // Do stuff here!
}
//---------------------------------------------------------------------------
bool GlowEffect::RegisterShaderLibrary()
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // Register callbacks
    NiShaderFactory::RegisterRunParserCallback(RunParser);
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);

    NiCgShaderLib_RegisterShaderCreator();
#else
    // Load Cg Shader Library, if it exists
    const char* const pcCgShaderLibName = "NiCgShaderLib"
    #if defined(_DX8)
        "DX8"
    #elif defined(_DX9)
        "DX9"
    #endif //DX

        "12"

    #if _MSC_VER == 1200 // VC6
        "VC60"
    #elif _MSC_VER == 1300 // VC7
        "VC70"
    #elif _MSC_VER == 1310 // VC71
        "VC71"
    #endif //_MSC_VER

    #if defined(_DEBUG)
        "D"
    #endif //#if defined(_DEBUG)
        ".dll";
    
    m_hCgShaderLib = LoadLibrary(pcCgShaderLibName);
    if (m_hCgShaderLib)
    {
        unsigned int (*pfnGetCompilerVersionFunc)(void) =
            (unsigned int (*)(void))GetProcAddress(m_hCgShaderLib, 
            "GetCompilerVersion");
        if (pfnGetCompilerVersionFunc)
        {
            unsigned int uiPluginVersion = pfnGetCompilerVersionFunc();
            if (uiPluginVersion != (_MSC_VER))
            {
                FreeLibrary(m_hCgShaderLib);
            }
        }
    }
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
bool GlowEffect::LibraryClassCreate(const char* pcLibFile, 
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
unsigned int GlowEffect::RunParser(const char* pcLibFile, 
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

#endif //#if defined(_NI_CG_SHADER_PROGRAM_FORMAT)
