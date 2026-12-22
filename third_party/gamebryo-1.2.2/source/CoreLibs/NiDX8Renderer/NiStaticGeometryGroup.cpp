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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiStaticGeometryGroup.h"
#include "NiGeometryBufferData.h"
#include "NiVBSet.h"
#include <NiTriShapeData.h>
#include <NiTriStripsData.h>
#include <NiGeometryGroupManager.h>
#include <NiSkinPartition.h>
#include <NiScreenPolygon.h>
#include <NiScreenTexture.h>
#if defined(_XBOX)
    #include "NiXBoxVBCache.h"
    #include "NiXBoxRenderer.h"
#endif  //#if defined(_XBOX)

//---------------------------------------------------------------------------
NiStaticGeometryGroup::~NiStaticGeometryGroup()
{
    Purge();
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::Purge()
{
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiFVF;
        NiVBSet* pkSet;
        m_kSets.GetNext(kPos, uiFVF, pkSet);
        m_kSets.RemoveAt(uiFVF);

        delete pkSet;
    }
}
//---------------------------------------------------------------------------
NiGeometryGroup* NiStaticGeometryGroup::Create(unsigned int uiFlags)
{
    NiStaticGeometryGroup* pkGroup = new NiStaticGeometryGroup();
    pkGroup->m_uiDefaultFlags = uiFlags;
#if defined(_XBOX)
    NiXBoxRenderer* pkRenderer = 
        (NiXBoxRenderer*)NiRenderer::GetRenderer();
    assert(pkRenderer);
    pkGroup->m_pkVBCache = pkRenderer->GetVBCache();
    assert(pkGroup->m_pkVBCache);
#endif  //#if defined(_XBOX)

    return pkGroup;
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::AddObject(NiGeometryData* pkData, 
    NiSkinInstance* pkSkinInstance, NiSkinPartition::Partition* pkPartition,
    unsigned int uiFlags)
{
    assert (pkData && pkData->GetConsistency() != NiGeometryData::VOLATILE);

    NiGeometryBufferData* pkBuffData = NULL;
    if (pkPartition)
    {
        assert (pkSkinInstance);

        // Create NiGeometryBufferData
        pkBuffData = pkPartition->m_pkBuffData;
        if (pkBuffData)
            return;

        pkBuffData = new NiGeometryBufferData;
        if (pkPartition->m_usStrips == 0)
            pkBuffData->SetType(D3DPT_TRIANGLELIST);
        else // (pkPartition->m_usStrips != 0)
            pkBuffData->SetType(D3DPT_TRIANGLESTRIP);

        pkPartition->m_pkBuffData = pkBuffData;
    }
    else
    {
        // Create NiGeometryBufferData
        pkBuffData = pkData->GetRendererData();
        if (pkBuffData)
            return;

        pkBuffData = new NiGeometryBufferData;
        if (NiIsKindOf(NiTriShapeData, pkData))
            pkBuffData->SetType(D3DPT_TRIANGLELIST);
        else if (NiIsKindOf(NiTriStripsData, pkData))
            pkBuffData->SetType(D3DPT_TRIANGLESTRIP);
        // ignore anything else like NiParticles or NiLines

        pkData->SetRendererData(pkBuffData);
    }

    unsigned int uiT = pkData->GetTextureSets();
    bool bNorms = (pkData->GetNormals() != NULL);

    NiD3DRenderer::SetHasNormalsFromFlags(bNorms, uiFlags);
    NiD3DRenderer::SetNumUVsInFlags(uiT, uiFlags);

    uiFlags |= m_uiDefaultFlags;

    pkBuffData->SetFlags(uiFlags);
    
    NiGeometryGroup::AddObject(pkBuffData, uiFlags);
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkData->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::RemoveObject(
    NiSkinPartition::Partition* pkPartition)
{
    NiGeometryBufferData* pkBuffData = pkPartition->m_pkBuffData;
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkPartition->m_pkBuffData = NULL;
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::AddObject(NiScreenPolygon* pkScreenPoly, 
    unsigned int uiFlags)
{
    assert (pkScreenPoly);

    // Create NiGeometryBufferData
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (pkBuffData)
        return;

    pkBuffData = new NiGeometryBufferData;
    pkBuffData->SetType(D3DPT_TRIANGLEFAN);

    pkScreenPoly->SetRendererData(pkBuffData);

    unsigned int uiT = (pkScreenPoly->GetTextures() != NULL ? 1 : 0);
    bool bNorms = false;

    NiD3DRenderer::SetHasNormalsFromFlags(bNorms, uiFlags);
    NiD3DRenderer::SetNumUVsInFlags(uiT, uiFlags);
    
    uiFlags |= m_uiDefaultFlags;

    pkBuffData->SetFlags(uiFlags);

    NiGeometryGroup::AddObject(pkBuffData, uiFlags);
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::RemoveObject(NiScreenPolygon* pkScreenPoly)
{
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkScreenPoly->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture, 
    unsigned int uiFlags)
{
    assert (pkScreenTexture);

    // Create NiGeometryBufferData
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (pkBuffData)
        return;

    pkBuffData = new NiGeometryBufferData;
    pkBuffData->SetType(D3DPT_TRIANGLELIST);

    unsigned int uiT = 1;
    bool bNorms = false;

    NiD3DRenderer::SetHasNormalsFromFlags(bNorms, uiFlags);
    NiD3DRenderer::SetNumUVsInFlags(uiT, uiFlags);
    
    uiFlags |= m_uiDefaultFlags;

    pkBuffData->SetFlags(uiFlags);

    NiGeometryGroup::AddObject(pkBuffData, uiFlags);
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::RemoveObject(NiScreenTexture* pkScreenTexture)
{
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkScreenTexture->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
NiVBChip* NiStaticGeometryGroup::CreateChip(NiGeometryBufferData* pkBuffData,
    unsigned int uiStream)
{
#if defined(_XBOX)
    unsigned int uiNumStreams = pkBuffData->GetStreamCount();
    assert(uiStream < uiNumStreams);

    // Create new NiVBChip for each object - no blocks or sets
    unsigned int uiBufferSize = pkBuffData->GetMaxVertCount() * 
        pkBuffData->GetVertexStride(uiStream);

    D3DVertexBufferPtr pkVB = 0;
    NiVBChip* pkChip = NiVBChip::Create(NULL, pkVB, 0,
        uiBufferSize, 0);

    pkChip->SetVBType(NiXBoxVBCacheEntry::TYPE_STATIC);
    pkChip->SetSize(uiBufferSize);
    assert(m_pkVBCache);
    NiXBoxVBCacheEntry* pkCacheEntry = m_pkVBCache->GetVBEntry(pkChip);
    assert(pkCacheEntry);
    pkChip->SetVBCacheEntry(pkCacheEntry);
    pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
    assert(pkChip->GetVB());

    // Fill in offset value in pkBuffData
    assert(uiNumStreams == 1 || pkChip->GetOffset() == 0);
    assert(pkChip->GetOffset() % pkBuffData->GetVertexStride(uiStream) == 0);
    pkBuffData->SetBaseVertexIndex(pkChip->GetOffset() /
        pkBuffData->GetVertexStride(uiStream));

    return pkChip;
#else   //#if defined(_XBOX)
    NiVBSet* pkSet = NULL;

    unsigned int uiIndex = pkBuffData->GetFVF();
    unsigned int uiStride = pkBuffData->GetVertexStride(uiStream);
    if (uiIndex == 0)
    {
        uiIndex = INDEX_MASK_STRIDE | uiStride;
    }

    unsigned int uiFlags = 0;

    if (pkBuffData->GetSoftwareVP())
    {
        uiIndex |= INDEX_MASK_SOFTWAREVP;
        uiFlags |= NiVBSet::NIVBSET_FLAG_SOFTWAREVP;
    }

    if (!m_kSets.GetAt(uiIndex, pkSet) || pkSet == NULL)
    {
        pkSet = NiVBSet::Create(NiVBSet::NIVBSET_DEF_BLOCKSIZE, 
            m_pkD3DDevice, uiIndex, uiFlags, /*index*/0);
        m_kSets.SetAt(uiIndex, pkSet);
    }

    unsigned int uiNumStreams = pkBuffData->GetStreamCount();
    assert (uiStream < uiNumStreams);

    NiVBChip* pkChip = pkSet->AllocateChip(pkBuffData->GetMaxVertCount() *
        uiStride, (uiNumStreams > 1));

    // Fill in offset value in pkBuffData
    assert (uiNumStreams == 1 || pkChip->GetOffset() == 0);
    assert (pkChip->GetOffset() % uiStride == 0);
    pkBuffData->SetBaseVertexIndex(pkChip->GetOffset() / uiStride);

    return pkChip;
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------
void NiStaticGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData,
    unsigned int uiStream)
{
#if defined(_XBOX)
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (!pkChip)
        return;

    if (pkChip->GetVB())
    {
        assert(m_pkVBCache);
        m_pkVBCache->PurgeVB(pkChip);
    }

    delete pkChip;
    pkBuffData->SetVBChip(uiStream, 0);
#else   //#if defined(_XBOX)
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        if (pkChip->GetVB())
        {

            NiVBBlock* pkBlock = pkChip->GetBlock();
            assert (pkBlock && pkBlock->GetSet());

            pkBlock->GetSet()->FreeChip(pkBlock->GetIndex(), 
                pkChip->GetIndex());
        }
        pkBuffData->RemoveVBChip(uiStream);
    }
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------
bool NiStaticGeometryGroup::IsDynamic()
{
    return false;
}
//---------------------------------------------------------------------------
