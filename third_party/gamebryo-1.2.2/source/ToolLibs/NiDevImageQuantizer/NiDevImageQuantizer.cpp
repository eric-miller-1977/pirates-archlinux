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

#include <NiPixelData.h>
#include "NiDevImageQuantizer.h"
#include "QuantizeUtil.h"
#include "NiTextureSwizzle.h"

#define DIRECTDRAW_VERSION 0x0700
#include <ddraw.h>

#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "ddraw.lib")

const NiPixelFormat NiDevImageQuantizer::XBOX_COMPRESS1(
    NiPixelFormat::COMPRESS1);
const NiPixelFormat NiDevImageQuantizer::XBOX_COMPRESS3(
    NiPixelFormat::COMPRESS3);
const NiPixelFormat NiDevImageQuantizer::XBOX_COMPRESS5(
    NiPixelFormat::COMPRESS5);

//---------------------------------------------------------------------------
typedef HRESULT (WINAPI * NILPDIRECTDRAWCREATEEXA)
    ( GUID FAR* lpGuid, LPVOID* lplpDD, REFIID iid, IUnknown FAR* pUnkOuter);


//---------------------------------------------------------------------------
bool NiDevImageQuantizer::Compress(NiPixelData& kDest, 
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
const NiPixelFormat* NiDevImageQuantizer::FindClosestPixelFormatXBOX(
        const NiTexture::FormatPrefs& kFmtPrefs, const NiPixelFormat& kSrcFmt,
        const NiPixelFormat& kDesiredFmt)
{
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kDesiredFmt == XBOX_COMPRESS1)
            return &XBOX_COMPRESS1;
        else if (kDesiredFmt == XBOX_COMPRESS3)
            return &XBOX_COMPRESS3;
        else if (kDesiredFmt == XBOX_COMPRESS5)
            return &XBOX_COMPRESS5;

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
NiDevImageQuantizer* NiDevImageQuantizer::Create()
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

    NiDevImageQuantizer* pkThis = new NiDevImageQuantizer;

    pkThis->m_pkDD7 = pkDD7;

    pkThis->m_pkDDrawDLL = hInst;

    return pkThis;
}
//---------------------------------------------------------------------------
NiDevImageQuantizer::NiDevImageQuantizer()
: m_kRGBAFormat(0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000, 32)
{
    m_pkDD7 = NULL;
    m_pkDDrawDLL = 0;
    m_pQuantUtil = new QuantizeUtil;
}
//---------------------------------------------------------------------------
NiDevImageQuantizer::~NiDevImageQuantizer()
{
    if (m_pkDD7)
        m_pkDD7->Release();

    FreeLibrary((HINSTANCE)m_pkDDrawDLL);
    delete m_pQuantUtil;
}
//---------------------------------------------------------------------------
void NiDevImageQuantizer::SetNumberOfColorBits( unsigned int uiColorBits )
{
    assert(m_pQuantUtil);
    
    if (m_pQuantUtil)
        m_pQuantUtil->SetNumberOfColorBits( uiColorBits );
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::CanConvertPixelData(
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDestFmt)
{
    if (NiDevImageConverter::CanConvertPixelData(kSrcFmt, kDestFmt))
        return true;

    // One more case can be handled - compressing textures
    // If the source can be converted to the given RGBA format, then
    // this converter can compress that format
    if (kDestFmt.GetCompressed() &&
        NiDevImageConverter::CanConvertPixelData(kSrcFmt, m_kRGBAFormat))
        return true;

    // One more case can be handled - palettizing textures
    // If the source can be converted to the given RGBA format, then this
    // converter can compress that format
    if (kDestFmt.GetPalettized() && 
        NiDevImageConverter::CanConvertPixelData(kSrcFmt, NiPixelFormat::RGBA32))
        return true;

/*    if (kSrcFmt != NiPixelFormat::RGBA)
        return false;

    unsigned int uiSrcBPP = kSrcFmt.GetBitsPerPixel();

    if (uiSrcBPP != 32)
        return false;
    
    if (kDestFmt == NiPixelFormat::PALA8 ||
        kDestFmt == NiPixelFormat::PALA4)
        return true;

    if (kDestFmt == NiPixelFormat::PAL8 ||
        kDestFmt == NiPixelFormat::PAL4)
        return true;
*/
    return false; 
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageQuantizer::ConvertPixelData(
    const NiPixelData& kSrc, const NiPixelFormat& kDestFmt, 
    NiPixelData* pkOptDest, bool bMipmap)
{
    // if the destination is compressed and the source is not the same
    // compressed format, then this converter is the only hope - we need not
    // even try the base class
    if (kDestFmt.GetCompressed() && (kDestFmt != kSrc.GetPixelFormat()))
    {
        NiPixelDataPtr spRGBATemp = NULL;

        if (NiDevImageConverter::CanConvertPixelData(kSrc.GetPixelFormat(), 
            m_kRGBAFormat))
        {
            // convert the data to the intermediate RGBA format that the 
            // compressor requries
            spRGBATemp = NiDevImageConverter::ConvertPixelData(
                kSrc, m_kRGBAFormat, NULL, bMipmap);            
        }
        else
        {
            // convert the data to the intermediate RGBA format that the 
            // compressor requries
            NiPixelDataPtr spNewSrc = ConvertPixelData(kSrc,
                NiPixelFormat::RGBA32, NULL, bMipmap);
            assert(spNewSrc);
            spRGBATemp = NiDevImageConverter::ConvertPixelData(
                *(spNewSrc), m_kRGBAFormat, NULL, bMipmap);
        }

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
bool NiDevImageQuantizer::ConvertPixelDataFormat(NiPixelData& kDest, 
    const NiPixelData& kSrc, int iMipmapLevel)
{
    NiPixelFormat::Format eDestFmt = kDest.GetPixelFormat().GetFormat();
    NiPixelFormat::Format eSrcFmt = kSrc.GetPixelFormat().GetFormat();

    if ((eDestFmt == NiPixelFormat::PAL ||
        eDestFmt == NiPixelFormat::PALALPHA) && 
        (eSrcFmt == NiPixelFormat::RGBA || eSrcFmt == NiPixelFormat::RGB || 
        CanConvertPixelData(kSrc.GetPixelFormat(), NiPixelFormat::RGBA32)))
    {
        unsigned int uiDestBPP = kDest.GetPixelFormat().GetBitsPerPixel();
        unsigned int uiSrcBPP = kSrc.GetPixelFormat().GetBitsPerPixel();

        if (uiDestBPP == 4 || uiDestBPP == 8)
        { 
            if (uiSrcBPP == 32)
            {
                SetNumberOfColorBits(uiDestBPP);
                return Quantize(kDest, kSrc, iMipmapLevel);
            }
            else
            {
                // We must now blow out to 32-bit
                bool bMipMap = kSrc.GetNumMipmapLevels() > 1;
                NiPixelDataPtr spNewSrc = ConvertPixelData(kSrc,
                    NiPixelFormat::RGBA32, NULL, bMipMap);
                assert(spNewSrc);
                
                SetNumberOfColorBits(uiDestBPP);
                return Quantize(kDest, *spNewSrc, iMipmapLevel);
            }
        }
    }
    else if (kDest.GetPixelFormat().GetCompressed() && 
        (kDest.GetPixelFormat() != kSrc.GetPixelFormat()))
    {
        return Compress(kDest, kSrc, iMipmapLevel);
    }
    

    return NiDevImageConverter::ConvertPixelDataFormat(kDest, kSrc, 
            iMipmapLevel);
    
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::Quantize(NiPixelData& kDest, 
    const NiPixelData& kSrc, int iMipmapLevel)
{
    unsigned int uiPalSize = m_pQuantUtil->GetNumberOfPaletteColors();

    // Image to be Quantized must be 32 bit RGBA
    const NiPixelFormat& kSrcFmt = kSrc.GetPixelFormat();

    // kSrcFmt & m_kRGBAFormat may have different color 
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

    const NiPixelFormat& kDestFmt = kDest.GetPixelFormat();


    // Step 1
    // Transfer src into quantizer structure

    unsigned long ulWidth = kSrc.GetTotalSizeInBytes()/kSrc.GetPixelStride();
    unsigned long ulHeight = 1;
    unsigned long ulPixelSize = kSrc.GetPixelStride();
    const unsigned char* pucPixels = kSrc.GetPixels();
    unsigned long ulBytes = ulPixelSize;


    // QuantizeUtil expects pixels to have RGB values
    // first and the last value reserved for alpha.
    // Quantizer doesn't care if values are read
    // as RGB, BGR, etc as quantization will
    // yield like formatted palettes.

    ImgInfo MyImgInfo;

    MyImgInfo.pucSaveIndexData = NULL;
    MyImgInfo.ulWidth = ulWidth;
    MyImgInfo.ulHeight = ulHeight;
    MyImgInfo.ulRowBytes = ulWidth * ulBytes;
    MyImgInfo.pucRGBAData = pucPixels;  
    MyImgInfo.pucIndexedData = NULL;

    MyImgInfo.ppucRowPointers = new const unsigned char*[ulHeight];
    
    unsigned long ulI;
    for (ulI=0; ulI< ulHeight; ulI++)
    {
        MyImgInfo.ppucRowPointers[ulI] = 
            pucPixels + ulI * ulWidth * ulBytes;
    }

    MyImgInfo.iInterlaced = 0;
    MyImgInfo.iChannels = ulBytes;
    MyImgInfo.iSampleDepth = 0;
    MyImgInfo.iNumPalette = 0;      
    MyImgInfo.iNumTrans = 0;    

    memset( MyImgInfo.Palette, 0 , sizeof(RGBAPixel) * uiPalSize );

    // Step 2
    // Quantize and get structure back
    m_pQuantUtil->Quantize(&MyImgInfo);

    // Step 3
    // Transfer structure to NiPixelData kDest
    // Later app could use for TGA-writer, etc.

    // pixel formats should match exactly - just memcpy rows, but
    // be sure to clear out the texels that are in the surface but
    // not in the source (when the surface is bigger than the source)
    unsigned char* pucDestPixels = kDest.GetPixels(0);

    if (uiPalSize == 16)
    {
        // This is 4-bit, we pack in the  info...

        // Check for odd size
        unsigned int uiByteSize = ulWidth * ulHeight;
        if (uiByteSize %2)
        {
            uiByteSize++;
        }

        unsigned char* pkPackedPixels = new unsigned char[uiByteSize];
        for (unsigned int i=0; i<ulWidth*ulHeight; i++)
        {
            if (i%2 == 0) // even
                pkPackedPixels[i>>1] = MyImgInfo.pucSaveIndexData[i];
            else
                pkPackedPixels[i>>1] |= MyImgInfo.pucSaveIndexData[i] << 4;
        }

         memcpy(pucDestPixels, pkPackedPixels, ulWidth * ulHeight >> 1);

        delete [] pkPackedPixels;
    }
    else
    {
        // Assume 8-bit
        memcpy(pucDestPixels, MyImgInfo.pucSaveIndexData, ulWidth * ulHeight);
    }

    // Copy in colormap
    // We allocate the palette to 256 regardless of the
    // uiPalSize since NiPalette always assumes 256.
    NiPalette::PaletteEntry* pkPalEntry = 
        new NiPalette::PaletteEntry[256];

    for ( ulI = 0; ulI < uiPalSize; ulI++ )
    {
        RGBAPixel* pkQuantPal = &(MyImgInfo.Palette[ulI]);
        NiPalette::PaletteEntry* pkPixPal = &(pkPalEntry[ulI]);
        
        pkPixPal->m_ucRed   = pkQuantPal->ucRed;
        pkPixPal->m_ucGreen = pkQuantPal->ucGreen;
        pkPixPal->m_ucBlue  = pkQuantPal->ucBlue;
        pkPixPal->m_ucAlpha = pkQuantPal->ucAlpha;
    }

    NiPalette* pkPal = new NiPalette(true, uiPalSize, pkPalEntry);

    kDest.SetPalette( pkPal );

   return true;
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::IsAnAlphaSupportedMipmapGenerationFormat(
    const NiPixelFormat& kSrcFmt)
{
    if (NiDevImageConverter::IsAnAlphaSupportedMipmapGenerationFormat(
        kSrcFmt))
        return true;

    // Quantizer also supports RGBA16 and BGRA16
    if ((kSrcFmt == NiPixelFormat::RGBA16) ||
        (kSrcFmt == NiPixelFormat::BGRA16))
        return true;

    return false;
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::IsANonAlphaSupportedMipmapGenerationFormat(
    const NiPixelFormat& kSrcFmt)
{
    if (NiDevImageConverter::IsANonAlphaSupportedMipmapGenerationFormat(
        kSrcFmt))
        return true;

    // Quantizer does not add any additional support yet.
    return false;
}
//---------------------------------------------------------------------------
NiPixelDataPtr NiDevImageQuantizer::GenerateMipmapLevels(
    NiPixelDataPtr spSrc, NiPixelDataPtr spOptDest)
{
    if (spSrc != NULL && spSrc->GetNumMipmapLevels() == 
        NiPixelData::ComputeMipmapLevels(spSrc->GetWidth(), spSrc->GetHeight()))
    {
        spOptDest = (NiPixelData*)spSrc;
        return spOptDest;
    }

    const NiPixelFormat& kSrcFmt = spSrc->GetPixelFormat();
    NiPixelFormat kDestFmt;

    kDestFmt = kSrcFmt;
    
    if ((kSrcFmt == NiPixelFormat::RGBA16) ||
        (kSrcFmt == NiPixelFormat::BGRA16))
    {
        if (kSrcFmt.GetBits(NiPixelFormat::ALPHA) > 0)
        {
            spSrc = ConvertPixelData(*spSrc, NiPixelFormat::RGBA32, 
                NULL, false);
        }
        else
        {
            spSrc = ConvertPixelData(*spSrc, NiPixelFormat::RGB24, 
                NULL, false);
        }
    }
    if (kSrcFmt.GetCompressed())
    {
        spSrc = ConvertPixelData(*spSrc, NiPixelFormat::RGBA32, 
                NULL, false);
    }

    NiPixelDataPtr spDest = NiDevImageConverter::GenerateMipmapLevels(spSrc, 
        spOptDest);

    assert(spDest->GetNumMipmapLevels() != 1);
    if (spDest && spDest->GetPixelFormat() != kDestFmt)
    {
        spDest = ConvertPixelData(*spDest, kDestFmt, spOptDest, true);
    }

    return spDest;
}
//---------------------------------------------------------------------------
NiPixelDataPtr NiDevImageQuantizer::ProcessPixelData(NiPixelDataPtr spPixelData, 
        NiTexture::FormatPrefs kPrefs, bool bMipMap, bool bUseAlphaIfAvailable,
        NiPixelFormat kDestFormat, unsigned int uiSizeDivideBy, bool bPS23Pass,
        NiDevImageConverter::Platform ePlatform, float fOutputLevel,
        const char* pcFilename, char* pcErrorBuffer, 
        unsigned int uiErrorBufferLength)
{
    bool bRequiresConversion = false;
    NiDevImageQuantizer* pkConverter = 
            (NiDevImageQuantizer*) NiImageConverter::GetImageConverter();
    assert(pkConverter);
        
    if (!spPixelData)
        return NULL;

    NiPixelFormat kOriginalFormat = spPixelData->GetPixelFormat();
    if (kOriginalFormat.GetFormat() == NiPixelFormat::RGBA && 
        kDestFormat.GetFormat() == NiPixelFormat::PAL)
    {
        kDestFormat = NiPixelFormat::PALALPHA;
    }

    if (kDestFormat != kOriginalFormat)
    {
        bRequiresConversion = true;
    }

    if (uiSizeDivideBy != 1)
        bRequiresConversion = true;

    if (bMipMap == true && spPixelData->GetNumMipmapLevels() == 1)
        bRequiresConversion = true;

    if (FormatHasAlpha(kDestFormat) && !bUseAlphaIfAvailable)
    {
        NiPixelFormat kNewFormat = kDestFormat;
        if (ConvertIfNecessaryForAlphaSwitch(kNewFormat))
        {
            // Pretty much blow everything out to 24 and then convert back
            spPixelData =  pkConverter->ConvertPixelData(*spPixelData, kNewFormat,
                NULL, bMipMap);
            kOriginalFormat = kNewFormat;
            bRequiresConversion = true;
        }
    }

    const NiPixelFormat* pkFinalFormat = pkConverter->FindClosestPixelFormat(
        ePlatform, kPrefs, kOriginalFormat, kDestFormat);

    if (*pkFinalFormat != kDestFormat)
    {
        kDestFormat = *pkFinalFormat;
        bRequiresConversion = true;
    }

    if (spPixelData && bRequiresConversion)
    {
        //Resize the image as necessary
        if (uiSizeDivideBy != 1 || bMipMap)
        {
            spPixelData = pkConverter->GenerateMipmapLevels(spPixelData, NULL);
            
            assert(spPixelData->GetNumMipmapLevels() != 1);
            if (spPixelData->GetNumMipmapLevels() != 1 && uiSizeDivideBy != 1)
            {
                unsigned int uiWhichMipMapLevel = 0;
                if (uiSizeDivideBy == 1)
                    uiWhichMipMapLevel = 0;
                else if (uiSizeDivideBy == 2)
                    uiWhichMipMapLevel = 1;
                else if (uiSizeDivideBy == 4)
                    uiWhichMipMapLevel = 2;
                else if (uiSizeDivideBy == 8)
                    uiWhichMipMapLevel = 3;
                else if (uiSizeDivideBy == 16)
                    uiWhichMipMapLevel = 4;
                else if (uiSizeDivideBy == 32)
                    uiWhichMipMapLevel = 5;
                else if (uiSizeDivideBy == 64)
                    uiWhichMipMapLevel = 6;
                else
                {
                    assert(!"uiSizeDivideBy must be a power of two!");
                    uiWhichMipMapLevel = 0;
                }

                unsigned int uiWidth = spPixelData->GetWidth(uiWhichMipMapLevel);
                unsigned int uiHeight= spPixelData->GetHeight(uiWhichMipMapLevel);
                unsigned int uiMipMapLevels = spPixelData->GetNumMipmapLevels() - uiWhichMipMapLevel;
                
                NiPixelDataPtr spTempData = new NiPixelData(uiWidth, uiHeight, 
                    spPixelData->GetPixelFormat(), uiMipMapLevels);
                if (spPixelData->GetPalette() != NULL)
                    spTempData->SetPalette(spPixelData->GetPalette());

                for (unsigned int ui = 0, uj = uiWhichMipMapLevel; ui < uiMipMapLevels; 
                    ui++, uj++)
                {
                    unsigned char* pcSrcPixels = spPixelData->GetPixels(uj);
                    unsigned char* pcDestPixels = spTempData->GetPixels(ui);

                    unsigned int uiSrcSize = spPixelData->GetSizeInBytes(uj);
                    assert(uiSrcSize == spTempData->GetSizeInBytes(ui));
                    memcpy(pcDestPixels, pcSrcPixels, uiSrcSize);
                }

                spPixelData = spTempData;
            }
        }
        
        //Compress or convert the image as necessary...
        if (kDestFormat != kOriginalFormat)
        {
            if (!pkConverter->CanConvertPixelData(kOriginalFormat, kDestFormat))
            {
                char* pcOriginalFormat = GetImageFormatString(kOriginalFormat);
                char* pcDestFormat = GetImageFormatString(kDestFormat);
                sprintf(pcErrorBuffer, "WARNING! Cannot convert texture, \"%s\" from a "
                    "%s format\n to a %s format...\n"
                    "Try recreating the original image"
                    " as a 32 bit R8G8B8A8 image.\n", 
                    pcFilename, pcOriginalFormat, pcDestFormat);

                delete pcOriginalFormat;
                delete pcDestFormat;
                return NULL;
            }
            spPixelData =  pkConverter->ConvertPixelData(*spPixelData, kDestFormat,
                NULL, bMipMap);
            assert(spPixelData);
            assert(spPixelData->GetPixelFormat() == kDestFormat);
        }
    }

    // Platform Specific changes
    if (spPixelData)
    {
        switch (ePlatform)
        {
        case NiDevImageConverter::PLAYSTATION2:

            if (bPS23Pass)
            {
                spPixelData = pkConverter->ConvertForPS2ThreePass(
                    spPixelData, fOutputLevel);
            }

            // Scale the Pixel Alpha
            pkConverter->ScalePixelDataAlpha(spPixelData, fOutputLevel);

            // Sqizzle the pixel data
            NiTextureSwizzle::SwizzlePS2(spPixelData);
            break;
        }
    }

    return spPixelData;
}
//---------------------------------------------------------------------------

char* NiDevImageQuantizer::GetImageFormatString(NiPixelFormat kFormat)
{
    char* pcString = new char[256];
    sprintf(pcString, "%d bpp ", (int) kFormat.GetBitsPerPixel());
    
    NiPixelFormat::Component aeWhichOrder[4];
    memset(aeWhichOrder, 0, 4 * sizeof(NiPixelFormat::Component));

    unsigned int uiCount = 0;
    for (unsigned int ui = 0; ui < 4; ui++)
    {
        NiPixelFormat::Component eComp0 = (NiPixelFormat::Component) ui;
        unsigned int uiMask0 = kFormat.GetMask(eComp0);

        unsigned int uiIndex = uiCount;
        for (unsigned int uj = 0; uj < uiCount; uj++)
        {
            NiPixelFormat::Component eComp1 = aeWhichOrder[uj];
            unsigned int uiMask1 = kFormat.GetMask(eComp1);

            if (uiMask0 < uiMask1)
            {
                for (int ix = uiCount; ix > (int)uj; ix--)
                {
                    aeWhichOrder[ix] = aeWhichOrder[ix-1];
                }
                uiIndex = uj;
                break;
            }
        }

        aeWhichOrder[uiIndex] = eComp0;
        uiCount++;
    }
        
    for (int iIndex = 3; iIndex >= 0; iIndex--)
    {
        NiPixelFormat::Component eComp = aeWhichOrder[iIndex];
        unsigned int uiMask = kFormat.GetMask(eComp); 
        char cChannel = '\0';
        if (eComp == NiPixelFormat::RED)
            cChannel = 'R';
        else if (eComp == NiPixelFormat::GREEN)
            cChannel = 'G';
        else if (eComp == NiPixelFormat::BLUE)
            cChannel = 'B';
        else if (eComp == NiPixelFormat::ALPHA)
            cChannel = 'A';

        sprintf(pcString, "%s%c%d", pcString, cChannel, CalcMaskSize(uiMask));
    }

    return pcString;
}
//---------------------------------------------------------------------------
unsigned int NiDevImageQuantizer::CalcMaskSize(unsigned int uiMask)
{
    unsigned int uiTotal = 0;
    while (uiMask != 0)
    {
        uiTotal += (uiMask & 1);
        uiMask = uiMask >> 1;
    }
    return uiTotal;
    
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::FormatHasAlpha(NiPixelFormat eFormat)
{
    if (eFormat.GetMask(NiPixelFormat::ALPHA) != 0)
        return true;
    if (eFormat.GetPaletteHasAlpha())
        return true;
    if (eFormat.GetCompressed())
        return true;
    return false;
}
//---------------------------------------------------------------------------
bool NiDevImageQuantizer::ConvertIfNecessaryForAlphaSwitch(
    NiPixelFormat& eFormat)
{
    NiPixelFormat eOrigFormat = eFormat;
    if (eFormat == NiPixelFormat::RGBA16)
        eFormat = NiPixelFormat::RGB24;
    if (eFormat == NiPixelFormat::RGBA32)
        eFormat = NiPixelFormat::RGB24;
    if (eFormat == NiPixelFormat::PALA8)
        eFormat = NiPixelFormat::RGB24;
    if (eFormat == NiPixelFormat::PALA4)
        eFormat = NiPixelFormat::RGB24;
    if (eFormat.GetCompressed())
        eFormat = NiPixelFormat::RGB24;
    if (eFormat == eOrigFormat)
        return false;
    else
        return true;
}
//---------------------------------------------------------------------------
