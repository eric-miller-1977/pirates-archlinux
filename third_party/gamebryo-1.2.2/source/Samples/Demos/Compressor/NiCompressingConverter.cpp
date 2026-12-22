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

#define DIRECTDRAW_VERSION 0x0700
#include <ddraw.h>

#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "ddraw.lib")

#include <NiPixelData.h>
#include "NiCompressingConverter.h"

const NiPixelFormat NiCompressingConverter::XBOX_COMPRESS1(
    NiPixelFormat::COMPRESS1);
const NiPixelFormat NiCompressingConverter::XBOX_COMPRESS3(
    NiPixelFormat::COMPRESS3);
const NiPixelFormat NiCompressingConverter::XBOX_COMPRESS5(
    NiPixelFormat::COMPRESS5);

//---------------------------------------------------------------------------
typedef HRESULT (WINAPI * NILPDIRECTDRAWCREATEEXA)
    ( GUID FAR* lpGuid, LPVOID* lplpDD, REFIID iid, IUnknown FAR* pUnkOuter);

//---------------------------------------------------------------------------
NiCompressingConverter* NiCompressingConverter::Create()
{
    NILPDIRECTDRAWCREATEEXA pfnDirectDrawCreateEx = NULL;

    HINSTANCE hInst = LoadLibrary("DDRAW.DLL");
    HMODULE hDDrawDLL = GetModuleHandle("DDRAW.DLL");
    if (hDDrawDLL)
    {
        // Find the DDraw enumeration function, and call it
        // This function is statically linked into DX6 and above, but
        // not on NT4.0.  So, we need to query it
        pfnDirectDrawCreateEx = (NILPDIRECTDRAWCREATEEXA)
            GetProcAddress( hDDrawDLL, "DirectDrawCreateEx" );

        if (!pfnDirectDrawCreateEx)
            return NULL;
    }
    else
    {
        return NULL;
    }

    LPDIRECTDRAW7 pkDD7 = NULL;
    if(pfnDirectDrawCreateEx(NULL, (void**)&pkDD7, IID_IDirectDraw7, NULL))
        return NULL;

    if (pkDD7->SetCooperativeLevel(NULL, DDSCL_NORMAL))
        return NULL;

    NiCompressingConverter* pkThis = new NiCompressingConverter;

    pkThis->m_pkDD7 = pkDD7;

    pkThis->m_pkDDrawDLL = hInst;

    return pkThis;
}
//---------------------------------------------------------------------------
NiCompressingConverter::NiCompressingConverter()
: m_kRGBAFormat(0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000, 32)
{
    m_pkDD7 = NULL;
    m_pkDDrawDLL = 0;
}
//---------------------------------------------------------------------------
NiCompressingConverter::~NiCompressingConverter()
{
    if (m_pkDD7)
        m_pkDD7->Release();

    FreeLibrary((HINSTANCE)m_pkDDrawDLL);
}
//---------------------------------------------------------------------------
bool NiCompressingConverter::CanConvertPixelData(
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDestFmt) const
{
    if (NiDevImageConverter::CanConvertPixelData(kSrcFmt, kDestFmt))
        return true;

    // One more case can be handled - compressing textures
    // If the source can be converted to the given RGBA format, then
    // this converter can compress that format
    if (kDestFmt.GetCompressed() &&
        NiDevImageConverter::CanConvertPixelData(kSrcFmt, m_kRGBAFormat))
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
NiPixelData* NiCompressingConverter::ConvertPixelData(
    const NiPixelData& kSrc, const NiPixelFormat& kDestFmt, 
    NiPixelData* pkOptDest, bool bMipmap)
{
    // if the destination is compressed and the source is not the same
    // compressed format, then this converter is the only hope - we need not
    // even try the base class
    if (kDestFmt.GetCompressed() && (kDestFmt != kSrc.GetPixelFormat()))
    {
        // convert the data to the intermediate RGBA format that the 
        // compressor requries
        NiPixelDataPtr spRGBATemp = NiDevImageConverter::ConvertPixelData(
            kSrc, m_kRGBAFormat, NULL, bMipmap);

        NiPixelData* pkLocalDest = NULL;
        NiPixelData* pkDest = NULL;

        if (pkOptDest && (pkOptDest->GetWidth() == spRGBATemp->GetWidth()) &&
             (pkOptDest->GetHeight() == spRGBATemp->GetHeight()) &&
             (pkOptDest->GetNumMipmapLevels() 
                == spRGBATemp->GetNumMipmapLevels()) &&
             (pkOptDest->GetPixelFormat() == kDestFmt))
        {
            // Use the supplied (matching) optional destination
            pkDest = pkOptDest;
        }
        else
        {
            // Create the destination data object
            pkDest = new NiPixelData(kSrc.GetWidth(), kSrc.GetHeight(), 
                kDestFmt, kSrc.GetNumMipmapLevels());
            pkLocalDest = pkDest;
        }

        assert(pkDest);

        // Compress the data
        if (spRGBATemp && Compress(*pkDest, *spRGBATemp, -1))
        {
            return pkDest;
        }
        else
        {
            // Delete the temporary destination (if it was alocated locally)
            NiPixelDataPtr spDelete = pkLocalDest;
            return NULL;
        }
    }
    else
    {
        return NiDevImageConverter::ConvertPixelData(kSrc, kDestFmt, 
            pkOptDest, bMipmap);
    }
}
//---------------------------------------------------------------------------
bool NiCompressingConverter::ConvertPixelDataFormat(NiPixelData& kDest, 
        const NiPixelData& kSrc, int iMipmapLevel)
{
    if (kDest.GetPixelFormat().GetCompressed() && 
        (kDest.GetPixelFormat() != kSrc.GetPixelFormat()))
    {
        return Compress(kDest, kSrc, iMipmapLevel);
    }
    else
    {
        return NiDevImageConverter::ConvertPixelDataFormat(kDest, kSrc, 
            iMipmapLevel);
    }
}
//---------------------------------------------------------------------------
bool NiCompressingConverter::Compress(NiPixelData& kDest, 
    const NiPixelData& kSrc, int iMipmapLevel)
{
    assert(kSrc.GetPixelFormat() == m_kRGBAFormat);

    if ((kSrc.GetWidth() != kDest.GetWidth()) || 
        (kSrc.GetHeight() != kDest.GetHeight()))
        return false;

    // if iMipmapLevel is -1, then all mimpmap levels are copied
    // The source must have at least as many mipmap levels as the dest
    unsigned int uiMinLevel, uiMaxLevel;
    if (iMipmapLevel == -1)
    {
        if (kSrc.GetNumMipmapLevels() < kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = 0;
        uiMaxLevel = kDest.GetNumMipmapLevels() - 1;
    }
    else
    {
        // If a mipmap level is specified, it must exist in the source and
        // dest
        if ((unsigned int)iMipmapLevel >= kSrc.GetNumMipmapLevels())
            return false;

        if ((unsigned int)iMipmapLevel >= kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = uiMaxLevel = (unsigned int)iMipmapLevel;
    }

    unsigned long dwFourCC;

    const NiPixelFormat& kDestFmt = kDest.GetPixelFormat();

    switch(kDestFmt.GetFormat())
    {
        case NiPixelFormat::COMPRESS1:
            dwFourCC = FOURCC_DXT1;
            break;
        case NiPixelFormat::COMPRESS3:
            dwFourCC = FOURCC_DXT3;
            break;
        case NiPixelFormat::COMPRESS5:
            dwFourCC = FOURCC_DXT5;
            break;
        default:
            return false;
    }

    DDSURFACEDESC2 kDDSDRGBA;
    DDSURFACEDESC2 kDDSDComp;
    
    memset(&kDDSDRGBA, 0, sizeof(kDDSDRGBA));
    kDDSDRGBA.dwSize = sizeof(kDDSDRGBA);
    kDDSDRGBA.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
    kDDSDRGBA.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT |
        DDSD_PIXELFORMAT;
    kDDSDRGBA.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
    kDDSDRGBA.ddpfPixelFormat.dwFlags = DDPF_RGB | DDPF_ALPHAPIXELS;
    kDDSDRGBA.ddpfPixelFormat.dwRGBBitCount = 32;
    kDDSDRGBA.ddpfPixelFormat.dwFourCC = 0;
    kDDSDRGBA.ddpfPixelFormat.dwRBitMask = 0x00ff0000;
    kDDSDRGBA.ddpfPixelFormat.dwGBitMask = 0x0000ff00;
    kDDSDRGBA.ddpfPixelFormat.dwBBitMask = 0x000000ff;
    kDDSDRGBA.ddpfPixelFormat.dwRGBAlphaBitMask = 0xff000000;

    memset(&kDDSDComp, 0, sizeof(kDDSDRGBA));
    kDDSDComp.dwSize = sizeof(kDDSDRGBA);
    kDDSDComp.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | 
        DDSD_PIXELFORMAT;
    kDDSDComp.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
    memset(&kDDSDComp.ddpfPixelFormat, 0, sizeof(kDDSDComp.ddpfPixelFormat));
    kDDSDComp.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
    kDDSDComp.ddpfPixelFormat.dwFlags = DDPF_FOURCC;
    kDDSDComp.ddpfPixelFormat.dwFourCC = dwFourCC;

    DDSURFACEDESC2 kDDSD2;
    memset(&kDDSD2, 0, sizeof(DDSURFACEDESC2));
    kDDSD2.dwSize = sizeof(DDSURFACEDESC2);

    // For each mipmap level,
    // 1) Copy the source pixel data into the RGBA surface
    // 2) Use BLT to compress the RGBA surface into a DXT surface
    // 3) Copy the data into the destination pixel data
    for (unsigned int i = uiMinLevel; i <= uiMaxLevel; i++)
    {
        // The width and height of the resulting compressed surface must be
        // a multiple of 4.  So, we round the surface sizes to the next 
        // highest multiple of four.  The BLT source and destination must
        // have the same dimensions.
        // As a result, we need to be careful when copying into the source
        // surface, and only copy the subset of the surface pixels that are 
        // in the source pixel data 
        kDDSDRGBA.dwWidth = kDDSDComp.dwWidth 
            = ((kSrc.GetWidth(i) + 3) & ~0x3);
        kDDSDRGBA.dwHeight = kDDSDComp.dwHeight 
            = ((kSrc.GetHeight(i) + 3) & ~0x3);

        // Create the RGBA surface of the correct size
        LPDIRECTDRAWSURFACE7 pkRGBASurf = NULL;
        if (m_pkDD7->CreateSurface(&kDDSDRGBA, &pkRGBASurf, NULL))
            return false;

        // Create the compressed surface of the correct size
        LPDIRECTDRAWSURFACE7 pkCompSurf = NULL;
        if (m_pkDD7->CreateSurface(&kDDSDComp, &pkCompSurf, NULL))
        {
            pkRGBASurf->Release();
            return false;
        }

        // *1* Copy RGBA pixels into RGBA surface
        pkRGBASurf->Lock(NULL, &kDDSD2, DDLOCK_SURFACEMEMORYPTR, 0);

        unsigned int uiSrcRowStride 
            = kSrc.GetWidth(i) * kSrc.GetPixelStride();

        unsigned int uiDestRowOverBytes = 0;
        if ((4 * kDDSD2.dwWidth) > uiSrcRowStride)
            uiDestRowOverBytes = (4 * kDDSD2.dwWidth) - uiSrcRowStride;

        const unsigned char* pucSrc = kSrc.GetPixels(i);
        unsigned int j;
        for (j = 0; j < kSrc.GetHeight(i); j++)
        {
            unsigned char *pucDest 
                = ((unsigned char *)(kDDSD2.lpSurface)) + j * kDDSD2.lPitch;

            // pixel formats should match exactly - just memcpy rows, but
            // be sure to clear out the texels that are in the surface but
            // not in the source (when the surface is bigger than the source)
            memcpy(pucDest,
                pucSrc, uiSrcRowStride);

            // skip extra columns in dest, clearing them
            if (uiDestRowOverBytes)
            {
                pucDest += uiSrcRowStride;

                memset(pucDest, 0, uiDestRowOverBytes);
            }

            pucSrc += uiSrcRowStride;
        }

        // skip extra rows in dest, clearing them
        for (j = kSrc.GetHeight(i); j <  kDDSD2.dwHeight; j++)
        {
            memset(((unsigned char *)(kDDSD2.lpSurface)) + j * kDDSD2.lPitch,
                0, 4 * kDDSD2.dwWidth);
        }

        pkRGBASurf->Unlock(NULL);

        // *2* Compress the RGBA surface
        if (pkCompSurf->Blt(NULL, pkRGBASurf, NULL, DDBLT_WAIT, NULL))
        {
            pkRGBASurf->Release();
            pkCompSurf->Release();
            return false;
        }

        // *3* Copy the compressed data into the destination pixel data
        pkCompSurf->Lock(NULL, &kDDSD2, DDLOCK_SURFACEMEMORYPTR, 0);

        assert (!(kDDSD2.dwFlags & DDSD_PITCH));

        // Copy the compressed, linear data from the surface to the
        // pixel data object
        memcpy(kDest.GetPixels(i), (unsigned char*)(kDDSD2.lpSurface), 
            kDest.GetSizeInBytes(i));

        pkCompSurf->Unlock(NULL);

        pkRGBASurf->Release();
        pkCompSurf->Release();
   }

    return true;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiCompressingConverter::FindClosestPixelFormatXBOX(
    const NiTexture::FormatPrefs& kFmtPrefs, const NiPixelFormat& kSrcFmt,
    const NiPixelFormat& kDesiredFmt)
{
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
            kSrcFmt.GetPaletteHasAlpha() : 
            kSrcFmt.GetBits(NiPixelFormat::ALPHA) > 0;

        if (!bSrcAlpha || 
            (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY) ||
            (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::NONE))
        {
            return &XBOX_COMPRESS1;
        }
        else
        {
            return &XBOX_COMPRESS3;
        }
    }

    return NiDevImageConverter::FindClosestPixelFormatXBOX(kFmtPrefs, 
        kSrcFmt, kDesiredFmt);
}
//---------------------------------------------------------------------------
