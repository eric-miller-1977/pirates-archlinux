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

#include <libgraph.h>
#include <NiSystem.h>
#include "NiPS2PaletteData8Bit.h"
#include "NiPS2Renderer.h"

//---------------------------------------------------------------------------
NiPS2PaletteData8Bit::NiPS2PaletteData8Bit(NiPalette* pkPalette) :
    NiPS2PaletteData(pkPalette) 
{
    m_kTxfrData.m_uiTransferQWC = 64;
    m_kTxfrData.m_ulBitBltBuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, 0, 1, 
         SCE_GS_PSMCT32);
    m_kTxfrData.m_ulTrxReg = SCE_GS_SET_TRXREG(16, 16);
    m_kTxfrData.m_pucPixelData = new unsigned char[NUM_ENTRIES * 4];
    assert(m_kTxfrData.m_pucPixelData);

    NiPalette::PaletteEntry* pkEntry = pkPalette->GetEntries();
    if (pkEntry != NULL)
    {
        SwizzleEntries((unsigned char*) pkEntry);
    }

    m_uiRevisionID = pkPalette->GetRevisionID();
    pkPalette->SetRendererData(this);
}

//-----------------------------------------------------------------------------
void NiPS2PaletteData8Bit::SwizzleEntries(unsigned char* pucIncoming)
{
    // In blocks of 8 entries transferred as 16 x 16, pattern is:
    // 0  2
    // 1  3
    // 4  6
    // 5  7
    // ...
    unsigned char* pucDest = (unsigned char*) m_kTxfrData.m_pucPixelData;

#ifdef NIIGNORE_ASSEMBLY
    const unsigned int uiBlockByteSize = 32;
    // Swizzle palette entries as 8 groups of 4, 8 entry blocks
    for (unsigned int i = 0; i < 8; i++)
    {
        // Need to swap (i * 4 + 1)th and (i * 4 + 2)th blocks of 8 entries
        unsigned int uiBlockIdx = i * 4;
        unsigned int uiAddr0 = uiBlockIdx * uiBlockByteSize;
        unsigned int uiAddr1 = (uiBlockIdx + 1) * uiBlockByteSize;
        unsigned int uiAddr2 = (uiBlockIdx + 2) * uiBlockByteSize;
        unsigned int uiAddr3 = (uiBlockIdx + 3) * uiBlockByteSize;

        memcpy(pucDest + uiAddr0, pucIncoming + uiAddr0, uiBlockByteSize);
        memcpy(pucDest + uiAddr1, pucIncoming + uiAddr2, uiBlockByteSize);
        memcpy(pucDest + uiAddr2, pucIncoming + uiAddr1, uiBlockByteSize);
        memcpy(pucDest + uiAddr3, pucIncoming + uiAddr3, uiBlockByteSize);
    }
#else
    u_long128 q0, q1;
    unsigned int ui0;

    asm __volatile__("
        or %2, $0, 8
     1: lq %0, 0(%3)
        lq %1, 16(%3)
        sq %0, 0(%4)
        sq %1, 16(%4)

        lq %0, 32(%3)
        lq %1, 48(%3)
        sq %0, 64(%4)
        sq %1, 80(%4)

        lq %0, 64(%3)
        lq %1, 80(%3)
        sq %0, 32(%4)
        sq %1, 48(%4)

        lq %0, 96(%3)
        lq %1, 112(%3)
        sq %0, 96(%4)
        sq %1, 112(%4)

        sub %2, %2, 1
        add %3, %3, 128
        add %4, %4, 128
        bne %2, $0, 1b
    ": "=&r" (q0), "=&r" (q1), "=&r" (ui0)
    : "r" (pucIncoming), "r" (pucDest)
    );
#endif
}

//---------------------------------------------------------------------------
void NiPS2PaletteData8Bit::MakeRamp()
{
    unsigned int auiRamp[NUM_ENTRIES];

    for (unsigned int i = 0; i < NUM_ENTRIES; i++)
    {
        auiRamp[i] = i << 24;
    }

    SwizzleEntries((unsigned char*) auiRamp);
}
