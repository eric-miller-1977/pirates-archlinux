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

#include "DolphinTweenEffect.h"

#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)

#include "ShaderSample.h"

#include <NiD3DShaderFactory.h>
#include <NiRendererExtraData.h>
#if defined(_DX8)
    #include <NiDX8PropertyData.h>
#elif defined(_DX9)
    #include <NiDX9PropertyData.h>
#elif defined(_XBOX)
    #include <NiXBoxPropertyData.h>
#endif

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

DolphinTweenEffect* DolphinTweenEffect::ms_pkDTEffect = NULL;
DolphinTweenEffectHelper g_kHelper;

//---------------------------------------------------------------------------
DolphinTweenEffectHelper::DolphinTweenEffectHelper()
{
    DolphinTweenEffect::ms_pkDTEffect = new DolphinTweenEffect;
}
//---------------------------------------------------------------------------
DolphinTweenEffect::DolphinTweenEffect() : 
    ShaderEffect(),
    m_pkDolphin(NULL),
    m_pkSeaFloor(NULL),
    m_pkDolphinTexProp(NULL),
    m_pkSeaFloorTexProp(NULL)
{
    ShaderSample::RegisterEffect(this);
}
//---------------------------------------------------------------------------
DolphinTweenEffect::~DolphinTweenEffect()
{
    //...
}
//---------------------------------------------------------------------------
bool DolphinTweenEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    if (!ShaderEffect::Init(pkRenderer, pkCamera))
        return false;

    // Load Scene
    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("Dolphin1.NIF"));
    m_spScene = (NiNode*)kStream.GetObjectAt(0);
    m_pkDolphin = (NiGeometry*)m_spScene->GetObjectByName("Dolph01");

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("SeaFloor.NIF"));
    NiNode* pkSeaFloor = (NiNode*)kStream.GetObjectAt(0);
    m_pkSeaFloor = (NiGeometry*)pkSeaFloor->GetObjectByName("SeaFloor");
    m_spScene->AttachChild(pkSeaFloor);

    m_spCamera = pkCamera;

    m_spCamera->SetScene(m_spScene);

    m_pkTransformTarget = m_spScene;

    // Store caustic textures
    char acBuf[32];
    for (unsigned int i = 0; i < TextureCount; i++)
    {
        if (i < 10)
            sprintf(acBuf, "caust0%d.tga", i);
        else
            sprintf(acBuf, "caust%d.tga", i);

        m_aspCausticTextures[i] = NiSourceTexture::Create(
            NiApplication::ConvertMediaFilename(acBuf));
    }

    // Create NiRendererExtraData object to hold extra data streams
    NiRendererExtraData* pkDolphinData = NiRendererExtraData::Create(4);

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("Dolphin2.NIF"));
    NiNode* pkNode = (NiNode*)kStream.GetObjectAt(0);
    NiGeometry* pkGeom = (NiGeometry*)pkNode->GetObjectByName("Dolph02");

    NiPoint3* pkVertexData = pkGeom->GetVertices();
    unsigned int uiVertexCount = pkGeom->GetVertexCount();
    bool bResult = pkDolphinData->SetDataBlock(0, (unsigned char*)pkVertexData, 
        uiVertexCount * sizeof(*pkVertexData));

    NiPoint3* pkNormalData = pkGeom->GetNormals();
    bResult = pkDolphinData->SetDataBlock(1, (unsigned char*)pkNormalData, 
        uiVertexCount * sizeof(*pkNormalData));

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("Dolphin3.NIF"));
    pkNode = (NiNode*)kStream.GetObjectAt(0);
    pkGeom = (NiGeometry*)pkNode->GetObjectByName("Dolph03");

    assert (uiVertexCount == pkGeom->GetVertexCount());

    pkVertexData = pkGeom->GetVertices();
    bResult = pkDolphinData->SetDataBlock(2, (unsigned char*)pkVertexData, 
        uiVertexCount * sizeof(*pkVertexData));

    pkNormalData = pkGeom->GetNormals();
    bResult = pkDolphinData->SetDataBlock(3, (unsigned char*)pkNormalData, 
        uiVertexCount * sizeof(*pkNormalData));

    // Map extra data streams
    unsigned int uiBlockSize;
    const unsigned char* pucData = 
        pkDolphinData->GetDataBlock(0, uiBlockSize);
    assert (uiBlockSize == uiVertexCount * sizeof(*pkVertexData));
    bResult = pkDolphinData->SetDataStream(0, (unsigned char*)pucData, 
        NiRendererExtraData::RED_NITYPE_FLOAT3, uiVertexCount, 
        sizeof(*pkVertexData), sizeof(*pkVertexData));

    pucData = pkDolphinData->GetDataBlock(1, uiBlockSize);
    assert (uiBlockSize == uiVertexCount * sizeof(*pkNormalData));
    bResult = pkDolphinData->SetDataStream(1, (unsigned char*)pucData, 
        NiRendererExtraData::RED_NITYPE_FLOAT3, uiVertexCount, 
        sizeof(*pkNormalData), sizeof(*pkNormalData));

    pucData = pkDolphinData->GetDataBlock(2, uiBlockSize);
    assert (uiBlockSize == uiVertexCount * sizeof(*pkNormalData));
    bResult = pkDolphinData->SetDataStream(2, (unsigned char*)pucData, 
        NiRendererExtraData::RED_NITYPE_FLOAT3, uiVertexCount, 
        sizeof(*pkNormalData), sizeof(*pkNormalData));

    pucData = pkDolphinData->GetDataBlock(3, uiBlockSize);
    assert (uiBlockSize == uiVertexCount * sizeof(*pkNormalData));
    bResult = pkDolphinData->SetDataStream(3, (unsigned char*)pucData, 
        NiRendererExtraData::RED_NITYPE_FLOAT3, uiVertexCount, 
        sizeof(*pkNormalData), sizeof(*pkNormalData));

    // Create Ni***PropertyData object to hold NiRendererExtraData
#if defined(_DX8)
    NiDX8PropertyData* pkPropertyData = new NiDX8PropertyData();
#elif defined(_DX9)
    NiDX9PropertyData* pkPropertyData = new NiDX9PropertyData();
#elif defined(_XBOX)
    NiXBoxPropertyData* pkPropertyData = new NiXBoxPropertyData();
#endif
    pkPropertyData->SetExtraData(pkDolphinData);

    // Create NiRendererSpecificProperty object to hold Ni***PropertyData
    NiRendererSpecificProperty* pkRSProp = new NiRendererSpecificProperty();
    pkRSProp->SetRendererData(pkPropertyData);

    // Attach NiRendererSpecificProperty
    m_pkDolphin->AttachProperty(pkRSProp);

    // Manually zero-out texture sets - the DX sample is set up this way, 
    // and I don't know how to model it this way in Max.
    NiPoint2* pkTex = m_pkDolphin->GetTextureSet(0);
    memset(pkTex, 0, uiVertexCount * sizeof(*pkTex));
    // Don't mark as changed - the data hasn't yet been packed

    // Grab ExtraData object for weights 
    m_spWeightsExtraData = 
        (NiFloatsExtraData*)m_pkDolphin->GetExtraData("weights");
    assert (m_spWeightsExtraData);

    // Set diffuse light color
    float afLightDiffuse[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    NiD3DShaderFactory::UpdateGlobalShaderConstant("LightDiffuse",
        sizeof(afLightDiffuse), &afLightDiffuse);

    // Store various texturing properties
    m_pkDolphinTexProp = 
        (NiTexturingProperty*)m_pkDolphin->GetProperty(NiProperty::TEXTURING);
    m_pkSeaFloorTexProp = 
        (NiTexturingProperty*)m_pkSeaFloor->GetProperty(NiProperty::TEXTURING);

    // Scale scene
    m_pkDolphin->SetScale(0.01f);

    // Update scene
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    NiShader* pkShader = m_pkDolphin->GetShader();
    if (NiIsKindOf(NiD3DShader, pkShader))
    {
        m_spText->sprintf("DolphinTween Shader\n"
            "NSF shader using assembly and compiled VS 1.1.");
    }
    else
    {
        return false;
    }

    m_bInitialized = true;
    return true;
}
//---------------------------------------------------------------------------
void DolphinTweenEffect::Shutdown()
{
    m_spWeightsExtraData = 0;

    ShaderEffect::Shutdown();

    delete ms_pkDTEffect;
    ms_pkDTEffect = NULL;
}
//---------------------------------------------------------------------------
void DolphinTweenEffect::UpdateScene(float fTime)
{
    // Manually update dolphin position, as in DolphinVS sample
    float fKickFreq = 2 * fTime;
    float fPhase = fTime / 3;
    float fBlendWeight = sinf(fKickFreq);

    NiMatrix3 kRotZ, kRotY;
    kRotZ.MakeZRotation(cosf(fKickFreq) / 6.0f);
    kRotY.MakeYRotation(-fPhase);
    m_pkDolphin->SetRotate(kRotY * kRotZ);
    m_pkDolphin->SetTranslate(-5.0f * sinf(fPhase), 
        sinf(fKickFreq) * 0.5f, 10.0f - 10.0f * cosf(fPhase));

    // Update weights
    float fWeight1;
    float fWeight2;
    float fWeight3;
    if( fBlendWeight > 0.0f )
    {
        fWeight1 = fabsf(fBlendWeight);
        fWeight2 = 1.0f - fabsf(fBlendWeight);
        fWeight3 = 0.0f;
    }
    else
    {
        fWeight1 = 0.0f;
        fWeight2 = 1.0f - fabsf(fBlendWeight);
        fWeight3 = fabsf(fBlendWeight);
    }

    m_spWeightsExtraData->SetValue(0, fWeight1);
    m_spWeightsExtraData->SetValue(1, fWeight2);
    m_spWeightsExtraData->SetValue(2, fWeight3);

    m_spScene->Update(fTime);

    // Update model-space light direction
    NiPoint3 kWSLightDirection(0.0f, 1.0f, 0.0f);

    NiMatrix3 kWorldRot = m_pkDolphin->GetWorldRotate();
    kWorldRot.Inverse();
    NiPoint3 kMSLightDirection = kWorldRot * kWSLightDirection;

    NiD3DShaderFactory::UpdateGlobalShaderConstant("MSLightDirection",
        sizeof(kMSLightDirection), &kMSLightDirection);

    // Update caustic variables
    float afCaustics[4] = 
        { 0.05f, 0.05f, sinf(fTime) * 0.125f, cosf(fTime) * 0.1f };
    NiD3DShaderFactory::UpdateGlobalShaderConstant("Caustics",
        sizeof(afCaustics), &afCaustics);

    // Update caustic texture
    unsigned int uiTex = 
        ((unsigned int)(fTime * (float)TextureCount)) % TextureCount;

    NiTexture* pkCurrentCausticTexture = m_aspCausticTextures[uiTex];
    m_pkDolphinTexProp->GetDetailMap()->SetTexture(pkCurrentCausticTexture);
    m_pkSeaFloorTexProp->GetDetailMap()->SetTexture(pkCurrentCausticTexture);
}
//---------------------------------------------------------------------------
void DolphinTweenEffect::Enable()
{
    m_spRenderer->SetBackgroundColor(NiColor(0.0f, 0.251f, .502f));

    float fRadius = m_pkDolphin->GetWorldBound().GetRadius();

    // Set camera parameters
    m_spCamera->SetTranslate(0.0f, fRadius, 
        -fRadius * 10.0f);
    NiMatrix3 kRotY;
    kRotY.MakeYRotation(NI_HALF_PI);
    NiMatrix3 kRotX;
    kRotX.MakeXRotation(-0.05f);
    m_spCamera->SetRotate(kRotX * kRotY);
    m_spCamera->Update(0.0f);

    ShaderEffect::Enable();
}
//---------------------------------------------------------------------------
void DolphinTweenEffect::ReloadShader()
{
    // Do stuff here!
}
//---------------------------------------------------------------------------
bool DolphinTweenEffect::RegisterShaderLibrary()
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
bool DolphinTweenEffect::LibraryClassCreate(const char* pcLibFile, 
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
unsigned int DolphinTweenEffect::RunParser(const char* pcLibFile, 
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

#endif //#if defined(_NI_ASM_SHADER_PROGRAM_FORMAT)
