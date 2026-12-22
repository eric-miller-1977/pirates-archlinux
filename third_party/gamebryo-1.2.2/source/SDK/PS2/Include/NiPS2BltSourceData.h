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

#ifndef NIPS2BLTSOURCEDATA_H
#define NIPS2BLTSOURCEDATA_H

#include <NiBltSource.h>
#include <NiPixelFormat.h>
#include <NiRect.h>
#include "NiPS2VramBltTxfr.h"
#include <eestruct.h>

class NiPS2GifDma;
class NiPS2Renderer;

class NiPS2BltSourceData : public NiBltSource::RendererData
{
public:
    NiPS2VramTxfr* SetIPU(bool bColumnMajor);

    // *** begin NDL internal use only ***
    NiPS2BltSourceData(NiBltSource* pkBlt, const NiPS2Renderer* pkRenderer);
    virtual ~NiPS2BltSourceData();

    virtual unsigned int GetWidth() const;
    virtual unsigned int GetHeight() const;

    void DoBlt(NiPS2GifDma& kGifDma, unsigned int uiDestX,
        unsigned int uiDestY, unsigned int uiFBP, unsigned int uiFBW);
    // *** end NDL internal use only ***

protected:
    void Format();
    void ConvertPixelDataToFormat(NiPixelData* pkPixels, bool b24BitRGB);
    const NiPixelFormat& FindMatchingPixelFormat(
        const NiPixelData* pkSrcPixels, bool b24BitRGB);

    unsigned char m_ucPSM;
    NiPS2VramBltTxfr m_kTxfrData;
    NiPixelDataPtr m_spRendPixelData;
};

#include "NiPS2BltSourceData.inl"

#endif // NIPS2BLTSOURCEDATA_H
