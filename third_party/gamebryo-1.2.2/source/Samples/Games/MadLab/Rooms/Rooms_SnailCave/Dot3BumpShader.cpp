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
#include "Dot3BumpShader.h"
#include <NiD3DRendererHeaders.h>
#include <NiD3DPass.h>
#include <NiD3DShaderProgramFactory.h>
#if defined(_DX8)
#include <NiDX8SourceTextureData.h>
#elif defined(_DX9)
#include <NiDX9SourceTextureData.h>
#elif defined(_XBOX)
#include <NiXBoxSourceTextureData.h>
#endif
#include "NiD3DRendererEffectUtil.h"
#include "NiD3DShaderFactory.h"

#include <NiSystem.h>
#include <NiMaterialProperty.h>

NiImplementRTTI(Dot3BumpShader,BaseShader);

//---------------------------------------------------------------------------
Dot3BumpShader::Dot3BumpShader(NiD3DRenderer* pkRenderer,
    NiD3DShaderDeclaration* pkShaderDecl) : 
    BaseShader(pkRenderer, pkShaderDecl),
    m_kDefaultPtLightPos(99.0f, 3.0f, -2.75f),
    m_pkPtLightPosition(NULL)
{
    //  Bump the size of our pass array, as we now it can have up to 4.
    m_kPasses.SetSize(4);

    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }
    m_pkRenderStateGroup->SetRenderState(D3DRS_LIGHTING, FALSE, true);
}
//---------------------------------------------------------------------------
Dot3BumpShader::~Dot3BumpShader()
{
    ResetPasses();
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::SetupGeometry(NiGeometry* pkGeometry)
{
    // Setup shader constant maps
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex(m_pkD3DRenderer);

        // Projection to clip space
        unsigned int uiDefinedMatrixFlags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 
            uiDefinedMatrixFlags, 0, 4, 4);

        // World to model space
        m_spVertexConstantMap->AddEntry("InvWorldTranspose", 
            uiDefinedMatrixFlags, 0, 0, 4);

        // Set Constants
        unsigned int uiGlobalPoint3Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT3) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;

        NiD3DShaderFactory* pkFactory = 
            (NiD3DShaderFactory*)NiD3DShaderFactory::GetInstance();

        unsigned int uiGlobalPoint4Flags = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4) | 
            NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;

        D3DXVECTOR4 kInitialLoc(99.0f, 3.0f, -2.75f, 1.0f);
        const char* const pcPtName = "PointLightPos";
        NiD3DShaderFactory::RegisterGlobalShaderConstant(pcPtName, 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4),
            sizeof(D3DXVECTOR4), &kInitialLoc);
        m_pkPtLightPosition = 
            pkFactory->GetGlobalShaderConstantEntry(pcPtName);
        m_spVertexConstantMap->AddEntry(pcPtName, 
            uiGlobalPoint3Flags, 0, 11, 1, NULL, 
            m_pkPtLightPosition->GetDataSize(), 
            m_pkPtLightPosition->GetDataSize(), 
            m_pkPtLightPosition->GetDataSource());
    }

    return BaseShader::SetupGeometry(pkGeometry);
}
//---------------------------------------------------------------------------
unsigned int Dot3BumpShader::PreProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // NiD3DShader::PreProcessPipeline does not update render states - do so
    m_pkD3DRenderState->UpdateRenderState(pkState);

    // Update the lights
    NiPoint3 kNiPtLightPos;
    if (m_spPtLight != NULL)
        kNiPtLightPos = m_spPtLight->GetWorldTranslate();
    else
        kNiPtLightPos = m_kDefaultPtLightPos;

    D3DXVECTOR4 kPtLightPos;
    kPtLightPos.x = kNiPtLightPos.x;
    kPtLightPos.y = kNiPtLightPos.y;
    kPtLightPos.z = kNiPtLightPos.z;
    kPtLightPos.w = 1.0f;

    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        m_pkPtLightPosition->GetKey(), m_pkPtLightPosition->GetDataSize(),
        &kPtLightPos);

    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int Dot3BumpShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    //  Clear out values from the last run...
    ResetPasses();

    // Render the bumps lit by the point light. This normalizes the
    // normal from the normal map, by dotproducting it with the
    // normalization cubemap
    if (m_spPtLight != NULL)
    {
        NiColor kColor = m_spPtLight->GetDiffuseColor() * 
            m_spPtLight->GetDimmer();

        unsigned int uiPtLightColor = ConvertColorToInt(kColor);
        m_spPointLightPass->SetRenderState(D3DRS_TEXTUREFACTOR, uiPtLightColor);

        m_kPasses.SetAt(m_uiPassCount, m_spPointLightPass);
        m_uiPassCount++;

        if (m_uiPassCount == 1)
        {
            // No alpha on first pass
        }
        else
        {
            m_spPointLightPass->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        }
    }

    // Finally, render the object with the base texture
    unsigned int uiColor = 0xFFFFFFFF;
        
    NiMaterialProperty* pkMaterial = pkState->GetMaterial();
    if (pkMaterial)
        uiColor = ConvertColorToInt(pkMaterial->GetDiffuseColor());
    m_spBaseMapPass->SetRenderState(D3DRS_TEXTUREFACTOR, uiColor);

    m_kPasses.SetAt(m_uiPassCount, m_spBaseMapPass);
    m_uiPassCount++;

    if (m_uiPassCount == 1)
    {
        // No alpha on first pass
        m_spBaseMapPass->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    }
    else
    {
        m_spBaseMapPass->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    }

    return 0;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::CreateStagesAndPasses()
{
    m_spPointLightPass = NiD3DPass::CreateNewPass();
    m_spBaseMapPass = NiD3DPass::CreateNewPass();

    //  Preset the stages
    PresetPointStages(m_spPointLightPass);
    PresetBaseStages(m_spBaseMapPass);

    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::PresetPointStages(NiD3DPass* pkPass)
{
    //  Point stages go in 'pass' 2
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();

    spStage->SetStage(0);
    spStage->SetTexture(m_spBumpTexture);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 0);
    spStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_WRAP);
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
    spStage->SetTexture(m_spCubeMap);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_DOTPRODUCT3);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_CURRENT);
    spStage->SetStageState(D3DTSS_COLORARG2, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 1);
    spStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSW, 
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
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_MODULATE);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_CURRENT);
    spStage->SetStageState(D3DTSS_COLORARG2, D3DTA_TFACTOR);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_CURRENT);
    pkPass->SetStage(2, spStage);

    pkPass->SetVertexShader(m_spVertexShader);
    pkPass->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::PresetBaseStages(NiD3DPass* pkPass)
{
    //  Base stages go in 'pass' 3
    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();

    spStage->SetStage(0);
    spStage->SetTexture(m_spBaseTexture);
    spStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    spStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    spStage->SetStageState(D3DTSS_TEXCOORDINDEX, 0);
    spStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MAGFILTER, 
        D3DTEXF_LINEAR);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MINFILTER,
        D3DTEXF_LINEAR);
    spStage->SetSamplerState(NiD3DRenderState::NISAMP_MIPFILTER, 
        D3DTEXF_LINEAR);
    pkPass->SetStage(0, spStage);

    pkPass->SetVertexShader(m_spVertexShader);
    pkPass->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    pkPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
    pkPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);

    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::CreateShaders(NiD3DRenderer* pkD3DRenderer)
{
    //  Create the Texture Blend vertex shader
    char acPath[1024];
#if defined(_DX8)
    GeneratePath(acPath, "Shaders\\PPLight_DX8.Vsh");
#elif defined(_DX9)
    GeneratePath(acPath, "Shaders\\PPLight_DX9.Vsh");
#elif defined(_XBOX)
    GeneratePath(acPath, "Shaders\\PPLight.xvu");
#endif

    m_spVertexShader = NiD3DShaderProgramFactory::CreateVertexShaderFromFile(
        acPath, "PPLight", 0, 0, m_spShaderDecl->GetD3DDeclaration(), 0);
    if (m_spVertexShader == NULL)
        return false;

    // Handle case where this is not the first time these are created
    if (m_spVertexShader->GetShaderHandle() == NULL)
    {
        m_spVertexShader->RecreateRendererData();
    }
    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::CreateTextures()
{
    CreateNormalizationCubeMap(256);
    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::ConvertBumpToNormalMap(NiSourceTexture* pkTexture)
{
    if (pkTexture == NULL)
        return false;
    
    // Compute the normal map from the gray scale texture
#if defined(_DX8)
    NiDX8SourceTextureData* pkSTData = (NiDX8SourceTextureData*)
        (pkTexture->GetRendererData());

    LPDIRECT3DTEXTURE8 pkD3DTexture = 
        (LPDIRECT3DTEXTURE8)(pkSTData->GetD3DTexture());
#elif defined(_DX9)
    NiDX9SourceTextureData* pkSTData = (NiDX9SourceTextureData*)
        (pkTexture->GetRendererData());

    LPDIRECT3DTEXTURE9 pkD3DTexture = 
        (LPDIRECT3DTEXTURE9)(pkSTData->GetD3DTexture());
#elif defined(_XBOX)
    NiXBoxSourceTextureData* pkSTData = (NiXBoxSourceTextureData*)
        (pkTexture->GetRendererData());

    LPDIRECT3DTEXTURE8 pkD3DTexture = 
        (LPDIRECT3DTEXTURE8)(pkSTData->GetD3DTexture());
#endif

    if (!pkD3DTexture)
        return false;

    D3DSURFACE_DESC kDesc;
    D3DLOCKED_RECT kLock;
    DWORD* pdwBits;

    pkD3DTexture->GetLevelDesc(0, &kDesc);
    
    assert(kDesc.Format == D3DFMT_A8R8G8B8 || kDesc.Format == D3DFMT_X8R8G8B8);

    if (kDesc.Format != D3DFMT_A8R8G8B8 && kDesc.Format != D3DFMT_X8R8G8B8)
        return false;

    pkD3DTexture->LockRect(0, &kLock, 0, 0L);

    pdwBits = (DWORD*)kLock.pBits;
    for (DWORD y=0; y<kDesc.Height; y++)
    {
        for (DWORD x=0; x<kDesc.Width; x++)
        {
            DWORD* p00 = pdwBits + (x+0) + kDesc.Width*(y+0);
            
            DWORD* p10 = NULL;
            DWORD* p01 = NULL;

            if (x == kDesc.Width - 1 )
                p10 = pdwBits + (x+1) + kDesc.Width*(y+0);
            else
                p10 = pdwBits  + kDesc.Width*(y+0);
            
            if (y == kDesc.Height - 1 )
                p01 = pdwBits + (x+0);
            else
                p01 = pdwBits + (x+0) + kDesc.Width*(y+1);

            FLOAT fHeight00 = (FLOAT)(((*p00)&0x00ff0000)>>16)/255.0f;
            FLOAT fHeight10 = (FLOAT)(((*p10)&0x00ff0000)>>16)/255.0f;
            FLOAT fHeight01 = (FLOAT)(((*p01)&0x00ff0000)>>16)/255.0f;

            D3DXVECTOR3 vPoint00(x+0.0f, y+0.0f, fHeight00);
            D3DXVECTOR3 vPoint10(x+0.1f, y+0.0f, fHeight10);
            D3DXVECTOR3 vPoint01(x+0.0f, y+0.1f, fHeight01);
            D3DXVECTOR3 v10 = vPoint10 - vPoint00;
            D3DXVECTOR3 v01 = vPoint01 - vPoint00;

            D3DXVECTOR3 v;
            D3DXVec3Cross(&v, &v10, &v01);
            D3DXVec3Normalize(&v, &v);

            D3DCOLOR r = (D3DCOLOR)((v.x + 1.0f) * 127.5f);
            D3DCOLOR g = (D3DCOLOR)((v.y + 1.0f) * 127.5f);
            D3DCOLOR b = (D3DCOLOR)((v.z + 1.0f) * 127.5f);
            D3DCOLOR a = (D3DCOLOR)(255.0f * 1.0f);

            *p00 = ((a<<24L) + (r<<16L) + (g<<8L) + (b<<0L));
        }
    }

    pkD3DTexture->UnlockRect(0);
    return true;
}
//---------------------------------------------------------------------------
bool Dot3BumpShader::CreateNormalizationCubeMap(unsigned int uiSize)
{
    //  Create the raw pixel data...
    NiPixelData* pkRaw[6] = { 0, 0, 0, 0, 0, 0 };

    // Fill all six 'sides' of the cubemap
    for (unsigned int ui = 0; ui < 6; ui++)
    {
#if defined(_DX8)
        NiDX8PixelFormat** ppCubeMapFormats = 
            m_pkD3DRenderer->GetTextureFormatArray(
            NiD3DRenderer::TEXUSE_CUBE);
#elif defined(_DX9)
        NiDX9PixelFormat** ppCubeMapFormats = 
            m_pkD3DRenderer->GetTextureFormatArray(
            NiD3DRenderer::TEXUSE_CUBE);
#elif defined(_XBOX)
        NiXBoxPixelFormat** ppCubeMapFormats = 
            m_pkD3DRenderer->GetTextureFormatArray(
            NiD3DRenderer::TEXUSE_CUBE);
#endif
        pkRaw[ui] = new NiPixelData(uiSize, uiSize, 
            *ppCubeMapFormats[NiD3DRenderer::TEX_RGB888], 1);
        if (pkRaw[ui] == 0)
        {
            assert(0);
        }

        unsigned char* pkPixels = pkRaw[ui]->GetPixels();

        unsigned int* puiPixels = (unsigned int*)pkPixels;

        // Write the RGBA-encoded normals to the surface pixels
        D3DXVECTOR3 n;
        float fW, fH;

        for (unsigned int uiY = 0; uiY < uiSize; uiY++)
        {
            fH  = (float)uiY / (float)(uiSize - 1);   // 0 to 1
            fH  = (fH * 2.0f) - 1.0f;               // -1 to 1
            
            for (unsigned int uiX = 0; uiX < uiSize; uiX++)
            {
                fW = (float)uiX / (float)(uiSize - 1);  // 0 to 1
                fW = (fW * 2.0f) - 1.0f;                // -1 to 1

                // Calc the normal for this texel
                switch (ui)
                {
                    case D3DCUBEMAP_FACE_POSITIVE_X:    // +x
                        n.x = +1.0;
                        n.y = -fH;
                        n.z = -fW;
                        break;
                        
                    case D3DCUBEMAP_FACE_NEGATIVE_X:    // -x
                        n.x = -1.0;
                        n.y = -fH;
                        n.z = +fW;
                        break;
                        
                    case D3DCUBEMAP_FACE_POSITIVE_Y:    // y
                        n.x = +fW;
                        n.y = +1.0;
                        n.z = +fH;
                        break;
                        
                    case D3DCUBEMAP_FACE_NEGATIVE_Y:    // -y
                        n.x = +fW;
                        n.y = -1.0;
                        n.z = -fH;
                        break;
                        
                    case D3DCUBEMAP_FACE_POSITIVE_Z:    // +z
                        n.x = +fW;
                        n.y = -fH;
                        n.z = +1.0;
                        break;
                        
                    case D3DCUBEMAP_FACE_NEGATIVE_Z:    // -z
                        n.x = -fW;
                        n.y = -fH;
                        n.z = -1.0;
                        break;
                }

                // Store the normal as an RGBA color
                D3DXVec3Normalize(&n, &n);

                D3DCOLOR r = (D3DCOLOR)((n.x + 1.0f) * 127.5f);
                D3DCOLOR g = (D3DCOLOR)((n.y + 1.0f) * 127.5f);
                D3DCOLOR b = (D3DCOLOR)((n.z + 1.0f) * 127.5f);
                D3DCOLOR a = (D3DCOLOR)(255.0f * 1.0f);
                *puiPixels++ = ((a << 24L) + (r << 16L) + (g << 8L) + 
                    (b << 0L));
            }
        }
    }

    // Create the cube map
    m_spCubeMap = NiSourceCubeMap::Create(pkRaw[0], pkRaw[1], 
        pkRaw[2], pkRaw[3], pkRaw[4], pkRaw[5], m_pkD3DRenderer);

    if (m_spCubeMap == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
void Dot3BumpShader::DestroyRendererData()
{
    m_spVertexShader->DestroyRendererData();
    BaseShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void Dot3BumpShader::RecreateRendererData()
{
    m_spVertexShader->RecreateRendererData();
    BaseShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
void Dot3BumpShader::SetPointLight(NiPointLight* pkLight)
{
    m_spPtLight = pkLight;
}
//---------------------------------------------------------------------------
NiPointLight* Dot3BumpShader::GetPointLight()
{
    return m_spPtLight;
}
//---------------------------------------------------------------------------
unsigned int Dot3BumpShader::ConvertColorToInt(NiColor kColor)
{
    DWORD r = (DWORD)(kColor.r * 255.f);
    DWORD g = (DWORD)(kColor.g * 255.f);
    DWORD b = (DWORD)(kColor.b * 255.f);
    DWORD a = (DWORD)(1.0f * 255.0f);
    return ((a<<24L) + (r<<16L) + (g<<8L) + (b<<0L));
}
//---------------------------------------------------------------------------
void Dot3BumpShader::SetBaseTexture(NiTexture* pkTexture)
{
    m_spBaseTexture = pkTexture;
}
//---------------------------------------------------------------------------
NiTexture* Dot3BumpShader::GetBaseTexture()
{
    return m_spBaseTexture;
}
//---------------------------------------------------------------------------
void Dot3BumpShader::SetBumpTexture(NiTexture* pkTexture, 
    bool bConvertToNormal)
{
    m_spBumpTexture = pkTexture;
    if (bConvertToNormal)
    {
        bool bSuccess = ConvertBumpToNormalMap((NiSourceTexture*) pkTexture);
        if (!bSuccess)
        {
            NiMessageBox("Could not convert bump to normal map!",
                "Dot3BumpShader");
        }
    }
}
//---------------------------------------------------------------------------
NiTexture* Dot3BumpShader::GetBumpTexture()
{
    return m_spBumpTexture;
}
//---------------------------------------------------------------------------
