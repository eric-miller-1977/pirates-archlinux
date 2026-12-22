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

#include "NiPS2VramSrcTxfr.h"
#include <NiMath.h>
#include <libgraph.h>

unsigned int NiPS2VramSrcTxfr::ms_uiFrame = 0;

//----------------------------------------------------------------------------
void NiPS2VramSrcTxfr::Fill(const unsigned char* pucPixels,
    unsigned int uiImageWidth, unsigned int uiImageHeight, 
    unsigned int uiBitsPerPixel, const Format& kFormat)
{
    NiPS2VramTxfr::Fill(pucPixels, uiImageWidth, uiImageHeight,
        uiBitsPerPixel);

    m_uiImageHeight = uiImageHeight;
    m_uiBW =
        NiMax((int) (uiImageWidth / 64), (int) kFormat.m_uiBufferWidthMin);

    unsigned int uiPageWidth = 1 << kFormat.m_uiPageWidthLog;
    unsigned int uiPagesW = (uiImageWidth + uiPageWidth - 1) >>
        kFormat.m_uiPageWidthLog;

    unsigned int uiPageHeight = 1 << kFormat.m_uiPageHeightLog;
    unsigned int uiPagesH = (uiImageHeight + uiPageHeight - 1) >>
        kFormat.m_uiPageHeightLog;

    m_uiBlockSize = CalcBlockSize(uiPagesW, uiPagesH);

    // DBP field of BITBLTBUF cannot be filled in until GS memory address 
    // is known.

    bool bSwizzle = (kFormat.m_uiApplyPSM != kFormat.m_uiTransferPSM);

    if (bSwizzle)
    {
        // Swizzle transfer request is only observed if image
        // dimensions exceed dimensions of a single GS column.

        if (kFormat.m_uiApplyPSM == SCE_GS_PSMT8)
        {
            bSwizzle = (uiImageWidth >= 16 && uiImageHeight >= 4);
        }
        else
        {
            assert(kFormat.m_uiApplyPSM == SCE_GS_PSMT4);

            bSwizzle = (uiImageWidth >= 32 && uiImageHeight >= 4);
        }
    }

    unsigned int uiPSM, uiBW;

    if (bSwizzle)
    {
        // Clamp BW value that is packed into BITBLTBUF up to 1 instead of 2.
        uiBW = (uiImageWidth / 2 + 63) / 64;
        uiPSM = kFormat.m_uiTransferPSM;
        m_ulTrxReg = SCE_GS_SET_TRXREG(uiImageWidth / 2, uiImageHeight / 2);
    }
    else
    {
        uiBW = m_uiBW;
        uiPSM = kFormat.m_uiApplyPSM;
    }

    m_ulBitBltBuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, 0, uiBW, uiPSM);

    // Pack with parent if parent does not utilize an entire GS page:
    unsigned int uiParentWidth = 2 * uiImageWidth;
    unsigned int uiParentHeight = 2 * uiImageHeight;

    m_bPackWithParent = PagePartiallyFree(uiParentWidth, uiParentHeight,
        uiPageWidth, uiPageHeight);

    // ONLY used by 3 pass operations
    unsigned int ui3H = uiImageHeight / 3;
    unsigned int ui3BH =
        (ui3H > uiPageHeight) ? (ui3H >> kFormat.m_uiPageHeightLog) : 1;
    m_uiBlocksWidth = m_uiBW * 16 * ui3BH;
}

//----------------------------------------------------------------------------
NiPS2VramSrcTxfr::Format::Format(const NiPixelFormat& kFormat)
{
    assert(kFormat.GetSwizzleType() == NiPixelFormat::SWIZZLE_PS2 ||
        kFormat.GetSwizzleType() == NiPixelFormat::SWIZZLE_NONE);

    m_uiBufferWidthMin = 1;

    switch (kFormat.GetBitsPerPixel())
    {
    case 32:
        m_uiApplyPSM = SCE_GS_PSMCT32;
        m_uiTransferPSM = SCE_GS_PSMCT32;
        m_uiPageWidthLog = 6;
        m_uiPageHeightLog = 5;
        break;
    case 24:
        m_uiApplyPSM = SCE_GS_PSMCT24;
        m_uiTransferPSM = SCE_GS_PSMCT24;
        m_uiPageWidthLog = 6;
        m_uiPageHeightLog = 5;
        break;
    case 16:
        m_uiApplyPSM = SCE_GS_PSMCT16;
        m_uiTransferPSM = SCE_GS_PSMCT16;
        m_uiPageWidthLog = 6;
        m_uiPageHeightLog = 6;
        break;
    case 8:
        m_uiApplyPSM = SCE_GS_PSMT8;
        m_uiTransferPSM = 
            (kFormat.GetSwizzleType() == NiPixelFormat::SWIZZLE_PS2)
            ? SCE_GS_PSMCT32 : SCE_GS_PSMT8;
        m_uiPageWidthLog = 7;
        m_uiPageHeightLog = 6;
        m_uiBufferWidthMin = 2;
        break;
    case 4:
        m_uiApplyPSM = SCE_GS_PSMT4;
        m_uiTransferPSM = 
            (kFormat.GetSwizzleType() == NiPixelFormat::SWIZZLE_PS2)
            ? SCE_GS_PSMCT16 : SCE_GS_PSMT4;
        m_uiPageWidthLog = 7;
        m_uiPageHeightLog = 7;
        m_uiBufferWidthMin = 2;
        break;
    default:
        assert(0);
        break;
    }
}

