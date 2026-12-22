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

#ifndef NIPS2VRAMTXFR_H
#define NIPS2VRAMTXFR_H

#include <NiBool.h>
#include <assert.h>
#include <eekernel.h>
#include <eetypes.h>

class NiPS2GifDma;

class NiPS2VramTxfr
{
public:
    void Wait();

    // *** begin NDL internal use only ***
    NiPS2VramTxfr();
    ~NiPS2VramTxfr();
    void Fill(const unsigned char* pucPixels, unsigned int uiImageWidth,
        unsigned int uiImageHeight, unsigned int uiBitsPP);
    void Transfer(NiPS2GifDma& kGifDma, unsigned long ulBitBltBuf,
        unsigned long ulTrxPos);
    void SetIPU(unsigned int uiWidth, unsigned int uiHeight,
        bool bColumnMajor);

    static int Dma2Handler(int iCh, void* pvArg, void* pvAddr);
    static void ResetStats();
    static void GetStats(unsigned int& uiImages, unsigned int& uiQWC);
    // *** end NDL internal use only ***

protected:
    enum
    {
        // The maximum quad word loop size for a gif packet:
        MAX_QWC = 32767
    };

    union
    {
        unsigned long m_ulTrxReg;
        struct
        {
            u_long128* m_puqGifPacket;
            unsigned short m_usTransferCount;
            short m_sSema;
        };
    };

    const unsigned char* m_pucPixelData;
    unsigned int m_uiTransferQWC;
    unsigned short m_usPartialTransferQWC;

    enum
    {
        NORMAL,
        IPU_ROW_MAJOR,
        IPU_COLUMN_MAJOR
    };

    unsigned char m_ucFormat;

    static unsigned int ms_uiIPUImages;
    static int ms_iDma2Hid;
    static unsigned int ms_uiImages;
    static unsigned int ms_uiQWC;
};

#include "NiPS2VramTxfr.inl"

#endif // NIPS2VRAMTXFR_H
