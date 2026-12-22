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

#ifndef NIPS2FREEPRIQUEUE_H
#define NIPS2FREEPRIQUEUE_H

#include <assert.h>

class NiPS2FreePriQueue
{
public:
    NiPS2FreePriQueue(unsigned int uiInitialSize = 25);
    ~NiPS2FreePriQueue();

    unsigned int GetMax();
    void ExtractMax(unsigned int& uiBlocks, unsigned int& uiAddr);
    void Insert(unsigned int uiBlocks, unsigned int uiAddr);
    void RemoveAll();

protected:
    void Heapify(unsigned int uiIndex);
    void Realloc();
    unsigned int Parent(unsigned int uiIndex);
    unsigned int Left(unsigned int uiIndex);
    unsigned int Right(unsigned int uiIndex);

    unsigned int m_uiSize;
    unsigned int m_uiInitialSize;
    unsigned int m_uiUsed;

    class FreeEntry
    {
    public:
        FreeEntry();
        unsigned int m_uiBlocks;
        unsigned int m_uiBlockAddr;
    };

    FreeEntry* m_pkHeap;
};

#include "NiPS2FreePriQueue.inl"

#endif // NIPS2FREEPRIQUEUE_H