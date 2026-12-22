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

#include <NiPS2DmaPacket.h>

#include <NiPS2Dma.h>
#include <NiPS2DmaTag.h>
#include <NiPS2GifTag.h>
#include <NiPS2Macros.h>
#include <NiPS2VifCode.h>

#include <eekernel.h>
#include <malloc.h>

//---------------------------------------------------------------------------
// NiPS2DmaPacket::DmaBlock

//---------------------------------------------------------------------------
NiPS2DmaPacket::DmaBlock::DmaBlock(unsigned int uiSlices)
{
    m_puqData = (u_long128*) NiPS2Allocator::GetAllocator()->MemAlign(64,
        128 * uiSlices);
    // m_puqData will be accessed as uncached memory, so flush the cache:
    FlushCache(WRITEBACK_DCACHE);
    m_pkNext = NULL;
}

//---------------------------------------------------------------------------
NiPS2DmaPacket::DmaBlock::~DmaBlock()
{
    NiPS2Allocator::GetAllocator()->Free(m_puqData);
    delete m_pkNext;
}

//---------------------------------------------------------------------------
// NiPS2DmaPacket

//---------------------------------------------------------------------------
NiPS2DmaPacket::NiPS2DmaPacket(unsigned int uiSlicesPerBlock)
{
#ifndef NDEBUG
    m_eState = CLOSED;
#endif
    m_apkHead[0] = new DmaBlock(m_uiSlicesPerBlock = uiSlicesPerBlock);
    m_apkHead[1] = new DmaBlock(m_uiSlicesPerBlock);
    m_ucWhich = 0;
    StartNewTransfer(false);
}

//---------------------------------------------------------------------------
NiPS2DmaPacket::~NiPS2DmaPacket()
{
    delete m_apkHead[0];
    delete m_apkHead[1];
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::StartNewTransfer(bool bFlip)
{
#ifndef NDEBUG
    m_eState = OPEN;
#endif

    if (bFlip)
    {
        m_ucWhich ^= 1;
    }
    m_pkCurrentBlock = m_apkHead[m_ucWhich];
    m_puqCurrentQuad = Uncached(m_pkCurrentBlock->m_puqData);
    m_uiAvailQWC = 8 * m_uiSlicesPerBlock;
}

//---------------------------------------------------------------------------
u_long128* NiPS2DmaPacket::Reserve(unsigned int uiQuads)
{
    assert(m_eState == OPEN);

    Need(uiQuads);
    return Skip(uiQuads);
}

//---------------------------------------------------------------------------
u_long128* NiPS2DmaPacket::Skip(unsigned int uiQuads)
{
    assert(m_uiAvailQWC > uiQuads);

    u_long128* puqReturn = m_puqCurrentQuad;
    m_puqCurrentQuad += uiQuads;
    m_uiAvailQWC -= uiQuads;
    return puqReturn;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::OpenTag(unsigned int uiMaxQWC)
{
#ifndef NDEBUG
    assert(m_uiAvailQWC > 0);
    assert(m_eState == OPEN);
    m_eState = DMA;
    m_uiQWC = uiMaxQWC;
#endif

    Need(uiMaxQWC + 1);
    m_puqOpenTag = m_puqCurrentQuad++;
    m_uiAvailQWC--;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::AddQuads(const u_long128* puqData, unsigned int uiQuads)
{
    assert(m_uiAvailQWC >= uiQuads);
    assert(m_eState == DMA || m_eState == GIF);

    // Both compilers produce useless loads without these "register"
    // declarations:

    register u_long128* puqDst = m_puqCurrentQuad;
    register const u_long128* puqSrc = puqData;
    
    for (unsigned int i = 0; i < uiQuads; i++)
    {
        puqDst[i] = puqSrc[i];
    }

    m_puqCurrentQuad += uiQuads;
    m_uiAvailQWC -= uiQuads;    
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::CloseCntTag()
{
    unsigned int uiQWC = m_puqCurrentQuad - m_puqOpenTag - 1;
#ifndef NDEBUG
    assert(m_uiAvailQWC > 0);
    assert(m_eState == DMA);
    m_eState = OPEN;
    assert(uiQWC <= m_uiQWC);
#endif

    *m_puqOpenTag = NiPS2DmaTag(uiQWC, NiPS2DmaTag::CNT);
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::CloseEndTag()
{
    unsigned int uiQWC = m_puqCurrentQuad - m_puqOpenTag - 1;
#ifndef NDEBUG
    assert(m_uiAvailQWC > 0);
    assert(m_eState == DMA);
    m_eState = OPEN;
    assert(uiQWC <= m_uiQWC);
#endif

    *m_puqOpenTag = NiPS2DmaTag(uiQWC, NiPS2DmaTag::END);
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::CloseCallTag(const void* pvTag)
{
    unsigned int uiQWC = m_puqCurrentQuad - m_puqOpenTag - 1;
#ifndef NDEBUG
    assert(m_uiAvailQWC > 0);
    assert(m_eState == DMA);
    m_eState = OPEN;
    assert(uiQWC <= m_uiQWC);
#endif

    *m_puqOpenTag = NiPS2DmaTag(uiQWC, NiPS2DmaTag::CALL, pvTag);
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::AddRefTag(unsigned int uiQWC, const void* pvData)
{
    assert(m_uiAvailQWC > 0);
    assert(m_eState == OPEN);

    Need(1);
    *m_puqCurrentQuad++ = NiPS2DmaTag(uiQWC, NiPS2DmaTag::REF, pvData);
    m_uiAvailQWC--;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::AddTag(u_long128 uqTag)
{
    assert(m_uiAvailQWC > 0);
    assert(m_eState == OPEN);

    Need(1);
    *m_puqCurrentQuad++ = uqTag;
    m_uiAvailQWC--;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::StartNewBlock()
{
    if (m_pkCurrentBlock->m_pkNext == NULL)
    {
        DmaBlock* pkNewBlock = new DmaBlock(m_uiSlicesPerBlock);
        m_pkCurrentBlock->m_pkNext = pkNewBlock;
    }

    *m_puqCurrentQuad = NiPS2DmaTag(0, NiPS2DmaTag::NEXT,
        m_pkCurrentBlock->m_pkNext->m_puqData);
    
    m_pkCurrentBlock = m_pkCurrentBlock->m_pkNext;
    m_puqCurrentQuad = Uncached(m_pkCurrentBlock->m_puqData);
    m_uiAvailQWC = 8 * m_uiSlicesPerBlock;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::AddCallTag(const void* pvTag)
{
    assert(m_uiAvailQWC > 0);
    assert(m_eState == OPEN);

    Need(1);
    *m_puqCurrentQuad++ = NiPS2DmaTag(0, NiPS2DmaTag::CALL, pvTag);
    m_uiAvailQWC--;
}

//---------------------------------------------------------------------------
void NiPS2DmaPacket::AddEndTag()
{
#ifndef NDEBUG
    assert(m_uiAvailQWC > 0);
    assert(m_eState == OPEN);
#endif

    *m_puqCurrentQuad = NiPS2DmaTag(0, NiPS2DmaTag::END);
}
