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
// Precompiled Header
#include "NiCursorPCH.h"

#include "NiDXCursor.h"

//---------------------------------------------------------------------------
NiImplementRTTI(NiDXCursor, NiCursor);
//---------------------------------------------------------------------------
// Each platform needs to implement this function!
//---------------------------------------------------------------------------
NiCursor* NiDXCursor::Create(NiRenderer* pkRenderer, 
    NiRect<int>& kRect, unsigned int uiFlags, 
    unsigned int uiHotSpotX, unsigned int uiHotSpotY, 
    const char* pacImageFile)
{
    NiDXCursor* pkDXCursor = new NiDXCursor(pkRenderer);
    if (!pkDXCursor)
        return 0;

    pkDXCursor->SetFlags(uiFlags);
    // Set the hotspot
    pkDXCursor->SetHotSpot(uiHotSpotX, uiHotSpotY);
    pkDXCursor->SetRect(kRect);

    // Set the image
    if (!pkDXCursor->SetImage(pacImageFile))
    {
        delete pkDXCursor;
        return 0;
    }

    return (NiCursor*)pkDXCursor;
}
//---------------------------------------------------------------------------
NiDXCursor::~NiDXCursor()
{
    if (m_pkD3DSurface)
        D3D_POINTER_RELEASE(m_pkD3DSurface);
    m_pkD3DSurface = 0;
    if (m_pkD3DDevice)
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    m_pkD3DDevice = 0;
}
//---------------------------------------------------------------------------
int NiDXCursor::Show(bool bShow)
{
    int iShow = NiCursor::Show(bShow);
    if (iShow > 0)
        m_pkD3DDevice->ShowCursor(true);
    else
        m_pkD3DDevice->ShowCursor(false);

    return iShow;
}
//---------------------------------------------------------------------------
bool NiDXCursor::SetPosition(float fTime, int iScreenSpaceX, 
    int iScreenSpaceY)
{
    if (NiCursor::SetPosition(fTime, iScreenSpaceX, iScreenSpaceY))
    {
        if (m_uiFlags & IMMEDIATE)
        {
            m_pkD3DDevice->SetCursorPosition(iScreenSpaceX, 
                iScreenSpaceY, D3DCURSOR_IMMEDIATE_UPDATE);
        }
        else
        {
            m_pkD3DDevice->SetCursorPosition(iScreenSpaceX, 
                iScreenSpaceY, 0);
        }

        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiDXCursor::Move(float fTime, int iDeltaX, int iDeltaY)
{
    if (NiCursor::Move(fTime, iDeltaX, iDeltaY))
    {
        m_pkD3DDevice->SetCursorProperties(m_uiHotSpotX, m_uiHotSpotY,
            m_pkD3DSurface);
//        if (m_uiFlags & IMMEDIATE)
        if (1)
        {
            m_pkD3DDevice->SetCursorPosition(m_iScreenSpaceX, 
                m_iScreenSpaceY, D3DCURSOR_IMMEDIATE_UPDATE);
        }
        else
        {
            m_pkD3DDevice->SetCursorPosition(m_iScreenSpaceX, 
                m_iScreenSpaceY, 0);
        }

        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiDXCursor::Draw(NiCamera* pkCamera)
{
    // DX cursor automatically draws...
}
//---------------------------------------------------------------------------
bool NiDXCursor::SetImage(const char* pacImageFile)
{
    // Create the texture. It must be A8R8G8B8 format on PC, 
	// dimensions of power of two (not necessarily square), and 
	// the alpha channel must be either 0.0 or 1.0.
    NiTexture::FormatPrefs kPrefs;

    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::BINARY;

    NiSourceTexture* pkSource = NiSourceTexture::Create(pacImageFile, 
        kPrefs);
    if (!pkSource)
        return false;

    m_spImage = pkSource;

    D3DTexturePtr pkD3DTexture;
    // Extract the D3DSurface
#if defined(_DX9)
    NiDX9SourceTextureData* pkSourceTD = 
        (NiDX9SourceTextureData*)(pkSource->GetRendererData());
#else   //#if defined(_DX9)
    NiDX8SourceTextureData* pkSourceTD = 
        (NiDX8SourceTextureData*)(pkSource->GetRendererData());
#endif  //#if defined(_DX9)
    pkD3DTexture = (D3DTexturePtr)(pkSourceTD->GetD3DTexture());

    HRESULT d3dRet;

    d3dRet = pkD3DTexture->GetSurfaceLevel(0, &m_pkD3DSurface);
    if (d3dRet != S_OK)
        return false;

    assert(m_pkD3DSurface);

    d3dRet = m_pkD3DDevice->SetCursorProperties(m_uiHotSpotX, m_uiHotSpotY,
        m_pkD3DSurface);
    if (d3dRet != S_OK)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiDXCursor::WriteImageData(NiBinaryStream& kStream)
{
    return true;
}
//---------------------------------------------------------------------------
bool NiDXCursor::ReadImageData(NiBinaryStream& kStream)
{
    return true;
}
//---------------------------------------------------------------------------
