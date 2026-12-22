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

#include "NiDX8RenderedTextureData.h"
#include "NiDX8Renderer.h"
#include "NiDX8RenderTarget.h"
#include <NiRenderedTexture.h>

//---------------------------------------------------------------------------
NiDX8RenderedTextureData* NiDX8RenderedTextureData::Create(
    NiRenderedTexture* pkTexture, NiDX8Renderer* pkRenderer)
{
    NiDX8RenderedTextureData* pkThis 
        = new NiDX8RenderedTextureData(pkTexture, pkRenderer);

    NiDX8Renderer::TexFormat eFmt = NiDX8Renderer::TEX_DEFAULT;
    NiDX8PixelFormat* pkFmt = pkThis->CreateSurf(pkTexture, eFmt);

    if (!pkFmt)
    {
        delete pkThis;
        return NULL;
    }

    //  Create a depth stencil surface...
    D3DFORMAT eD3DDepthStencilFormat = D3DFMT_UNKNOWN;

    LPDIRECT3DSURFACE8 pkD3DSurface8;
    HRESULT eD3dRet = pkRenderer->GetD3DDevice8()->GetDepthStencilSurface(
        &pkD3DSurface8);
    assert(SUCCEEDED(eD3dRet));

    if (pkD3DSurface8)
    {
        D3DSURFACE_DESC kSurfDesc;

        pkD3DSurface8->GetDesc(&kSurfDesc);
        D3D_POINTER_RELEASE(pkD3DSurface8);

        eD3DDepthStencilFormat = kSurfDesc.Format;
    }
    else
    {
        eD3DDepthStencilFormat = NiDX8Renderer::GetD3DFormat(
            pkRenderer->GetTextureDepthStencil(eFmt));
    }

    //  Need to stick this in the RenderTargetPairs array...
    pkThis->m_pkTarget = NiDX8TextureRenderTarget::Create(
        (LPDIRECT3DTEXTURE8)pkThis->GetD3DTexture(), 
        eD3DDepthStencilFormat, pkRenderer->GetD3DDevice8());

    if (!pkThis->m_pkTarget)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8RenderedTextureData::NiDX8RenderedTextureData(
    NiRenderedTexture* pkTexture, NiDX8Renderer* pkRenderer) : 
    NiDX8TextureData(pkTexture, pkRenderer)
{
    assert(pkTexture && pkRenderer);

    m_pkD3DTexture = 0;

    m_pkTarget = NULL;
}
//---------------------------------------------------------------------------
NiDX8RenderedTextureData::~NiDX8RenderedTextureData()
{
    if (m_pkD3DTexture)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DTexture);
        D3D_POINTER_RELEASE(m_pkD3DTexture);
        m_pkD3DTexture = 0;
    }

    // make sure we don't delete the current framebuffer
    if (m_pkTarget)
        m_pkRenderer->SetRenderTarget();

    delete m_pkTarget;
    m_pkTarget = NULL;

    m_pkRenderer->RemoveRenderedTextureData((NiRenderedTexture*)m_pkTexture);
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE8 NiDX8RenderedTextureData::GetD3DTexture() const
{
    return m_pkD3DTexture;
}
//---------------------------------------------------------------------------
bool NiDX8RenderedTextureData::IsLoaded() const
{
    if (m_pkD3DTexture)
        return true;

    return false;
}
//---------------------------------------------------------------------------
NiDX8PixelFormat* NiDX8RenderedTextureData::CreateSurf(
    const NiRenderedTexture* pkTexture, NiDX8Renderer::TexFormat& eFmt)
{
    if (pkTexture == 0)
        return NULL;

    m_uiWidth = pkTexture->GetWidth();
    m_uiHeight = pkTexture->GetHeight();
    m_uiLevels = 1;

    //  Need a format...
    // Determine the desired pixel format for the buffer - for now, just look
    // at the alpha
    const NiTexture::FormatPrefs kPrefs = pkTexture->GetFormatPreferences();

    NiDX8PixelFormat** ppkDestFmts = m_pkRenderer->GetTextureFormatArray(
        NiDX8Renderer::TEXUSE_RENDERED_TEX);

    // Select format
    eFmt = NiDX8Renderer::TEX_DEFAULT;
    if ((kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY) ||
        (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH))
    {
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Try to get 16-bit if requested.
            if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                eFmt = NiDX8Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                eFmt = NiDX8Renderer::TEX_RGB555;
        }
        if (eFmt == NiDX8Renderer::TEX_DEFAULT)
        {
            if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                eFmt = NiDX8Renderer::TEX_RGBA8888;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                eFmt = NiDX8Renderer::TEX_RGBA4444;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                eFmt = NiDX8Renderer::TEX_RGBA5551;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                eFmt = NiDX8Renderer::TEX_RGB888;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                eFmt = NiDX8Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                eFmt = NiDX8Renderer::TEX_RGB555;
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
                eFmt = NiDX8Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                eFmt = NiDX8Renderer::TEX_RGB555;
        }
        if (eFmt == NiDX8Renderer::TEX_DEFAULT)
        {
            if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                eFmt = NiDX8Renderer::TEX_RGB888;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                eFmt = NiDX8Renderer::TEX_RGBA8888;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                eFmt = NiDX8Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                eFmt = NiDX8Renderer::TEX_RGB555;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                eFmt = NiDX8Renderer::TEX_RGBA4444;
            else if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                eFmt = NiDX8Renderer::TEX_RGBA5551;
            else 
                return NULL;
        }
    }

    NiDX8PixelFormat* pkFmt = ppkDestFmts[eFmt];

    D3DFORMAT eD3DFmt = pkFmt->GetD3DFormat();

    LPDIRECT3DDEVICE8 pkD3DDevice8 = m_pkRenderer->GetD3DDevice8();

    HRESULT eD3dRet = pkD3DDevice8->CreateTexture(m_uiWidth, m_uiHeight, 1, 
        D3DUSAGE_RENDERTARGET, eD3DFmt, D3DPOOL_DEFAULT,
        &m_pkD3DTexture);
    
    if (FAILED(eD3dRet))
    {
       NiDX8Renderer::Warning("NiDX8RenderedTextureData::CreateSurf> "
           "Failed CreateImageSurface - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        m_pkD3DTexture = NULL;
        return NULL;
    }
    
    return pkFmt;
}
//---------------------------------------------------------------------------
