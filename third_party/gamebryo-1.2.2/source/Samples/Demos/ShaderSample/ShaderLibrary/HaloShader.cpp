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
#include "HaloShader.h"
#include "HaloConstants.h"

#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderFactory.h>
#include <NiD3DShaderProgramFactory.h>
#include <NiD3DTimeSyncController.h>
#include <NiBooleanExtraData.h>
#include <NiNode.h>

NiImplementRTTI(HaloShader,NiD3DShader);

const char* const HaloShader::ms_pcAttributeName = "EnableToon";
NiShaderDescPtr HaloShader::ms_spShaderDesc;

//---------------------------------------------------------------------------
HaloShader::HaloShader() :
    m_eMethod(HALOSHADER_HALO),
    m_fEdgeSize(0.5f),
    m_fPulse(0.0f),
    m_kColor(0.9f, 0.9f, 0.0f, 0.0f),
    m_kScaling(0.0f, 0.0f, 0.0f, 0.0f)
{
    // Create the render state group
    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }

    // Enable ZBuffering (disable WBuffering)
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL, true);

    // Skip lighting
    m_pkRenderStateGroup->SetRenderState(D3DRS_LIGHTING, FALSE, true);

    // Turn off fog to prevent accidental fogging from dolphin
    m_pkRenderStateGroup->SetRenderState(D3DRS_FOGENABLE, FALSE);

    // Set the name!
    SetName("HaloShader");
}
//---------------------------------------------------------------------------
HaloShader::~HaloShader()
{
    ResetPasses();
    NiD3DShaderFactory::ReleaseGlobalShaderConstant("HaloScaling");
    NiD3DShaderFactory::ReleaseGlobalShaderConstant("HaloMethod");
}
//---------------------------------------------------------------------------
bool HaloShader::Initialize(NiD3DRenderer* pkRenderer)
{
    if (m_bInitialized)
        return true;

    if (!NiD3DShader::Initialize(pkRenderer))
        return false;

    // Setup the shader declaration
    //  Create the shader declaration instance
#if defined(_DX8)
    m_spShaderDecl = NiDX8ShaderDeclaration::Create(pkRenderer, false, 2);
#elif defined(_DX9)
    m_spShaderDecl = NiDX9ShaderDeclaration::Create(pkRenderer, 2);
#elif defined(_XBOX)
    m_spShaderDecl = NiXBoxShaderDeclaration::Create(pkRenderer, false, 2);
#endif

    assert(m_spShaderDecl);
    //  Set our data entries
    //  POSITION
    m_spShaderDecl->SetEntry(0, 0, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);
    //  NORMAL
    m_spShaderDecl->SetEntry(1, 1, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);

    //  Create the shader...
    if (CreateShaders() == false)
    {
        return false;
    }

    //  Create the textures...
    CreateTextures();

    //  Create the local stages and passes we will use...
    CreateStagesAndPasses();

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::SetupGeometry(NiGeometry* pkGeometry)
{
    // Setup shader constant maps
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex(m_pkD3DRenderer);

        // Projection to clip space
        unsigned int uiDefinedMatrixFlags = 
            NiD3DShaderConstantMapEntry::GetAttributeFlags(
            NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 
            uiDefinedMatrixFlags, 0, CV_WORLDVIEWPROJ_0, 4);

        m_spVertexConstantMap->AddEntry("WorldTranspose", 
            uiDefinedMatrixFlags, 0, CV_WORLD_0, 4);

        // World to model space
        m_spVertexConstantMap->AddEntry("InvWorldView", 
            uiDefinedMatrixFlags, 0, CV_WORLD_IT_0, 4);

        // Set Constants
        unsigned int uiConstantPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeFlags(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;

        //  Light direction
        D3DXVECTOR4 kLightDir(1.0f, 0.0f, -1.0f, 0.0f);
        D3DXVec4Normalize(&kLightDir, &kLightDir);
        m_spVertexConstantMap->AddEntry("Light Direction", 
            uiConstantPoint4Flags, 0, CV_LIGHT_DIRECTION, 1, NULL, 
            sizeof(kLightDir), sizeof(float), &kLightDir, true);

        //  Constant values...
        D3DXVECTOR4 kConstNums(0.0f, 2.0f, 1.0f, 30.0f);
        m_spVertexConstantMap->AddEntry("Constants", 
            uiConstantPoint4Flags, 0, CV_CONSTANTS, 1, NULL, 
            sizeof(kConstNums), sizeof(float), &kConstNums, true);

        //  Set the 'eye'
        D3DXVECTOR4 kEye(0.0f, 0.0f, -150.0f, 0.0f);
        m_spVertexConstantMap->AddEntry("Eye", 
            uiConstantPoint4Flags, 0, CV_EYE, 1, NULL, 
            sizeof(kEye), sizeof(float), &kEye, true);

        // Save pointers to these constants instead of the actual data
        m_spVertexConstantMap->AddEntry("Color", 
            uiConstantPoint4Flags, 0, CV_COLOR, 1, NULL, 
            sizeof(m_kColor), sizeof(float), &m_kColor);

        // Set up a global entry for the scale value
        unsigned int uiGlobalPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeFlags(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;
        m_spVertexConstantMap->AddEntry("HaloScaling", 
            uiGlobalPoint4Flags, 0, CV_SCALING, 1, NULL, 
            sizeof(m_kScaling), sizeof(float), &m_kScaling);

        // Register it w/ the renderer
        NiD3DShaderFactory::RegisterGlobalShaderConstant("HaloScaling",
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4, sizeof(m_kScaling), 
            &m_kScaling);

        // We are also going to use a global to allow for changing the
        // mode
        NiD3DShaderFactory::RegisterGlobalShaderConstant("HaloMethod",
            NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT, 
            sizeof(m_eMethod), &m_eMethod);

        m_spVertexConstantMap->AddEntry("time", 
            NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED, 
            0, -1, 1);
    }

    // We are using time, so attach a time sync controller
    NiD3DTimeSyncController* pkTimeCtrlr = new NiD3DTimeSyncController();
    assert(pkTimeCtrlr);
    pkTimeCtrlr->SetTarget(pkGeometry);

    // Ensure object will be updated by UpdateSelected.
    NiAVObject* pkObject = pkGeometry;
    while (pkObject != NULL)
    {
        pkObject->SetSelectiveUpdate(true);
        pkObject = pkObject->GetParent();
    }

    pkGeometry->UpdateProperties();
    pkGeometry->UpdateEffects();
    pkGeometry->UpdateControllers(0.0f);

    return NiD3DShader::SetupGeometry(pkGeometry);
}
//---------------------------------------------------------------------------
unsigned int HaloShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // See if the method has changed...
    NiBooleanExtraData* pkExtra = 
        (NiBooleanExtraData*)pkGeometry->GetExtraData(ms_pcAttributeName);
    if (pkExtra)
    {
        bool bUseToon = pkExtra->GetValue();
        m_eMethod = (bUseToon ? HALOSHADER_TOON : HALOSHADER_HALO);
    }

    if (m_eMethod == HALOSHADER_TOON)
    {
        m_kColor = D3DXVECTOR4(0.0f, 0.0f, 0.0f, 0.0f);
        m_kScaling = D3DXVECTOR4(0.15f, 0.0f, 0.0f, 0.0f);
        m_kPasses.SetAt(1, m_spToonPass);
    }
    else
    {
        m_kColor = D3DXVECTOR4(0.9f, 0.9f, 0.0f, 0.0f);
        m_kScaling = 
            D3DXVECTOR4(m_fPulse + m_fEdgeSize, 0.0f, 0.0f, 0.0f);
        m_kPasses.SetAt(1, m_spNormPass);

        NiFloatExtraData* pkFloatED = 
            (NiFloatExtraData*)pkGeometry->GetExtraData(
                NiD3DShaderConstantMap::GetTimeExtraDataName());
        if (pkFloatED)
        {
            float fTime = pkFloatED->GetValue();
            m_fPulse = 0.25f * m_fEdgeSize * (float)sin(1.25f * fTime);
            m_kScaling.x = m_fPulse + m_fEdgeSize;

            NiD3DShaderFactory::UpdateGlobalShaderConstant("HaloScaling",
                sizeof(m_kScaling), &m_kScaling);
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
void HaloShader::DestroyRendererData()
{
    m_spHaloVertexShader->DestroyRendererData();
    m_spNormVertexShader->DestroyRendererData();
    m_spToonVertexShader->DestroyRendererData();

    NiD3DShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void HaloShader::RecreateRendererData()
{
    m_spHaloVertexShader->RecreateRendererData();
    m_spNormVertexShader->RecreateRendererData();
    m_spToonVertexShader->RecreateRendererData();

    NiD3DShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
bool HaloShader::CreateStagesAndPasses()
{
    NiD3DPassPtr spHaloPass = NiD3DPass::CreateNewPass();
    m_spToonPass = NiD3DPass::CreateNewPass();
    m_spNormPass = NiD3DPass::CreateNewPass();

    //  Preset the stages
    PresetHaloStages(spHaloPass);
    PresetNormStages(m_spNormPass);
    PresetToonStages(m_spToonPass);

    m_kPasses.SetAt(0, spHaloPass);
    m_kPasses.SetAt(1, m_spNormPass);
    m_uiPassCount = 2;

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::PresetHaloStages(NiD3DPass* pkPass)
{
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(0);
    spStage->SetTexture(NULL);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    pkPass->AppendStage(spStage);

    pkPass->SetVertexShader(m_spHaloVertexShader);
    pkPass->SetRenderState(D3DRS_ZENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    pkPass->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    pkPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::PresetNormStages(NiD3DPass* pkPass)
{
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(0);
    spStage->SetTexture(NULL);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    pkPass->AppendStage(spStage);

    pkPass->SetVertexShader(m_spNormVertexShader);
    pkPass->SetRenderState(D3DRS_ZENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::PresetToonStages(NiD3DPass* pkPass)
{
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(0);
    spStage->SetTexture(m_spShadeTexture);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 0);
    spStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 
        D3DTTFF_DISABLE);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_CLAMP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MAGFILTER, 
        D3DTEXF_POINT);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MINFILTER,
        D3DTEXF_POINT);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MIPFILTER, 
        D3DTEXF_NONE);
    pkPass->AppendStage(spStage);

    pkPass->SetVertexShader(m_spToonVertexShader);
    pkPass->SetRenderState(D3DRS_ZENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::CreateShaders()
{
    m_spHaloVertexShader = 
        NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
#if defined(_XBOX)
        "Halo.xvu",
#else   //if defined(_XBOX)
        "Halo.Vsh",
#endif  //if defined(_XBOX)
        "Halo", NULL, NULL, m_spShaderDecl->GetD3DDeclaration(), 0);

    m_spNormVertexShader = 
        NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
#if defined(_XBOX)
        "NormalTransform.xvu",
#else   //if defined(_XBOX)
        "NormalTransform.Vsh",
#endif  //if defined(_XBOX)
        "NormalTransform", NULL, NULL, m_spShaderDecl->GetD3DDeclaration(), 0);

    m_spToonVertexShader = 
        NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
#if defined(_XBOX)
        "ToonShade.xvu",
#else   //#if defined(_XBOX)
        "ToonShade.Vsh",
#endif  //#if defined(_XBOX)
        "ToonShade", NULL, NULL, m_spShaderDecl->GetD3DDeclaration(), 0);

    return true;
}
//---------------------------------------------------------------------------
bool HaloShader::CreateTextures()
{
    m_spShadeTexture = (NiTexture*)NiSourceTexture::Create(
#if defined(_XBOX)
        "D:\\Data\\64shade.bmp");
#else   //#if defined(_XBOX)
        "../../Data/64shade.bmp");
#endif  //#if defined(_XBOX)

    if (m_spShadeTexture == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
NiShaderDesc* HaloShader::GetShaderDesc()
{
    if (ms_spShaderDesc == NULL)
    {
        ms_spShaderDesc = new NiShaderDesc();
        assert(ms_spShaderDesc);

        ms_spShaderDesc->SetName("Halo");
        ms_spShaderDesc->SetDescription("Halo programmatic shader");

        ms_spShaderDesc->SetNumberOfImplementations(1);

        // Add attribute for selecting Halo/Toon method
        NiShaderAttributeDesc* pkDesc = new NiShaderAttributeDesc;
        pkDesc->SetName(ms_pcAttributeName);
        pkDesc->SetType(NiShaderAttributeDesc::ATTRIB_TYPE_BOOL);
        pkDesc->SetHidden(false);
        pkDesc->SetValue_Bool(false);

        ms_spShaderDesc->AddAttribute(pkDesc);

        // Add requirements
        NiShaderRequirementDesc* pkReq = new NiShaderRequirementDesc;
        assert(pkReq);
        pkReq->AddPixelShaderVersion(D3DPS_VERSION(0,0));
        pkReq->AddVertexShaderVersion(D3DVS_VERSION(1,1));
        pkReq->AddUserDefinedVersion(D3DVS_VERSION(0,0));
        // Works on all platforms (but Xbox at the moment)
        pkReq->SetPlatformDX8(true);
        pkReq->SetPlatformDX9(true);
        pkReq->SetPlatformXbox(false);
        // No matrix palette skinned objects
        pkReq->SetBonesPerPartition(0);
        // No tangent space data required
        pkReq->SetBinormalTangentMethod(NiGeometryData::NBT_METHOD_NONE);

        ms_spShaderDesc->AddPixelShaderVersion(
            pkReq->GetMinPixelShaderVersion());
        ms_spShaderDesc->AddPixelShaderVersion(
            pkReq->GetMaxPixelShaderVersion());
        ms_spShaderDesc->AddVertexShaderVersion(
            pkReq->GetMinVertexShaderVersion());
        ms_spShaderDesc->AddVertexShaderVersion(
            pkReq->GetMaxVertexShaderVersion());
        ms_spShaderDesc->AddUserDefinedVersion(
            pkReq->GetMinUserDefinedVersion());
        ms_spShaderDesc->AddUserDefinedVersion(
            pkReq->GetMaxUserDefinedVersion());
        ms_spShaderDesc->AddPlatformFlags(pkReq->GetPlatformFlags());

        ms_spShaderDesc->SetBonesPerPartition(
            pkReq->GetBonesPerPartition());
        ms_spShaderDesc->SetBinormalTangentMethod(
            pkReq->GetBinormalTangentMethod());

        ms_spShaderDesc->SetImplementationDescription(0, pkReq);
    }
    return ms_spShaderDesc;
}
//---------------------------------------------------------------------------
void HaloShader::DestroyShaderDesc()
{
    ms_spShaderDesc = NULL;
}
//---------------------------------------------------------------------------
