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

#include "NiDX8SourceCubeMapData.h"
#include "NiDX8Renderer.h"

#include <NiImageConverter.h>

//---------------------------------------------------------------------------
NiDX8SourceCubeMapData* NiDX8SourceCubeMapData::Create(
    NiSourceCubeMap* pkTexture, NiDX8Renderer* pkRenderer)
{
    NiDX8PixelFormat** ppkPixFmts = pkRenderer->GetTextureFormatArray(
        NiDX8Renderer::TEXUSE_CUBE);

    // Quick-out if no cube map formats supported
    unsigned int i;
    for (i = 0; i < NiDX8Renderer::TEX_NUM; i++)
    {
        if (ppkPixFmts[i] != NULL)
            break;
    }
    if (i == NiDX8Renderer::TEX_NUM)
    {
        NiDX8Renderer::Warning("NiDX8SourceCubeMapData::Create> "
           "No Cube Map texture formats supported\n");
        return NULL;
    }

    NiDX8SourceCubeMapData* pkThis = new NiDX8SourceCubeMapData(
        pkTexture, pkRenderer);
    NiPixelDataPtr aspSrcPixels[NiSourceCubeMap::FACE_NUM];
    const NiPixelFormat* pkSrcFmt = NULL;
    unsigned int uiSize = 0;
    unsigned int uiSrcMipmapLevels = 0;

    bool abBadData[NiSourceCubeMap::FACE_NUM];
    bool bReplaceAll = false;

    for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++)
    {
        abBadData[i] = false;
        aspSrcPixels[i] = NULL;
    
        const char* pcFilename = pkTexture->GetFacePlatformFilename(
            (NiSourceCubeMap::FaceID)i);
        if (pcFilename)
        {
            // Import file into pixel data object
            aspSrcPixels[i] = 
                NiImageConverter::GetImageConverter()->ReadImageFile(
                pcFilename, NULL);
        }
        else
        {
            // Use existing source pixel data
            aspSrcPixels[i] = pkTexture->GetFaceSourcePixelData(
                (NiSourceCubeMap::FaceID)i);
        }

        if (!aspSrcPixels[i])
        {
            aspSrcPixels[i] = GetReplacementData(pkTexture, FILENOTFOUND);
            abBadData[i] = true;
            bReplaceAll = true;
        }

        pkThis->m_auiSourceRevID[i] = aspSrcPixels[i]->GetRevisionID();

        // must check the image dimensions - height must equal width, the
        // dimension must be a power of two, and all faces must have the same
        // dimensions as each other.
        if (!uiSize)
        {
            if((aspSrcPixels[i]->GetWidth() != 
                aspSrcPixels[i]->GetHeight()) ||
                !IsPowerOf2(aspSrcPixels[i]->GetWidth()))
            {
                aspSrcPixels[i] = GetReplacementData(pkTexture, 
                    BADDIMENSIONS);
                abBadData[i] = true;
                bReplaceAll = true;
            }

            uiSize = aspSrcPixels[i]->GetWidth();
            uiSrcMipmapLevels = aspSrcPixels[i]->GetNumMipmapLevels();
        }
        else
        {
            if ((uiSize != aspSrcPixels[i]->GetWidth()) ||
                (uiSize != aspSrcPixels[i]->GetHeight()) ||
                (uiSrcMipmapLevels != aspSrcPixels[i]->GetNumMipmapLevels()))
            {
                aspSrcPixels[i] = GetReplacementData(pkTexture, 
                    BADDIMENSIONS);
                abBadData[i] = true;
                bReplaceAll = true;
            }
        }

        // Every face must have the same source image pixel format
        if (pkSrcFmt)
        {
            if (*pkSrcFmt != aspSrcPixels[i]->GetPixelFormat())
            {
                aspSrcPixels[i] = GetReplacementData(pkTexture, 
                    NOCUBEMAPMATCH);
                abBadData[i] = true;
                bReplaceAll = true;
            }
        }
        else
        {
            pkSrcFmt = &(aspSrcPixels[i]->GetPixelFormat());
        }
    }

    const NiTexture::FormatPrefs& kPrefs = pkTexture->GetFormatPreferences();
    const NiDX8PixelFormat* pkDestFmt = pkThis->FindMatchingPixelFormat(
        aspSrcPixels[0]->GetPixelFormat(), kPrefs, ppkPixFmts);
    if (!pkDestFmt)
    {
        for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++ )
        {
            aspSrcPixels[i] = GetReplacementData(pkTexture, NOCUBEMAPMATCH);
            abBadData[i] = true;
            bReplaceAll = true;
        }
        pkDestFmt = pkRenderer->GetTextureFormatArray(
            NiDX8Renderer::TEXUSE_TEX)[pkRenderer->GetReplacementDataFormat()];
    }

    assert(pkDestFmt);

    if ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES) ||
        ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::MIP_DEFAULT) && 
        NiTexture::GetMipmapByDefault()) && pkRenderer->GetMipmapCubeMaps())
    {
        pkThis->m_bMipmap = true;
    }
    else
    {
        pkThis->m_bMipmap = false;
    }

    pkThis->m_kPixelFormat = *pkDestFmt;
    pkThis->m_uiWidth = pkThis->m_uiHeight = uiSize;

    NiPixelDataPtr aspFormatted[NiSourceCubeMap::FACE_NUM];

    for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++ )
    {
        if (abBadData[i])
        {
            aspFormatted[i] = aspSrcPixels[i];
            continue;
        }

        // Convert data format
        aspFormatted[i] = 
            NiImageConverter::GetImageConverter()->ConvertPixelData(
            *(aspSrcPixels[i]), *pkDestFmt, aspSrcPixels[i], 
            pkThis->m_bMipmap);

        if (!aspFormatted[i])
        {
            aspFormatted[i] = GetReplacementData(pkTexture, FAILEDCONVERT);
            abBadData[i] = true;
            bReplaceAll = true;
        }

        pkThis->m_uiFormattedSize += aspFormatted[i]->GetTotalSizeInBytes();
    }

    // If one face has a replacement texture, then all the others need a 
    // replacement texture as well
    if (bReplaceAll)
    {
        for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++ )
        {
            if (abBadData[i])
                continue;

            aspFormatted[i] = GetReplacementData(pkTexture, NOCUBEMAPMATCH);
        }
        pkThis->m_uiWidth = pkThis->m_uiHeight = aspFormatted[0]->GetWidth();

        pkThis->m_uiFormattedSize = NiSourceCubeMap::FACE_NUM * 
            aspFormatted[0]->GetTotalSizeInBytes();
        pkThis->m_bReplacementData = true;
    }

    pkThis->m_uiLevels = pkRenderer->GetMipmapCubeMaps() 
        ? aspFormatted[0]->GetNumMipmapLevels() : 1;

    // Allocate cube map texture
    pkThis->CreateCubeMap();

    if (!pkThis->m_pkD3DCubeMap)
    {
        delete pkThis;
        return NULL;
    }

    for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++ )
    {
        // Copy to texture
        pkThis->CopyDataToCubeMapFace(*(aspFormatted[i]),
            (NiSourceCubeMap::FaceID)i);
    }

    // Cube maps only support a single palette shared by all faces.  As a
    // result, the palette from the POS_X face is used for all faces.
    pkThis->UpdatePalette(aspSrcPixels[0]->GetPalette());

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8SourceCubeMapData::~NiDX8SourceCubeMapData()
{
    if (m_pkD3DCubeMap)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DCubeMap);

        D3D_POINTER_RELEASE(m_pkD3DCubeMap);
        m_pkD3DCubeMap = 0;
    }
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE8 NiDX8SourceCubeMapData::GetD3DTexture() const
{
    return m_pkD3DCubeMap;
}
//---------------------------------------------------------------------------
bool NiDX8SourceCubeMapData::IsLoaded() const
{
    if (m_pkD3DCubeMap)
        return true;

    return false;
}
//---------------------------------------------------------------------------
NiDX8SourceCubeMapData::NiDX8SourceCubeMapData(NiSourceCubeMap* pkTexture, 
    NiDX8Renderer* pkRenderer)
    : NiDX8SourceTextureData(pkTexture, pkRenderer)
{
    m_pkD3DCubeMap = NULL;

    for (unsigned int i = 0; i < NiSourceCubeMap::FACE_NUM; i++)
        m_auiSourceRevID[i] = 0;
}
//---------------------------------------------------------------------------
bool NiDX8SourceCubeMapData::CreateCubeMap()
{
    D3DFORMAT eD3DFmt = m_kPixelFormat.GetD3DFormat();

    LPDIRECT3DDEVICE8 pkD3DDevice8 = m_pkRenderer->GetD3DDevice8();

    HRESULT eD3dRet = pkD3DDevice8->CreateCubeTexture(m_uiWidth, m_uiLevels,
        0, eD3DFmt, D3DPOOL_MANAGED, &m_pkD3DCubeMap);
    if (FAILED(eD3dRet))
    {
        NiDX8Renderer::Warning("NiDX8SourceCubeMapData::CreateSurf> "
           "Failed CreateImageSurface - %s\n", 
            NiDX8ErrorString((unsigned int)eD3dRet));
        m_pkD3DCubeMap = NULL;
        return false;
    }
    
    return true;
}
//---------------------------------------------------------------------------
void NiDX8SourceCubeMapData::CopyDataToCubeMapFace(
    const NiPixelData& kPixels, NiSourceCubeMap::FaceID eFace)
{
    const unsigned char* pucPixels = kPixels.GetPixels();

    assert(m_pkD3DCubeMap);

    for (unsigned int i = 0; i < m_uiLevels; i++)
    {
        LPDIRECT3DSURFACE8 pkMipLevel;
        HRESULT eD3dRet = m_pkD3DCubeMap->GetCubeMapSurface(
            (D3DCUBEMAP_FACES)eFace, i, &pkMipLevel);

        if (FAILED(eD3dRet))
        {
            NiDX8Renderer::Error("NiDX8SourceCubeMapData::CopyDataToSurface>"
                " Failed GetSurfaceLevel (%d)- %s", i,
                NiDX8ErrorString((unsigned int)eD3dRet));
            D3D_POINTER_RELEASE(m_pkD3DCubeMap);
            return;
        }

        CopyDataToSurfaceLevel(kPixels, i, pkMipLevel);

        D3D_POINTER_RELEASE(pkMipLevel);
    }
}
//---------------------------------------------------------------------------
void NiDX8SourceCubeMapData::Update()
{
    // Textures using pixel replacement data needs not be updated
    if (m_bReplacementData)
        return;

    NiSourceCubeMap* pkTex = (NiSourceCubeMap*)m_pkTexture;

    bool bPaletteExpand = false;
    unsigned int i;
    for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++)
    {
        NiPixelData* pkFace = pkTex->GetFaceSourcePixelData(
            (NiSourceCubeMap::FaceID)i);
        if (pkFace)
        {
            if (UpdatePalette(pkFace->GetPalette()))
                bPaletteExpand = true;

            break;
        }
    }
    
    for (i = 0; i < NiSourceCubeMap::FACE_NUM; i++)
    {
        NiPixelData* pkSrcPixels = pkTex->GetFaceSourcePixelData(
            (NiSourceCubeMap::FaceID)i);

        if (pkSrcPixels)
        {
            // The most common reason for this case below is a change to the
            // pixels in the pixel data object.  We may also have to enter this 
            // case when a palette changes and the destination format has no
            // palette (in which case the palette must be re-expanded into the
            // RGB(A) texture data, and expensive operation)
            if ((pkSrcPixels->GetRevisionID() != m_auiSourceRevID[i]) 
                || bPaletteExpand)
            {
                // Convert data format
                NiPixelData* pkFormatted = 
                    NiImageConverter::GetImageConverter()->ConvertPixelData(
                        *pkSrcPixels, m_kPixelFormat, pkSrcPixels, m_bMipmap);

                assert(pkFormatted);

                m_auiSourceRevID[i] = pkSrcPixels->GetRevisionID();

                // Copy to DirectDraw Surface
                if (m_pkD3DCubeMap)
                    CopyDataToCubeMapFace(*pkFormatted, 
                        (NiSourceCubeMap::FaceID)i);

                // Some of the objects used locally may have zero refcounts.  
                // We have avoided using smart pointers in the function for speed.
                // Here, at the end of the function, we assign them to smart 
                // pointers to force destruction as needed
                NiPixelDataPtr spDestructor = pkFormatted;
            }
        }
    }
}
//---------------------------------------------------------------------------
