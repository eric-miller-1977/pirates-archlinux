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
#include "AnimMngr_RoomClone.h"
#include "MadLabUtils.h"


#include <NiSystem.h>

char* AnimMngr_RoomClone::ms_apszKeyframeFiles[ROOMCLONE_ANIM_COUNT] = {
        "CLONE\\CLONE.KF",
        ""
    };
//---------------------------------------------------------------------------
AnimMngr_RoomClone::AnimMngr_RoomClone() : AnimationManager()
{
}
//---------------------------------------------------------------------------
AnimMngr_RoomClone::~AnimMngr_RoomClone()
{
}
//---------------------------------------------------------------------------
AnimationManager* AnimMngr_RoomClone::Create(NiNode* pkRootNode)
{
    AnimMngr_RoomClone* pkMainRoomAM = new AnimMngr_RoomClone();
    if (pkMainRoomAM)
    {
        if (pkMainRoomAM->Initialize(pkRootNode) == false)
        {
            delete pkMainRoomAM;
            pkMainRoomAM = 0;
        }
    }

    return pkMainRoomAM;
}
//---------------------------------------------------------------------------
bool AnimMngr_RoomClone::Initialize(NiNode* pkRootNode)
{
    for (unsigned int ui = 0; ui < ROOMCLONE_ANIM_COUNT; ui++)
    {
        if (ms_apszKeyframeFiles[ui] &&
            (strcmp(ms_apszKeyframeFiles[ui], "")))
        {
            m_listKeyframeFiles.AddTail(ms_apszKeyframeFiles[ui]);
        }
    }

    return AnimationManager::Initialize(pkRootNode);
}
//---------------------------------------------------------------------------
bool AnimMngr_RoomClone::RetrieveSequences(NiStream& kStream)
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
            pkSeqInfo->m_eCycleType = NiTimeController::CLAMP;
            spSequence->SetCycleType(NiTimeController::CLAMP);
            
            m_mapSequenceIDs.SetAt(spSequence->GetName(), uiID);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
