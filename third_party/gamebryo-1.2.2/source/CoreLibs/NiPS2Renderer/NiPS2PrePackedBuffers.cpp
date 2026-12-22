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

#include "NiPS2PrePackedBuffers.h"

#include "NiPS2Dma.h"
#include "NiPS2PackedVertexParams.h"
#include "NiPS2TransferArgs.h"
#include <NiMath.h>
#include <NiRenderer.h>

NiTSet<NiPS2PrePackedPass*> NiPS2PrePackedBuffers::ms_akDeletedPasses[2];
NiTSet<char*> NiPS2PrePackedBuffers::ms_kDeletedVertexBuffers(0);
unsigned char NiPS2PrePackedBuffers::ms_ucWhich = 0;

//---------------------------------------------------------------------------
NiPS2PrePackedBuffers::NiPS2PrePackedBuffers()
{
    m_pcPackedVert = NULL;
    m_pkPass[0] = m_pkPass[1] = NULL;
    m_aucValid[0] = m_aucValid[1] = false;
    m_uiFrameStamp = ~0;
}

//---------------------------------------------------------------------------
NiPS2PrePackedBuffers::~NiPS2PrePackedBuffers()
{
    NiPS2Allocator::GetAllocator()->Free(m_pcPackedVert);
    delete[] m_pkPass[0];
    delete[] m_pkPass[1];
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::AllocateVertexBuffers(
    unsigned int uiStripLengthSum, unsigned int uiTextures, bool bPackNormal,
    bool bPackRGBA, bool bPackWeight, unsigned int uiCompressFlags)
{
    m_uiMaxStripLengthSum = uiStripLengthSum;
    m_ucPassCount = NiMax(uiTextures, 1);

    if (m_pcPackedVert != NULL)
    {
        ms_kDeletedVertexBuffers.Add(m_pcPackedVert);
    }

    // Allocate all buffers as one block to minimize fragmentation.
    // Allocation alignment and size are a multiple of 64 to allow us to
    // use uncached memory. (Hence the FlushCache)
    // Aligning on 128-byte (slice) boundary speeds up DMA.

    unsigned int uiBytes = m_kVertexFormat.Configure(m_uiMaxStripLengthSum,
        uiTextures, bPackNormal, bPackRGBA, bPackWeight, uiCompressFlags);

    m_pcPackedVert = (char *) NiPS2Allocator::GetAllocator()->MemAlign(128,
        uiBytes);

    FlushCache(WRITEBACK_DCACHE);
    
    // force reallocation of passes
    m_auiBase[0] = m_auiBase[1] = 0;
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::GetPackedTexture(NiPoint2 *&pkTex,
    unsigned int uiTexture)
{
    unsigned int uiOffset = 128 * 
        NiPS2VertexFormat::Point4Slices(m_uiMaxStripLengthSum);

    unsigned int uiSlices = m_kVertexFormat.GetTextureSlices(
        m_uiMaxStripLengthSum);
    unsigned int uiTextureBytesPerPass = 128 * uiSlices;

    pkTex = (NiPoint2 *) &m_pcPackedVert[
        uiOffset + uiTextureBytesPerPass * uiTexture];
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::GetPackedArrays(
    NiPS2PackedVertexParams& kParams, unsigned int uiTexture)
{
    kParams.m_pkVert = (NiPoint4 *) m_pcPackedVert;

    unsigned int uiPoint4Slices = NiPS2VertexFormat::Point4Slices(
        m_uiMaxStripLengthSum);
    unsigned int uiOffset = 128 * uiPoint4Slices;

    if (m_kVertexFormat.HasTextureCoords())
    {
        char* pcPackedTex = &m_pcPackedVert[uiOffset];

        unsigned int uiSlices = m_kVertexFormat.GetTextureSlices(
            m_uiMaxStripLengthSum);
        unsigned int uiTextureBytesPerPass = 128 * uiSlices;

        kParams.m_pkTex = 
            (NiPoint2 *) &pcPackedTex[uiTextureBytesPerPass * uiTexture];
        unsigned int uiTextureSlices = m_ucPassCount * uiSlices;
        uiOffset += 128 * uiTextureSlices;
    }
    else
    {
        assert(uiTexture == 0);
        kParams.m_pkTex = NULL;
    }

    if (m_kVertexFormat.HasNormals())
    {
        kParams.m_pkNorm = (NiPoint3 *) &m_pcPackedVert[uiOffset];

        unsigned int uiSlices = m_kVertexFormat.GetNormalSlices(
            m_uiMaxStripLengthSum);

        uiOffset += 128 * uiSlices;
    }
    else
    {
        kParams.m_pkNorm = NULL;
    }

    if (m_kVertexFormat.HasColors())
    {
        kParams.m_pkColor = (NiColorA *) &m_pcPackedVert[uiOffset];

        unsigned int uiSlices = m_kVertexFormat.GetColorSlices(
            m_uiMaxStripLengthSum);
        uiOffset += 128 * uiSlices;
    }
    else
    {
        kParams.m_pkColor = NULL;
    }

    kParams.m_pfWeight = m_kVertexFormat.HasWeights() ?
        (float*) &m_pcPackedVert[uiOffset] : NULL;

    kParams.m_kFormat = m_kVertexFormat;
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::AllocatePasses(bool bClip, unsigned int uiBase,
    unsigned int uiVertsPerPacket)
{
    FreePasses(bClip);

    m_pkPass[bClip] = new NiPS2PrePackedPass[m_ucPassCount];

    NiPS2PrePackedPass* pkPass = m_pkPass[bClip];

    if (bClip)
    {
        // As many as 4 vertices can be repeated per packet when clipping:
        uiVertsPerPacket -= 4;
    }

    // Calculate ceil(m_uiMaxStripLengthSum / uiVertsPerPacket) by adding
    // (uiVertsPerPacket - 1) to nominator and doing integer division:

    unsigned int uiPackets = (m_uiMaxStripLengthSum + uiVertsPerPacket - 1)
        / uiVertsPerPacket;

    for (unsigned int i = 0; i < m_ucPassCount; i++)
    {
        pkPass[i].Init(m_kVertexFormat, uiBase, uiPackets);
    }

    m_auiBase[bClip] = uiBase;

    const NiPS2PrePackedPass* pkOther = m_pkPass[bClip ^ 1];
    if (pkOther != NULL)
    {
        pkPass->CopyTexRangeInv(pkOther);
    }
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::FreePasses(bool bClip)
{
    if (m_pkPass[bClip] != NULL)
    {
        // This pass being deleted may be referenced in the frame that is 
        // currently being built, so it is not safe to delete the pass
        // at the end of the next frame. Have to wait for one more frame 
        // after that.
        ms_akDeletedPasses[ms_ucWhich].Add(m_pkPass[bClip]);
        m_pkPass[bClip] = NULL;
        m_aucValid[bClip] = false;
    }
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::ComputeTextureRange()
{
    if (m_kVertexFormat.HasTextureCoords())
    {
        for (unsigned int t = 0; t < m_ucPassCount; t++)
        {
            ComputeTextureRange(t);
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::ComputeTextureRange(unsigned int uiTexture)
{
    // Packed verts are in uncached memory. Easiest way to access them is
    // to tranfer them to SPR.

    NiPoint2 kMin(FLT_MAX, FLT_MAX);
    NiPoint2 kMax(-FLT_MAX, -FLT_MAX);
    unsigned int uiRemainingVerts = m_uiMaxStripLengthSum;
    NiPoint2* pkTex;    
    GetPackedTexture(pkTex, uiTexture);

    if (m_kVertexFormat.HasCompressedTextureCoords())
    {
        enum
        {
            VERTS_PER_PACKET = 4096
        };

        short* psTex = (short*) pkTex;

        while (uiRemainingVerts != 0)
        {
            const short* psSPR = (short*) 0x70000000;
            unsigned int uiVerts =
                NiMin((int) uiRemainingVerts, VERTS_PER_PACKET);
            unsigned int uiQWC = (uiVerts + 3) / 4;
            NiPS2Dma::NormalSend9(uiQWC, psTex, 0);
            NiPS2Dma::Wait9();
            
            for (unsigned int i = 0; i < uiVerts; i++)
            {
                short sU = psSPR[0];
                float fU = sU / 4096.f;
                kMin.x = NiMin(kMin.x, fU);
                kMax.x = NiMax(kMax.x, fU);

                short sV = psSPR[1];
                float fV = sV / 4096.f;
                kMin.y = NiMin(kMin.y, fV);
                kMax.y = NiMax(kMax.y, fV);
                psSPR += 2;
            }
            
            uiRemainingVerts -= uiVerts;
            psTex += 2 * VERTS_PER_PACKET;
        }

    }
    else
    {
        enum
        {
            VERTS_PER_PACKET = 2048
        };
        
        while (uiRemainingVerts != 0)
        {
            const NiPoint2* pkSPR = (NiPoint2*) 0x70000000;
            unsigned int uiVerts =
                NiMin((int) uiRemainingVerts, VERTS_PER_PACKET);
            unsigned int uiQWC = (uiVerts + 1) / 2;
            NiPS2Dma::NormalSend9(uiQWC, pkTex, 0);
            NiPS2Dma::Wait9();
            
            for (unsigned int i = 0; i < uiVerts; i++)
            {
                kMin.x = NiMin(kMin.x, pkSPR->x);
                kMax.x = NiMax(kMax.x, pkSPR->x);
                kMin.y = NiMin(kMin.y, pkSPR->y);
                kMax.y = NiMax(kMax.y, pkSPR->y);
                pkSPR++;
            }
            
            uiRemainingVerts -= uiVerts;
            pkTex += VERTS_PER_PACKET;
        }
    }

    NiPoint2 kTexRangeInv = kMax - kMin;
    kTexRangeInv.x = 1.0f / kTexRangeInv.x;
    kTexRangeInv.y = 1.0f / kTexRangeInv.y;

    for (unsigned int i = 0; i < 2; i++)
    {
        if (m_pkPass[i] != NULL)
        {
            m_pkPass[i][uiTexture].SetTexRangeInv(kTexRangeInv);
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::CopyTextureRange(NiPS2PrePackedBuffers* pkSrc)
{
    assert(m_ucPassCount == pkSrc->m_ucPassCount);

    for (unsigned int i = 0; i < 2; i++)
    {
        NiPS2PrePackedPass* pkDstPass = m_pkPass[i];
        NiPS2PrePackedPass* pkSrcPass = pkSrc->m_pkPass[i];

        if (pkSrcPass != NULL && pkDstPass != NULL)
        {
            for (unsigned int t = 0; t < m_ucPassCount; t++)
            {
                pkDstPass[t].CopyTexRangeInv(&pkSrcPass[t]);
            }
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::LoadBinary(NiStream& kStream)
{
    m_kVertexFormat.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiMaxStripLengthSum);
    NiStreamLoadBinary(kStream, m_ucPassCount);
    unsigned int uiBytes;
    NiStreamLoadBinary(kStream, uiBytes);
    assert((uiBytes % 128) == 0);

    m_pcPackedVert = (char *) NiPS2Allocator::GetAllocator()->MemAlign(128,
        uiBytes);

    FlushCache(WRITEBACK_DCACHE);

    NiStreamLoadBinary(kStream, m_pcPackedVert, uiBytes);
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::EndFrame()
{
    unsigned int i, uiSize;

    NiTSet<NiPS2PrePackedPass*>& kPassSet =
        ms_akDeletedPasses[ms_ucWhich ^= 1];
    uiSize = kPassSet.GetSize();
    for (i = 0; i < uiSize; i++)
    {
        delete[] kPassSet.GetAt(i);
    }
    kPassSet.RemoveAll();

    uiSize = ms_kDeletedVertexBuffers.GetSize();
    for (i = 0; i < uiSize; i++)
    {
        NiPS2Allocator::GetAllocator()->Free(
            ms_kDeletedVertexBuffers.GetAt(i));
    }
    ms_kDeletedVertexBuffers.RemoveAll();
}

//---------------------------------------------------------------------------
void NiPS2PrePackedBuffers::FreeAll()
{
    // Call EndFrame twice to make sure both pass sets get freed.
    EndFrame();
    EndFrame();
    ms_akDeletedPasses[0].Realloc();
    ms_akDeletedPasses[1].Realloc();
    ms_kDeletedVertexBuffers.Realloc();
}
