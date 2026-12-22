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

#include "NiDynamicGeometryGroup.h"
#include "NiGeometryBufferData.h"
#include "NiVBDynamicSet.h"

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

NiDynamicGeometryGroup* NiDynamicGeometryGroup::ms_pkGroup = NULL;

//---------------------------------------------------------------------------
#if defined(_XBOX)
unsigned int NiDynamicGeometryGroup::ms_uiDynamicQueueCount = 
    NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_QUEUE;
unsigned int NiDynamicGeometryGroup::ms_uiDynamicQueueSize = 
    NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_SIZE;
unsigned int NiDynamicGeometryGroup::ms_uiDynamicQueueStreamCount = 
    NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_COUNT;
unsigned int NiDynamicGeometryGroup::ms_auiDynamicQueueStreamEntries[
    NiDynamicGeometryGroup::XBOX_DYNAMIC_MAX_STREAMS] = 
    {   
        NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_QUEUE,
        NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_QUEUE, 
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };
unsigned int NiDynamicGeometryGroup::ms_auiDynamicQueueStreamSizes[
    NiDynamicGeometryGroup::XBOX_DYNAMIC_MAX_STREAMS] = 
    {
        NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_SIZE,
        NiDynamicGeometryGroup::XBOX_DYNAMIC_DEFAULT_SIZE,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

unsigned int NiDynamicGeometryGroup::ms_uiDynamicQuadQueueCount = 
    NiDynamicGeometryGroup::XBOX_DYNAMIC_QUAD_DEFAULT_QUEUE;
unsigned int NiDynamicGeometryGroup::ms_uiDynamicQuadQueueSize = 
    NiDynamicGeometryGroup::XBOX_DYNAMIC_QUAD_DEFAULT_SIZE;
#endif  //#if defined(_XBOX)
//---------------------------------------------------------------------------
NiDynamicGeometryGroup::NiDynamicGeometryGroup() : 
    m_uiNextIndex(0)
#if defined(_XBOX)
    , 
    m_uiDynamicQueueStreamCount(0), 
    m_puiDynamicQueueStreamEntries(0), 
    m_puiDynamicQueueStreamSizes(0), 
    m_ppkDynamicArray(0), 
    m_ppkCurrDynamic(0), 
    m_uiDynamicQuadQueueCount(0), 
    m_uiDynamicQuadQueueSize(0), 
    m_ppkDynamicQuadArray(0), 
    m_pkCurrDynamicQuad(0)
#endif  //#if defined(_XBOX)
{ /* */ }
//---------------------------------------------------------------------------
NiDynamicGeometryGroup::~NiDynamicGeometryGroup()
{
    // Slightly different than Purge, since the chips are deleted.
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBDynamicSet* pkSet;
        m_kSets.GetNext(kPos, uiIndex, pkSet);
        m_kSets.RemoveAt(uiIndex);

        delete pkSet;
    }

    kPos = m_kChips.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBChip* pkChip;
        m_kChips.GetNext(kPos, uiIndex, pkChip);
        m_kChips.RemoveAt(uiIndex);

        pkChip->SetVB(NULL);
        delete pkChip;
    }

    assert (m_kMultiStreamSets.GetAllocatedSize() == 
        m_kMultiStreamChips.GetAllocatedSize());
    for (unsigned int i = 0; i < m_kMultiStreamSets.GetAllocatedSize(); i++)
    {
        NiVBDynamicSet* pkSet = m_kMultiStreamSets.RemoveAt(i);
        delete pkSet;

        NiVBChip* pkChip = m_kMultiStreamChips.RemoveAt(i);
        pkChip->SetVB(NULL);
        delete pkChip;
    }

    if (this == ms_pkGroup)
    {
#if defined(_XBOX)
        ms_pkGroup->ReleaseDynamicArray();
        m_pkVBCache = 0;
#endif  //#if defined(_XBOX)
        ms_pkGroup = NULL;
    }

#if defined(_XBOX)
    delete [] m_puiDynamicQueueStreamEntries;
    delete [] m_puiDynamicQueueStreamSizes;

    delete [] m_ppkDynamicArray;
    delete [] m_ppkCurrDynamic;

    delete [] m_ppkDynamicQuadArray;
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::Purge()
{
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBDynamicSet* pkSet;
        m_kSets.GetNext(kPos, uiIndex, pkSet);
        m_kSets.RemoveAt(uiIndex);

        delete pkSet;
    }

    kPos = m_kChips.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBChip* pkChip;
        m_kChips.GetNext(kPos, uiIndex, pkChip);

        pkChip->SetVB(NULL);
    }

    assert(m_kMultiStreamSets.GetAllocatedSize() == 
        m_kMultiStreamChips.GetAllocatedSize());
    for (unsigned int i = 0; i < m_kMultiStreamSets.GetAllocatedSize(); i++)
    {
        NiVBDynamicSet* pkSet = m_kMultiStreamSets.RemoveAt(i);
        delete pkSet;

        NiVBChip* pkChip = m_kMultiStreamChips.GetAt(i);
        pkChip->SetVB(NULL);
    }
}
//---------------------------------------------------------------------------
NiGeometryGroup* NiDynamicGeometryGroup::Create(unsigned int uiFlags)
{
    if (ms_pkGroup == NULL)
    {
        ms_pkGroup = new NiDynamicGeometryGroup();
        ms_pkGroup->m_uiDefaultFlags = uiFlags;
#if defined(_XBOX)
        NiXBoxRenderer* pkRenderer = 
            (NiXBoxRenderer*)NiRenderer::GetRenderer();
        assert(pkRenderer);
        ms_pkGroup->m_pkVBCache = pkRenderer->GetVBCache();
        assert(ms_pkGroup->m_pkVBCache);

        unsigned int ui;

        ms_pkGroup->m_uiDynamicQueueStreamCount = 
            ms_uiDynamicQueueStreamCount;
        ms_pkGroup->m_puiDynamicQueueStreamEntries = 
            new unsigned int[ms_pkGroup->m_uiDynamicQueueStreamCount];
        ms_pkGroup->m_puiDynamicQueueStreamSizes = 
            new unsigned int[ms_pkGroup->m_uiDynamicQueueStreamCount];

        assert(ms_pkGroup->m_puiDynamicQueueStreamEntries);
        assert(ms_pkGroup->m_puiDynamicQueueStreamSizes);

        for (ui = 0; ui < ms_pkGroup->m_uiDynamicQueueStreamCount; ui++)
        {
            ms_pkGroup->m_puiDynamicQueueStreamEntries[ui] = 
                ms_auiDynamicQueueStreamEntries[ui];
            ms_pkGroup->m_puiDynamicQueueStreamSizes[ui] = 
                ms_auiDynamicQueueStreamSizes[ui];
        }

        ms_pkGroup->m_uiDynamicQuadQueueCount = ms_uiDynamicQuadQueueCount;
        ms_pkGroup->m_uiDynamicQuadQueueSize = ms_uiDynamicQuadQueueSize;

        ms_pkGroup->AllocateDynamicArray();
#endif  //#if defined(_XBOX)
    }

    return ms_pkGroup;
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::AddObject(NiGeometryData* pkData, 
    NiSkinInstance* pkSkinInstance, NiSkinPartition::Partition* pkPartition,
    unsigned int uiFlags)
{
    assert (pkData);
    pkData->SetConsistency(NiGeometryData::VOLATILE);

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
#if defined(_XBOX)
        else if (NiIsKindOf(NiParticlesData, pkData))
            pkBuffData->SetType(D3DPT_QUADLIST);
#else   //#if defined(_XBOX)
        // ignore anything else like NiParticles or NiLines
#endif  //#if defined(_XBOX)
        
        pkData->SetRendererData(pkBuffData);
    }

    unsigned int uiT = pkData->GetTextureSets();
    bool bNorms = (pkData->GetNormals() != NULL);

    NiD3DRenderer::SetHasNormalsFromFlags(bNorms, uiFlags);
    NiD3DRenderer::SetNumUVsInFlags(uiT, uiFlags);

    uiFlags |= m_uiDefaultFlags;

    pkBuffData->SetFlags(uiFlags);
    
    NiGeometryGroup::AddObject(pkBuffData, uiFlags);

    pkData->MarkAsChanged(0xffff);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    pkBuffData->RemoveAllVBChips();
    delete pkBuffData;
    pkData->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::RemoveObject(
    NiSkinPartition::Partition* pkPartition)
{
    NiGeometryBufferData* pkBuffData = pkPartition->m_pkBuffData;
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    pkBuffData->RemoveAllVBChips();
    delete pkBuffData;
    pkPartition->m_pkBuffData = NULL;
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::AddObject(NiScreenPolygon* pkScreenPoly, 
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

    pkScreenPoly->MarkAsChanged(0xffff);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::RemoveObject(NiScreenPolygon* pkScreenPoly)
{
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    pkBuffData->RemoveAllVBChips();
    delete pkBuffData;
    pkScreenPoly->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture, 
    unsigned int uiFlags)
{
    assert (pkScreenTexture);

    // Create NiGeometryBufferData
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (pkBuffData)
        return;

    pkBuffData = new NiGeometryBufferData;
    pkBuffData->SetType(D3DPT_TRIANGLELIST);

    pkScreenTexture->SetRendererData(pkBuffData);

    unsigned int uiT = 1;
    bool bNorms = false;

    NiD3DRenderer::SetHasNormalsFromFlags(bNorms, uiFlags);
    NiD3DRenderer::SetNumUVsInFlags(uiT, uiFlags);
    
    uiFlags |= m_uiDefaultFlags;

    pkBuffData->SetFlags(uiFlags);

    NiGeometryGroup::AddObject(pkBuffData, uiFlags);

    pkScreenTexture->MarkAsChanged(0xffff);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::RemoveObject(NiScreenTexture* pkScreenTexture)
{
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    pkBuffData->RemoveAllVBChips();
    delete pkBuffData;
    pkScreenTexture->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
NiVBChip* NiDynamicGeometryGroup::CreateChip(
    NiGeometryBufferData* pkBuffData, unsigned int uiStream)
{
#if defined(_XBOX)
    assert(pkBuffData);

    unsigned int uiSize = pkBuffData->GetMaxVertCount() * 
        pkBuffData->GetVertexStride(uiStream);
    unsigned int uiOffset = 0; 
    unsigned int uiFlags = 0;

    // Grab the current pointer
    assert(uiStream < m_uiDynamicQueueStreamCount);

    NiVBChip* pkChip = 0;

    if (pkBuffData->GetType() == D3DPT_QUADLIST)
    {
        pkChip = m_pkCurrDynamicQuad->GetNext();
        if (!pkChip)
            pkChip = m_ppkDynamicQuadArray[0];
        assert(pkChip);

        // Check the fence on the buffer
        NiXBoxVBCacheEntry* pkCacheEntry = pkChip->GetVBCacheEntry();
        DWORD dwFence = pkCacheEntry->GetFence();
        if (dwFence)
        {
            if (m_pkD3DDevice->IsFencePending(dwFence))
            {
                // It's pending, so we will block...
                m_pkD3DDevice->BlockOnFence(dwFence);
            }
        }

        if ((pkChip->GetSize() < uiSize) || 
            (pkChip->GetSize() < m_uiDynamicQuadQueueSize))
        {
            if (m_uiDynamicQuadQueueSize < uiSize)
                m_uiDynamicQuadQueueSize = uiSize;
            // Release the VB cache entry, and reallocate the larger one
            m_pkVBCache->PurgeVB(pkChip);

            pkChip->SetSize(m_uiDynamicQuadQueueSize);

            NiXBoxVBCacheEntry* pkCacheEntry = 
                m_pkVBCache->GetVBEntry(pkChip);
            assert(pkCacheEntry);
            pkChip->SetVBCacheEntry(pkCacheEntry);
            pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
            assert(pkChip->GetVB());
        }
        else
        {
            NiXBoxVBCacheEntry* pkCacheEntry = pkChip->GetVBCacheEntry();
            assert(pkCacheEntry);
            assert(pkCacheEntry->GetD3DVertexBuffer());
            pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
        }

        // Bump the currently available chip pointer
        m_pkCurrDynamicQuad = pkChip;
    }
    else
    {
        pkChip = m_ppkCurrDynamic[uiStream]->GetNext();
        if (!pkChip)
            pkChip = m_ppkDynamicArray[uiStream];
        assert(pkChip);

        // Check the fence on the buffer
        NiXBoxVBCacheEntry* pkCacheEntry = pkChip->GetVBCacheEntry();
        DWORD dwFence = pkCacheEntry->GetFence();
        if (dwFence)
        {
            if (m_pkD3DDevice->IsFencePending(dwFence))
            {
                // It's pending, so we will block...
                m_pkD3DDevice->BlockOnFence(dwFence);
            }
        }

        if ((pkChip->GetSize() < uiSize) || 
            (pkChip->GetSize() < m_puiDynamicQueueStreamSizes[uiStream]))
        {
            if (m_puiDynamicQueueStreamSizes[uiStream] < uiSize)
                m_puiDynamicQueueStreamSizes[uiStream] = uiSize;
            // Release the VB cache entry, and reallocate the larger one
            m_pkVBCache->PurgeVB(pkChip);

            pkChip->SetSize(m_puiDynamicQueueStreamSizes[uiStream]);

            NiXBoxVBCacheEntry* pkCacheEntry = m_pkVBCache->GetVBEntry(pkChip);
            assert(pkCacheEntry);
            pkChip->SetVBCacheEntry(pkCacheEntry);
            pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
            assert(pkChip->GetVB());
        }
        else
        {
            NiXBoxVBCacheEntry* pkCacheEntry = pkChip->GetVBCacheEntry();
            assert(pkCacheEntry);
            assert(pkCacheEntry->GetD3DVertexBuffer());
            pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
        }

        // Bump the currently available chip pointer
        m_ppkCurrDynamic[uiStream] = pkChip;
    }

    assert(pkChip->GetVB());

    return pkChip;
#else   //#if defined(_XBOX)
    NiVBChip* pkChip = NULL;
    unsigned int uiNumStreams = pkBuffData->GetStreamCount();
    assert (uiStream < uiNumStreams);

    unsigned int uiFVF = pkBuffData->GetFVF();
    unsigned int uiStride = pkBuffData->GetVertexStride(uiStream);
    unsigned int uiSize = pkBuffData->GetMaxVertCount() * uiStride;
    unsigned int uiOffset = 0; 
    unsigned int uiFlags = 0;

    if (uiNumStreams > 1)
    {
        assert (uiFVF == NULL && uiStream < uiNumStreams);

        if (m_kMultiStreamSets.GetAllocatedSize() < uiNumStreams)
        {
            m_kMultiStreamSets.SetSize(uiNumStreams);
            m_kMultiStreamChips.SetSize(uiNumStreams);
        }
        assert (m_kMultiStreamSets.GetAllocatedSize() == 
            m_kMultiStreamChips.GetAllocatedSize());

        if (m_uiNextIndex >= m_kMultiStreamSets.GetAllocatedSize())
            m_uiNextIndex = 0;

        NiVBDynamicSet* pkSet = m_kMultiStreamSets.GetAt(m_uiNextIndex);
        if (pkSet == NULL)
        {
            pkSet = NiVBDynamicSet::Create(
                NiVBDynamicSet::NIVBDYNAMICSET_DEF_BLOCKSIZE, m_pkD3DDevice, 
                0, /*index*/0);
            m_kMultiStreamSets.SetAt(m_uiNextIndex, pkSet);
        }

        // Force a fresh buffer
        D3DVertexBufferPtr pkVB = pkSet->AllocateBufferSpace(uiSize, 
            uiOffset, uiFlags, true, pkBuffData->GetSoftwareVP());
        assert (uiOffset == 0 && (uiFlags | D3DLOCK_DISCARD) != 0);

        pkChip = m_kMultiStreamChips.GetAt(m_uiNextIndex);
        if (pkChip == NULL)
        {
            pkChip = NiVBChip::Create(NULL, pkVB, uiOffset, uiSize, 
                /*index*/0);
            assert (pkChip);
            m_kMultiStreamChips.SetAt(m_uiNextIndex, pkChip);
        }
        else
        {
            pkChip->SetVB(pkVB);
            pkChip->SetOffset(uiOffset);
            pkChip->SetSize(uiSize);
        }
        pkChip->SetLockFlags(uiFlags);
        pkBuffData->SetBaseVertexIndex(0);
        m_uiNextIndex++;
    }
    else
    {
        assert (uiStream == 0);

        NiVBDynamicSet* pkSet = NULL;

        unsigned int uiIndex = (uiFVF ? uiFVF : INDEX_MASK_STRIDE | uiStride);
        if (!m_kSets.GetAt(uiIndex, pkSet) || pkSet == NULL)
        {
            pkSet = NiVBDynamicSet::Create(
                NiVBDynamicSet::NIVBDYNAMICSET_DEF_BLOCKSIZE, m_pkD3DDevice, 
                uiFVF, /*index*/0);
            m_kSets.SetAt(uiIndex, pkSet);
        }

        D3DVertexBufferPtr pkVB = pkSet->AllocateBufferSpace(uiSize, 
            uiOffset, uiFlags, false, pkBuffData->GetSoftwareVP());
        m_kChips.GetAt(uiIndex, pkChip);
        if (pkChip == NULL)
        {
            pkChip = NiVBChip::Create(NULL, pkVB, uiOffset, uiSize, 
                /*index*/0);
            assert (pkChip);
            m_kChips.SetAt(uiIndex, pkChip);
        }
        else
        {
            pkChip->SetVB(pkVB);
            pkChip->SetOffset(uiOffset);
            pkChip->SetSize(uiSize);
        }
        pkChip->SetLockFlags(uiFlags);

        // Fill in offset value in pkBuffData
        assert (uiOffset % uiStride == 0);
        pkBuffData->SetBaseVertexIndex(uiOffset / uiStride);
    }
    return pkChip;
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData,
    unsigned int uiStream)
{
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        pkBuffData->RemoveVBChip(uiStream);
    }
}
//---------------------------------------------------------------------------
bool NiDynamicGeometryGroup::IsDynamic()
{
    return true;
}
//---------------------------------------------------------------------------
#if defined(_XBOX)
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::AllocateDynamicArray()
{
    unsigned int ui;

    if (!m_ppkDynamicArray)
    {
        //  Allocate them
        m_ppkDynamicArray = new NiVBChip*[m_uiDynamicQueueStreamCount];
        m_ppkCurrDynamic = new NiVBChip*[m_uiDynamicQueueStreamCount];
        assert(m_ppkDynamicArray);
        assert(m_ppkCurrDynamic);

        for (ui = 0; ui < m_uiDynamicQueueStreamCount; ui++)
        {
            m_ppkDynamicArray[ui] = 0;
            m_ppkCurrDynamic[ui] = 0;
        }

        // For each stream covered, allocate the chips for the stream
        unsigned int uiStream;
        for (uiStream = 0; uiStream < m_uiDynamicQueueStreamCount; 
            uiStream++)
        {
            NiVBChip* pkChip = 0;
            NiVBChip* pkLastChip = 0;

            for (ui = 0; ui < m_puiDynamicQueueStreamEntries[uiStream]; ui++)
            {
                // Allocate a chip
                pkChip = NiVBChip::Create(0, 0, 0, 0, 0);
                assert(pkChip);
                if (ui == 0)
                {
                    // If it's the first one, setup the dynamic array
                    m_ppkDynamicArray[uiStream] = pkChip;
                    pkChip->SetPrev(0);
                    pkChip->SetNext(0);
                }
                else
                {
                    //  Put the in the queue
                    assert(pkLastChip);
                    pkLastChip->SetNext(pkChip);
                    pkChip->SetPrev(pkLastChip);
                    pkChip->SetNext(0);
                }
                // Allocate the VB cache entry
                pkChip->SetVBType(NiXBoxVBCacheEntry::TYPE_DYNAMIC);
                pkChip->SetSize(ms_auiDynamicQueueStreamSizes[uiStream]);

                NiXBoxVBCacheEntry* pkCacheEntry = 
                    m_pkVBCache->GetVBEntry(pkChip);
                assert(pkCacheEntry);
                pkChip->SetVBCacheEntry(pkCacheEntry);
                pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());

                // Set the previous chip pointer
                pkLastChip = pkChip;

            }
            m_ppkCurrDynamic[uiStream] = m_ppkDynamicArray[uiStream];
        }
    }

    if (!m_ppkDynamicQuadArray)
    {
        // Allocate them
        m_ppkDynamicQuadArray = new NiVBChip*[m_uiDynamicQuadQueueCount];
        assert(m_ppkDynamicQuadArray);

        for (ui = 0; ui < m_uiDynamicQuadQueueCount; ui++)
            m_ppkDynamicQuadArray[ui] = 0;

        NiVBChip* pkChip = 0;
        NiVBChip* pkLastChip = 0;
        
        for (ui = 0; ui < m_uiDynamicQuadQueueCount; ui++)
        {
            // Allocate a chip
            m_ppkDynamicQuadArray[ui] = NiVBChip::Create(0, 0, 0, 0, 0);
            assert(m_ppkDynamicQuadArray[ui]);
            pkChip = m_ppkDynamicQuadArray[ui];
            if (ui == 0)
            {
                // If it's the first one, setup the dynamic array
                pkChip->SetPrev(0);
                pkChip->SetNext(0);
            }
            else
            {
                //  Put the in the queue
                assert(pkLastChip);
                pkLastChip->SetNext(pkChip);
                pkChip->SetPrev(pkLastChip);
                pkChip->SetNext(0);
            }

            // Allocate the VB cache entry
            pkChip->SetVBType(NiXBoxVBCacheEntry::TYPE_DYNAMIC);
            pkChip->SetSize(m_uiDynamicQuadQueueSize);

            NiXBoxVBCacheEntry* pkCacheEntry = 
                m_pkVBCache->GetVBEntry(pkChip);
            assert(pkCacheEntry);
            pkChip->SetVBCacheEntry(pkCacheEntry);
            pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());

            // Set the previous chip pointer
            pkLastChip = pkChip;
        }

        m_pkCurrDynamicQuad = m_ppkDynamicQuadArray[0];
    }
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::ReleaseDynamicArray()
{
    //  Cycle through them and release the VBs
    unsigned int uiStream;

    for (uiStream = 0; uiStream < m_uiDynamicQueueStreamCount; uiStream++)
    {
        NiVBChip* pkChip = m_ppkDynamicArray[uiStream];
        NiVBChip* pkNextChip;
    
        while (pkChip)
        {
            pkNextChip = pkChip->GetNext();
            // Free the VB
            NiXBoxVBCacheEntry* pkVBCacheEntry = pkChip->GetVBCacheEntry();
            if (pkVBCacheEntry)
                m_pkVBCache->PurgeVB(pkChip);
            pkChip->SetVBCacheEntry(0);
            delete pkChip;
            pkChip = pkNextChip;
        }

        m_ppkDynamicArray[uiStream] = 0;
    }

    // Now, release the quad chips
    if (m_ppkDynamicQuadArray)
    {
        // Release them
        NiVBChip* pkChip = m_ppkDynamicQuadArray[0];
        NiVBChip* pkNextChip;
    
        while (pkChip)
        {
            pkNextChip = pkChip->GetNext();
            // Free the VB
            NiXBoxVBCacheEntry* pkVBCacheEntry = pkChip->GetVBCacheEntry();
            if (pkVBCacheEntry)
                m_pkVBCache->PurgeVB(pkChip);
            pkChip->SetVBCacheEntry(0);
            delete pkChip;
            pkChip = pkNextChip;
        }
    }
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::SetDynamicFence()
{
    DWORD dwFence = m_pkD3DDevice->InsertFence();

    unsigned int uiStream;

    for (uiStream = 0; uiStream < m_uiDynamicQueueStreamCount; uiStream++)
    {
        NiXBoxVBCacheEntry* pkCacheEntry = 
            m_ppkCurrDynamic[uiStream]->GetVBCacheEntry();
        assert(pkCacheEntry);
        pkCacheEntry->SetFence(dwFence);
    }
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::SetDynamicQuadFence()
{
    DWORD dwFence = m_pkD3DDevice->InsertFence();

    NiXBoxVBCacheEntry* pkCacheEntry = 
        m_pkCurrDynamicQuad->GetVBCacheEntry();
    assert(pkCacheEntry);
    pkCacheEntry->SetFence(dwFence);
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::SetDynamicQueueInfo(
    unsigned int uiDynamicQueueCount, unsigned int uiDynamicQueueSize)
{
    if (uiDynamicQueueCount)
        ms_uiDynamicQueueCount = uiDynamicQueueCount;
    if (uiDynamicQueueSize)
        ms_uiDynamicQueueSize = uiDynamicQueueSize;
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::SetDynamicQueueCountAndStreamInfo(
    unsigned int uiStreamCount, unsigned int uiDefaultQueueEntries, 
    unsigned int uiDefaultQueueSize)
{
    if (uiStreamCount <= XBOX_DYNAMIC_MAX_STREAMS)
        ms_uiDynamicQueueStreamCount = uiStreamCount;
    else
        ms_uiDynamicQueueStreamCount = XBOX_DYNAMIC_MAX_STREAMS;

    unsigned int ui;

    // This variable holds the number of queue entries per stream
    for (ui = 0; ui < ms_uiDynamicQueueStreamCount; ui++)
        ms_auiDynamicQueueStreamEntries[ui] = uiDefaultQueueEntries;
    for (; ui < XBOX_DYNAMIC_MAX_STREAMS; ui++)
        ms_auiDynamicQueueStreamEntries[ui] = 0;

    // This variable holds the size of queue entries per stream
    for (ui = 0; ui < ms_uiDynamicQueueStreamCount; ui++)
        ms_auiDynamicQueueStreamSizes[ui] = uiDefaultQueueSize;
    for (; ui < XBOX_DYNAMIC_MAX_STREAMS; ui++)
        ms_auiDynamicQueueStreamSizes[ui] = 0;
}
//---------------------------------------------------------------------------
void NiDynamicGeometryGroup::SetDynamicQueueStreamInfo(unsigned int uiStream, 
    unsigned int uiQueueEntries, unsigned int uiQueueSize)
{
    // NOTE: This function will set the given stream AND ALL THOSE AFTER IT
    // the the provided values. ie, if you have 3 streams, and you set #2 to
    // have 5 entries and a queue size of 1024, then stream 3 will be set
    // that way as well.
    // To have different values for all streams, ensure that you call this
    // function sequentially for each stream!

    unsigned int ui;
    for (ui = uiStream; ui < ms_uiDynamicQueueStreamCount; ui++)
    {
        ms_auiDynamicQueueStreamEntries[ui] = uiQueueEntries;
        ms_auiDynamicQueueStreamSizes[ui] = uiQueueSize;
    }
}
//---------------------------------------------------------------------------
#endif  //#if defined(_XBOX)
//---------------------------------------------------------------------------
