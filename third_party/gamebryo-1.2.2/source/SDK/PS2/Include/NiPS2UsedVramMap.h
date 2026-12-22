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

#ifndef NIPS2USEDVRAMMAP_H
#define NIPS2USEDVRAMMAP_H

#include "NiPS2VramSrcTxfr.h"
#include <NiMath.h>
#include <assert.h>

class NiPS2UsedVramMap 
{
public:
    NiPS2UsedVramMap();
    ~NiPS2UsedVramMap();

    unsigned int GetCount() const;
    unsigned int FindFreeBaseAddr() const;

    // add or remove elements
    void Add(NiPS2VramSrcTxfr* pkData);
    bool RemoveAt(NiPS2VramSrcTxfr* pkData);
    void RemoveAll();
    void RemoveAllUnlocked();
    void MoveToHead(NiPS2VramSrcTxfr* pkData);

    bool Evict(unsigned int uiBlockSize, NiPS2VramSrcTxfr*& pkEvict);

    void SetMaxImageBlocks(unsigned int uiMaxImageBlocks);
    unsigned int GetMaxImageBlocks() const;

    void EndFrame();

protected:
    enum
    {
        BUCKETS = 9
    };

    bool RemoveAt(unsigned int uiBlocks, NiPS2VramSrcTxfr*& pkData);
    unsigned int KeyToBucket(unsigned int uiBlocks) const;

    unsigned int m_uiMaxImageBlocks;
    unsigned int m_uiCount;     // number of elements in lists
    NiPS2VramSrcTxfr* m_apkHeads[BUCKETS];
    NiPS2VramSrcTxfr* m_apkTails[BUCKETS];
};

#include "NiPS2UsedVramMap.inl"

#endif // NIPS2USEDVRAMMAP_H
