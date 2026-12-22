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
NiPS2PaletteData::NiPS2PaletteData(NiPalette* pkPalette) :
    NiPalette::RendererData(pkPalette)
{
}
//---------------------------------------------------------------------------
NiPS2PaletteData::NiPS2PaletteData() :
    NiPalette::RendererData(0)
{
}
//-----------------------------------------------------------------------------
NiPS2PaletteData::~NiPS2PaletteData()
{
    NiPS2Renderer::RemoveClut(&m_kTxfrData);
    delete[] m_kTxfrData.m_pucPixelData;
}
//-----------------------------------------------------------------------------
void NiPS2PaletteData::SwizzleEntries(unsigned char* pucIncoming)
{
}
//-----------------------------------------------------------------------------
