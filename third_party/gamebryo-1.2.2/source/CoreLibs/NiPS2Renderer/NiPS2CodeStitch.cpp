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

#include "NiPS2CodeStitch.h"

#include "NiPS2Dma.h"
#include "NiPS2DmaPacket.h"
#include "NiPS2VifCode.h"
#include "NiPS2DmaTag.h"
#include "NiPS2Global.h"
#include "NiPS2Macros.h"
#include <NiTextureEffect.h>

//---------------------------------------------------------------------------
void NiPS2CodeStitch::BeginFrame()
{
    m_bClipBuffer = false;
    m_bUseSource = false;
    m_bClipTex = true;
    m_bFogTex = true;
    m_bSkinCompressedNormals = false;
    m_eParticleType = NONE;
    m_bMulTexW = true;
}

//---------------------------------------------------------------------------
void NiPS2CodeStitch::AddClipStripsCode(bool bTex, 
    const NiTextureEffect *pkEffect, NiPS2DmaPacket& kDma)
{
    if (bTex != m_bClipTex)
    {
        m_bClipTex = bTex;
        AddCode(m_bClipTex ? &g_kClipScale128Tag : &g_kClipScale255Tag, kDma);
    }

    bool bMulTexW = (pkEffect == NULL || 
        pkEffect->GetTextureCoordGen() != NiTextureEffect::WORLD_PERSPECTIVE);

    if (m_bMulTexW != bMulTexW)
    {
        NiPS2DmaTag *pkTag = g_apkClipMulTexWTags[bMulTexW];
        AddCode(pkTag, kDma);
        m_bMulTexW = bMulTexW;
    }
}

//---------------------------------------------------------------------------
void NiPS2CodeStitch::AddParticleCode(bool bWire, unsigned int uiIndex,
    NiPS2DmaPacket& kDma)
{
    if (m_eParticleType != bWire)
    {
        if (bWire)
        {
            AddCode(&g_kWireParticleTag, kDma);
        }
        m_eParticleType = (PrimType) bWire;
        m_uiParticleIndex = (unsigned int) -1;
    }

    if (m_uiParticleIndex != uiIndex)
    {
        NiPS2DmaTag* pkTag = bWire ?
            (&g_pkWireParticleStoreTags)[uiIndex] :
            (&g_pkSolidParticleStoreTags)[uiIndex];
        AddCode(pkTag, kDma);
        m_uiParticleIndex = uiIndex;
    }
}
