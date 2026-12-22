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

#include "NiDX8PixelFormat.h"
#include "NiDX8Renderer.h"
#include "NiDX8RenderTarget.h"
#include "NiDX8SystemDesc.h"

//---------------------------------------------------------------------------
NiDX8RenderTarget::~NiDX8RenderTarget()
{
    ReleaseRTReferences();
}
//---------------------------------------------------------------------------
NiDX8RenderTarget::NiDX8RenderTarget()
{
    m_uiWidth = 0;
    m_uiHeight = 0;
    m_pkRenderTarget = NULL;
    m_pkDepthStencil = NULL;

    m_pkRenderImagePixFmt = NULL;
}
//---------------------------------------------------------------------------
bool NiDX8RenderTarget::SetRenderTarget(LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    if (IsValid())
    {
        return !pkD3DDevice8->SetRenderTarget(m_pkRenderTarget, 
            m_pkDepthStencil);
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
void NiDX8RenderTarget::ReleaseReferences()
{
    ReleaseRTReferences();
}
//---------------------------------------------------------------------------
void NiDX8RenderTarget::ReleaseRTReferences()
{
    if (m_pkDepthStencil)
    {
        D3D_POINTER_RELEASE(m_pkDepthStencil);
        m_pkDepthStencil = 0;
    }
    if (m_pkRenderTarget)
    {
        D3D_POINTER_RELEASE(m_pkRenderTarget);
        m_pkRenderTarget = 0;
    }

    delete m_pkRenderImagePixFmt;
    m_pkRenderImagePixFmt = 0;
}
//---------------------------------------------------------------------------
NiDX8SwapChainRenderTarget::NiDX8SwapChainRenderTarget()
{
    m_pkSwapChain = NULL;
}
//---------------------------------------------------------------------------
NiDX8SwapChainRenderTarget::~NiDX8SwapChainRenderTarget()
{
    ReleaseSCRTReferences();
}
//---------------------------------------------------------------------------
NiDX8SwapChainRenderTarget* NiDX8SwapChainRenderTarget::Create(
    LPDIRECT3DDEVICE8 pkD3DDevice8, 
    const D3DPRESENT_PARAMETERS& kD3DPresentParams)
{
    NiDX8SwapChainRenderTarget* pkThis = new NiDX8SwapChainRenderTarget;

    memcpy(&pkThis->m_kD3DPresentParams, &kD3DPresentParams, 
        sizeof(kD3DPresentParams));

    if (pkD3DDevice8->CreateAdditionalSwapChain(
        &pkThis->m_kD3DPresentParams, &pkThis->m_pkSwapChain))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkRenderTarget = NULL;

    //  Grab the render target and depth-stencil target
    HRESULT eD3DRet = pkThis->m_pkSwapChain->GetBackBuffer(0, 
        D3DBACKBUFFER_TYPE_MONO, &pkThis->m_pkRenderTarget);

    if (FAILED(eD3DRet))
    {
        delete pkThis;
        return NULL;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3DRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3DRet))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkRenderImagePixFmt =
        new NiDX8PixelFormat(kSurfDesc.Format);

    NiDX8Renderer::Message(
        "NiDX8Renderer::Create> Using %s backbuffer format\n",
        NiDX8SystemDesc::GetD3D8FormatString(kSurfDesc.Format));

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    IDirect3DSurface8* pkDepthStencil = NULL;
    if (!pkD3DDevice8->CreateDepthStencilSurface(kSurfDesc.Width, 
        kSurfDesc.Height, 
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat,
        pkThis->m_kD3DPresentParams.MultiSampleType, &pkDepthStencil))
    {
        pkThis->m_pkDepthStencil = pkDepthStencil;
    }
    else
    {
        // could not create depth stencil - leave as NULL
        pkThis->m_pkDepthStencil = NULL;
    }

    NiDX8Renderer::Message(
        "NiDX8Renderer::Create> Using %s depth/stencil format\n",
        NiDX8SystemDesc::GetD3D8FormatString(
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat));

    return pkThis;
}
//---------------------------------------------------------------------------
bool NiDX8SwapChainRenderTarget::Swap()
{
    return !m_pkSwapChain->Present(NULL, NULL, NULL, NULL);
}
//---------------------------------------------------------------------------
bool NiDX8SwapChainRenderTarget::Shutdown()
{
    ReleaseReferences();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8SwapChainRenderTarget::Recreate(LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    if (IsValid())
        Shutdown();

    m_pkSwapChain = NULL;
    m_pkRenderTarget = NULL;
    m_pkDepthStencil = NULL;
    m_uiWidth = 0;
    m_uiHeight = 0;
    if (!pkD3DDevice8->CreateAdditionalSwapChain(
        &m_kD3DPresentParams, &m_pkSwapChain))
    {
        //  Grab the render target and depth-stencil target
        HRESULT eD3DRet = m_pkSwapChain->GetBackBuffer(0, 
            D3DBACKBUFFER_TYPE_MONO, &m_pkRenderTarget);

        //  Get the surface desc...
        D3DSURFACE_DESC kSurfDesc;
        if (m_pkRenderTarget->GetDesc(&kSurfDesc) == 0)
        {
            m_pkRenderImagePixFmt = new NiDX8PixelFormat(kSurfDesc.Format);

            NiDX8Renderer::Message(
                "NiDX8Renderer::Recreate> Using %s backbuffer format\n",
                NiDX8SystemDesc::GetD3D8FormatString(kSurfDesc.Format));
        }
        else
        {
            D3D_POINTER_RELEASE(m_pkRenderTarget);
            m_pkRenderTarget = 0;

            D3D_POINTER_RELEASE(m_pkSwapChain);
            m_pkSwapChain = 0;

            return false;
        }

        pkD3DDevice8->CreateDepthStencilSurface(kSurfDesc.Width, 
            kSurfDesc.Height, 
            m_kD3DPresentParams.AutoDepthStencilFormat,
            m_kD3DPresentParams.MultiSampleType, &m_pkDepthStencil);

        NiDX8Renderer::Message(
            "NiDX8Renderer::Recreate> Using %s depth/stencil format\n",
            NiDX8SystemDesc::GetD3D8FormatString(
            m_kD3DPresentParams.AutoDepthStencilFormat));

        m_uiWidth = kSurfDesc.Width;
        m_uiHeight = kSurfDesc.Height;
    }
    else
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiDX8SwapChainRenderTarget::ReleaseReferences()
{
    NiDX8OnscreenRenderTarget::ReleaseReferences();
    ReleaseSCRTReferences();
}
//---------------------------------------------------------------------------
void NiDX8SwapChainRenderTarget::ReleaseSCRTReferences()
{
    if (m_pkSwapChain)
    {
        D3D_POINTER_RELEASE(m_pkSwapChain);
        m_pkSwapChain = 0;
    }
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget::~NiDX8TextureRenderTarget()
{
    ReleaseTRTReferences();
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget::NiDX8TextureRenderTarget()
{
    m_pkRenderTexture = NULL;
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget* NiDX8TextureRenderTarget::Create(
    LPDIRECT3DTEXTURE8 pkD3DTexture,
    D3DFORMAT eD3DDepthStencilFormat, LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    NiDX8TextureRenderTarget* pkThis = new NiDX8TextureRenderTarget;

    assert(pkD3DTexture);
    pkThis->m_pkRenderTexture = pkD3DTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(0, 
        &pkThis->m_pkRenderTarget);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning(
            "NiDX8TextureRenderTarget::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_pkRenderImagePixFmt 
        = new NiDX8PixelFormat(kSurfDesc.Format);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    // Do not fail if this cannot create a depth buffer
    eD3dRet = pkD3DDevice8->CreateDepthStencilSurface(
        kSurfDesc.Width, kSurfDesc.Height, eD3DDepthStencilFormat, 
        D3DMULTISAMPLE_NONE, &pkThis->m_pkDepthStencil);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget* NiDX8TextureRenderTarget::Create(
    LPDIRECT3DTEXTURE8 pkD3DTexture, LPDIRECT3DSURFACE8 pkD3DDepthStencil)
{
    NiDX8TextureRenderTarget* pkThis = new NiDX8TextureRenderTarget;

    assert(pkD3DTexture);
    pkThis->m_pkRenderTexture = pkD3DTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(0, 
        &pkThis->m_pkRenderTarget);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning(
            "NiDX8TextureRenderTarget::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    D3DFORMAT eRenderFormat = kSurfDesc.Format;
    pkThis->m_pkRenderImagePixFmt = new NiDX8PixelFormat(eRenderFormat);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    // Check validity of DS surface
    if (pkD3DDepthStencil == NULL)
        return pkThis;

    eD3dRet = pkD3DDepthStencil->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    assert (NiIsKindOf(NiDX8Renderer, NiRenderer::GetRenderer()));
    NiDX8Renderer* pkRenderer = (NiDX8Renderer*)NiRenderer::GetRenderer();

    const NiDX8DeviceDesc* pkDeviceDesc = pkRenderer->GetDeviceDesc();
    D3DPRESENT_PARAMETERS* pkParams = pkRenderer->GetPresentParams();
    const NiDX8DeviceDesc::DisplayFormatInfo* pkDFI = 
        pkDeviceDesc->GetFormatInfo(pkParams->BackBufferFormat);

    // Do not fail if depth buffer is not valid
    if (pkDFI->IsDepthStencilValid(pkParams->Windowed == TRUE, 
        eRenderFormat, kSurfDesc.Format) &&
        kSurfDesc.Width >= pkThis->m_uiWidth &&
        kSurfDesc.Height >= pkThis->m_uiHeight)
    {
        pkThis->m_pkDepthStencil = pkD3DDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget* NiDX8TextureRenderTarget::CreateCubeFace(
    LPDIRECT3DCUBETEXTURE8 pkD3DCubeTexture, D3DCUBEMAP_FACES eFace, 
    NiDX8TextureRenderTarget* pkExistingFace, LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    //  Need to stick this in the RenderTargetPairs array...
    NiDX8TextureRenderTarget* pkThis = new NiDX8TextureRenderTarget;

    assert(pkD3DCubeTexture);

    pkThis->m_pkRenderTexture = pkD3DCubeTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    //  Fetch the surface...
    HRESULT eD3dRet = ((LPDIRECT3DCUBETEXTURE8)(pkThis->m_pkRenderTexture))
        ->GetCubeMapSurface((D3DCUBEMAP_FACES)eFace, 0, 
        &pkThis->m_pkRenderTarget);
    
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning(
            "NiDX8Renderer::CreateRenderedTextureRendererData> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        pkThis->m_pkRenderTarget = 0;

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;
    pkThis->m_pkRenderImagePixFmt 
        = new NiDX8PixelFormat(kSurfDesc.Format);

    LPDIRECT3DSURFACE8 pkDepthStencil = NULL;
    if (pkExistingFace)
        pkDepthStencil = pkExistingFace->m_pkDepthStencil;

    if (pkDepthStencil)
    {
        pkThis->m_pkDepthStencil = pkDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }
    else
    {
        // TODO - Check this!!!!
        // Note: both D24S8 and D24X8 surfaces give problems with
        // depth buffer clears on cube maps smaller than 128x128 on
        // the GeForce3 (1070 drivers, reported to nVidia), so
        // for now we are using D16 to avoid this issue.

        //  Create a depth stencil surface...
        HRESULT eD3dRet = 
            pkD3DDevice8->CreateDepthStencilSurface(
            pkThis->m_uiWidth, pkThis->m_uiHeight, 
            D3DFMT_D16, D3DMULTISAMPLE_NONE, &pkThis->m_pkDepthStencil);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8TextureRenderTarget* NiDX8TextureRenderTarget::CreateCubeFace(
    LPDIRECT3DCUBETEXTURE8 pkD3DCubeTexture, D3DCUBEMAP_FACES eFace, 
    NiDX8TextureRenderTarget* pkExistingFace, 
    LPDIRECT3DSURFACE8 pkD3DDepthStencil)
{
    //  Need to stick this in the RenderTargetPairs array...
    NiDX8TextureRenderTarget* pkThis = new NiDX8TextureRenderTarget;

    assert(pkD3DCubeTexture);

    pkThis->m_pkRenderTexture = pkD3DCubeTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    //  Fetch the surface...
    HRESULT eD3dRet = ((LPDIRECT3DCUBETEXTURE8)(pkThis->m_pkRenderTexture))
        ->GetCubeMapSurface((D3DCUBEMAP_FACES)eFace, 0, 
        &pkThis->m_pkRenderTarget);
    
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning(
            "NiDX8Renderer::CreateRenderedTextureRendererData> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        pkThis->m_pkRenderTarget = 0;

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    D3DFORMAT eRenderFormat = kSurfDesc.Format;
    pkThis->m_pkRenderImagePixFmt = new NiDX8PixelFormat(eRenderFormat);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    if (pkExistingFace)
    {
        pkD3DDepthStencil = pkExistingFace->m_pkDepthStencil;
    }
    else if (pkD3DDepthStencil)
    {
        // Check validity of DS surface
        eD3dRet = pkD3DDepthStencil->GetDesc(&kSurfDesc);
        if (FAILED(eD3dRet))
        {
            delete pkThis;

            return NULL;
        }

        assert (NiIsKindOf(NiDX8Renderer, NiRenderer::GetRenderer()));
        NiDX8Renderer* pkRenderer = (NiDX8Renderer*)NiRenderer::GetRenderer();

        const NiDX8DeviceDesc* pkDeviceDesc = pkRenderer->GetDeviceDesc();
        D3DPRESENT_PARAMETERS* pkParams = pkRenderer->GetPresentParams();
        const NiDX8DeviceDesc::DisplayFormatInfo* pkDFI = 
            pkDeviceDesc->GetFormatInfo(pkParams->BackBufferFormat);

        // Do not fail if depth buffer is not valid
        if (!pkDFI->IsDepthStencilValid(pkParams->Windowed == TRUE, 
            eRenderFormat, kSurfDesc.Format) ||
            kSurfDesc.Width < pkThis->m_uiWidth ||
            kSurfDesc.Height < pkThis->m_uiHeight)
        {
            pkD3DDepthStencil = NULL;
        }
    }

    if (pkD3DDepthStencil)
    {
        pkThis->m_pkDepthStencil = pkD3DDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
bool NiDX8TextureRenderTarget::Swap()
{
    // No need to swap a texture target
    return true;
}
//---------------------------------------------------------------------------
void NiDX8TextureRenderTarget::ReleaseReferences()
{
    ReleaseTRTReferences();

    NiDX8RenderTarget::ReleaseReferences();
}
//---------------------------------------------------------------------------
void NiDX8TextureRenderTarget::ReleaseTRTReferences()
{
    if (m_pkRenderTexture)
    {
        D3D_POINTER_RELEASE(m_pkRenderTexture);
        m_pkRenderTexture = 0;
    }
}
//---------------------------------------------------------------------------
NiDX8ImplicitRenderTarget::NiDX8ImplicitRenderTarget()
{
    m_pkD3DDevice8 = NULL;
}
//---------------------------------------------------------------------------
NiDX8ImplicitRenderTarget* 
    NiDX8ImplicitRenderTarget::Create(
    LPDIRECT3DDEVICE8 pkD3DDevice8, 
    const D3DPRESENT_PARAMETERS& kD3DPresentParams)
{
    NiDX8ImplicitRenderTarget* pkThis = new NiDX8ImplicitRenderTarget;

    memcpy(&pkThis->m_kD3DPresentParams, &kD3DPresentParams, 
        sizeof(kD3DPresentParams));

    pkThis->m_pkD3DDevice8 = pkD3DDevice8;
    D3D_POINTER_REFERENCE(pkThis->m_pkD3DDevice8);

    //  Grab the render target and depth-stencil target
    HRESULT eD3dRet = pkD3DDevice8->GetRenderTarget(
        &(pkThis->m_pkRenderTarget));

    if (FAILED(eD3dRet))
    {

        delete pkThis;

        return NULL;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    pkThis->m_pkRenderImagePixFmt =
        new NiDX8PixelFormat(kSurfDesc.Format);

    NiDX8Renderer::Message(
        "NiDX8Renderer::Create> Using %s backbuffer format\n",
        NiDX8SystemDesc::GetD3D8FormatString(kSurfDesc.Format));

    eD3dRet = pkD3DDevice8->GetDepthStencilSurface(
        &(pkThis->m_pkDepthStencil));

    // It is not an error if the target has no depth/stencil
//    if (FAILED(eD3dRet))
//    {
//
//    }

    NiDX8Renderer::Message(
        "NiDX8Renderer::Create> Using %s depth/stencil format\n",
        NiDX8SystemDesc::GetD3D8FormatString(
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat));

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8ImplicitRenderTarget::~NiDX8ImplicitRenderTarget()
{
    ReleaseIRTReferences();
}
//---------------------------------------------------------------------------
bool NiDX8ImplicitRenderTarget::Swap()
{
    return !m_pkD3DDevice8->Present(NULL, NULL, NULL, NULL);
}
//---------------------------------------------------------------------------
bool NiDX8ImplicitRenderTarget::Shutdown()
{
    ReleaseReferences();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8ImplicitRenderTarget::Recreate(LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    if (IsValid())
        Shutdown();

    // If we have an invalid object with a valid device
    if (m_pkD3DDevice8)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice8);
        m_pkD3DDevice8 = NULL;
    }

    m_pkD3DDevice8 = pkD3DDevice8;
    D3D_POINTER_REFERENCE(m_pkD3DDevice8);

    //  Grab the render target and depth-stencil target
    HRESULT eD3dRet = m_pkD3DDevice8->GetRenderTarget(&(m_pkRenderTarget));
    if (FAILED(eD3dRet))
    {
        return false;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        D3D_POINTER_RELEASE(m_pkRenderTarget);
        m_pkRenderTarget = NULL;

        return false;
    }

    m_uiWidth = kSurfDesc.Width;
    m_uiHeight = kSurfDesc.Height;

    m_pkRenderImagePixFmt =
        new NiDX8PixelFormat(kSurfDesc.Format);

    NiDX8Renderer::Message(
        "NiDX8Renderer::Recreate> Using %s backbuffer format\n",
        NiDX8SystemDesc::GetD3D8FormatString(kSurfDesc.Format));

    eD3dRet = pkD3DDevice8->GetDepthStencilSurface(&m_pkDepthStencil);
    assert(SUCCEEDED(eD3dRet));

    if (m_pkDepthStencil)
    {
        NiDX8Renderer::Message(
            "NiDX8Renderer::Recreate> Using %s depth/stencil format\n",
            NiDX8SystemDesc::GetD3D8FormatString(
            m_kD3DPresentParams.AutoDepthStencilFormat));
    }

    return true;
}
//---------------------------------------------------------------------------
void NiDX8ImplicitRenderTarget::ReleaseReferences()
{
    ReleaseIRTReferences();

    NiDX8OnscreenRenderTarget::ReleaseReferences();
}
//---------------------------------------------------------------------------
void NiDX8ImplicitRenderTarget::ReleaseIRTReferences()
{
    if (m_pkD3DDevice8)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice8);
        m_pkD3DDevice8 = 0;
    }
}
//---------------------------------------------------------------------------

