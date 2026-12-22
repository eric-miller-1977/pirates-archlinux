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
// AnimationManager inline functions
//---------------------------------------------------------------------------
inline AnimationManager::AM_SequenceInfo::AM_SequenceInfo()
{
    m_uiID = 0xFFFFFFFF;
    m_spSequence = 0;
    m_fStartTime = 0.0f;
    m_fTotalTime = 0.0f;
    m_pfnClampCallback = 0;
    m_pvContext = 0;
    m_uiContext = 0;
    m_pkNext = 0;
    m_pkPrev = 0;
}
//---------------------------------------------------------------------------
inline AnimationManager::AM_SequenceInfo::~AM_SequenceInfo()
{
    m_uiID = 0xFFFFFFFF;
    m_spSequence = 0;
}
//---------------------------------------------------------------------------
inline void AnimationManager::AM_SequenceInfo::SetIDAndSequence(
    unsigned int uiID, NiControllerSequencePtr spSequence)
{
    m_uiID = uiID;
    m_spSequence = spSequence;
}
//---------------------------------------------------------------------------
inline void AnimationManager::AM_SequenceInfo::SetCallbackAndContext(
    ClampCallback pfnClampCallback, void* pvContext, unsigned int uiContext)
{
    m_pfnClampCallback = pfnClampCallback;
    m_pvContext = pvContext;
    m_uiContext = uiContext;
}
//---------------------------------------------------------------------------
inline void AnimationManager::AM_SequenceInfo::SetCycleType(
    NiTimeController::CycleType eCycleType)
{
    m_eCycleType = eCycleType;
}
//---------------------------------------------------------------------------
    inline void AnimationManager::AM_SequenceInfo::SetStartTime(float fStartTime)
{
    m_fStartTime = fStartTime;
}
//---------------------------------------------------------------------------
inline bool AnimationManager::AM_SequenceInfo::IsDone(float fCurrTime)
{
    if (fCurrTime >= (m_fStartTime + m_fTotalTime))
        return true;

    return false;
}
//---------------------------------------------------------------------------
inline AnimationManager::AnimationManager()
{
    m_spRootNode = 0;
    m_spManager = 0;
    m_aSeqInfo.RemoveAll();
    m_mapSequenceIDs.RemoveAll();
    m_listKeyframeFiles.RemoveAll();
    m_pkActiveList = 0;
}
//---------------------------------------------------------------------------
inline void AnimationManager::InsertSequenceInfoIntoActiveList(
    AM_SequenceInfo* pkSeqInfo)
{
    assert(pkSeqInfo);
    assert(pkSeqInfo->m_pkNext == 0);
    assert(pkSeqInfo->m_pkPrev == 0);

    if (m_pkActiveList)
        m_pkActiveList->m_pkPrev = pkSeqInfo;
    pkSeqInfo->m_pkNext = m_pkActiveList;
    m_pkActiveList = pkSeqInfo;
}
//---------------------------------------------------------------------------
inline void AnimationManager::RemoveSequenceInfoFromActiveList(
    AM_SequenceInfo* pkSeqInfo)
{
    assert(pkSeqInfo);

    AM_SequenceInfo* pkNext = pkSeqInfo->m_pkNext;
    AM_SequenceInfo* pkPrev = pkSeqInfo->m_pkPrev;

    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkSeqInfo == m_pkActiveList)
        m_pkActiveList = pkNext;

    pkSeqInfo->m_pkNext = 0;
    pkSeqInfo->m_pkPrev = 0;
}
//---------------------------------------------------------------------------
