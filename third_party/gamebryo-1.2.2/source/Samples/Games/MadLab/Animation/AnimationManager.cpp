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
#include "AnimationManager.h"
#include "MadLabUtils.h"
#include <NiApplication.h>

//---------------------------------------------------------------------------
AnimationManager::~AnimationManager()
{
    m_spRootNode = 0;
    m_spManager = 0;

    unsigned int uiCount = m_aSeqInfo.GetSize();
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(ui);
        if (pkSeqInfo)
            delete pkSeqInfo;
        m_aSeqInfo.SetAt(ui, 0);
    }

    m_aSeqInfo.RemoveAll();
    m_mapSequenceIDs.RemoveAll();
    m_listKeyframeFiles.RemoveAll();
}
//---------------------------------------------------------------------------
AnimationManager* AnimationManager::Create(NiNode* pkRootNode)
{
    AnimationManager* pkAnimationMngr = new AnimationManager();
    if (pkAnimationMngr)
    {
        if (pkAnimationMngr->Initialize(pkRootNode) == false)
        {
            delete pkAnimationMngr;
            pkAnimationMngr = 0;
        }
    }

    return pkAnimationMngr;
}
//---------------------------------------------------------------------------
bool AnimationManager::Initialize(NiNode* pkRootNode,
    bool bCumulativeAnimations)
{
    if (!pkRootNode)
        return false;

    m_spRootNode = pkRootNode;

    // Create a keyframe manager
    m_spManager = new NiControllerManager(pkRootNode, bCumulativeAnimations);
    if (m_spManager == 0)
        return false;

    // Load the keyframe, and the sequences
    if (!LoadKeyframeFiles())
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool AnimationManager::LoadKeyframeFile(char* pszKeyframeFile)
{
    if (!pszKeyframeFile || (strcmp(pszKeyframeFile, "") == 0))
        return false;
    if (m_spManager == 0)
        return false;

    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename(pszKeyframeFile));

    return RetrieveSequences(kStream);
}
//---------------------------------------------------------------------------
NiControllerSequencePtr AnimationManager::GetSequence(unsigned int uiSequenceID)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (pkSeqInfo)
        return pkSeqInfo->m_spSequence;

    return 0;
}
//---------------------------------------------------------------------------
NiControllerSequencePtr AnimationManager::GetSequence(char* pszSequence)
{
    unsigned int uiID = GetSequenceID(pszSequence);

    if (uiID == 0xFFFFFFFF)
        return 0;

    return GetSequence(uiID);
}
//---------------------------------------------------------------------------
bool AnimationManager::SetSequenceCallbackAndContext(
    unsigned int uiSequenceID, ClampCallback pfnClampCallback, 
    void* pvContext, unsigned int uiContext)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (!pkSeqInfo || (pkSeqInfo->m_spSequence == 0))
        return false;

    pkSeqInfo->SetCallbackAndContext(pfnClampCallback, pvContext, uiContext);
    return true;
}
//---------------------------------------------------------------------------
bool AnimationManager::SetSequenceCycleType(unsigned int uiSequenceID,
    NiTimeController::CycleType m_eCycleType)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (!pkSeqInfo || (pkSeqInfo->m_spSequence == 0))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool AnimationManager::ActivateSequence(unsigned int uiSequenceID, 
    float fTime)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (!pkSeqInfo || (pkSeqInfo->m_spSequence == 0))
        return false;

    NiControllerSequence* pkSequence = pkSeqInfo->m_spSequence;
    pkSequence->SetOffset(-fTime);
    if (m_spManager->ActivateSequence(pkSequence))
    {
        pkSeqInfo->m_fStartTime = fTime;
        InsertSequenceInfoIntoActiveList(pkSeqInfo);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool AnimationManager::ActivateSequence(char* pszSequence, float fTime)
{
    unsigned int uiID = GetSequenceID(pszSequence);

    if (uiID == 0xFFFFFFFF)
        return false;

    return ActivateSequence(uiID, fTime);
}
//---------------------------------------------------------------------------
bool AnimationManager::DeactivateSequence(unsigned int uiSequenceID)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (!pkSeqInfo || (pkSeqInfo->m_spSequence == 0))
        return false;

    if (m_spManager->DeactivateSequence(pkSeqInfo->m_spSequence))
    {
        RemoveSequenceInfoFromActiveList(pkSeqInfo);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool AnimationManager::DeactivateSequence(char* pszSequence)
{
    unsigned int uiID = GetSequenceID(pszSequence);

    if (uiID == 0xFFFFFFFF)
        return false;

    return DeactivateSequence(uiID);
}
//---------------------------------------------------------------------------
bool AnimationManager::ActivateSequence_JumpToEnd(unsigned int uiSequenceID, 
    float fTime)
{
    AM_SequenceInfo* pkSeqInfo = m_aSeqInfo.GetAt(uiSequenceID);
    if (!pkSeqInfo || (pkSeqInfo->m_spSequence == 0))
        return false;

    NiControllerSequence* pkSequence = pkSeqInfo->m_spSequence;

    float fTimeOffset = pkSeqInfo->m_fTotalTime - 
        (pkSeqInfo->m_fTotalTime / 50.0f);

    pkSequence->SetOffset(-fTime + fTimeOffset);
    if (m_spManager->ActivateSequence(pkSequence))
    {
        pkSeqInfo->m_fStartTime = fTime - fTimeOffset + 0.075f;
        InsertSequenceInfoIntoActiveList(pkSeqInfo);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool AnimationManager::ActivateSequence_JumpToEnd(char* pszSequence, 
    float fTime)
{
    unsigned int uiID = GetSequenceID(pszSequence);

    if (uiID == 0xFFFFFFFF)
        return false;

    return ActivateSequence_JumpToEnd(uiID, fTime);
}
//---------------------------------------------------------------------------
bool AnimationManager::Update(float fTime)
{
    // Cycle through all the active sequences. If their time is expired,
    // deactivate them and remove them from the list...
    AM_SequenceInfo* pkSeqInfo = m_pkActiveList;
    AM_SequenceInfo* pkNextSeqInfo;

    while (pkSeqInfo)
    {
        pkNextSeqInfo = pkSeqInfo->m_pkNext;

        if (pkSeqInfo->m_eCycleType != NiTimeController::LOOP)
        {
            if ((pkSeqInfo->m_fStartTime + pkSeqInfo->m_fTotalTime) < fTime)
            {
                DeactivateSequence(pkSeqInfo->m_uiID);
                if (pkSeqInfo->m_eCycleType == NiTimeController::CLAMP)
                {
                    if (pkSeqInfo->m_pfnClampCallback)
                    {
                        pkSeqInfo->m_pfnClampCallback(fTime, 
                            pkSeqInfo->m_pvContext, pkSeqInfo->m_uiContext);
                    }
                }
            }
        }

        pkSeqInfo = pkNextSeqInfo;
    }

    return false;
}
//---------------------------------------------------------------------------
unsigned int AnimationManager::GetSequenceID(char* pszSequence)
{
    if (!pszSequence || (strcmp(pszSequence, "") == 0))
        return 0xFFFFFFFF;

    unsigned int uiID;
    
    if (m_mapSequenceIDs.GetAt(pszSequence, uiID) == false)
        return 0xFFFFFFFF;

    return uiID;
}
//---------------------------------------------------------------------------
bool AnimationManager::LoadKeyframeFiles(void)
{
    bool bResult;
    bool bReturn = true;

    // Cycle through the list of keyframe files, and load them.
    NiTListIterator pos;

    pos = m_listKeyframeFiles.GetHeadPos();
    while (pos)
    {
        char* pszName = m_listKeyframeFiles.GetNext(pos);
        if (pszName)
        {
            bResult = LoadKeyframeFile(pszName);
            if (!bResult)
                bReturn = false;
        }
    }

    return bReturn;
}
//---------------------------------------------------------------------------
bool AnimationManager::RetrieveSequences(NiStream& kStream)
{
    for (unsigned int ui = 0; ui < kStream.GetObjectCount(); ui++)
    {
        NiControllerSequencePtr spSequence = m_spManager->AddSequenceFromFile(
            kStream, ui);
        // store spSequence somewhere for use later
        if (spSequence != 0)
        {
            // Add it to the arrays
            AM_SequenceInfo* pkSeqInfo = new AM_SequenceInfo();
            assert(pkSeqInfo);

            unsigned int uiID = m_aSeqInfo.Add(pkSeqInfo);

            pkSeqInfo->SetIDAndSequence(uiID, spSequence);

            // Determine the total time...
            pkSeqInfo->m_fTotalTime = 
                spSequence->GetEndKeyTime() - 
                spSequence->GetBeginKeyTime();
            pkSeqInfo->m_eCycleType = spSequence->GetCycleType();

            m_mapSequenceIDs.SetAt(spSequence->GetName(), uiID);
        }
        else
        {
            // Add a blank entry so as not to screw up the IDs
            unsigned int uiID = m_aSeqInfo.Add(0);

            MadLabUtils::LogMessage("    Failed to find sequence %d!\n", 
                uiID);
        }
    }

    if (kStream.GetObjectCount() == 0)
    {
        // Add a blank entry so as not to screw up the IDs
        m_aSeqInfo.Add(0);

        MadLabUtils::LogMessage("    No sequences in keyframe!!!\n");
    }

    return true;
}
//---------------------------------------------------------------------------
