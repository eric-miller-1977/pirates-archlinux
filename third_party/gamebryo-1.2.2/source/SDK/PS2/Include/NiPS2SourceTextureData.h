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

#ifndef NIPS2SOURCETEXTUREDATA_H
#define NIPS2SOURCETEXTUREDATA_H

#include <libgraph.h>
#include <NiPalette.h>
#include <NiPixelData.h>
#include "NiPS2TextureData.h"
#include "NiPS2VramSrcTxfr.h"

class NiPS2GifDma;
class NiPS2PaletteData;
class NiSourceTexture;

class NiPS2SourceTextureData : public NiPS2TextureData
{
public:
    NiPS2VramTxfr* SetIPU(bool bColumnMajor);
    unsigned char GetPaletteOffset(bool bMip) const;
    void SetPaletteOffset(bool bMip, unsigned char PaletteOffset);

    // *** begin NDL internal use only ***
    static NiPS2SourceTextureData* Create(NiSourceTexture* pkTexture);
    virtual ~NiPS2SourceTextureData();

    virtual bool IsLoaded() const;
    virtual unsigned int GetWidth() const;
    virtual unsigned int GetHeight() const;
    void ClearRendLock();
    virtual const NiPixelFormat* GetPixelFormat() const;
    virtual unsigned int ApplyTextureModes(
        NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
        int iL, int iK);

    bool AddToVRAM(NiPS2VramManager* pkVramMgr, NiPS2GifDma& kGifDma,
        bool &bPurge, unsigned int uiMipSkip);
    virtual void RemoveFromVRAM(NiPS2VramManager* pkVramMgr);
    virtual bool CompareRevisionIDs(const NiPixelData* pkData);
    virtual bool ConvertPixelDataToFormat(NiPixelData* pkPixels);

    bool IsMipMapped() const;
    NiPixelData* GetPixelData() const;
    virtual bool IsSource() const;

    unsigned int GetStamp() const;
    void SetStamp(unsigned int uiStamp);

    bool CompareMipLevel(unsigned int uiMipSkip) const;

    const static NiPixelFormat RGB555;
    const static NiPixelFormat RGBA5551;
    // *** end NDL internal use only ***

protected:
    NiPS2SourceTextureData(NiSourceTexture* pkTexture);
    virtual bool FinishConstruction(NiPixelData* pkPixels);
    virtual void Format();
    bool FindMatchingPixelFormat(
        const NiPixelData* pkSrcPixels, NiPixelFormat& kDestFmt);
    void GenerateMipLevels();
    void CalculateL();
    void CalculateK();

    enum 
    { 
        MAX_MIP_LEVELS = 7
    };

    unsigned int m_uiNumMipMapLevels;
    unsigned int m_uiMipSkip;
    unsigned int m_uiRevisionID;
    unsigned int m_uiStamp;
    NiPixelDataPtr m_spRendPixelData;
    NiPS2VramSrcTxfr* m_pkMip;
    NiPS2VramSrcTxfr* m_pkPackedPage;
    unsigned int m_uiFirstPacked;
    unsigned char m_aucMipOffset[3];
    unsigned char m_aucPaletteOffset[2];
    unsigned char m_ucTCC;
};

#include "NiPS2SourceTextureData.inl"

#endif // NIPS2SOURCETEXTUREDATA_H
