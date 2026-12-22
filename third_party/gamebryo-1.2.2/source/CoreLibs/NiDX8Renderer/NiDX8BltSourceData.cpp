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

#include "NiDX8BltSourceData.h"
#include "NiDX8Renderer.h"

#include <NiImageConverter.h>

//---------------------------------------------------------------------------
NiDX8BltSourceData* NiDX8BltSourceData::Create(NiBltSource* pkBlt, 
    NiDX8Renderer* pkRenderer)
{
    // It is safe to use our own regular pointers, as we know that the
    // image converter functions never assign incoming or outgoing data
    // to smart pointers
    NiPixelData* pkSrcPixels = NULL;

    // Use existing source pixel data - we can safely cast away const 
    // here, as we will not destroy the object or change its data
    pkSrcPixels = (NiPixelData*)(pkBlt->GetSourcePixelData());  

    if (pkSrcPixels == NULL)
    {
        // Import file into pixel data object
        const char* pcFilename = pkBlt->GetPlatformSpecificFilename();
        pkSrcPixels = NiImageConverter::GetImageConverter()->ReadImageFile(
            pcFilename, NULL);
    }

    const NiDX8PixelFormat& kDestFmt = pkRenderer->GetScreenPixelFormat();

    if (!pkSrcPixels)
        return NULL;

    // Convert data format
    NiPixelData* pkFormatted = 
        NiImageConverter::GetImageConverter()->ConvertPixelData(*pkSrcPixels,
            kDestFmt, pkSrcPixels, false);

    if (!pkFormatted)
        return NULL;

    NiDX8BltSourceData* pkThis = new NiDX8BltSourceData(pkBlt, pkRenderer);

    pkThis->m_uiWidth = pkSrcPixels->GetWidth();
    pkThis->m_uiHeight = pkSrcPixels->GetHeight();

    // Allocate surface
    if (!pkThis->m_pkSurf)
        pkThis->CreateSurf(*pkFormatted, kDestFmt);

    // Some of the objects used locally may have zero refcounts.  We have 
    // avoided using smart pointers in the function for speed.  Here, at the
    // end of the function, we assign them to smart pointers to force
    // destruction as needed
    NiPixelDataPtr spDestructor = pkFormatted;
    spDestructor = pkSrcPixels;

    pkBlt->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8BltSourceData::NiDX8BltSourceData(NiBltSource* pkBlt, 
    NiDX8Renderer* pkRenderer) : NiBltSource::RendererData(pkBlt)
{
    m_pkRenderer = pkRenderer;
    m_pkSurf = 0;
    m_uiRevID = 0;
    m_uiWidth = 0;
    m_uiHeight = 0;
}
//---------------------------------------------------------------------------
NiDX8BltSourceData::~NiDX8BltSourceData()
{
    if (m_pkSurf)
    {
        D3D_POINTER_RELEASE(m_pkSurf);
        m_pkSurf = 0;
    }
}
//---------------------------------------------------------------------------
unsigned int NiDX8BltSourceData::GetWidth() const
{
    return m_uiWidth;
}
//---------------------------------------------------------------------------
unsigned int NiDX8BltSourceData::GetHeight() const
{
    return m_uiHeight;
}
//---------------------------------------------------------------------------
void NiDX8BltSourceData::ClearBltData(NiDX8Renderer* pkRenderer)
{
    NiBltSource* pkBlt = NiBltSource::GetListHead();

    while (pkBlt)
    {
        NiDX8BltSourceData* pkData = (NiDX8BltSourceData*)
            (pkBlt->GetRendererData());

        if (pkData)
        {
            pkBlt->SetRendererData(NULL);
            delete pkData;
        }

        pkBlt = pkBlt->GetListNext();
    }
}
//---------------------------------------------------------------------------
bool NiDX8BltSourceData::CreateSurf(const NiPixelData& kPixels, 
        const NiDX8PixelFormat& kFormat)
{
    D3DFORMAT eD3DFmt = kFormat.GetD3DFormat();
    unsigned int uiWidth = kPixels.GetWidth();
    unsigned int uiHeight = kPixels.GetHeight();

    LPDIRECT3DDEVICE8 pkD3DDevice8 = m_pkRenderer->GetD3DDevice8();

    HRESULT eD3dRet = pkD3DDevice8->CreateImageSurface(uiWidth, uiHeight, 
        eD3DFmt, &m_pkSurf);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning("NiDX8BltSourceData::CreateSurf> Failed "
            "CreateImageSurface - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        return false;
    }

    assert(m_pkSurf);

    const unsigned char* pucPixels = kPixels.GetPixels();

    assert(!kPixels.GetPalette());

    D3DSURFACE_DESC kSurfDesc;
    D3DLOCKED_RECT kLockRect;

    eD3dRet = m_pkSurf->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning("NiDX8BltSourceData::CreateSurf> Failed "
            "GetDesc - %s", NiDX8ErrorString((unsigned int)eD3dRet));

        D3D_POINTER_RELEASE(m_pkSurf);
        m_pkSurf = 0;
        return false;
    }
    eD3dRet = m_pkSurf->LockRect(&kLockRect, NULL, 0);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning("NiDX8BltSourceData::CreateSurf> Failed "
            "kLockRect - %s", NiDX8ErrorString((unsigned int)eD3dRet));

        D3D_POINTER_RELEASE(m_pkSurf);
        m_pkSurf = 0;
        return false;
    }

    unsigned int uiRowSize = kPixels.GetWidth(0) * kPixels.GetPixelStride();
    const unsigned char* pucSrc = kPixels.GetPixels(0);
    for (unsigned int y = 0; y < kSurfDesc.Height; y++)
    {
        unsigned char* pucDest = 
            ((unsigned char*)(kLockRect.pBits)) + y * kLockRect.Pitch;

        memcpy(pucDest, pucSrc, uiRowSize);

        pucSrc += uiRowSize;
    }

    m_pkSurf->UnlockRect();

    return true;
}
//---------------------------------------------------------------------------
