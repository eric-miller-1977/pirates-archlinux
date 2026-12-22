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

#ifndef NIPS2THREEPASSTEXTUREDATA_H
#define NIPS2THREEPASSTEXTUREDATA_H

#include "NiPS2SourceTextureData.h"

class NiPalette;

class NiPS2ThreePassTextureData : public NiPS2SourceTextureData
{
public:
    // *** begin NDL internal use only ***
    NiPS2ThreePassTextureData(NiSourceTexture* pkTexture);
    virtual ~NiPS2ThreePassTextureData();

    virtual const NiPixelFormat* GetPixelFormat() const;
    virtual unsigned int ApplyTextureModes(
        NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
        int iL, int iK);

    virtual bool CompareRevisionIDs(const NiPixelData* pkData);
    virtual bool ConvertPixelDataToFormat(NiPixelData* pkPixels);

    unsigned int SetTEXRegisters(u_long128* puqRegData, unsigned int uiPass);

    // *** end NDL internal use only ***

protected:
    unsigned int GetPassAddressOffset(NiPS2VramSrcTxfr* pkData, 
        unsigned int uiPass);
    virtual void Format();
    virtual bool FinishConstruction(NiPixelData* pkPixels);

    static NiPalette* ms_pkRampPalette;
    static unsigned int ms_uiObjects;
    int m_iL;
    int m_iK;
    unsigned char m_ucTFX;
};

#include "NiPS2ThreePassTextureData.inl"

#endif // NIPS2THREEPASSTEXTUREDATA_H
