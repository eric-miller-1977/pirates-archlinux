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
#include "AnisoShader.h"
#include <NiD3DShaderProgramFactory.h>

NiImplementRTTI(AnisoShader,NiD3DShader);

NiShaderDescPtr AnisoShader::ms_spShaderDesc;

//---------------------------------------------------------------------------
AnisoShader::AnisoShader()
{
    //  Disable W Buffering!
    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL, true);

    // Skip lighting
    m_pkRenderStateGroup->SetRenderState(D3DRS_LIGHTING, FALSE, true);

    // Turn off fog to prevent accidental fogging from dolphin
    m_pkRenderStateGroup->SetRenderState(D3DRS_FOGENABLE, FALSE);

    // No alpha blending
    m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE, 
        true);

    // Set the name!
    SetName("AnisoShader");
}
//---------------------------------------------------------------------------
AnisoShader::~AnisoShader()
{
    ResetPasses();
}
//---------------------------------------------------------------------------
bool AnisoShader::Initialize(NiD3DRenderer* pkRenderer)
{
    if (m_bInitialized)
        return true;

    if (!NiD3DShader::Initialize(pkRenderer))
        return false;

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
    m_spShaderDecl->SetEntry(1, 3, 
        NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL,
        NiD3DShaderDeclaration::SPTYPE_FLOAT3);

    //  Create the shader...
    if (!CreateShaders())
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
bool AnisoShader::SetupGeometry(NiGeometry* pkGeometry)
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
            uiDefinedMatrixFlags, 0, 0, 4);

        m_spVertexConstantMap->AddEntry("InvWorldView", 
            uiDefinedMatrixFlags, 0, 5, 4);

        // World to model space
        m_spVertexConstantMap->AddEntry("WorldTranspose", 
            uiDefinedMatrixFlags, 0, 11, 4);

        // Set Constants
        unsigned int uiConstantPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeFlags(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;

        D3DXVECTOR4 kLightDir(1.0f, 0.0f, -1.0f, 0.0f);
        D3DXVec4Normalize(&kLightDir, &kLightDir);
        m_spVertexConstantMap->AddEntry("LightDirection", 
            uiConstantPoint4Flags, 0, 4, 1, NULL, sizeof(kLightDir), 
            sizeof(float), &kLightDir, true);

        D3DXVECTOR4 kConstNums(0.0f, 0.5f, 1.0f,-1.0f);
        m_spVertexConstantMap->AddEntry("Constants", 
            uiConstantPoint4Flags, 0, 9, 1, NULL, sizeof(kConstNums), 
            sizeof(float), &kConstNums, true);

        D3DXVECTOR4 kEye(-15.0f, 0.0f, 0.0f, 0.0f);
        m_spVertexConstantMap->AddEntry("Eye", 
            uiConstantPoint4Flags, 0, 10, 1, NULL, sizeof(kEye), 
            sizeof(float), &kEye, true);
    }

    return NiD3DShader::SetupGeometry(pkGeometry);
}
//---------------------------------------------------------------------------
unsigned int AnisoShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Do nothing; passes already set up
    return 0;
}
//---------------------------------------------------------------------------
void AnisoShader::DestroyRendererData()
{
    m_spVertexShader->DestroyRendererData();

    NiD3DShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void AnisoShader::RecreateRendererData()
{
    m_spVertexShader->RecreateRendererData();

    NiD3DShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
bool AnisoShader::CreateStagesAndPasses()
{
    NiD3DPassPtr spPass = NiD3DPass::CreateNewPass();
    assert(spPass);

    //  Preset the stages
    PresetAnisoStages(spPass);

    m_kPasses.SetAt(0, spPass);
    m_uiPassCount = 1;

    return true;
}
//---------------------------------------------------------------------------
bool AnisoShader::PresetAnisoStages(NiD3DPass* pkPass)
{
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(0);
    spStage->SetTexture(m_spShadeTexture);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_MODULATE4X);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_COLORARG2, 
        D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 0);
    spStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);

    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_MIRROR);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MAGFILTER, 
        D3DTEXF_LINEAR);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MINFILTER, 
        D3DTEXF_LINEAR);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MIPFILTER, 
        D3DTEXF_NONE);
    pkPass->AppendStage(spStage);

    pkPass->SetVertexShader(m_spVertexShader);

    return true;
}
//---------------------------------------------------------------------------
bool AnisoShader::CreateShaders()
{
    if (m_spShaderDecl == NULL)
        return false;

    m_spVertexShader = NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
#if defined(_XBOX)
        "Aniso.xvu",
#else   //#if defined(_XBOX)
        "Aniso.vsh",
#endif  //#if defined(_XBOX)
        "Aniso", NULL, NULL, m_spShaderDecl->GetD3DDeclaration(), 0);

    return (m_spVertexShader != NULL);
}
//---------------------------------------------------------------------------
bool AnisoShader::CreateTextures()
{
    m_spShadeTexture = (NiTexture*)NiSourceTexture::Create(
#if defined(_XBOX)
        "D:\\Data\\Aniso2.tga");
#else   //#if defined(_XBOX)
        "../../Data/Aniso2.tga");
#endif  //#if defined(_XBOX)

    if (m_spShadeTexture == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
NiShaderDesc* AnisoShader::GetShaderDesc()
{
    if (ms_spShaderDesc == NULL)
    {
        ms_spShaderDesc = new NiShaderDesc();
        assert(ms_spShaderDesc);

        ms_spShaderDesc->SetName("Aniso");
        ms_spShaderDesc->SetDescription("Anisotropic programmatic shader");

        ms_spShaderDesc->SetNumberOfImplementations(1);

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
void AnisoShader::DestroyShaderDesc()
{
    ms_spShaderDesc = NULL;
}
//---------------------------------------------------------------------------
