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

#include "NiPS2VramManager.h"

#include "NiPS2Dma.h"
#include "NiPS2GifDma.h"
#include "NiPS2GifTag.h"
#include "NiPS2PaletteData.h"
#include "NiPS2VramSrcTxfr.h"

#include <libgraph.h>
#include <NiMath.h>
#include <NiPalette.h>
#include <NiPixelData.h>
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiPS2VramManager::NiPS2VramManager(unsigned int uiBaseAddr, 
    unsigned int uiClut8MemPages, unsigned int uiClut4MemPages) :
    m_kFreeMemQueue(10)
{
    m_uiClut8MemPages = uiClut8MemPages;
    m_uiClut8Slots = m_uiClut8MemPages * CLUTS8_PER_PAGE;
    m_ppkClut8Map = new NiPS2VramSrcTxfr*[m_uiClut8Slots];
    for (unsigned int i = 0; i < m_uiClut8Slots; i++)
    {
        // Using a sentinel avoids need for comparisons to NULL.
        m_ppkClut8Map[i] = &m_kSentinelClut;
    }

    m_uiClut4MemPages = uiClut4MemPages;
    m_uiClut4Slots = m_uiClut4MemPages * CLUTS4_PER_PAGE;
    m_ppkClut4Map = new NiPS2VramSrcTxfr*[m_uiClut4Slots];
    m_uiClut4Base = uiBaseAddr + BLOCKS_PER_PAGE * uiClut8MemPages;
    for (unsigned int i = 0; i < m_uiClut4Slots; i++)
    {
        // Using a sentinel avoids need for comparisons to NULL.
        m_ppkClut4Map[i] = &m_kSentinelClut;
    }

    Reset(uiBaseAddr);
    ResetFrameStats();

#ifdef _DEBUG
    ClearTextureVRAM();
#endif
}

//---------------------------------------------------------------------------
NiPS2VramManager::~NiPS2VramManager()
{
    delete[] m_ppkClut8Map;
    delete[] m_ppkClut4Map;
}

//---------------------------------------------------------------------------
#ifdef _DEBUG
void NiPS2VramManager::ClearTextureVRAM()
{
    enum
    {
        TAG_QUADS = 6,
        QUADS_PER_PAGE = 512,

        TOTAL_QUADS = TAG_QUADS + QUADS_PER_PAGE
    };

    u_long128 m_auqPacket[TOTAL_QUADS];

    m_auqPacket[0] = NiPS2GifTag(0, 4, SCE_GIF_PACKED, 1, SCE_GIF_PACKED_AD);
    m_auqPacket[1] = NiPS2ADRegister(SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0),
        SCE_GS_TRXPOS);
    m_auqPacket[3] = NiPS2ADRegister(SCE_GS_SET_TRXREG(64, 32), SCE_GS_TRXREG);
    m_auqPacket[4] = NiPS2ADRegister(SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    m_auqPacket[5] = NiPS2GifTag(1, QUADS_PER_PAGE, SCE_GIF_IMAGE, 0, 0);

    for (unsigned int i = 0; i < QUADS_PER_PAGE; i++)
    {
        m_auqPacket[i + TAG_QUADS] = 0xff;
    }

    NiPS2Dma::Wait2();

    assert(m_uiBaseAddr % 32 == 0);
    unsigned int uiPage;
    for (uiPage = m_uiBaseAddr / 32; uiPage < PAGE_COUNT; uiPage++)
    {
        m_auqPacket[2] = NiPS2ADRegister(
            SCE_GS_SET_BITBLTBUF(0, 0, 0, uiPage * 32, 1, SCE_GS_PSMCT32),
            SCE_GS_BITBLTBUF);
        FlushCache(WRITEBACK_DCACHE);
        NiPS2Dma::NormalSend2(TOTAL_QUADS, m_auqPacket);
        NiPS2Dma::Wait2();
    }
}
#endif

//---------------------------------------------------------------------------
void NiPS2VramManager::Reset(unsigned int uiBaseAddr)
{
    m_uiBaseAddr = uiBaseAddr;
    RemoveAll();
    m_kUsedMemMap.SetMaxImageBlocks(1 << NiFastLog(m_uiBlocksFree));
}

//---------------------------------------------------------------------------
void NiPS2VramManager::RemoveVramData(NiPS2VramSrcTxfr* pkVramData)
{
    if (m_kUsedMemMap.RemoveAt(pkVramData))
    {
        m_uiBlocksFree += pkVramData->GetBlockSize();
        m_kFreeMemQueue.Insert(pkVramData->GetBlockSize(), 
            pkVramData->GetAddress());
        pkVramData->MarkAsRemoved();
        m_uiNumDataRemoved++;
    }
}

//---------------------------------------------------------------------------
void NiPS2VramManager::RemoveAll()
{
    m_uiNumDataRemoved = GetInventorySize();
    m_kUsedMemMap.RemoveAll();
    m_kFreeMemQueue.RemoveAll();
    // Free space is equivalent to total memory less base address 
    // and pages left free for CLUTs
    unsigned uiClutBlocks = 
        (m_uiClut8MemPages + m_uiClut4MemPages) * BLOCKS_PER_PAGE;

    m_uiBlocksFree = BLOCK_COUNT - m_uiBaseAddr - uiClutBlocks;
    m_kFreeMemQueue.Insert(m_uiBlocksFree, m_uiBaseAddr + uiClutBlocks);

    ResetClut8Map();
    ResetClut4Map();
}

//---------------------------------------------------------------------------
void NiPS2VramManager::RemoveAllUnlocked()
{
    m_uiNumDataRemoved = GetInventorySize();
    m_kUsedMemMap.RemoveAllUnlocked();
    m_uiNumDataRemoved -= GetInventorySize();

    // Find address following last locked texture
    unsigned int uiLastUsed = m_kUsedMemMap.FindFreeBaseAddr();
    unsigned int uiStart;
    if (uiLastUsed == 0)
    {
        unsigned uiClutBlocks =
            (m_uiClut8MemPages + m_uiClut4MemPages) * BLOCKS_PER_PAGE;

        m_uiBlocksFree = BLOCK_COUNT - m_uiBaseAddr - uiClutBlocks;
        uiStart = m_uiBaseAddr + uiClutBlocks;
    }
    else
    {
        m_uiBlocksFree = BLOCK_COUNT - uiLastUsed;
        uiStart = uiLastUsed;
    }

    // Free space is equivalent to total memory less base address, pages 
    // left free for CLUTs, and space used by application locked textures.
    m_kFreeMemQueue.RemoveAll();
    m_kFreeMemQueue.Insert(m_uiBlocksFree, uiStart);
}

//---------------------------------------------------------------------------
unsigned int NiPS2VramManager::UseFreeLocation(unsigned int uiNeededBlocks)
{
    // Remove free queue entry.
    unsigned int uiBlockAddr;
    unsigned int uiFreeBlocks;

    m_kFreeMemQueue.ExtractMax(uiFreeBlocks, uiBlockAddr);
    assert(uiFreeBlocks >= uiNeededBlocks);
    
    // Add remaining free space back to free queue.
    if (uiFreeBlocks > uiNeededBlocks)
    {
        m_kFreeMemQueue.Insert(uiFreeBlocks - uiNeededBlocks,
            uiBlockAddr + uiNeededBlocks);
    }
    
    m_uiBlocksFree -= uiNeededBlocks;

    return uiBlockAddr;
}

//---------------------------------------------------------------------------
bool NiPS2VramManager::FindMemLocation(NiPS2VramSrcTxfr* pkData)
{
    unsigned int uiBlockSize = pkData->GetBlockSize();

    // The result of this function is the assignment of a memory address
    // to pkData's m_uiBlockAddr member variable.

    assert(pkData->GetBlockSize() > 0);

    // If this assertion is hit, the incoming data is larger than 
    // ALL texture VRAM space excluding clut pages.
    assert(pkData->GetBlockSize() <= m_kUsedMemMap.GetMaxImageBlocks() &&
        "Texture too big for VRAM");

    unsigned int uiBlockAddr;
    NiPS2VramSrcTxfr* pkEvict;

    // See if there is a free chunk big enough for pkData. If not, evict
    // another texture.

    if (m_kFreeMemQueue.GetMax() >= uiBlockSize)
    {
        uiBlockAddr = UseFreeLocation(uiBlockSize);
    }
    else if (m_kUsedMemMap.Evict(uiBlockSize, pkEvict))
    {
        unsigned int uiEvictSize = pkEvict->GetBlockSize();
        assert(uiEvictSize >= uiBlockSize);

        uiBlockAddr = pkEvict->GetAddress();
        pkEvict->MarkAsRemoved();
        m_uiNumDataRemoved++;
        
        if (uiEvictSize != uiBlockSize)
        {
            // Add remaining blocks to free queue.
            unsigned int uiLeftOver = uiEvictSize - uiBlockSize;
            m_kFreeMemQueue.Insert(uiLeftOver, uiBlockAddr +
                uiBlockSize);
            m_uiBlocksFree += uiLeftOver;
        }
    }
    else
    {
        return false;
    }

    pkData->SetAddress(uiBlockAddr);
    m_kUsedMemMap.Add(pkData);
    return true;
}

//---------------------------------------------------------------------------
void NiPS2VramManager::FindClut8MemLocation(NiPS2VramSrcTxfr* pkData)
{
    // If hit, application is attempting to use an 8-bit 
    // image but has created the renderer with no 8-bit clut pages.
    assert(m_uiClut8MemPages >= 1);

    if (m_ppkClut8Map[m_uiNextClut8Idx]->GetLock())
    {
        if (++m_uiNextClut8Idx == m_uiClut8Slots)
        {
            m_uiNextClut8Idx = 0;
        }
        
        // It shouldn't be possible for more than one clut to be locked:
        assert(!m_ppkClut8Map[m_uiNextClut8Idx]->GetLock());
    }
    
    m_ppkClut8Map[m_uiNextClut8Idx]->MarkAsRemoved();
    m_ppkClut8Map[m_uiNextClut8Idx] = pkData;
    pkData->SetAddress(m_uiBaseAddr + m_uiNextClut8Idx * BLOCKS_PER_CLUT8);

    // Roll to start if at end of clut slots
    if (++m_uiNextClut8Idx == m_uiClut8Slots)
    {
        m_uiNextClut8Idx = 0;
    }
}

//---------------------------------------------------------------------------
void NiPS2VramManager::FindClut4MemLocation(NiPS2VramSrcTxfr* pkData)
{
    // If hit, application is attempting to use a 4-bit 
    // image but has created the renderer with no 4-bit clut pages.
    assert(m_uiClut4MemPages >= 1);

    if (m_ppkClut4Map[m_uiNextClut4Idx]->GetLock())
    {
        if (++m_uiNextClut4Idx == m_uiClut4Slots)
        {
            m_uiNextClut4Idx = 0;
        }
        
        // It shouldn't be possible for more than one clut to be locked:
        assert(!m_ppkClut4Map[m_uiNextClut4Idx]->GetLock());
    }
    
    m_ppkClut4Map[m_uiNextClut4Idx]->MarkAsRemoved();
    m_ppkClut4Map[m_uiNextClut4Idx] = pkData;
    pkData->SetAddress(m_uiClut4Base + m_uiNextClut4Idx * BLOCKS_PER_CLUT4);
    
    // Roll to start if at end of clut slots
    if (++m_uiNextClut4Idx == m_uiClut4Slots)
    {
        m_uiNextClut4Idx = 0;
    }
}

//---------------------------------------------------------------------------
void NiPS2VramManager::ResetClut8Map()
{
    for (unsigned int i = 0; i < m_uiClut8Slots; i++)
    {
        m_ppkClut8Map[i]->MarkAsRemoved(); 
        m_ppkClut8Map[i] = &m_kSentinelClut;
    }

    m_uiNextClut8Idx = 0;
}

//---------------------------------------------------------------------------
void NiPS2VramManager::ResetClut4Map()
{
    for (unsigned int i = 0; i < m_uiClut4Slots; i++)
    {
        m_ppkClut4Map[i]->MarkAsRemoved(); 
        m_ppkClut4Map[i] = &m_kSentinelClut;
    }

    m_uiNextClut4Idx = 0;

}
//---------------------------------------------------------------------------
void NiPS2VramManager::RemoveClut8(NiPS2VramSrcTxfr* pkData)
{
    for (unsigned int i = 0; i < m_uiClut8Slots; i++)
    {
        if (m_ppkClut8Map[i] == pkData)
        {
            m_ppkClut8Map[i] = &m_kSentinelClut;
            break;
        }
    }
}
//---------------------------------------------------------------------------
void NiPS2VramManager::RemoveClut4(NiPS2VramSrcTxfr* pkData)
{
    for (unsigned int i = 0; i < m_uiClut4Slots; i++)
    {
        if (m_ppkClut4Map[i] == pkData)
        {
            m_ppkClut4Map[i] = &m_kSentinelClut;
            break;
        }
    }
}
    
