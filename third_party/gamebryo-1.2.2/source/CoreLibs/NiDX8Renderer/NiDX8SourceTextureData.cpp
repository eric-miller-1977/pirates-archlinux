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

#include "NiDX8SourceTextureData.h"
#include "NiDX8SourceCubeMapData.h"
#include "NiDX8Renderer.h"

#include <NiImageConverter.h>
#include <NiSourceCubeMap.h>

unsigned int NiDX8SourceTextureData::ms_uiSkipLevels = 0;

//---------------------------------------------------------------------------
NiDX8SourceTextureData* NiDX8SourceTextureData::Create(
    NiSourceTexture* pkTexture, NiDX8Renderer* pkRenderer)
{
    if (NiIsKindOf(NiSourceCubeMap, pkTexture))
    {
        return NiDX8SourceCubeMapData::Create((NiSourceCubeMap*)pkTexture, 
            pkRenderer);
    }

    NiDX8SourceTextureData* pkThis = new NiDX8SourceTextureData(
        pkTexture, pkRenderer);

    // It is safe to use our own regular pointers, as we know that the
    // image converter functions never assign incoming or outgoing data
    // to smart pointers
    NiPixelData* pkSrcPixels = pkTexture->GetSourcePixelData();

    const NiTexture::FormatPrefs& kPrefs = pkTexture->GetFormatPreferences();

    if (pkSrcPixels == NULL)
    {
        // Import file into pixel data object
        const char* pcFilename = pkTexture->GetPlatformSpecificFilename();

        if (pkTexture->GetLoadDirectToRendererHint())
        {
            bool bSuccess = pkThis->LoadTextureFile(pcFilename, pkRenderer,
                kPrefs);

            if (bSuccess)
            {
                pkThis->m_pkTexture->SetRendererData(pkThis);
                return pkThis;
            }
        }

        pkSrcPixels = NiImageConverter::GetImageConverter()->ReadImageFile(
            pcFilename, NULL);
    }
    
    const NiDX8PixelFormat* pkDestFmt = NULL;

    const NiDX8Renderer::TexUsage eTex = NiDX8Renderer::TEXUSE_TEX;

    // This smart pointer exists to allow pkSrcPixels to be deleted if
    //   it needs to be.
    NiPixelDataPtr spSrcPixels = pkSrcPixels;

    // Using the new default texture formats.
    NiDX8PixelFormat** ppkPixFmts = pkRenderer->GetTextureFormatArray(eTex);
    if (!pkSrcPixels)
    {
        pkSrcPixels = GetReplacementData(pkTexture, FILENOTFOUND);
        pkDestFmt = ppkPixFmts[pkRenderer->GetReplacementDataFormat()];
        pkThis->m_bReplacementData = true;
    }
    else
    {
        if (!(IsPowerOf2(pkSrcPixels->GetWidth()) && 
            IsPowerOf2(pkSrcPixels->GetHeight())))
        {
            pkSrcPixels = GetReplacementData(pkTexture, BADDIMENSIONS);
            pkDestFmt = ppkPixFmts[pkRenderer->GetReplacementDataFormat()];
            pkThis->m_bReplacementData = true;
        }
        else 
        {
            pkDestFmt = pkThis->FindMatchingPixelFormat(
                pkSrcPixels->GetPixelFormat(), kPrefs, 
                pkRenderer->GetTextureFormatArray(eTex));

            if (pkDestFmt == NULL)
            {
                pkSrcPixels = GetReplacementData(pkTexture, FAILEDCONVERT);
                pkDestFmt = ppkPixFmts[pkRenderer->GetReplacementDataFormat()];
                pkThis->m_bReplacementData = true;
            }
        }
    }

    assert(pkSrcPixels && pkDestFmt);

    pkThis->m_uiSourceRevID = pkSrcPixels->GetRevisionID();
    pkThis->m_kPixelFormat = *pkDestFmt;
    pkThis->m_uiWidth = pkSrcPixels->GetWidth();
    pkThis->m_uiHeight = pkSrcPixels->GetHeight();

    pkThis->m_bMipmap = ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES) ||
        ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::MIP_DEFAULT) && 
        NiTexture::GetMipmapByDefault())) ? true : false;

    // Convert data format
    NiPixelData* pkFormatted 
        = NiImageConverter::GetImageConverter()->ConvertPixelData(
        *pkSrcPixels, *pkDestFmt, pkSrcPixels, pkThis->m_bMipmap);

    assert(pkFormatted);

    // Allocate texture
    if (!pkThis->m_pkD3DTexture)
        pkThis->CreateSurf(*pkFormatted);

    // Copy to texture
    if (pkThis->m_pkD3DTexture)
        pkThis->CopyDataToSurface(*pkFormatted);

    pkThis->UpdatePalette(pkSrcPixels->GetPalette());

    pkThis->m_uiFormattedSize = pkFormatted->GetTotalSizeInBytes();

    // Some of the objects used locally may have zero refcounts.  We have 
    // avoided using smart pointers in the function for speed.  Here, at the
    // end of the function, we assign them to smart pointers to force
    // destruction as needed
    NiPixelDataPtr spDestructor = pkFormatted;

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8SourceTextureData::NiDX8SourceTextureData(NiSourceTexture* pkTexture, 
    NiDX8Renderer* pkRenderer) : 
    NiDX8TextureData(pkTexture, pkRenderer),
    m_pkD3DTexture(0),
    m_uiSourceRevID(0),
    m_bReplacementData(false),
    m_bMipmap(false),
    m_uiFormattedSize(0),
    m_uiLevelsSkipped(0)
{
    /* */
}
//---------------------------------------------------------------------------
NiDX8SourceTextureData::~NiDX8SourceTextureData()
{
    if (m_pkD3DTexture)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DTexture);
        D3D_POINTER_RELEASE(m_pkD3DTexture);
        m_pkD3DTexture = 0;
    }
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE8 NiDX8SourceTextureData::GetD3DTexture() const
{
    return m_pkD3DTexture;
}
//---------------------------------------------------------------------------
bool NiDX8SourceTextureData::IsLoaded() const
{
    if (m_pkD3DTexture == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8SourceTextureData::CreateSurf(const NiPixelData& kPixels)
{
    D3DFORMAT eD3DFmt = NiDX8PixelFormat::DetermineD3DFormat(m_kPixelFormat);
    m_uiLevels = kPixels.GetNumMipmapLevels();

    LPDIRECT3DDEVICE8 pD3DDevice8 = m_pkRenderer->GetD3DDevice8();

    unsigned int uiSkipLevels = ms_uiSkipLevels;
    if (uiSkipLevels > m_uiLevels - 1)
        uiSkipLevels = m_uiLevels - 1;
    
    m_uiWidth >>= uiSkipLevels;
    m_uiHeight >>= uiSkipLevels;
    m_uiLevelsSkipped = uiSkipLevels;

    assert (ms_uiSkipLevels == 0 || m_uiLevels != 0);

    LPDIRECT3DTEXTURE8 pkD3DTexture = NULL;
    HRESULT eD3DRet = pD3DDevice8->CreateTexture(m_uiWidth, m_uiHeight,
        m_uiLevels - m_uiLevelsSkipped, 0, eD3DFmt, D3DPOOL_MANAGED, 
        &pkD3DTexture);
    if (FAILED(eD3DRet) || pkD3DTexture == NULL)
    {
        NiDX8Renderer::Warning("NiDX8SourceTextureData::CreateSurf> Failed"
            " CreateImageSurface - %s\n", 
            NiDX8ErrorString((unsigned int)eD3DRet));
        m_pkD3DTexture = NULL;
        return false;
    }

    m_pkD3DTexture = pkD3DTexture;

    // Attach palette if the surface is palettized

    return true;
}
//---------------------------------------------------------------------------
void NiDX8SourceTextureData::CopyDataToSurface(const NiPixelData& kPixels)
{
    if (m_pkD3DTexture == NULL ||
        m_pkD3DTexture->GetType() == D3DRTYPE_CUBETEXTURE ||
        m_pkD3DTexture->GetType() == D3DRTYPE_VOLUMETEXTURE)
    {
        return;
    }

    const unsigned char* pucPixels = kPixels.GetPixels();
    m_uiLevels = kPixels.GetNumMipmapLevels();

    assert(m_pkD3DTexture);
    LPDIRECT3DTEXTURE8 pkD3DTexture = (LPDIRECT3DTEXTURE8)m_pkD3DTexture;
    LPDIRECT3DSURFACE8 pkMipLevel;
    for (unsigned int i = 0; i < m_uiLevels - m_uiLevelsSkipped; i++)
    {
        HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(i, &pkMipLevel);
        if (FAILED(eD3dRet))
        {
            NiDX8Renderer::Error("NiDX8SourceTextureData::CopyDataToSurface>"
                " Failed GetSurfaceLevel (%d)- %s", i,
                NiDX8ErrorString((unsigned int)eD3dRet));
            return;
        }

        CopyDataToSurfaceLevel(kPixels, i + m_uiLevelsSkipped, pkMipLevel);

        D3D_POINTER_RELEASE(pkMipLevel);
    }
}
//---------------------------------------------------------------------------
void NiDX8SourceTextureData::CopyDataToSurfaceLevel(
    const NiPixelData& kPixels, unsigned int uiLevel, 
    LPDIRECT3DSURFACE8 pkMipLevel)
{
    D3DLOCKED_RECT kLockRect;
    D3DSURFACE_DESC kSurfDesc;

    HRESULT eD3dRet = pkMipLevel->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Error("NiDX8SourceTextureData::CopyDataToSurface>"
            " Failed GetDesc - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        return;
    }

    eD3dRet = pkMipLevel->LockRect(&kLockRect, NULL, 0);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Error("NiDX8SourceTextureData::CopyDataToSurface>"
            " Failed GetSurfaceLevel - %s", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        return;
    }

    unsigned int uiSrcRowSize = kPixels.GetWidth(uiLevel) * 
        kPixels.GetPixelStride();
    unsigned int uiDestRowSize = (unsigned int)kLockRect.Pitch;
    unsigned int uiMinNumRows = 
        (kPixels.GetHeight(uiLevel) > kSurfDesc.Height ? 
        kSurfDesc.Height : kPixels.GetHeight(uiLevel));

    if (kPixels.GetPixelFormat().GetCompressed())
    {
        // For compressed formats, the pitch = the number of bytes per
        // row of blocks
        // Each row of blocks is 4 rows of pixels
        assert (kSurfDesc.Format == D3DFMT_DXT1 ||
            kSurfDesc.Format == D3DFMT_DXT2 ||
            kSurfDesc.Format == D3DFMT_DXT3 ||
            kSurfDesc.Format == D3DFMT_DXT4 ||
            kSurfDesc.Format == D3DFMT_DXT5);
        uiDestRowSize /= 4;

        // kPixels.GetPixelStride = 0 for compressed formats; need to
        // recalculate and account for non-divisible-by-four pixel counts
        if (kSurfDesc.Format == D3DFMT_DXT1)
            uiSrcRowSize = ((kPixels.GetWidth(uiLevel) + 3) & 0xFFFFFFC) / 2;
        else
            uiSrcRowSize = (kPixels.GetWidth(uiLevel) + 3) & 0xFFFFFFC;

        // Account for non-divisible-by-four pixel counts;
        uiMinNumRows = (uiMinNumRows + 3) & 0xFFFFFFC;
    }

    if (uiDestRowSize != uiSrcRowSize)
    {
        unsigned int uiMinRowSize = (uiSrcRowSize > uiDestRowSize ? 
            uiDestRowSize : uiSrcRowSize); 

        const unsigned char* pucSrc = kPixels.GetPixels(uiLevel);
        unsigned char* pucDest = (unsigned char*)(kLockRect.pBits);
        for (unsigned int y = 0; y < uiMinNumRows; y++)
        {
            memcpy(pucDest, pucSrc, uiMinRowSize);

            pucSrc += uiSrcRowSize;
            pucDest += kLockRect.Pitch;
        }
    }
    else
    {
        unsigned int uiDataSize = uiSrcRowSize * uiMinNumRows;
        assert (kPixels.GetSizeInBytes(uiLevel) >= uiDataSize);
        memcpy((unsigned char*)(kLockRect.pBits), 
            kPixels.GetPixels(uiLevel), uiDataSize);
    }

    pkMipLevel->UnlockRect();
}
//---------------------------------------------------------------------------
void NiDX8SourceTextureData::Update()
{
    // Textures using pixel replacement data needs not be updated
    if (m_bReplacementData)
        return;

    NiPixelData* pkSrcPixels = 
        ((NiSourceTexture*)m_pkTexture)->GetSourcePixelData();

    if (pkSrcPixels)
    {
        bool bPaletteExpand = UpdatePalette(pkSrcPixels->GetPalette());

        // The most common reason for this case below is a change to the
        // pixels in the pixel data object.  We may also have to enter this 
        // case when a palette changes and the destination format has no
        // palette (in which case the palette must be re-expanded into the
        // RGB(A) texture data, and expensive operation)
        if ((pkSrcPixels->GetRevisionID() != m_uiSourceRevID) 
            || bPaletteExpand)
        {
            // Convert data format
            NiPixelData* pkFormatted = 
                NiImageConverter::GetImageConverter()->ConvertPixelData(
                    *pkSrcPixels, m_kPixelFormat, pkSrcPixels, m_bMipmap);

            assert(pkFormatted);

            m_uiSourceRevID = pkSrcPixels->GetRevisionID();

            // Copy to DirectDraw Surface
            if (m_pkTexture)
                CopyDataToSurface(*pkFormatted);

            // Some of the objects used locally may have zero refcounts.  
            // We have avoided using smart pointers in the function for speed.
            // Here, at the end of the function, we assign them to smart 
            // pointers to force destruction as needed
            NiPixelDataPtr spDestructor = pkFormatted;
        }
    }
}
//---------------------------------------------------------------------------
bool NiDX8SourceTextureData::UpdatePalette(NiPalette* pkNewPalette)
{
    bool bPaletteExpand = false;

    // If the Pixel Data has a Palette, We need to check for:
    // 1) New palette attached to data
    // 2) Palette elements changed
    if (pkNewPalette)
    {
        unsigned int uiPalRevID = pkNewPalette->GetRevisionID();


        // We know that the dest is not palettized, so if the palette
        // entries have changed, then we need to re-expand the data
        if (m_uiPalRevID != uiPalRevID)
            bPaletteExpand = true;

        m_uiPalRevID = uiPalRevID;

        // We know that the dest is not palettized, so if the palette
        // itself has changed, then we need to re-expand the data
        if (m_spPalette != pkNewPalette)
        {
            m_spPalette = pkNewPalette;
            bPaletteExpand = true;
        }
    }

    return bPaletteExpand;
}
//---------------------------------------------------------------------------
bool NiDX8SourceTextureData::LoadTextureFile(const char* pcFilename,
    NiDX8Renderer* pkRenderer, const NiTexture::FormatPrefs& kPrefs)
{
    if (pkRenderer == NULL)
        return false;

    LPDIRECT3DDEVICE8 pkD3DDevice = pkRenderer->GetD3DDevice();
    if (pkD3DDevice == NULL)
        return false;

    // Find file
    char acStandardFilename[NI_MAX_PATH];
    strcpy(acStandardFilename, pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    D3DXIMAGE_FILEFORMAT eFormat = D3DXIFF_FORCE_DWORD;

    if (stricmp(pcExt, ".bmp") == 0)
        eFormat = D3DXIFF_BMP;
    else if (stricmp(pcExt, ".tga") == 0)
        eFormat = D3DXIFF_TGA;
    else if (stricmp(pcExt, ".dds") == 0)
        eFormat = D3DXIFF_DDS;

    if (eFormat == D3DXIFF_FORCE_DWORD)
        return false;

    NiFile* pkIstr = NiFile::GetFile(acStandardFilename, NiFile::READ_ONLY);
    if ((!pkIstr) || (!(*pkIstr)))
    {
        delete pkIstr;
        return false;
    }

    unsigned int uiBufferLength = pkIstr->GetFileSize();
    if (uiBufferLength == 0)
    {
        delete pkIstr;
        return false;
    }

    // Read file into memory
    unsigned char* pucBuffer = new unsigned char[uiBufferLength];
    pkIstr->Read(pucBuffer, uiBufferLength);

    delete pkIstr;

    D3DXIMAGE_INFO kImageInfo;
    HRESULT hr = D3DXGetImageInfoFromFileInMemory((VOID*)pucBuffer, 
        uiBufferLength, &kImageInfo);

    if (FAILED(hr))
    {
        delete[] pucBuffer;
        return false;
    }

    // Special case: any bump maps not in a signed format
    // must have data massaged in NiPixelData format
    if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP &&
        kImageInfo.Format != D3DFMT_V8U8 &&
        kImageInfo.Format != D3DFMT_Q8W8V8U8 &&
        kImageInfo.Format != D3DFMT_V16U16 &&
        kImageInfo.Format != D3DFMT_L6V5U5 &&
        kImageInfo.Format != D3DFMT_X8L8V8U8 &&
        kImageInfo.Format != D3DFMT_A2W10V10U10)
    {
        delete[] pucBuffer;
        return false;
    }

    LPDIRECT3DBASETEXTURE8 pkD3DTexture = NULL;

    if (kImageInfo.ResourceType == D3DRTYPE_TEXTURE)
    {
        LPDIRECT3DTEXTURE8 pk2DTexture = NULL;
        hr = D3DXCreateTextureFromFileInMemory(pkD3DDevice,
            (VOID*)pucBuffer, uiBufferLength, &pk2DTexture);
        pkD3DTexture = (LPDIRECT3DBASETEXTURE8)pk2DTexture;
    }
    else if (kImageInfo.ResourceType == D3DRTYPE_CUBETEXTURE)
    {
        assert (eFormat == D3DXIFF_DDS);
        LPDIRECT3DCUBETEXTURE8 pkCubeTexture = NULL;
        hr = D3DXCreateCubeTextureFromFileInMemory(pkD3DDevice,
            (VOID*)pucBuffer, uiBufferLength, &pkCubeTexture);
        pkD3DTexture = (LPDIRECT3DBASETEXTURE8)pkCubeTexture;
    }
    else if (kImageInfo.ResourceType == D3DRTYPE_VOLUMETEXTURE)
    {
        assert (eFormat == D3DXIFF_DDS);
        LPDIRECT3DVOLUMETEXTURE8 pk3DTexture = NULL;
        hr = D3DXCreateVolumeTextureFromFileInMemory(pkD3DDevice,
            (VOID*)pucBuffer, uiBufferLength, &pk3DTexture);
        pkD3DTexture = (LPDIRECT3DBASETEXTURE8)pk3DTexture;
    }
    else
    {
        hr = D3DERR_INVALIDCALL;
    }

    delete[] pucBuffer;

    if (FAILED(hr) || pkD3DTexture == NULL)
        return false;

    bool bSuccess = InitializeFromD3DTexture(pkD3DTexture);
    if (bSuccess == false)
        pkD3DTexture->Release();

    return bSuccess;
}
//---------------------------------------------------------------------------
bool NiDX8SourceTextureData::InitializeFromD3DTexture(
    LPDIRECT3DBASETEXTURE8 pkD3DTexture)
{
    m_uiLevels = pkD3DTexture->GetLevelCount();
    m_bMipmap = (m_uiLevels != 1);

    m_uiFormattedSize = 0;
    D3DRESOURCETYPE eType = pkD3DTexture->GetType();
    if (eType == D3DRTYPE_TEXTURE)
    {
        LPDIRECT3DTEXTURE8 pk2DTexture = (LPDIRECT3DTEXTURE8)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        for (unsigned int i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pk2DTexture->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;

                // Currently do not support palettized D3D textures
                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
            }

            m_uiFormattedSize += kDesc.Width * kDesc.Height * 
                m_kPixelFormat.GetBitsPerPixel() / 8;
        }
    }
    else if (eType == D3DRTYPE_CUBETEXTURE)
    {
        LPDIRECT3DCUBETEXTURE8 pkCubeTexture = 
            (LPDIRECT3DCUBETEXTURE8)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        for (unsigned int i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pkCubeTexture->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;
                // Currently do not support palettized D3D textures
                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
            }

            m_uiFormattedSize += kDesc.Width * kDesc.Height * 
                m_kPixelFormat.GetBitsPerPixel() / 8;
        }

        m_uiFormattedSize *= 6;
    }
    else if (eType == D3DRTYPE_VOLUMETEXTURE)
    {
        LPDIRECT3DVOLUMETEXTURE8 pk3DTexture = 
            (LPDIRECT3DVOLUMETEXTURE8)pkD3DTexture;

        D3DVOLUME_DESC kDesc;
        for (unsigned int i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pk3DTexture->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;

                // Currently do not support palettized D3D textures
                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
            }

            m_uiFormattedSize += kDesc.Width * kDesc.Height * kDesc.Depth *
                m_kPixelFormat.GetBitsPerPixel() / 8;
        }
    }

    m_pkD3DTexture = pkD3DTexture;

    return true;
}
//---------------------------------------------------------------------------
