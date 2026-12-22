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
#include "TextureBlendShader.h"

#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderDeclaration.h>
#include <NiD3DShaderProgramFactory.h>
#include "NiD3DRendererEffectUtil.h"

#include <NiPointLight.h>
#include <NiAmbientLight.h>
#include <NiMaterialProperty.h>

NiImplementRTTI(TextureBlendShader,BaseShader);

//#define USE_INTERP
//---------------------------------------------------------------------------
TextureBlendShader::TextureBlendShader(NiD3DRenderer* pkRenderer, 
    NiD3DShaderDeclaration* pkShaderDecl) :
    BaseShader(pkRenderer, pkShaderDecl)
{
    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }
    m_pkRenderStateGroup->SetRenderState(D3DRS_LIGHTING, FALSE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_SPECULARENABLE, TRUE, true);
}
//---------------------------------------------------------------------------
TextureBlendShader::~TextureBlendShader()
{
    ResetPasses();

    m_spDarkStage = 0;
}
//---------------------------------------------------------------------------
unsigned int TextureBlendShader::PreProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // NiD3DShader::PreProcessPipeline does not update render states - do so
    m_pkD3DRenderState->UpdateRenderState(pkState);

    // Do this here instead of in SetupGeometry because updated properties,
    // effects, and transforms are needed.

    // Setup shader constant maps
    if (m_spVertexConstantMap == NULL)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex(m_pkD3DRenderer);

        // Projection to clip space
        unsigned int uiDefinedMatrixFlags = 
            NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 
            uiDefinedMatrixFlags, 0, 0, 4);

        // Set Constants
        unsigned int uiConstantPoint3Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT3) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;
        D3DXVECTOR3 kConstants(0.0f, 1.0f, 0.0f);
        m_spVertexConstantMap->AddEntry("Constant", 
            uiConstantPoint3Flags, 0, 4, 1, NULL, sizeof(D3DXVECTOR3), 
            sizeof(float), &kConstants, true);

        unsigned int uiConstantPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;
        D3DXVECTOR4 kTexturesVisible(1.0f, 1.0f, 1.0f, 1.0f);
        m_spVertexConstantMap->AddEntry("TexturesVisible", 
            uiConstantPoint4Flags, 0, 50, 1, NULL, sizeof(D3DXVECTOR4), 
            sizeof(float), &kTexturesVisible, true);

        // Set the default material color
        const NiMaterialProperty* pkMaterial = pkState->GetMaterial();
        NiColor kDiffuseColor = pkMaterial->GetDiffuseColor();
        D3DXVECTOR3 kMaterialColor(
            kDiffuseColor.r, kDiffuseColor.g, kDiffuseColor.b);

        m_spVertexConstantMap->AddEntry("MaterialColor", 
            uiConstantPoint3Flags, 0, 6, 1, NULL, sizeof(D3DXVECTOR3), 
            sizeof(float), &kMaterialColor, true);

        // Set the lights
        D3DXVECTOR3 kAmbientColor(0.0f, 0.0f, 0.0f);
        D3DXVECTOR3 akLightDirection[8];
        D3DXVECTOR3 akLightColor[8];
        D3DXVECTOR3 akLightAttenuation[8];

        // Compute the matrix set
        D3DXMATRIX kMatView = m_pkD3DRenderer->GetD3DView();
        D3DXMATRIX kMatProj = m_pkD3DRenderer->GetD3DProj();

        D3DXMATRIX kMatWorld;
        kMatWorld._11 = kWorld.m_Rotate.GetEntry(0,0) * kWorld.m_fScale;
        kMatWorld._12 = kWorld.m_Rotate.GetEntry(1,0) * kWorld.m_fScale;
        kMatWorld._13 = kWorld.m_Rotate.GetEntry(2,0) * kWorld.m_fScale;
        kMatWorld._21 = kWorld.m_Rotate.GetEntry(0,1) * kWorld.m_fScale;
        kMatWorld._22 = kWorld.m_Rotate.GetEntry(1,1) * kWorld.m_fScale;
        kMatWorld._23 = kWorld.m_Rotate.GetEntry(2,1) * kWorld.m_fScale;
        kMatWorld._31 = kWorld.m_Rotate.GetEntry(0,2) * kWorld.m_fScale;
        kMatWorld._32 = kWorld.m_Rotate.GetEntry(1,2) * kWorld.m_fScale;
        kMatWorld._33 = kWorld.m_Rotate.GetEntry(2,2) * kWorld.m_fScale;

        kMatWorld._41 = kWorld.m_Translate.x;
        kMatWorld._42 = kWorld.m_Translate.y;
        kMatWorld._43 = kWorld.m_Translate.z;

        kMatWorld._14 = 0.0f;
        kMatWorld._24 = 0.0f;
        kMatWorld._34 = 0.0f;
        kMatWorld._44 = 1.0f;

        D3DXMATRIX matTemp;
        D3DXMatrixMultiply(&matTemp, &kMatWorld, &kMatView);
        D3DXMATRIX kMatWorldViewProj;
        D3DXMatrixMultiply(&kMatWorldViewProj, &matTemp, &kMatProj);
        D3DXMATRIX kMatWorldView;
        D3DXMatrixMultiply(&kMatWorldView, &kMatWorld, &kMatView);
        
        // Create a 3x3 inverse of the worldview for the normal transformation 
        // (we transpose it as we load it into the constant store)
        D3DXMATRIX matInvWorld;
        D3DXMatrixInverse(&matInvWorld, NULL, &kMatWorld);

        unsigned int uiLightIndex = 0;

        NiDynEffectStateIter kIter = pkEffects->GetLightHeadPos();

        NiLight* pkLight = pkEffects->GetNextLight(kIter);

        while (pkLight)
        {
            if (NiIsKindOf(NiAmbientLight, pkLight))
            {
                // Set the ambient color
                NiColor kColor = pkLight->GetAmbientColor();
                kAmbientColor.x += kColor.r;
                kAmbientColor.y += kColor.g;
                kAmbientColor.z += kColor.b;
            }
            else
            {
                // Set the transform
                NiPoint3 kLoc = pkLight->GetWorldTranslate();
                akLightDirection[uiLightIndex].x = kLoc.x;
                akLightDirection[uiLightIndex].y = kLoc.y;
                akLightDirection[uiLightIndex].z = kLoc.z;

                D3DXVec3TransformCoord(&akLightDirection[uiLightIndex], 
                    &akLightDirection[uiLightIndex], &matInvWorld);
                
                // Set the diffuse color
                float fDimmer = pkLight->GetDimmer();
                NiColor kColor = pkLight->GetDiffuseColor();
                akLightColor[uiLightIndex].x = kColor.r * fDimmer;
                akLightColor[uiLightIndex].y = kColor.g * fDimmer;
                akLightColor[uiLightIndex].z = kColor.b * fDimmer;

                // Set the attenuation
                if (NiIsKindOf(NiPointLight, pkLight))
                {
                    // If this is a point light, set the REAL attenuation
                    NiPointLight* pkPtLight = (NiPointLight*) pkLight;
                    akLightAttenuation[uiLightIndex].x = 
                        pkPtLight->GetConstantAttenuation();
                    akLightAttenuation[uiLightIndex].y = 
                        pkPtLight->GetLinearAttenuation();
                    akLightAttenuation[uiLightIndex].z = 
                        pkPtLight->GetQuadraticAttenuation();
                }
                else
                {
                    // Set the attenuation constants for a directional light
                    akLightAttenuation[uiLightIndex].x = 1.0f;
                    akLightAttenuation[uiLightIndex].y = 0.0f;
                    akLightAttenuation[uiLightIndex].z = 0.0f;
                }

                uiLightIndex++;
            }
            pkLight = pkEffects->GetNextLight(kIter);
        }
        assert (uiLightIndex == 8);

        m_spVertexConstantMap->AddEntry("AmbientColor", 
            uiConstantPoint3Flags, 0, 5, 1, NULL, sizeof(D3DXVECTOR3), 
            sizeof(float), &kAmbientColor, true);

        char acBuf[20];
        unsigned int uiIndex = 7;
        for (unsigned int i = 0; i < uiLightIndex; i++)
        {
            sprintf(acBuf, "LightDirection%d", i);
            m_spVertexConstantMap->AddEntry(acBuf, uiConstantPoint3Flags, 0, 
                uiIndex++, 1, NULL, sizeof(D3DXVECTOR3), sizeof(float), 
                &akLightDirection[i], true);

            sprintf(acBuf, "LightColor%d", i);
            m_spVertexConstantMap->AddEntry(acBuf, uiConstantPoint3Flags, 0, 
                uiIndex++, 1, NULL, sizeof(D3DXVECTOR3), sizeof(float), 
                &akLightColor[i], true);

            sprintf(acBuf, "LightAttenuation%d", i);
            m_spVertexConstantMap->AddEntry(acBuf, uiConstantPoint3Flags, 0, 
                uiIndex++, 1, NULL, sizeof(D3DXVECTOR3), sizeof(float), 
                &akLightAttenuation[i], true);
        }
        assert (uiIndex == 31);
    }

    if (m_spPixelConstantMap == NULL)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel(m_pkD3DRenderer);

        unsigned int uiConstantPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;

        D3DXVECTOR4 kOnlyRed(1.0f, 0.0f, 0.0f, 0.0f);
        m_spPixelConstantMap->AddConstantEntry("Red", uiConstantPoint4Flags, 
            0, 1, 1, NULL, sizeof(D3DXVECTOR4), sizeof(float), &kOnlyRed);
        D3DXVECTOR4 kOnlyGreen(0.0f, 1.0f, 0.0f, 0.0f);
        m_spPixelConstantMap->AddConstantEntry("Green", uiConstantPoint4Flags, 
            0, 2, 1, NULL, sizeof(D3DXVECTOR4), sizeof(float), &kOnlyGreen);
        D3DXVECTOR4 kOnlyBlue(0.0f, 0.0f, 1.0f, 0.0f);
        m_spPixelConstantMap->AddConstantEntry("Blue", uiConstantPoint4Flags,
            0, 3, 1, NULL, sizeof(D3DXVECTOR4), sizeof(float), &kOnlyBlue);
        D3DXVECTOR4 kOnlyAlpha(0.0f, 0.0f, 0.0f, 1.0f);
        m_spPixelConstantMap->AddConstantEntry("Alpha", uiConstantPoint4Flags,
            0, 4, 1, NULL, sizeof(D3DXVECTOR4), sizeof(float), &kOnlyAlpha);
    }

    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int TextureBlendShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    //  Now, we will create our passes according to the users desired effects
    //  Add it to the pass, and set the pass in the current array...

    //  Get the shade map
    NiTexturingProperty* pkProperty = pkState->GetTexturing();
    
    NiTexture* pkTexture = NULL;
    NiTexturingProperty::Map* pkMap = NULL;
    NiTexturingProperty::Map* pkBaseMap = NULL;

    bool bHasDarkMap = false;
    NiD3DPass* pkPass = m_kPasses.GetAt(0);
    if (pkProperty)
    {     
        // Begin t0
        pkBaseMap = pkProperty->GetBaseMap();
        assert (pkBaseMap);

        pkTexture = pkBaseMap->GetTexture();
        assert (pkTexture);

        NiD3DTextureStage* pkStage = pkPass->GetStage(0);
        pkStage->SetTexture(pkTexture);
        SetTextureMode(pkBaseMap, pkStage);
        // End t0


        // Begin t1
        pkMap = pkProperty->GetDetailMap();
        assert (pkMap);

        pkTexture = pkMap->GetTexture();
        assert (pkTexture);        

        pkStage = pkPass->GetStage(1);
        pkStage->SetTexture(pkTexture);
        SetTextureMode(pkMap, pkStage);
        // End t1

        // Begin t2
        pkMap = pkProperty->GetDecalMap(0);
        assert (pkMap);

        pkTexture = pkMap->GetTexture();
        assert (pkTexture);        
    
        pkStage = pkPass->GetStage(2);
        pkStage->SetTexture(pkTexture);
        SetTextureMode(pkMap, pkStage);
        // End t2

        // Begin t3, which is the dark map
        pkMap = pkProperty->GetDarkMap();
        if (pkMap)
        {
            pkTexture = pkMap->GetTexture();
            assert (pkTexture);
            bHasDarkMap = true;
            pkStage = pkPass->GetStage(3);
            pkStage->SetTexture(pkTexture);
            SetTextureMode(pkMap, pkStage);
        }
        else
        {
            bHasDarkMap = false;
        }
        
        // End t3
    }
    else
    {
        assert(false);
    }

    //  Now, we will create our passes according to the users desired effects
    //  Add it to the pass, and set the pass in the current array...
    
    if (bHasDarkMap)
    {
        pkPass->SetStage(3, m_spDarkStage);
        pkPass->SetPixelShader(m_spPixelShaderDarkMap);
    }
    else
    {
        pkPass->SetStage(3, 0);
          pkPass->SetPixelShader(m_spPixelShader);
    }

    m_spCurrentPass = NULL;
   
    return 0;
}
//---------------------------------------------------------------------------
bool TextureBlendShader::CreateStagesAndPasses()
{
    NiD3DPassPtr spPass = NiD3DPass::CreateNewPass();
    assert(spPass != NULL);
    spPass->SetVertexShader(m_spVertexShader);

    m_kPasses.SetAt(0, spPass);
    m_uiPassCount = 1;

    //  Preset the stages
    PresetStages(spPass);
    return true;
}
//---------------------------------------------------------------------------
bool TextureBlendShader::PresetStages(NiD3DPass* pkPass)
{
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();

    spStage->SetStage(0);
    spStage->SetTexture(NULL);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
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
        D3DTEXF_LINEAR);
    pkPass->SetStage(0, spStage);

    spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(1);
    spStage->SetTexture(NULL);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_MODULATE);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_CURRENT);
    spStage->SetStageState(D3DTSS_COLORARG2, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 1);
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
        D3DTEXF_LINEAR);
    pkPass->SetStage(1, spStage);

    spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetStage(2);
    spStage->SetTexture(NULL);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_MODULATE);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_CURRENT);
    spStage->SetStageState(D3DTSS_COLORARG2, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 2);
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
        D3DTEXF_LINEAR);
    pkPass->SetStage(2, spStage);

    m_spDarkStage = NiD3DTextureStage::CreateNewStage();
    m_spDarkStage->SetStage(3);
    m_spDarkStage->SetTexture(NULL);
    m_spDarkStage->SetStageState(D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_spDarkStage->SetStageState(D3DTSS_COLORARG1, D3DTA_CURRENT);
    m_spDarkStage->SetStageState(D3DTSS_COLORARG2, D3DTA_TEXTURE);
    m_spDarkStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    m_spDarkStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    m_spDarkStage->SetStageState(D3DTSS_TEXCOORDINDEX, 3);
    m_spDarkStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 
        D3DTTFF_DISABLE);
    m_spDarkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_MIRROR);
    m_spDarkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    m_spDarkStage->SetSamplerState(NiD3DRenderState::NISAMP_MAGFILTER, 
        D3DTEXF_LINEAR);
    m_spDarkStage->SetSamplerState(NiD3DRenderState::NISAMP_MINFILTER, 
        D3DTEXF_LINEAR);
    m_spDarkStage->SetSamplerState(NiD3DRenderState::NISAMP_MIPFILTER, 
        D3DTEXF_LINEAR);

    return true;
}
//---------------------------------------------------------------------------
bool TextureBlendShader::CreateShaders(NiD3DRenderer* pD3DDevice8)
{
    //  Create the Texture Blend pixel shader
    char acPath[1024];
#if defined(_XBOX)
    GeneratePath(acPath, "Shaders\\TextureBlend_Xbox.xpu");
#else   //#if defined(_XBOX)
    GeneratePath(acPath, "Shaders\\TextureBlend.psh");
#endif  //#if defined(_XBOX)

    m_spPixelShader = NiD3DShaderProgramFactory::CreatePixelShaderFromFile(
        acPath, "TextureBlend", 0, 0);
    if (m_spPixelShader == NULL)
        return false;

    //  Create the Texture Blend vertex shader
#if defined(_DX8)
    GeneratePath(acPath, "Shaders\\TextureBlend_DX8.vsh");
#elif defined(_DX9)
    GeneratePath(acPath, "Shaders\\TextureBlend_DX9.vsh");
#elif defined(_XBOX)
    GeneratePath(acPath, "Shaders\\TextureBlend.xvu");
#endif
    m_spVertexShader = NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
        acPath, "TextureBlend", 0, 0, m_spShaderDecl->GetD3DDeclaration(), 0);
    if (m_spVertexShader == NULL)
        return false;

    //  Create the DarkMap Texture Blend pixel shader
#if defined(_XBOX)
    GeneratePath(acPath, "Shaders\\TextureBlendDarkMap_Xbox.xpu");
#else   //#if defined(_XBOX)
    GeneratePath(acPath, "Shaders\\TextureBlendDarkMap.psh");
#endif  //#if defined(_XBOX)

    m_spPixelShaderDarkMap = 
        NiD3DShaderProgramFactory::CreatePixelShaderFromFile(acPath, 
            "TextureBlendDarkMap", 0, 0);
    if (m_spPixelShaderDarkMap == NULL)
        return false;

    // Handle case where this is not the first time these are created
    if (m_spPixelShader->GetShaderHandle() == NULL)
        m_spPixelShader->RecreateRendererData();
    if (m_spVertexShader->GetShaderHandle() == NULL)
    {
        m_spVertexShader->RecreateRendererData();
    }

    return true;
}
//---------------------------------------------------------------------------
bool TextureBlendShader::CreateTextures()
{
    return true;
}
//---------------------------------------------------------------------------
void TextureBlendShader::DestroyRendererData()
{
    m_spPixelShader->DestroyRendererData();
    m_spVertexShader->DestroyRendererData();
    m_spPixelShaderDarkMap->DestroyRendererData();
    BaseShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void TextureBlendShader::RecreateRendererData()
{
    m_spPixelShader->RecreateRendererData();
    m_spVertexShader->RecreateRendererData();
    m_spPixelShaderDarkMap->RecreateRendererData();
    BaseShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
void TextureBlendShader::SetTextureMode(NiTexturingProperty::Map* pkMap, 
    NiD3DTextureStage* pkStage)
{
    if (!pkMap || !pkStage)
        return;

    NiTexturingProperty::ClampMode eClamp = pkMap->GetClampMode();

    switch (eClamp)
    {
    default:
    case NiTexturingProperty::CLAMP_S_CLAMP_T:
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
            D3DTADDRESS_CLAMP);
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
            D3DTADDRESS_CLAMP);
        break;
    case NiTexturingProperty::CLAMP_S_WRAP_T:
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
            D3DTADDRESS_CLAMP);
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
            D3DTADDRESS_WRAP);
        break;
    case NiTexturingProperty::WRAP_S_CLAMP_T:
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
            D3DTADDRESS_WRAP);
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
            D3DTADDRESS_CLAMP);
        break;
    case NiTexturingProperty::WRAP_S_WRAP_T:
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
            D3DTADDRESS_WRAP);
        pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
            D3DTADDRESS_WRAP);
        break;        
    };
}
//---------------------------------------------------------------------------
