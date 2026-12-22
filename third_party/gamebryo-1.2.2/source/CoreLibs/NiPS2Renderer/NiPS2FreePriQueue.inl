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

//---------------------------------------------------------------------------
inline NiPS2FreePriQueue::FreeEntry::FreeEntry()
{
    m_uiBlocks = 0;
    m_uiBlockAddr = 0;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2FreePriQueue::GetMax()
{
    return (m_uiUsed > 0) ? m_pkHeap[0].m_uiBlocks : 0;
}

//---------------------------------------------------------------------------
inline void NiPS2FreePriQueue::ExtractMax(
    unsigned int& uiBlocks, unsigned int& uiAddr)
{
    assert(m_uiUsed >= 1);

    uiBlocks = m_pkHeap[0].m_uiBlocks;
    uiAddr = m_pkHeap[0].m_uiBlockAddr;
    m_pkHeap[0] = m_pkHeap[--m_uiUsed];

    if (m_uiUsed >= 1)
    {
        Heapify(0);
    }
}

//---------------------------------------------------------------------------
inline void NiPS2FreePriQueue::Insert(unsigned int uiBlocks, 
    unsigned int uiAddr)
{
    unsigned int uiIndex = m_uiUsed;

    if (++m_uiUsed == m_uiSize)
    {
        Realloc();
    }

    while (uiIndex > 0 && m_pkHeap[Parent(uiIndex)].m_uiBlocks < uiBlocks)
    {
        m_pkHeap[uiIndex] = m_pkHeap[Parent(uiIndex)];
        uiIndex = Parent(uiIndex);
    }

    m_pkHeap[uiIndex].m_uiBlocks = uiBlocks;
    m_pkHeap[uiIndex].m_uiBlockAddr = uiAddr;
}

//---------------------------------------------------------------------------
inline void NiPS2FreePriQueue::RemoveAll()
{
    m_uiUsed = 0;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2FreePriQueue::Parent(unsigned int uiIndex)
{
    return uiIndex >> 1;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2FreePriQueue::Left(unsigned int uiIndex)
{
    return uiIndex << 1;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2FreePriQueue::Right(unsigned int uiIndex)
{
    return (uiIndex << 1) + 1;
}