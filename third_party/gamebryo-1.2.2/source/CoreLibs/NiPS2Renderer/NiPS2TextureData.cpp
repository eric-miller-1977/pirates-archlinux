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

#include "NiPS2TextureData.h"

#include "NiPS2VramSrcTxfr.h"
#include "NiPS2VramManager.h"
#include <libgraph.h>

unsigned int NiPS2TextureData::ms_auiNiFilterToSce[] =
{
    SCE_GS_NEAREST,
    SCE_GS_LINEAR,
    SCE_GS_LINEAR_MIPMAP_LINEAR,
    SCE_GS_NEAREST_MIPMAP_NEAREST,
    SCE_GS_NEAREST_MIPMAP_LENEAR,
    SCE_GS_LINEAR_MIPMAP_NEAREST
};

unsigned char NiPS2TextureData::ms_aucNiApplyToSce[] =
{
    SCE_GS_DECAL,
    SCE_GS_DECAL,
    SCE_GS_MODULATE,
    SCE_GS_HILIGHT,
    SCE_GS_HIGHLIGHT2
};

//---------------------------------------------------------------------------
NiPS2TextureData::~NiPS2TextureData()
{
    /* */
}
//----------------------------------------------------------------------------
void NiPS2TextureData::FormatBase()
{
    m_uiLogWidth = NiFastLog(GetWidth());
    m_uiLogHeight = NiFastLog(GetHeight());
}
//-----------------------------------------------------------------------------
bool NiPS2TextureData::IsSource() const
{
    return false;
}
