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

#include "NiPS2PrePackedPass.h"

#include "NiPS2DmaTag.h"
#include "NiPS2Dvpasm.h"
#include "NiPS2GifTag.h"
#include "NiPS2Macros.h"
#include "NiPS2PackedVertexParams.h"
#include "NiPS2TransferArgs.h"
#include "NiPS2VertexFormat.h"
#include "NiPS2VifCode.h"

//---------------------------------------------------------------------------
static unsigned long MemInitUnpack(unsigned int uiOffset,
    unsigned int uiTotalNum)
{
    enum
    {
        MAX_UNPACK_SIZE = 255
    };

    unsigned long ulUnpacks = 0;
    unsigned int uiShift = 0;

    do
    {
        assert(uiShift <= 32);

        unsigned int uiNum = NiMin(MAX_UNPACK_SIZE, uiTotalNum);
        unsigned long ulUnpack = NiPS2VifCode::Unpack(uiOffset, uiNum,
            NiPS2VifCode::V4_32, true, false);
        ulUnpacks |= (ulUnpack << uiShift);
        uiShift += 32;
        uiOffset += uiNum;
        uiTotalNum -= uiNum;
    } while (uiTotalNum > 0);

    return ulUnpacks;
}

//---------------------------------------------------------------------------
// NiPS2PrePackedPass

NiPS2PrePackedPass::NiPS2PrePackedPass() : m_kTexRangeInv(FLT_MAX, FLT_MAX)
{
    m_puqData = NULL;
}

//---------------------------------------------------------------------------
unsigned int NiPS2PrePackedPass::GetTrianglePacketSize(
    const NiPS2VertexFormat& kFormat)
{
    unsigned int uiSize = 
        7 + kFormat.HasTextureCoords() + kFormat.HasNormals() +
        2 * kFormat.HasColors() + kFormat.HasWeights();

    return uiSize;
}

//---------------------------------------------------------------------------
void NiPS2PrePackedPass::Init(const NiPS2VertexFormat& kFormat,
    unsigned int uiBufferAddress, unsigned int uiPackets)
{
    assert(uiPackets > 0);

    unsigned int uiQuadsPerPacket = GetTrianglePacketSize(kFormat);

    // m_puqData will be accessed as uncached memory, so it must be aligned on
    // a cache line boundary, its size must be a multiple of the size of a
    // cache line, and we have to flush the cache after allocating it.
    // (One cache line is 64 bytes.)

    unsigned int uiQuads = uiQuadsPerPacket * uiPackets;
    unsigned int uiLines = (uiQuads + 3) / 4;
    m_puqData = (u_long128*) NiPS2Allocator::GetAllocator()->MemAlign(64,
        64 * uiLines);
    FlushCache(WRITEBACK_DCACHE);
}

//---------------------------------------------------------------------------
NiPS2PrePackedPass::~NiPS2PrePackedPass()
{
    NiPS2Allocator::GetAllocator()->Free(m_puqData);
}

//---------------------------------------------------------------------------
u_long128* NiPS2PrePackedPass::PrepareTriangles(u_long128* puqPacket,
    unsigned int uiVerts, const NiPS2PackedVertexParams& kParams,
    const NiPS2TransferArgs *pkArgs)
{
    unsigned int uiTotalRegs = 3 * uiVerts;
    unsigned int uiAvailAddr = 2 + uiTotalRegs;
    unsigned int uiStCycl, uiUnpack;
    unsigned int uiNormalOffset, uiColorOffset;
    unsigned int uiQWC;
    NiPS2VifCode::Format eFormat;

    if (kParams.m_pkTex != NULL)
    {
        uiStCycl = NiPS2VifCode::StCycl(1, 3);

        if (kParams.m_kFormat.HasCompressedTextureCoords())
        {
            uiQWC = (uiVerts + 3) / 4;
            eFormat = NiPS2VifCode::V2_16;
        }
        else
        {
            uiQWC = (uiVerts + 1) / 2;
            eFormat = NiPS2VifCode::V2_32;
        }
        uiUnpack = NiPS2VifCode::Unpack(pkArgs->m_uiVUBufferAddr + 2, uiVerts,
            eFormat, false, false, false);

        assert(((unsigned int) kParams.m_pkTex & 0xf) == 0);
        *puqPacket++ = NiQuad(uiUnpack, uiStCycl, 
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, kParams.m_pkTex));
    }

    if (kParams.m_pkNorm != NULL)
    {
        uiStCycl = NiPS2VifCode::StCycl(1, 1);

        if (kParams.m_kFormat.HasCompressedNormals())
        {
            uiQWC = (uiVerts + 3) / 4;
            eFormat = NiPS2VifCode::V4_8;
        }
        else
        {
            uiQWC = (3 * uiVerts + 3) / 4;
            eFormat = NiPS2VifCode::V3_32;
        }

        uiUnpack = NiPS2VifCode::Unpack(pkArgs->m_uiVUBufferAddr + uiAvailAddr,
            uiVerts, eFormat, false, false, false);

        assert(((unsigned int) kParams.m_pkNorm & 0xf) == 0);
        *puqPacket++ = NiQuad(uiUnpack, uiStCycl, 
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, kParams.m_pkNorm));

        uiNormalOffset = uiAvailAddr;
        uiAvailAddr += uiVerts;
    }
    else
    {
        // Indicate to VU1 code that there are no normals:
        uiNormalOffset = 1;
    }

    if (kParams.m_pkColor != NULL)
    {
        // If m_bNeedAlpha is set, unpack vertex alpha. Otherwise
        // unpack material alpha from w component of row register.

        bool bVertAlpha =
            pkArgs->m_eLightingMode == NiVertexColorProperty::LIGHTING_E_A_D &&
            pkArgs->m_eSourceVertexMode == 
            NiVertexColorProperty::SOURCE_AMB_DIFF ||
            pkArgs->m_eLightingMode == NiVertexColorProperty::LIGHTING_E &&
            pkArgs->m_eSourceVertexMode == 
            NiVertexColorProperty::SOURCE_EMISSIVE;

        unsigned int uiMask = (bVertAlpha) ? 0 : 0x40;
        puqPacket[0] = NiQuad(uiMask, NiPS2VifCode::StMask(),
            NiPS2DmaTag(0, NiPS2DmaTag::CNT, 0));

        uiStCycl = NiPS2VifCode::StCycl(1, 1);

        if (kParams.m_kFormat.HasCompressedColors())
        {
            uiQWC = (uiVerts + 3) / 4;
            eFormat = NiPS2VifCode::V4_8;
        }
        else
        {
            uiQWC = uiVerts;
            eFormat = NiPS2VifCode::V4_32;
        }

        uiUnpack = NiPS2VifCode::Unpack(pkArgs->m_uiVUBufferAddr + uiAvailAddr,
            uiVerts, eFormat, true, false, true);

        assert(((unsigned int) kParams.m_pkColor & 0xf) == 0);
        puqPacket[1] = NiQuad(uiUnpack, uiStCycl,
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, kParams.m_pkColor));
        puqPacket += 2;

        uiColorOffset = uiAvailAddr;
        uiAvailAddr += uiVerts;
    }
    else
    {
        // Weight offset is calculated by the VU1 code as
        // (color offset + number of verts), so if colors are not used, set
        // color offset so that that calculation will still work.
        uiColorOffset = uiAvailAddr - uiVerts;
    }

    if (kParams.m_pfWeight != NULL)
    {
        uiStCycl = NiPS2VifCode::StCycl(1, 1);

        if (kParams.m_kFormat.HasCompressedWeights())
        {
            uiQWC = (uiVerts + 3) / 4;
            eFormat = NiPS2VifCode::V4_8;
        }
        else
        {
            uiQWC = uiVerts;
            eFormat = NiPS2VifCode::V4_32;
        }

        uiUnpack = NiPS2VifCode::Unpack(pkArgs->m_uiVUBufferAddr + uiAvailAddr,
            uiVerts, eFormat, false, false, true);

        assert(((unsigned int) kParams.m_pfWeight & 0xf) == 0);
        *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, kParams.m_pfWeight));
    }

    uiStCycl = NiPS2VifCode::StCycl(1, 3);
    uiUnpack = NiPS2VifCode::Unpack(4 + pkArgs->m_uiVUBufferAddr, uiVerts,
        NiPS2VifCode::V4_32, false, false);
    assert(((unsigned int) kParams.m_pkVert & 0xf) == 0);
    unsigned long ulTag = NiPS2DmaTag(uiVerts, NiPS2DmaTag::REF,
        kParams.m_pkVert);
    *puqPacket++ = NiQuad(uiUnpack, uiStCycl, ulTag);

    if (pkArgs->m_eApply != NiTexturingProperty::APPLY_REPLACE)
    {
        // initialize the memory that contains the lighting results
        // to contain the material emittance
        puqPacket[0] = NiQuad(0xffff55u, NiPS2VifCode::StMask(),
            NiPS2DmaTag(1, NiPS2DmaTag::CNT, 0));
        uiStCycl = NiPS2VifCode::StCycl(3, 0);
        unsigned long ulUnpack = MemInitUnpack(pkArgs->m_uiVUBufferAddr + 3,
            uiTotalRegs);
        puqPacket[1] = NiQuad(ulUnpack, NiPS2VifCode::Nop(), uiStCycl);
        puqPacket += 2;
    }

    puqPacket[0] = NiPS2DmaTag(3, NiPS2DmaTag::CNT, 0);
    uiStCycl = NiPS2VifCode::StCycl(1, 1);
    uiUnpack = NiPS2VifCode::Unpack(pkArgs->m_uiVUBufferAddr, 2,
        NiPS2VifCode::V4_32, false, false);
    puqPacket[1] = NiQuad(0 /* unused */, pkArgs->m_uiKickOffset, uiUnpack,
        uiStCycl);
    // If we set the EOP bit (first argument to NiPS2GifTag::Lower), the
    // VU code has to AND it out to determine the number of vertices, so don't
    // bother setting EOP.

    // Giftag is stored as two longs instead of as an NiPS2GifTag to allow
    // it to be unaligned.
    // When clipping the PRIM register must be set in the Giftag (i.e. PRE
    // must be 1) to allow the clipping code to switch between strips (for
    // unclipped triangles) and fans (for clipped triangles).

    unsigned long ulGifTagLower = NiPS2GifTag::Lower(0, uiVerts,
        pkArgs->m_bClip, pkArgs->m_ulPrim, SCE_GIF_PACKED, 3);
    puqPacket[2] = NiQuad(ulGifTagLower, uiColorOffset, uiNormalOffset);

    unsigned int uiCall = NiPS2VifCode::MsCal(PREAMBLE_ADDR);
    unsigned int uiItop = NiPS2VifCode::Itop(pkArgs->m_uiVUBufferAddr);

    puqPacket[3] = NiQuad(uiCall, uiItop, pkArgs->m_ulRegDesc);

    return puqPacket + 4;
}

//---------------------------------------------------------------------------
u_long128* NiPS2PrePackedPass::PreparePoints(u_long128* puqPacket,
    unsigned int uiVerts, const NiPoint3 *pkVert, const NiColorA *pkColor,
    const float *pfSize, const NiPS2TransferArgs *pkArgs,
    unsigned int uiVUBufferAddr)
{
    // For non-quadword sized data, bump the number of unpacked verts up to a
    // multiple of 4 to prevent the data following the vertex data from being
    // interpreted by the VIF as vifcodes.
    
    unsigned int uiPackVerts = (uiVerts + 3) & ~3;
    unsigned int uiAvailAddr = 
        2 + uiPackVerts * pkArgs->m_uiInterleavedParams;
    unsigned int uiStCycl, uiUnpack;

    uiStCycl = NiPS2VifCode::StCycl(1, 1);
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + uiAvailAddr, uiPackVerts,
        NiPS2VifCode::S_32, false, false);
    unsigned int uiQWC = uiPackVerts / 4;
    *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
        NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, pfSize));

    if (pkColor != NULL)
    {
        assert(pkArgs->m_uiInterleavedParams == 2);
        uiStCycl = NiPS2VifCode::StCycl(1, 2);
        uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + 2, uiVerts,
            NiPS2VifCode::V4_32, false, false);
        *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
            NiPS2DmaTag(uiVerts, NiPS2DmaTag::REF, pkColor));
    }

    uiStCycl = NiPS2VifCode::StCycl(1, pkArgs->m_uiInterleavedParams);
    unsigned int uiPoint3QWC = (3 * uiPackVerts) / 4;
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr +
        pkArgs->m_uiInterleavedParams + 1, uiPackVerts, NiPS2VifCode::V3_32,
        false, false);
    *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
        NiPS2DmaTag(uiPoint3QWC, NiPS2DmaTag::REF, pkVert));

    puqPacket[0] = NiPS2DmaTag(3, NiPS2DmaTag::CNT, 0);
    uiStCycl = NiPS2VifCode::StCycl(1, 1);
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr, 2, NiPS2VifCode::V4_32,
        false, false);
    puqPacket[1] = NiQuad(pkArgs->m_uiInterleavedParams,
        pkArgs->m_uiKickOffset, uiUnpack, uiStCycl);
    unsigned long ulGifTagLower = NiPS2GifTag::Lower(0, uiVerts,
        pkArgs->m_ulPrim, SCE_GIF_PACKED, pkArgs->m_uiGifRegsPerVert);
    puqPacket[2] = NiQuad(ulGifTagLower, 0, uiAvailAddr);
    unsigned int uiCall = NiPS2VifCode::MsCal(PREAMBLE_ADDR);
    unsigned int uiItop = NiPS2VifCode::Itop(uiVUBufferAddr);
    puqPacket[3] = NiQuad(uiCall, uiItop, pkArgs->m_ulRegDesc);

    return puqPacket + 4;
}

//---------------------------------------------------------------------------
u_long128* NiPS2PrePackedPass::PrepareLines(u_long128* puqPacket,
    unsigned int uiVerts, const NiPoint3* pkVert, const NiColorA* pkColor,
    const NiPoint2* pkTex, const NiBool* pbFlags,
    const NiPS2TransferArgs* pkArgs, unsigned int uiVUBufferAddr)
{
    unsigned int uiStCycl = NiPS2VifCode::StCycl(1, 3);

    if (pkTex != NULL)
    {
        unsigned int uiQWC = (uiVerts + 1) / 2;
        unsigned int uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + 1,
            2 * uiQWC, NiPS2VifCode::V2_32, false, false);

        *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, pkTex));
    }

    if (pkColor != NULL)
    {
        unsigned int uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + 2,
            uiVerts, NiPS2VifCode::V4_32, false, false);
        *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
            NiPS2DmaTag(uiVerts, NiPS2DmaTag::REF, pkColor));
    }

    unsigned int uiUnpack;

    unsigned int uiFlagQWC = (uiVerts + 15) / 16;
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + 3, 16 * uiFlagQWC,
        NiPS2VifCode::S_8, false, false);
    *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
        NiPS2DmaTag(uiFlagQWC, NiPS2DmaTag::REF, pbFlags));

    // round up to multiple of 4
    unsigned int uiPoint3Verts = (uiVerts + 3) & ~3;
    unsigned int uiPoint3QWC = 3 * uiPoint3Verts / 4;
    // Vertices use a masked unpack. Mask is set per-object (rather than per
    // vertex packet) before this code is called.
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr + 3, uiPoint3Verts,
        NiPS2VifCode::V3_32, true, false);
    *puqPacket++ = NiQuad(uiUnpack, uiStCycl,
        NiPS2DmaTag(uiPoint3QWC, NiPS2DmaTag::REF, pkVert));

    puqPacket[0] = NiPS2DmaTag(2, NiPS2DmaTag::CNT, 0);
    uiStCycl = NiPS2VifCode::StCycl(1, 1);
    uiUnpack = NiPS2VifCode::Unpack(uiVUBufferAddr, 1, NiPS2VifCode::V4_32,
        false, false);

    unsigned long ulGifTagLower = NiPS2GifTag::Lower(0, uiVerts,
        SCE_GIF_PACKED, 3);
    puqPacket[1] = NiQuad(ulGifTagLower, uiUnpack, uiStCycl);

    unsigned int uiCall = NiPS2VifCode::MsCal(LINES_ADDR);
    unsigned int uiItop = NiPS2VifCode::Itop(uiVUBufferAddr);
    puqPacket[2] = NiQuad(uiCall, uiItop, pkArgs->m_ulRegDesc);

    return puqPacket + 3;
}

//---------------------------------------------------------------------------
void NiPS2PrePackedPass::SetRet(u_long128* puqPacket)
{
    // Assuming puqPacket is a value that was returned by 
    // NiPS2PrePackedPass::PrepareTriangles, the last dma tag is located at
    // offset -4. That tag is a CNT tag with a QWC of 3, and can safely be
    // changed to a RET tag with the same QWC.

    // puqPacket points to uncached memory, so operations that read memory
    // pointed to by puqPacket must be avoided.

    puqPacket[-4] = NiPS2DmaTag(3, NiPS2DmaTag::RET);
}
