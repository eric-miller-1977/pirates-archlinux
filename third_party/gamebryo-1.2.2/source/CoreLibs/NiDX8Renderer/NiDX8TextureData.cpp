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

#include "NiDX8TextureData.h"
#include "NiDX8Renderer.h"

#include <NiImageConverter.h>

//---------------------------------------------------------------------------
NiDX8TextureData::NiDX8TextureData(NiTexture* pkTexture,    
    NiDX8Renderer* pkRenderer) : NiTexture::RendererData(pkTexture)
{
    m_pkRenderer = pkRenderer;

    m_uiWidth = 0;
    m_uiHeight = 0;
    m_uiLevels = 0;
    m_uiPalette = 0;
    m_uiPalRevID = 0;
}
//---------------------------------------------------------------------------
NiDX8TextureData::~NiDX8TextureData()
{
}
//---------------------------------------------------------------------------
const NiDX8PixelFormat* NiDX8TextureData::FindClosestPixelFormat(
    NiDX8Renderer* pkRenderer, const NiTexture::FormatPrefs& kPrefs,
    NiDX8PixelFormat** ppkDestFmts)
{
    NiTexture::FormatPrefs::PixelLayout eLayout = kPrefs.m_ePixelLayout;
    NiTexture::FormatPrefs::AlphaFormat eAlpha = kPrefs.m_eAlphaFmt;

    if (eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        eLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    }
    else 
    if ((eLayout == NiTexture::FormatPrefs::PALETTIZED_8) &&
        ((eAlpha == NiTexture::FormatPrefs::ALPHA_DEFAULT) ||
        (eAlpha == NiTexture::FormatPrefs::NONE)))
    {
        if (ppkDestFmts[NiDX8Renderer::TEX_PAL8])
            return ppkDestFmts[NiDX8Renderer::TEX_PAL8];
    }
    else 
    if ((eLayout == NiTexture::FormatPrefs::PALETTIZED_8) &&
        ((eAlpha == NiTexture::FormatPrefs::BINARY) ||
        (eAlpha == NiTexture::FormatPrefs::SMOOTH)))
    {
        if (ppkDestFmts[NiDX8Renderer::TEX_PALA8])
            return ppkDestFmts[NiDX8Renderer::TEX_PALA8];
    }

    switch (eLayout)
    {
        // If the above code didn't handle the palettized case, we have to
        // resort to using the RGB cases
        case NiTexture::FormatPrefs::PALETTIZED_8:
        // For now, treat compressed as 16-bit
        case NiTexture::FormatPrefs::COMPRESSED:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                case NiTexture::FormatPrefs::BINARY:
                {    
                    if (ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1])
                        return ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3])
                        return ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3];
                    break;
                }
            }
            // NO BREAK - fall to below
        }
        case NiTexture::FormatPrefs::HIGH_COLOR_16:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB565];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB555];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::BINARY:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    break;
                }
            }
            break;
        }
        case NiTexture::FormatPrefs::TRUE_COLOR_32:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB565])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB565];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGB555])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGB555];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::BINARY:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX8Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
                    break;
                }
            }
            break;
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
const NiDX8PixelFormat* NiDX8TextureData::FindMatchingPixelFormat(
    const NiPixelFormat& kSrcFmt, const NiTexture::FormatPrefs& kPrefs,
    NiDX8PixelFormat** ppkDestFmts)
{
    // * Must always select a pixel format that exists for the renderer
    // * We must select format pairs that can be converted between.  Use a 
    // less desirable format if the desirable format cannot supported by the 
    // current image converter
    // * In general, prefer matching the desires of the format prefs

    NiPixelFormat::Format eFmt = kSrcFmt.GetFormat();
    NiImageConverter* pkConvert = NiImageConverter::GetImageConverter();
    const NiDX8PixelFormat* pkDestFmt = NULL;

    if (kSrcFmt.GetSwizzleType() != NiPixelFormat::SWIZZLE_NONE)
        return NULL;

    if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        if ((eFmt == NiPixelFormat::BUMPLUMA) || 
            (eFmt == NiPixelFormat::RGBA))
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        return NULL;
    }

    switch (eFmt)
    {
        case NiPixelFormat::PAL:
        case NiPixelFormat::RGB:
        {
            if (kPrefs.m_ePixelLayout ==
                    NiTexture::FormatPrefs::COMPRESSED)
            {
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS5];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }

            bool bTrueColor = true;

            // Prefer true color formats for true color and high color
            // formats for high color, unless requested explicitly otherwise
            if ((bTrueColor && (kPrefs.m_ePixelLayout ==
                    NiTexture::FormatPrefs::HIGH_COLOR_16)) ||
                (!bTrueColor && (kPrefs.m_ePixelLayout !=
                    NiTexture::FormatPrefs::TRUE_COLOR_32)))
            {
                // Prefer 16 bit over 32 bit
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            else
            {
                // Prefer 32 bit over 16 bit
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB565];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGB555];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }

            // Last-ditch efforts to find _some_ working format
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }

            return NULL;
        }

        case NiPixelFormat::PALALPHA:
        case NiPixelFormat::RGBA:
            // fall down below to RGBA case
            break;
        
        case NiPixelFormat::COMPRESS1:
            if ((kPrefs.m_ePixelLayout 
                != NiTexture::FormatPrefs::HIGH_COLOR_16) &&
                (kPrefs.m_ePixelLayout !=
                    NiTexture::FormatPrefs::TRUE_COLOR_32))
            {
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            // No DXT1 support - fall down to RGBA
            break;

        case NiPixelFormat::COMPRESS3:
            if ((kPrefs.m_ePixelLayout 
                != NiTexture::FormatPrefs::HIGH_COLOR_16) &&
                (kPrefs.m_ePixelLayout !=
                    NiTexture::FormatPrefs::TRUE_COLOR_32))
            {
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            // No DXT3 support - fall down to RGBA
            break;

        case NiPixelFormat::COMPRESS5:
            if ((kPrefs.m_ePixelLayout 
                != NiTexture::FormatPrefs::HIGH_COLOR_16) &&
                (kPrefs.m_ePixelLayout !=
                    NiTexture::FormatPrefs::TRUE_COLOR_32))
            {
                pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS5];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            // No DXT5 support - fall down to RGBA
            break;

        case NiPixelFormat::BUMP:
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            return NULL;

        case NiPixelFormat::BUMPLUMA:
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            return NULL;

        default:
            return NULL;
    }

    // Default to RGBA case
    if (kPrefs.m_ePixelLayout ==
            NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kPrefs.m_eAlphaFmt == 
            NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS5];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS3];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS5];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_COMPRESS1];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }

    bool bTrueColor = true;

    // Prefer true color formats for true color and high color
    // formats for high color, unless requested explicitly otherwise
    if ((bTrueColor && (kPrefs.m_ePixelLayout ==
            NiTexture::FormatPrefs::HIGH_COLOR_16)) ||
        (!bTrueColor && (kPrefs.m_ePixelLayout !=
            NiTexture::FormatPrefs::TRUE_COLOR_32)))
    {
        // Prefer 16 bit over 32 bit
        if (kPrefs.m_eAlphaFmt ==
            NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }
    else
    {
        // Prefer 32 bit over 16 bit
        pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA8888];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }

        if (kPrefs.m_eAlphaFmt ==
            NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX8Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
void NiDX8TextureData::ClearTextureData(NiDX8Renderer* pkRenderer)
{
    NiTexture* pkTexture = NiTexture::GetListHead();

    while (pkTexture)
    {
        NiDX8TextureData* pkData = (NiDX8TextureData*)
            (pkTexture->GetRendererData());

        if (pkData)
        {
            pkTexture->SetRendererData(NULL);
            delete pkData;
        }

        pkTexture = pkTexture->GetListNext();
    }
}
//---------------------------------------------------------------------------
bool NiDX8TextureData::InitializeFromD3DTexture(
    LPDIRECT3DBASETEXTURE8 pkD3DTexture)
{
    m_uiLevels = pkD3DTexture->GetLevelCount();

    D3DRESOURCETYPE eType = pkD3DTexture->GetType();
    if (eType == D3DRTYPE_TEXTURE)
    {
        LPDIRECT3DTEXTURE8 pk2DTexture = (LPDIRECT3DTEXTURE8)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        HRESULT hr = pk2DTexture->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;

        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
    }
    else if (eType == D3DRTYPE_CUBETEXTURE)
    {
        LPDIRECT3DCUBETEXTURE8 pkCubeTexture = 
            (LPDIRECT3DCUBETEXTURE8)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        HRESULT hr = pkCubeTexture->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;
        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
    }
    else if (eType == D3DRTYPE_VOLUMETEXTURE)
    {
        LPDIRECT3DVOLUMETEXTURE8 pk3DTexture = 
            (LPDIRECT3DVOLUMETEXTURE8)pkD3DTexture;

        D3DVOLUME_DESC kDesc;
        HRESULT hr = pk3DTexture->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;

        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        m_kPixelFormat = NiDX8PixelFormat(kDesc.Format);
    }

    return true;
}
//---------------------------------------------------------------------------
