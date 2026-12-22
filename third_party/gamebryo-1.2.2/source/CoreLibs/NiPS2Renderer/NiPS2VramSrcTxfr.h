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

#ifndef NIPS2VRAMSRCTXFR_H
#define NIPS2VRAMSRCTXFR_H

#include "NiPS2VramTxfr.h"
#include <NiBool.h>
#include <NiPixelFormat.h>
#include <libgraph.h>

class NiPS2VramSrcTxfr : public NiPS2VramTxfr
{
public:
    // *** begin NDL internal use only ***
    NiPS2VramSrcTxfr();

    void SetAppLock();
    void ClearAppLock();
    bool GetAppLock() const;
    void SetRendLock();
    void ClearRendLock();
    void MarkAsRemoved();
    bool GetLock() const;
    void ClearLock();
    void SetAddress(unsigned int uiAddr);
    unsigned int GetAddress() const;
    unsigned int GetBlockSize() const;
    unsigned int GetBlocksWidth() const;
    unsigned int GetBufferWidth() const;
    unsigned int GetImageHeight() const;
    bool PackWithParent() const;
    bool InVRAM() const;
    unsigned int GetAge() const;
    void SetStamp();

    struct Format
    {
        Format(const NiPixelFormat& kFormat);

        unsigned int m_uiApplyPSM;
        unsigned int m_uiTransferPSM;
        unsigned int m_uiPageWidthLog;
        unsigned int m_uiPageHeightLog;
        unsigned int m_uiBufferWidthMin;
    };

    void Fill(const unsigned char* pucPixels, unsigned int uiImageWidth,
        unsigned int uiImageHeight, unsigned int uiBitsPerPixel,
        const Format& kFormat);
    void Transfer(NiPS2GifDma& kGifDma);

    static void EndFrame();
    static unsigned int CalcBlockSize(
        unsigned int uiLog2W, unsigned int uiLog2H);
    static bool PagePartiallyFree(unsigned int uiWidth, unsigned int uiHeight,
        unsigned int uiPageWidth, unsigned int uiPageHeight);
    // *** end NDL internal use only ***

protected:
    enum
    {
        REND_LOCK = 0x1,
        APP_LOCK = 0x2
    };

    unsigned int m_uiBlockAddr;
    unsigned long m_ulBitBltBuf;
    unsigned int m_uiBW;
    unsigned int m_uiImageHeight;
    unsigned int m_uiBlockSize;
    unsigned int m_uiBlocksWidth;
    unsigned int m_uiStamp;
    NiPS2VramSrcTxfr* m_pkNext;
    NiPS2VramSrcTxfr* m_pkPrev;
    unsigned char m_ucLock;
    NiBool m_bPackWithParent;
    NiBool m_bInVRAM;

    static unsigned int ms_uiFrame;

    friend class NiPS2TextureData;
    friend class NiPS2PaletteData;
    friend class NiPS2PaletteData8Bit;
    friend class NiPS2PaletteData4Bit;
    friend class NiPS2ThreePassTextureData;
    friend class NiPS2UsedVramMap;
};

#include "NiPS2VramSrcTxfr.inl"

#endif // NIPS2VRAMSRCTXFR_H
