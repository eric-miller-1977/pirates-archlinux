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

#include "NiPS2BltSourceData.h"

#include "NiPS2GifTag.h"
#include "NiPS2Renderer.h"
#include "NiPS2SourceTextureData.h"
#include <NiImageConverter.h>

//---------------------------------------------------------------------------
NiPS2BltSourceData::NiPS2BltSourceData(NiBltSource* pkBlt, 
    const NiPS2Renderer* pkRenderer) :
    NiBltSource::RendererData(pkBlt)
{
    NiPixelDataPtr spPixels;

    // Use existing source pixel data
    spPixels = (NiPixelData*)pkBlt->GetSourcePixelData();

    if (spPixels == NULL)
    {
        // Import file into pixel data object
        const char* pcFilename = pkBlt->GetPlatformSpecificFilename();
        spPixels = NiImageConverter::GetImageConverter()->
            ReadImageFile(pcFilename, NULL);
    }
    
    assert(spPixels);

    bool b24BitRGB = pkRenderer->BackBufferIs24Bit();
    ConvertPixelDataToFormat(spPixels, b24BitRGB);
    m_pkBlt->SetRendererData(this);
}
//----------------------------------------------------------------------------
NiPS2BltSourceData::~NiPS2BltSourceData()
{
}
//----------------------------------------------------------------------------
void NiPS2BltSourceData::ConvertPixelDataToFormat(NiPixelData* pkPixels,
    bool b24BitRGB)
{
    NiPixelData* pkDestPixels = 0;

    const NiPixelFormat& kDestFmt = 
        FindMatchingPixelFormat(pkPixels, b24BitRGB);

    if (pkPixels->GetPixelFormat() == kDestFmt)
    {
        pkDestPixels = pkPixels;
    }
    else
    {
        pkDestPixels = NiImageConverter::GetImageConverter()->
            ConvertPixelData(*pkPixels, kDestFmt, pkPixels, false);
    }

    m_spRendPixelData = pkDestPixels;
    Format();
}
//----------------------------------------------------------------------------
const NiPixelFormat& NiPS2BltSourceData::FindMatchingPixelFormat(
    const NiPixelData* pkSrcPixels, bool b24BitRGB) 
{
    // Framebuffer configurations can be either 32, 24 or 16 bit --
    const NiPixelFormat& kPixFmt = pkSrcPixels->GetPixelFormat();

    // Classify source data's alpha 
    unsigned char uiBitsPerPixel = kPixFmt.GetBitsPerPixel();
    bool bHasAlpha = (uiBitsPerPixel > 8) ? 
        kPixFmt.GetBits(NiPixelFormat::ALPHA) : kPixFmt.GetPaletteHasAlpha();
        
    const NiPixelFormat* pkDestFmt;

    if (bHasAlpha)
    {
        if (b24BitRGB)
            pkDestFmt = &NiPixelFormat::RGBA32;
        else
            pkDestFmt = &NiPS2SourceTextureData::RGBA5551;
    }
    else
    {
        if (b24BitRGB)
            pkDestFmt = &NiPixelFormat::RGB24;
        else
            pkDestFmt = &NiPS2SourceTextureData::RGB555;
    }

    // Assert that conversion is possible
    assert(NiImageConverter::GetImageConverter()->
        CanConvertPixelData(kPixFmt, *pkDestFmt));

    return *pkDestFmt;
}
//----------------------------------------------------------------------------
void NiPS2BltSourceData::Format()
{
    const NiPixelFormat& kFmt = m_spRendPixelData->GetPixelFormat();
    unsigned char uiBitsPerPixel = kFmt.GetBitsPerPixel();

    switch (uiBitsPerPixel)
    {
        case 32:
            m_ucPSM = SCE_GS_PSMCT32;
            break;
        case 24:
            m_ucPSM = SCE_GS_PSMCT24;
            break;
        case 16:
            m_ucPSM = SCE_GS_PSMCT16;
            break;
    }

    m_kTxfrData.Fill(m_spRendPixelData->GetPixels(), GetWidth(), GetHeight(),
        uiBitsPerPixel);
}
