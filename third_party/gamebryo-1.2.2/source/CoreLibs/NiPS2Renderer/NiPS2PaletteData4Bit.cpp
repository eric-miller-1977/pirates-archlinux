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
#include "NiPS2PaletteData4Bit.h"
#include "NiPS2Renderer.h"

//---------------------------------------------------------------------------
NiPS2PaletteData4Bit::NiPS2PaletteData4Bit(NiPalette* pkPalette) :
    NiPS2PaletteData(pkPalette) 
{
    m_kTxfrData.m_uiTransferQWC = 16;// 16 4-byte entries 
    m_kTxfrData.m_ulBitBltBuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, 0, 1, 
         SCE_GS_PSMCT32);
    m_kTxfrData.m_ulTrxReg = SCE_GS_SET_TRXREG(8, 2);
    m_kTxfrData.m_pucPixelData = (unsigned char*) pkPalette->GetEntries(); 
    
    assert(m_kTxfrData.m_pucPixelData);
    m_uiRevisionID = pkPalette->GetRevisionID();

    pkPalette->SetRendererData(this);
}

//---------------------------------------------------------------------------
NiPS2PaletteData4Bit::~NiPS2PaletteData4Bit()
{
    // Base class destructor deletes pixel data, so NULL it out since we
    // don't own it.
    m_kTxfrData.m_pucPixelData = NULL;
}