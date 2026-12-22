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

#ifndef NIPS2RENDEREDTEXTUREDATA_H
#define NIPS2RENDEREDTEXTUREDATA_H

#include <NiPixelFormat.h>
#include "NiPS2TextureData.h"
#include "NiPS2VramSrcTxfr.h"

class NiRenderedTexture;
class NiPS2VramManager;

class NiPS2RenderedTextureData : public NiPS2TextureData
{
public:
    // *** begin NDL internal use only ***
    static NiPS2RenderedTextureData* Create(NiRenderedTexture* pkTexture);
    virtual ~NiPS2RenderedTextureData();

    virtual bool IsLoaded() const;
    virtual unsigned int GetWidth() const;
    virtual unsigned int GetHeight() const;
    virtual const NiPixelFormat* GetPixelFormat() const;
    virtual unsigned int ApplyTextureModes(
        NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
        int iL, int iK);
    virtual void RemoveFromVRAM(NiPS2VramManager* pkVramMgr);
    unsigned int GetAddress() const;

    void SetAsTarget(NiPS2VramManager* pkMgr, unsigned int uiZBPSM,
        unsigned int& uiAddress, unsigned int& uiFBW, unsigned int& uiFBPSM);
    // *** end NDL internal use only ***

protected:
    NiPS2RenderedTextureData(NiRenderedTexture* pkTexture);
    virtual void Format();
    const NiPixelFormat& 
        FindMatchingPixelFormat(const NiTexture::FormatPrefs& kPrefs);

    NiPixelFormat m_kPixelFormat;
    NiPS2VramSrcTxfr m_kTxfrData;
    unsigned char m_ucTCC;
};

#include "NiPS2RenderedTextureData.inl"

#endif // NIPS2RENDEREDTEXTUREDATA_H
