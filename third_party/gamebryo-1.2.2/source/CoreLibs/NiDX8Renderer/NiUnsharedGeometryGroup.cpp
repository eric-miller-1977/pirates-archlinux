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

#include "NiUnsharedGeometryGroup.h"
#include "NiGeometryBufferData.h"
#include "NiVBSet.h"
#include <NiTriShapeData.h>
#include <NiTriStripsData.h>
#include <NiGeometryGroupManager.h>
#include <NiScreenPolygon.h>
#include <NiScreenTexture.h>

#if defined(_XBOX)
#include "NiXBoxVBCache.h"
#include "NiXBoxRenderer.h"
#endif  //#if defined(_XBOX)

NiUnsharedGeometryGroup* NiUnsharedGeometryGroup::ms_pkGroup = NULL;

//---------------------------------------------------------------------------
NiUnsharedGeometryGroup::~NiUnsharedGeometryGroup()
{
    Purge();

    if (this == ms_pkGroup)
        ms_pkGroup = NULL;
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::Purge()
{ /* */ }
//---------------------------------------------------------------------------
NiGeometryGroup* NiUnsharedGeometryGroup::Create(unsigned int uiFlags)
{
    if (ms_pkGroup == NULL)
    {
        ms_pkGroup = new NiUnsharedGeometryGroup();
        ms_pkGroup->m_uiDefaultFlags = uiFlags;
#if defined(_XBOX)
        NiXBoxRenderer* pkRenderer = 
            (NiXBoxRenderer*)NiRenderer::GetRenderer();
        assert(pkRenderer);
        ms_pkGroup->m_pkVBCache = pkRenderer->GetVBCache();
        assert(ms_pkGroup->m_pkVBCache);
#endif  //#if defined(_XBOX)
    }

    return ms_pkGroup;
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::AddObject(NiGeometryData* pkData, 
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
void NiUnsharedGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkData->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::RemoveObject(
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
void NiUnsharedGeometryGroup::AddObject(NiScreenPolygon* pkScreenPoly, 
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
void NiUnsharedGeometryGroup::RemoveObject(NiScreenPolygon* pkScreenPoly)
{
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkScreenPoly->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture, 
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
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::RemoveObject(NiScreenTexture* pkScreenTexture)
{
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (!pkBuffData)
        return;

    NiGeometryGroup::RemoveObject(pkBuffData);

    delete pkBuffData;
    pkScreenTexture->SetRendererData(NULL);
}
//---------------------------------------------------------------------------
NiVBChip* NiUnsharedGeometryGroup::CreateChip(
    NiGeometryBufferData* pkBuffData, unsigned int uiStream)
{
    // Create new NiVBChip for each object - no blocks or sets
    unsigned int uiBufferSize = pkBuffData->GetMaxVertCount() * 
        pkBuffData->GetVertexStride(uiStream);

    D3DVertexBufferPtr pkVB;

    unsigned int uiUsage = D3DUSAGE_WRITEONLY;
#if !defined(_XBOX)
    if (pkBuffData->GetSoftwareVP())
        uiUsage |= D3DUSAGE_SOFTWAREPROCESSING;
#endif  //#if !defined(_XBOX)

#if defined(_DX9)
    HRESULT eResult = m_pkD3DDevice->CreateVertexBuffer(
        uiBufferSize, uiUsage, pkBuffData->GetFVF(), 
        D3DPOOL_MANAGED, &pkVB, NULL);
#elif defined(_XBOX)
    HRESULT eResult = S_OK;
    pkVB = 0;
#else
    HRESULT eResult = m_pkD3DDevice->CreateVertexBuffer(
        uiBufferSize, uiUsage, pkBuffData->GetFVF(), 
        D3DPOOL_MANAGED, &pkVB);
#endif //#if defined(_DX9)

    assert (SUCCEEDED(eResult));

    NiVBChip* pkChip = NiVBChip::Create(NULL, pkVB, 0, uiBufferSize, 0);

#if defined(_XBOX)
    pkChip->SetVBType(NiXBoxVBCacheEntry::TYPE_UNSHARED);
    pkChip->SetSize(uiBufferSize);
    assert(m_pkVBCache);
    NiXBoxVBCacheEntry* pkCacheEntry = m_pkVBCache->GetVBEntry(pkChip);
    assert(pkCacheEntry);
    pkChip->SetVBCacheEntry(pkCacheEntry);
    pkChip->SetVB(pkCacheEntry->GetD3DVertexBuffer());
    assert(pkChip->GetVB());
#endif  //#if defined(_XBOX)

    return pkChip;
}
//---------------------------------------------------------------------------
void NiUnsharedGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData,
    unsigned int uiStream)
{
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        if (pkChip->GetVB())
        {
#if defined(_XBOX)
            assert(m_pkVBCache);
            m_pkVBCache->PurgeVB(pkChip);
#else   //#if defined(_XBOX)
            D3D_POINTER_RELEASE(pkChip->GetVB());
#endif  //#if defined(_XBOX)
        }
        pkBuffData->RemoveVBChip(uiStream);
        delete pkChip;
    }
}
//---------------------------------------------------------------------------
bool NiUnsharedGeometryGroup::IsDynamic()
{
    return false;
}
//---------------------------------------------------------------------------
