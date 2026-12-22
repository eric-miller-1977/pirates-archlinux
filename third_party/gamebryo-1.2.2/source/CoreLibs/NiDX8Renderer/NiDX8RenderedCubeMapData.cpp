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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiDX8RenderedCubeMapData.h"
#include "NiDX8Renderer.h"
#include "NiDX8RenderTarget.h"

//---------------------------------------------------------------------------
NiDX8RenderedCubeMapData* NiDX8RenderedCubeMapData::Create(
    NiRenderedCubeMap* pkTexture, NiDX8Renderer* pkRenderer)
{
    NiDX8RenderedCubeMapData* pkThis = new NiDX8RenderedCubeMapData(
        pkTexture, pkRenderer);

    NiDX8PixelFormat* pkFmt = pkThis->CreateSurf(pkTexture);

    if (!pkFmt)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_apkFaces[0] =
        NiDX8TextureRenderTarget::CreateCubeFace(
            (LPDIRECT3DCUBETEXTURE8)pkThis->GetD3DTexture(), 
            (D3DCUBEMAP_FACES)0, NULL, pkRenderer->GetD3DDevice8());

    if (!pkThis->m_apkFaces[0])
    {
        delete pkThis;
        return NULL;
    }

    NiDX8TextureRenderTarget* pkFirstFace = pkThis->m_apkFaces[0];

    for (unsigned int i = 1; i < NiRenderedCubeMap::FACE_NUM; i++)
    {
        pkThis->m_apkFaces[i] 
            = NiDX8TextureRenderTarget::CreateCubeFace(
                (LPDIRECT3DCUBETEXTURE8)pkThis->GetD3DTexture(), 
                (D3DCUBEMAP_FACES)i, pkFirstFace, 
                pkRenderer->GetD3DDevice8());

        if (!pkThis->m_apkFaces[i])
        {
            delete pkThis;
            return NULL;
        }
    }

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8RenderedCubeMapData::NiDX8RenderedCubeMapData(
    NiRenderedCubeMap* pkTexture, NiDX8Renderer* pkRenderer)
    : NiDX8RenderedTextureData(pkTexture, pkRenderer)
{
    m_pkD3DCubeMap = NULL;

    for (unsigned int i = 0; i < NiRenderedCubeMap::FACE_NUM; i++)
        m_apkFaces[i] = NULL;
}
//---------------------------------------------------------------------------
NiDX8RenderedCubeMapData::~NiDX8RenderedCubeMapData()
{
    if (m_pkD3DCubeMap)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DCubeMap);
        D3D_POINTER_RELEASE(m_pkD3DCubeMap);
        m_pkD3DCubeMap = 0;
    }

    for (unsigned int i = 0; i < NiRenderedCubeMap::FACE_NUM; i++)
    {
        delete m_apkFaces[i];
        m_apkFaces[i] = NULL;
    }

    m_pkRenderer->RemoveRenderedCubeMapData((NiRenderedCubeMap*)m_pkTexture);
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE8 NiDX8RenderedCubeMapData::GetD3DTexture() const
{
    return m_pkD3DCubeMap;
}
//---------------------------------------------------------------------------
bool NiDX8RenderedCubeMapData::IsLoaded() const
{
    if (m_pkD3DCubeMap)
        return true;

    return false;
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget* 
    NiDX8RenderedCubeMapData::GetTarget()
{
    return 
        m_apkFaces[((NiRenderedCubeMap*)m_pkTexture)->GetCurrentCubeFace()];
}
//---------------------------------------------------------------------------
NiDX8PixelFormat* NiDX8RenderedCubeMapData::CreateSurf(
    const NiRenderedCubeMap* pkTexture)
{
    if (pkTexture == 0)
        return NULL;

    m_uiWidth = m_uiHeight = pkTexture->GetWidth();
    m_uiLevels = 1;

    //  Need a format...
    // Determine the desired pixel format for the buffer - for now, just look
    // at the alpha
    const NiTexture::FormatPrefs kPrefs = pkTexture->GetFormatPreferences();

    NiDX8PixelFormat* pkFmt = NULL;

    NiDX8PixelFormat** ppkDestFmts = m_pkRenderer->GetTextureFormatArray(
        NiDX8Renderer::TEXUSE_RENDERED_CUBE);

    // Select format
    if ((kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY) ||
        (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH))
    {
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Try to get 16-bit if requested.
            if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
        }
        if (pkFmt == NULL)
        {
            if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB888];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
            else 
                return NULL;
        }
    }
    else
    {
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Try to get 16-bit if requested.
            if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
        }
        if (pkFmt == NULL)
        {
            if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB888];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                pkFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            else 
                return NULL;
        }
    }

    D3DFORMAT eD3DFmt = pkFmt->GetD3DFormat();

    LPDIRECT3DDEVICE8 pkD3DDevice8 = m_pkRenderer->GetD3DDevice8();

    HRESULT eD3dRet = pkD3DDevice8->CreateCubeTexture(m_uiWidth, 1,
        D3DUSAGE_RENDERTARGET, eD3DFmt, D3DPOOL_DEFAULT, &m_pkD3DCubeMap);
    if (FAILED(eD3dRet))
    {
       NiDX8Renderer::Warning("NiDX8RenderedCubeMapData::CreateSurf> "
           "Failed CreateImageSurface - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        m_pkD3DCubeMap = NULL;
        return NULL;
    }
    
    return pkFmt;
}
//---------------------------------------------------------------------------
