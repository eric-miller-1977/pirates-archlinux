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
#include "AnimMngr_RoomMain.h"

char* AnimMngr_RoomMain::ms_apszKeyframeFiles[ROOMMAIN_ANIM_COUNT] = {
        "MAIN\\MAIN.KF",
        ""
    };
//---------------------------------------------------------------------------
AnimMngr_RoomMain::AnimMngr_RoomMain() : AnimationManager()
{
}
//---------------------------------------------------------------------------
AnimMngr_RoomMain::~AnimMngr_RoomMain()
{
}
//---------------------------------------------------------------------------
AnimationManager* AnimMngr_RoomMain::Create(NiNode* pkRootNode)
{
    AnimMngr_RoomMain* pkMainRoomAM = new AnimMngr_RoomMain();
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
bool AnimMngr_RoomMain::Initialize(NiNode* pkRootNode)
{
    for (unsigned int ui = 0; ui < ROOMMAIN_ANIM_COUNT; ui++)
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
bool AnimMngr_RoomMain::RetrieveSequences(NiStream& kStream)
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
    }

    return true;
}
//---------------------------------------------------------------------------
