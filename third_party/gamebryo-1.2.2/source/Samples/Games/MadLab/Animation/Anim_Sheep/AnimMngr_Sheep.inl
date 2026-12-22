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
// AnimMngr_Sheep inline functions
//---------------------------------------------------------------------------
inline void AnimMngr_Sheep::InsertSheepIntoActiveList(
    Sheep_SeqInfo* pkSheepInfo)
{
    assert(pkSheepInfo);
    assert(pkSheepInfo->m_pkNext == 0);
    assert(pkSheepInfo->m_pkPrev == 0);

    if (m_pkActiveSheep)
        m_pkActiveSheep->m_pkPrev = pkSheepInfo;
    pkSheepInfo->m_pkNext = m_pkActiveSheep;
    m_pkActiveSheep = pkSheepInfo;
}
//---------------------------------------------------------------------------
inline void AnimMngr_Sheep::RemoveSheepFromActiveList(
    Sheep_SeqInfo* pkSheepInfo)
{
    assert(pkSheepInfo);

    AM_SequenceInfo* pkNext = pkSheepInfo->m_pkNext;
    AM_SequenceInfo* pkPrev = pkSheepInfo->m_pkPrev;

    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkSheepInfo == m_pkActiveSheep)
        m_pkActiveSheep = (Sheep_SeqInfo*)pkNext;

    pkSheepInfo->m_pkNext = 0;
    pkSheepInfo->m_pkPrev = 0;
}
//---------------------------------------------------------------------------
