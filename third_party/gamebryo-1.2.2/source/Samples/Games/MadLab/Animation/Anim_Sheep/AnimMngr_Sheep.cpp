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
#include "MadLabUtils.h"
#include "AnimMngr_Sheep.h"
#include "Rooms_Clone/Room_Clone.h"

char* AnimMngr_Sheep::ms_apszKeyframeFiles[SHEEP_ANIM_COUNT] = {
        "SHEEP\\FALL01.KF",      //SHEEP_ANIM_DROP
        "SHEEP\\IDLE01.KF",      //SHEEP_ANIM_IDLE1
        "SHEEP\\IDLE02.KF",      //SHEEP_ANIM_IDLE2
        "SHEEP\\IDLE03.KF",      //SHEEP_ANIM_IDLE3
        "SHEEP\\WALK.KF",        //SHEEP_ANIM_WALK
        "SHEEP\\TURNLEFT.KF",    //SHEEP_ANIM_TURN_LEFT
        "SHEEP\\TURNRGT.KF",     //SHEEP_ANIM_TURN_RIGHT
    };

char* AnimMngr_Sheep::ms_apszSequenceNames[SHEEP_ANIM_COUNT] = {
        "fall01",               //SHEEP_ANIM_DROP
        "idle01",               //SHEEP_ANIM_IDLE1
        "idle02",               //SHEEP_ANIM_IDLE2
        "idle03",               //SHEEP_ANIM_IDLE3
        "walk",                 //SHEEP_ANIM_WALK
        "turnleft",             //SHEEP_ANIM_TURN_LEFT
        "turnright",            //SHEEP_ANIM_TURN_RIGHT
    };
//---------------------------------------------------------------------------
AnimMngr_Sheep::Sheep_SeqInfo::Sheep_SeqInfo() : AM_SequenceInfo()
{
    m_iIndex = -1;
    m_spKFMngr = 0;
}
//---------------------------------------------------------------------------
AnimMngr_Sheep::Sheep_SeqInfo::~Sheep_SeqInfo()
{
    m_spKFMngr = 0;
}
//---------------------------------------------------------------------------
void AnimMngr_Sheep::Sheep_SeqInfo::SetIndex(int iIndex)
{
    m_iIndex = iIndex;
}
//---------------------------------------------------------------------------
void AnimMngr_Sheep::Sheep_SeqInfo::SetKeyframeManager(
    NiControllerManager* pkKFMngr)
{
    m_spKFMngr = pkKFMngr;
}
//---------------------------------------------------------------------------
int AnimMngr_Sheep::Sheep_SeqInfo::GetIndex(void)
{
    return m_iIndex;
}
//---------------------------------------------------------------------------
NiControllerManager* AnimMngr_Sheep::Sheep_SeqInfo::GetKeyframeManager(void)
{
    return m_spKFMngr;
}
//---------------------------------------------------------------------------
AnimMngr_Sheep::AnimMngr_Sheep() : AnimationManager()
{
    int iCount = Room_Clone::GetMaxSheepCount();
    m_aSheepSeqInfo.SetSize(iCount);

    // Preallocate them here...
    int ii;
    for (ii = 0; ii < iCount; ii++)
    {
        Sheep_SeqInfo* pkSheepInfo = new Sheep_SeqInfo();
        assert(pkSheepInfo);

        pkSheepInfo->SetIndex(ii);
        pkSheepInfo->SetKeyframeManager(0);

        m_aSheepSeqInfo.SetAt(ii, pkSheepInfo);
    }

    m_pkActiveSheep = 0;
}
//---------------------------------------------------------------------------
AnimMngr_Sheep::~AnimMngr_Sheep()
{
    int iCount = Room_Clone::GetMaxSheepCount();

    // Release them here...
    int ii;
    for (ii = 0; ii < iCount; ii++)
    {
        Sheep_SeqInfo* pkSheepInfo;

        pkSheepInfo = m_aSheepSeqInfo.GetAt(ii);
        delete pkSheepInfo;
        m_aSheepSeqInfo.SetAt(ii, 0);
    }

    m_pkActiveSheep = 0;
}
//---------------------------------------------------------------------------
AnimationManager* AnimMngr_Sheep::Create(NiNode* pkRootNode)
{
    AnimMngr_Sheep* pkSheepAM = new AnimMngr_Sheep();
    if (pkSheepAM)
    {
        if (pkSheepAM->Initialize(pkRootNode) == false)
        {
            delete pkSheepAM;
            pkSheepAM = 0;
        }
    }

    return pkSheepAM;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::Initialize(NiNode* pkRootNode)
{
    for (unsigned int ui = 0; ui < SHEEP_ANIM_COUNT; ui++)
    {
        if (ms_apszKeyframeFiles[ui] &&
            (strcmp(ms_apszKeyframeFiles[ui], "")))
        {
            m_listKeyframeFiles.AddTail(ms_apszKeyframeFiles[ui]);
        }
    }

    if (!AnimationManager::Initialize(pkRootNode, true))
        return false;

    assert(m_spManager->GetCumulativeAnimations() == true);
//    m_spManager->SetCumulativeAnimations(false);

    return true;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::AddSheep(int iIndex, NiControllerManager* pkKFMngr,
    ClampCallback pfnClampCallback, void* pvContext, unsigned int uiContext)
{
    Sheep_SeqInfo* pkSheepInfo = m_aSheepSeqInfo.GetAt(iIndex);
    if (!pkSheepInfo)
        return false;

    pkKFMngr->SetAnimType(NiTimeController::APP_TIME);
    assert(pkKFMngr->GetCumulativeAnimations() == true);
//  pkKFMngr->SetFrequency(25.0f);
//    pkKFMngr->SetCumulativeAnimations(false);
    pkSheepInfo->SetKeyframeManager(pkKFMngr);
    pkSheepInfo->SetCallbackAndContext(pfnClampCallback, pvContext, 
        uiContext);
    pkSheepInfo->SetCycleType(NiTimeController::CLAMP);

    return true;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::RemoveSheep(int iIndex)
{
    Sheep_SeqInfo* pkSheepInfo = m_aSheepSeqInfo.GetAt(iIndex);
    if (!pkSheepInfo)
        return false;

    pkSheepInfo->SetIndex(-1);
    pkSheepInfo->SetKeyframeManager(0);

    return true;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::ActivateSheepSequence(int iIndex, int iSeqID, 
    float fTime, bool bSetOffset)
{
    Sheep_SeqInfo* pkSheepInfo = m_aSheepSeqInfo.GetAt(iIndex);
    if (!pkSheepInfo)
        return false;

    // Look up the sequence in the KF manager
    NiControllerManager* pkKFMngr = pkSheepInfo->GetKeyframeManager();
    assert(pkKFMngr);

    assert(iSeqID >= 0);
    assert(iSeqID < SHEEP_ANIM_COUNT);

    NiControllerSequence* pkSequence = pkKFMngr->GetSequenceByName(
        ms_apszSequenceNames[iSeqID]);
    if (!pkSequence)
        return false;

    pkSheepInfo->SetIDAndSequence(iIndex, pkSequence);
    pkSheepInfo->m_uiContext = iSeqID;
    pkSheepInfo->m_fTotalTime = pkSequence->GetEndKeyTime() - 
        pkSequence->GetBeginKeyTime();

    pkSheepInfo->SetStartTime(fTime);

    if (bSetOffset)
    {
        pkSequence->SetOffset(-fTime);
        pkKFMngr->ActivateSequence(pkSequence);
    }
    else
    {
        pkKFMngr->BlendFromPose(pkSequence, 0.0f, 0.25f);
    }

    InsertSheepIntoActiveList(pkSheepInfo);

    return true;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::DeactivateSheepSequence(int iIndex)
{
    Sheep_SeqInfo* pkSheepInfo = m_aSheepSeqInfo.GetAt(iIndex);
    if (!pkSheepInfo)
        return false;

    NiControllerManager* pkKFMngr = pkSheepInfo->GetKeyframeManager();
    assert(pkKFMngr);

    if (pkKFMngr->DeactivateSequence(pkSheepInfo->m_spSequence))
    {
        pkSheepInfo->SetIDAndSequence(iIndex, 0);
        RemoveSheepFromActiveList(pkSheepInfo);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool AnimMngr_Sheep::Update(float fTime)
{
    // Cycle through all the active sheep. If their time is expired,
    // deactivate them and remove them from the list...
    Sheep_SeqInfo* pkSheepInfo = m_pkActiveSheep;
    Sheep_SeqInfo* pkNextSheepInfo;

    while (pkSheepInfo)
    {
        pkNextSheepInfo = (Sheep_SeqInfo*)pkSheepInfo->m_pkNext;

        if (pkSheepInfo->m_eCycleType != NiTimeController::LOOP)
        {
            if ((pkSheepInfo->m_fStartTime + pkSheepInfo->m_fTotalTime) < 
                fTime)
            {
                DeactivateSheepSequence(pkSheepInfo->GetIndex());
                if (pkSheepInfo->m_eCycleType == NiTimeController::CLAMP)
                {
                    if (pkSheepInfo->m_pfnClampCallback)
                    {
                        pkSheepInfo->m_pfnClampCallback(fTime, 
                            pkSheepInfo->m_pvContext, 
                            pkSheepInfo->m_uiContext);
                    }
                }
            }
        }

        pkSheepInfo = pkNextSheepInfo;
    }

    return true;
}
//---------------------------------------------------------------------------
