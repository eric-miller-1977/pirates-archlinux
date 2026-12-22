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

#include "NiPS2FreePriQueue.h"

//---------------------------------------------------------------------------
NiPS2FreePriQueue::NiPS2FreePriQueue(unsigned int uiInitialSize)
{
    m_uiSize = 
    m_uiInitialSize = uiInitialSize;
    m_pkHeap = new FreeEntry[m_uiSize];
    assert(m_pkHeap);
    m_uiUsed = 0;
}

//---------------------------------------------------------------------------
NiPS2FreePriQueue::~NiPS2FreePriQueue()
{
    delete[] m_pkHeap;
}

//---------------------------------------------------------------------------
void NiPS2FreePriQueue::Heapify(unsigned int uiIndex)
{
    unsigned int uiL = Left(uiIndex);
    unsigned int uiR = Right(uiIndex);
    unsigned int uiLargest;

    if (uiL < m_uiUsed && 
        m_pkHeap[uiL].m_uiBlocks > m_pkHeap[uiIndex].m_uiBlocks)
    {
        uiLargest = uiL;
    }
    else
    {
        uiLargest = uiIndex;
    }

    if (uiR < m_uiUsed && 
        m_pkHeap[uiR].m_uiBlocks > m_pkHeap[uiLargest].m_uiBlocks)
    {
        uiLargest = uiR;        
    }

    if (uiLargest != uiIndex)
    {
        FreeEntry temp = m_pkHeap[uiIndex];
        m_pkHeap[uiIndex] = m_pkHeap[uiLargest];
        m_pkHeap[uiLargest] = temp;

        Heapify(uiLargest);
    }
}

//---------------------------------------------------------------------------
void NiPS2FreePriQueue::Realloc()
{
    FreeEntry* pNewHeap = new FreeEntry[m_uiSize + m_uiInitialSize];
    assert(pNewHeap);

    for (unsigned int i = 0; i < m_uiUsed - 1; i++)
    {
        pNewHeap[i] = m_pkHeap[i];
    }

    m_uiSize += m_uiInitialSize;

    delete[] m_pkHeap;
    m_pkHeap = pNewHeap;
}
