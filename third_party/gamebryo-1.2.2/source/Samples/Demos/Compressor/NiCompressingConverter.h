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

#ifndef NICOMPRESSINGCONVERTER_H
#define NICOMPRESSINGCONVERTER_H

#include <NiDevImageConverter.h>
struct IDirectDraw7;

//---------------------------------------------------------------------------
class NiCompressingConverter : public NiDevImageConverter
{
public:
    // The constructor is left as protected because the creation of this
    // type of converter can fail if DirectX7 is not supported (e.g. NT4.0)
    static NiCompressingConverter* Create();

    virtual ~NiCompressingConverter();
    
    virtual bool CanConvertPixelData(const NiPixelFormat& kSrcFmt, 
        const NiPixelFormat& kDestFmt) const;

    virtual NiPixelData* ConvertPixelData(const NiPixelData& kSrc, 
        const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest, bool bMipmap);

    virtual bool ConvertPixelDataFormat(NiPixelData& kDest, 
        const NiPixelData& kSrc, int iMipmapLevel = 0);

    const static NiPixelFormat XBOX_COMPRESS1;
    const static NiPixelFormat XBOX_COMPRESS3;
    const static NiPixelFormat XBOX_COMPRESS5;

protected:
    NiCompressingConverter();

    // Adds the compressed formats as options, since this version can 
    // compress the textures on the fly
    virtual const NiPixelFormat* FindClosestPixelFormatXBOX(
        const NiTexture::FormatPrefs& kFmtPrefs, const NiPixelFormat& kSrcFmt,
        const NiPixelFormat& kDesiredFmt);

    // Incoming format of kSrc _must_ be m_kRGBAFormat
    bool Compress(NiPixelData& kDest, const NiPixelData& kSrc, 
        int iMipmapLevel);

    IDirectDraw7* m_pkDD7;

    const NiPixelFormat m_kRGBAFormat;

    void* m_pkDDrawDLL;
};

//---------------------------------------------------------------------------

#endif
