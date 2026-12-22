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

#ifndef NIPS2VRAMMANAGER_H
#define NIPS2VRAMMANAGER_H

#include "NiPS2FreePriQueue.h"
#include "NiPS2UsedVramMap.h"

class NiPS2GifDma;
class NiPS2VramSrcTxfr;

class NiPS2VramManager 
{
public:
    // *** begin NDL internal use only ***
    NiPS2VramManager(unsigned int uiBaseAddr,
        unsigned int uiClut8MemPages, unsigned int uiClut4MemPages = 0);
    ~NiPS2VramManager();

    void Reset(unsigned int uiBaseAddr);
    void ResetFrameStats();
    bool FindMemLocation(NiPS2VramSrcTxfr* pkData);
    unsigned int UseFreeLocation(unsigned int uiBlocks);
    void FindClut8MemLocation(NiPS2VramSrcTxfr* pkData);
    void FindClut4MemLocation(NiPS2VramSrcTxfr* pkData);
    void RemoveVramData(NiPS2VramSrcTxfr* pkData);
    void RemoveAll();
    void RemoveAllUnlocked();
    unsigned int GetStartPage() const;
    unsigned int GetBlocksFree() const;
    unsigned int GetBlocksUsed() const;
    unsigned int GetTotalBlocks() const;
    unsigned int GetInventorySize();
    unsigned int GetNumDataRemoved() const;
    void RemoveClut8(NiPS2VramSrcTxfr* pkData);
    void RemoveClut4(NiPS2VramSrcTxfr* pkData);
    void EndFrame();
    void LockAndStamp(NiPS2VramSrcTxfr* pkData);

    enum
    {
        BLOCKS_PER_CLUT8 = 4,
        CLUTS8_PER_PAGE = 8,
        BLOCKS_PER_CLUT4 = 1,
        CLUTS4_PER_PAGE = 32,
        PAGE_COUNT = 512,
        BLOCKS_PER_PAGE = 32,
        BLOCK_COUNT = (PAGE_COUNT * BLOCKS_PER_PAGE)
    };

    // *** end NDL internal use only ***

protected:
    void ResetClut8Map();
    void ResetClut4Map();
#ifdef _DEBUG
    void ClearTextureVRAM();
#endif

    NiPS2FreePriQueue m_kFreeMemQueue;
    NiPS2UsedVramMap m_kUsedMemMap;
    NiPS2VramSrcTxfr m_kSentinelClut;

    unsigned int m_uiBaseAddr;
    unsigned int m_uiBlocksFree;
    unsigned int m_uiNumDataRemoved;

    unsigned int m_uiClut8MemPages;
    unsigned int m_uiClut8Slots;
    unsigned int m_uiNextClut8Idx;
    NiPS2VramSrcTxfr** m_ppkClut8Map;

    unsigned int m_uiClut4Base;
    unsigned int m_uiClut4MemPages;
    unsigned int m_uiClut4Slots;
    unsigned int m_uiNextClut4Idx;
    NiPS2VramSrcTxfr** m_ppkClut4Map;
};

#include "NiPS2VramManager.inl"

#endif // NIPS2VRAMMANAGER_H
