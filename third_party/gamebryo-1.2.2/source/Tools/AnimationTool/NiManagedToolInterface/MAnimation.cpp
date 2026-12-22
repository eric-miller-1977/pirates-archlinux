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

#include "stdafx.h"
#include "MAnimation.h"
#include "MSharedData.h"
#include "MSceneGraph.h"
using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MAnimation::MAnimation(MTimeManager* pkClock) : m_pkClock(pkClock),
    m_fTimeIncrement(0.0333f), m_mapIDToSequence(NULL),
    m_mapIDToSequenceGroup(NULL), m_eMode(PlaybackMode::Uninitialized),
    m_pkModeData(NULL), m_fLastTime(-NI_INFINITY), m_fStartTime(-NI_INFINITY),
    m_fTransitionStartTime(INVALID_TIME), m_strKFMFilename(NULL),
    m_fDefaultSeqGroupWeight(1.0f), m_uiDefaultSeqGroupPriority(0),
    m_fDefaultSeqGroupEaseIn(0.25f), m_fDefaultSeqGroupEaseOut(0.25f),
    m_pkCallbackObject(NULL)
{
    m_aSequences = new ArrayList(0);
    m_aSequenceGroups = new ArrayList(0);
    m_mapIDToSequence = new Hashtable();
    m_mapIDToSequenceGroup = new Hashtable();
    m_pkCallbackObject = new CallbackObject;
    m_aUnresolvedSequences = new ArrayList();

    __hook(&MTimeManager::OnRunUpTime, m_pkClock, OnRunUpTime);
    m_bNeedToSave = false;
    m_bCanSave = false;
}
//---------------------------------------------------------------------------
void MAnimation::Shutdown()
{
    m_bNeedToSave = false;
    m_bCanSave = false;
    ClearSequenceArray();
    ClearSequenceGroupArray();
}
//---------------------------------------------------------------------------
NiActorManager* MAnimation::CreateActorManager()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = NiActorManager::Create(
        pkData->GetKFMTool(),
        pkData->GetKFMTool()->GetBaseKFMPath(), true);
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_CREATE_ACTOR_MANAGER_FAILED);
        pkData->Unlock();
        return NULL;
    }
    pkData->SetActorManager(pkActorManager);
    pkData->SetScene(MSharedData::CHARACTER_INDEX,
        pkActorManager->GetNIFRoot());
    m_bNeedToSave = true;
    pkData->Unlock();

    OnActorManagerCreated();
    return pkActorManager;
}
//---------------------------------------------------------------------------
void MAnimation::Update(float fTime)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (pkActorManager)
    {
        switch (m_eMode)
        {
            case PlaybackMode::Transition:
            {
                MTransition* pkTransition = static_cast<MTransition*>(
                    m_pkModeData);
                if (pkActorManager->GetTargetAnimation() ==
                    pkTransition->SrcID && fTime > m_fTransitionStartTime)
                {
                    bool bSuccess = SetTargetAnimation(pkTransition->DesID);
                    MAssert(bSuccess);
                    pkActorManager->SetCallbackObject(m_pkCallbackObject);
                    pkActorManager->RegisterCallback(
                        NiActorManager::END_OF_SEQUENCE, pkTransition->DesID);
                }
                else
                {
                    float fEventTime;
                    if (m_pkCallbackObject->CallbackReceived(fEventTime))
                    {
                        bool bSuccess = SetPlaybackMode(
                            PlaybackMode::Transition, pkTransition);
                        MAssert(bSuccess);
                        pkData->Unlock();
                        return;
                    }
                }

                break;
            }
        }

        pkActorManager->Update(fTime);
    }
    NiAVObject* pkScene = pkData->GetScene(MSharedData::CHARACTER_INDEX);
    if (pkScene)
    {
        pkScene->Update(fTime);
    }

    switch (m_eMode)
    {
        case PlaybackMode::Sequence:
        {
            MSequence* pkSequence = static_cast<MSequence*>(m_pkModeData);
            float fScaledTime = pkSequence->LastScaledTime;
            if (m_fStartTime == -NI_INFINITY)
            {
                pkSequence->StoreAccum();
                m_fStartTime = fTime;
            }
            if (fTime == m_fStartTime + pkSequence->Length)
            {
                fScaledTime = pkSequence->EndKeyTime;
            }
            if (m_fLastTime == -NI_INFINITY)
            {
                m_fLastTime = fTime - m_fStartTime; 
            }

            if (fScaledTime < m_fLastTime)
            {
                // We have looped in the engine.

                if (pkSequence->Loop)
                {
                    if (m_fLastTime >= pkSequence->Length)
                    {   
                        // Because of existence of phase, we may not really 
                        // have gone a full cycle... we want to detect when our
                        // lasttime exceeds or equals the length and then reset.                   
                        pkSequence->StoreAccum();
                        m_fStartTime += pkSequence->Length;
                    }
                }
            }
            m_fLastTime = fTime - m_fStartTime; 

            break;
        }
        case PlaybackMode::Transition:
        {
            MAssert(pkActorManager != NULL);
            MSequence* pkSequence = GetSequence(pkActorManager
                ->GetTargetAnimation());
            MAssert(pkSequence != NULL);

            if (m_fLastTime == -NI_INFINITY)
            {
                m_fLastTime = fTime;
            }
            if (m_fStartTime == -NI_INFINITY)
            {
                m_fStartTime = fTime;
            }
            if (fTime < m_fLastTime)
            {
                // We have looped in Engine

                if (m_fLastTime >= pkSequence->Length)
                {
                    // Because of existence of phase, we may not really 
                    // have gone a full cycle... we want to detect when our
                    // lasttime exceeds or equals the length and then reset.

                    pkActorManager->GetControllerManager()
                        ->ClearCumulativeAnimations();
                    m_fStartTime = fTime;
                }
            }
            m_fLastTime = fTime;

            break;
        }
    }

    pkData->Unlock();
}
//---------------------------------------------------------------------------
void MAnimation::NewKFM()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    pkData->SetScene(MSharedData::CHARACTER_INDEX, NULL);
    pkData->SetActorManager(NULL);
    pkData->SetKFMTool(NULL);
    NiKFMTool* pkKFMTool = new NiKFMTool;
    pkData->SetKFMTool(pkKFMTool);
    ClearSequenceArray();
    ClearSequenceGroupArray();
    HandleUnresolvedSequences();
    BuildSequenceArray();
    BuildSequenceGroupArray();

    SetInitialTransitionTimes();

    m_strKFMFilename = NULL;
    m_bCanSave = false;
    m_bNeedToSave = true;
    pkData->Unlock();

    OnNewKFM();
}
//---------------------------------------------------------------------------
bool MAnimation::LoadKFM(String* strFilename)
{
    if (strFilename == String::Empty)
    {
        SetLastErrorCode(MANIMATION_ERR_FILENAME_EMPTY);
        return false;
    }

    const char* pcFilename = MStringToCharPointer(strFilename);
    NiKFMToolPtr spKFMTool = new NiKFMTool;
    NiKFMTool::KFM_RC eRC = spKFMTool->LoadFile(pcFilename);
    
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString( NiKFMTool::LookupReturnCode(eRC));
        MFreeCharPointer(pcFilename);
        return false;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();


    NiActorManager* pkActorManager = 
        NiActorManager::Create(spKFMTool, pcFilename, true);

    bool bChangedNIF = false;
    if (!pkActorManager)
    {
        // If the actor manager was not created, the NIF file could not be
        // loaded, either because it is missing or corrupt.
        //
        // Give the user a chance find the right NIF file
        ModelNIFFailedLoadArgs* pkArgs = new ModelNIFFailedLoadArgs;
        pkArgs->strNIFFilename = spKFMTool->GetFullModelPath();

        pkData->Unlock();
        OnModelNIFLoadFailed(pcFilename, pkArgs);
        pkData->Lock();

        if (!pkArgs->bCancel)
        {
            const char* pcModelPath = MStringToCharPointer(pkArgs->strNIFFilename);
            spKFMTool->SetModelPath(pcModelPath);
            MFreeCharPointer(pcModelPath);

            const char* pcModelRoot = MStringToCharPointer(pkArgs->strModelRootName);
            spKFMTool->SetModelRoot(pcModelRoot);
            MFreeCharPointer(pcModelRoot);

            pkActorManager = NiActorManager::Create(spKFMTool, pcFilename, true);
            bChangedNIF = true;
        }
    }

    MFreeCharPointer(pcFilename);
    
    if (!pkActorManager)
    {
        // If the actor manager was not created, the NIF file could not be
        // loaded, either because it is missing or corrupt.
        SetLastErrorCode(MANIMATION_ERR_FAILED_TO_LOAD_CHARACTER_NIF);
        SetLastErrorString(String::Concat("Unable to load character NIF file at ",
            spKFMTool->GetFullModelPath(), "."));
        pkData->Unlock();
        return false;
    }

    NiAVObject* pkNIFRoot = pkActorManager->GetNIFRoot();
    if (!pkNIFRoot)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_NIF_ROOT_EXIST);
        pkData->Unlock();
        return false;
    }

    m_bCanSave = true;
    m_bNeedToSave = bChangedNIF;

    pkData->SetKFMTool(spKFMTool);
    pkData->SetActorManager(pkActorManager);
    pkData->SetScene(MSharedData::CHARACTER_INDEX, pkNIFRoot);

    HandleUnresolvedSequences();
    
    BuildSequenceArray();
    BuildSequenceGroupArray();

    SetInitialTransitionTimes();
   
    pkData->Unlock();
    m_strKFMFilename = strFilename;

    MLogger::LogGeneral(String::Concat("Loading: ", m_strKFMFilename));
    OnKFMLoaded();
    SetPlaybackMode(None, NULL);
    return true;
}
//---------------------------------------------------------------------------
bool MAnimation::SaveKFM(String* strFilename)
{
    if (strFilename == String::Empty)
    {
         SetLastErrorCode(MANIMATION_ERR_FILENAME_EMPTY);
        return false;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastError(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return false;
    }
    const char* pcFilename = MStringToCharPointer(strFilename);
    NiKFMTool::KFM_RC eRC = pkKFMTool->SaveFile(pcFilename);
    MFreeCharPointer(pcFilename);
    pkData->Unlock();

    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        return false;
    }

    m_bNeedToSave = false;

    m_strKFMFilename = strFilename;

    MLogger::LogGeneral(String::Concat("Saving: ", m_strKFMFilename));
    OnKFMSaved();

    return true;
}
//---------------------------------------------------------------------------
bool MAnimation::LoadAndAddKF(String* strSequencePath)
{
    ArrayList* pkList = GetSequencesNamesFromFile(strSequencePath);
    if (pkList == NULL)
        return false;

    MLogger::LogGeneral(String::Concat("Loading KF: ", strSequencePath));

    for (int i = 0; i < pkList->Count; i++)
    {
        String* strSeq = dynamic_cast<String*>(pkList->get_Item(i));
        if (GetSequenceByName(strSeq) != NULL)
            continue;

        if (AddSequence(FindUnusedSequenceID(), strSeq,  strSequencePath, 
            i) == NULL)
        {
            return false;
        }
        m_bNeedToSave = true;
    }

    return true;
}
//---------------------------------------------------------------------------
void MAnimation::ReloadNIF()
{
    SetPlaybackMode(PlaybackMode::None, NULL);

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkAM = pkData->GetActorManager();
    NiAVObject* pkRoot = pkData->GetScene(MSharedData::CHARACTER_INDEX);
    if (pkAM)
    {
        if (pkAM->ReloadNIFFile())
        {
            pkData->SetScene(MSharedData::CHARACTER_INDEX,
                pkAM->GetNIFRoot());
            OnActorManagerCreated();
        }
    }

    pkData->Unlock();
}

//---------------------------------------------------------------------------
ArrayList* MAnimation::GetSequencesNamesFromFile(String* strSequencePath)
{
    if (strSequencePath == String::Empty)
    {
        SetLastErrorCode(MANIMATION_ERR_KF_FILENAME_EMPTY);
        return NULL;
    }
    
    const char* pcFilename = MStringToCharPointer(strSequencePath);
    ArrayList* pkList = NULL; 
    
    {
        NiStream kStream;
        if (NiVirtualBoolBugWrapper::NiStream_Load(kStream, pcFilename) == 0)
        {
            SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
            SetLastErrorString(kStream.GetLastErrorMessage());
            return NULL;
        }

        pkList = new ArrayList(kStream.GetObjectCount());
        for (unsigned int ui = 0; ui < kStream.GetObjectCount(); ui++)
        {
            NiControllerSequencePtr spSequence = NiControllerSequence
                ::CreateSequenceFromFile(kStream, ui);
            if (spSequence == NULL)
            {
                SetLastErrorCode(MANIMATION_ERR_SEQUENCE_CAN_NOT_BE_LOADED);
                SetLastErrorString(String::Concat("The sequence at ",
                    ui.ToString(), " could not be loaded."));
                return NULL;
            }
            pkList->Add(new String(spSequence->GetName()));
        }
    }
    return pkList;
}
//---------------------------------------------------------------------------
bool MAnimation::SetModelPathAndRoot(String* strModelPath,
    String* strModelRoot)
{
    if (strModelPath == NULL || strModelPath == String::Empty)
    {
        SetLastErrorCode(MANIMATION_ERR_MODEL_PATH_EMPTY);
        return false;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return false;
    }

    // If model root passed into this function is empty, grab the name of
    // the first object in the NIF file.
    if (strModelRoot == NULL || strModelRoot == String::Empty)
    {
        const char* pcNIFPath = MStringToCharPointer(strModelPath);
        NiStream kStream;
        int iSuccess = NiVirtualBoolBugWrapper::NiStream_Load(kStream,
            pcNIFPath);
        MFreeCharPointer(pcNIFPath);
        if (iSuccess == 0)
        {
            SetLastErrorCode(MANIMATION_ERR_FAILED_LOADING_NIF);
            pkData->Unlock();
            return false;
        }
        NiObjectNET* pkRoot = NiDynamicCast(NiObjectNET,
            kStream.GetObjectAt(0));
        if (!pkRoot)
        {
            SetLastErrorCode(MANIMATION_ERR_NIF_OBJECT_NOT_NIOBJECTNET);
            pkData->Unlock();
            return false;
        }
        if (!pkRoot->GetName())
        {
            SetLastErrorCode(MANIMATION_ERR_NIF_NIF_OBJECT_NO_NAME_FOR_FILE);
            pkData->Unlock();
            return false;
        }
        strModelRoot = pkRoot->GetName();
    }

    String* strOldModelPath = pkKFMTool->GetModelPath();
    const char* pcModelPath = MStringToCharPointer(strModelPath);
    pkKFMTool->SetModelPath(pcModelPath);
    MFreeCharPointer(pcModelPath);

    String* strOldModelRoot = pkKFMTool->GetModelRoot();
    const char* pcModelRoot = MStringToCharPointer(strModelRoot);
    pkKFMTool->SetModelRoot(pcModelRoot);
    MFreeCharPointer(pcModelRoot);

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        pkActorManager = CreateActorManager();
        if (!pkActorManager)
        {
            SetLastErrorCode(MANIMATION_ERR_CREATE_ACTOR_MANAGER_FAILED);

            pcModelPath = MStringToCharPointer(strOldModelPath);
            pkKFMTool->SetModelPath(pcModelPath);
            MFreeCharPointer(pcModelPath);

            pcModelRoot = MStringToCharPointer(strOldModelRoot);
            pkKFMTool->SetModelRoot(pcModelRoot);
            MFreeCharPointer(pcModelRoot);

            pkData->Unlock();
            return false;
        }
    }
    else
    {
        if (pkActorManager->ReloadNIFFile())
        {
            pkData->SetScene(MSharedData::CHARACTER_INDEX,
                pkActorManager->GetNIFRoot());
        }
        else
        {
            SetLastErrorCode(MANIMATION_ERR_FAILED_TO_RELOAD_NIF);

            pcModelPath = MStringToCharPointer(strOldModelPath);
            pkKFMTool->SetModelPath(pcModelPath);
            MFreeCharPointer(pcModelPath);

            pcModelRoot = MStringToCharPointer(strOldModelRoot);
            pkKFMTool->SetModelRoot(pcModelRoot);
            MFreeCharPointer(pcModelRoot);

            pkData->Unlock();
            return false;
        }
    }

    m_bCanSave = true;
    m_bNeedToSave = true;
    pkData->Unlock();

    MLogger::LogGeneral(String::Concat("Model Path: ", strModelPath));
    MLogger::LogGeneral(String::Concat("Model Root: ", strModelRoot));

    OnModelPathAndRootChanged(strModelPath, strModelRoot);
    return true;
}
//---------------------------------------------------------------------------
ArrayList* MAnimation::GetModelRootConflicts()
{
    ArrayList* pkConflictingNodeNames = new ArrayList(0);

    String* strModelPath = this->ModelPath;
    String* strModelRoot = this->ModelRoot;
    if (strModelPath == String::Empty || strModelPath == NULL)
    {
        SetLastErrorCode(MANIMATION_ERR_MODEL_PATH_EMPTY);
        return pkConflictingNodeNames;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    const char* pcModelRoot = MStringToCharPointer(strModelRoot);
    NiAVObject* pkRoot = pkActorManager->GetNIFRoot();
    NiAVObject* pkNewRoot = pkRoot->GetObjectByName(pcModelRoot);

    if (pkNewRoot == NULL)
    {
        SetLastErrorCode(MANIMATION_ERR_MODEL_ROOT_NIF_MISMATCH);
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    if (Sequences == NULL || Sequences->Count == 0)
    {
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    for (int i = 0; i < Sequences->Count; i++)
    {
        NiControllerSequence* pkSequence = (static_cast<MSequence*>(
            Sequences->Item[i]))->GetControllerSequence();
        
        for (unsigned int j = 0; j < pkSequence->GetArraySize(); j++)
        {
            NiInterpolator* pkInterp = pkSequence->GetInterpolatorAt(j);
            if (!pkInterp)
                continue;
            NiControllerSequence::IDTag* pkTag = pkSequence->GetIDTag(j);
            if (pkTag == NULL || pkTag->GetAVObjectName() == NULL)
                continue;

            NiAVObject* pkObj = pkNewRoot->GetObjectByName(
                pkTag->GetAVObjectName());
            if (pkObj == NULL)
            {
                String* strName = new String(pkTag->GetAVObjectName());
                if (!pkConflictingNodeNames->Contains(strName))
                    pkConflictingNodeNames->Add(strName);  
            }
        }
    }

    MFreeCharPointer(pcModelRoot);
    pkData->Unlock();

    return pkConflictingNodeNames;
} 
//---------------------------------------------------------------------------
ArrayList* MAnimation::GetModelRootConflictsForSequence(MSequence* pkMSequence)
{
    ArrayList* pkConflictingNodeNames = new ArrayList(0);

    String* strModelPath = this->ModelPath;
    String* strModelRoot = this->ModelRoot;
    if (strModelPath == String::Empty || strModelPath == NULL)
    {
        SetLastErrorCode(MANIMATION_ERR_MODEL_PATH_EMPTY);
        return pkConflictingNodeNames;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    const char* pcModelRoot = MStringToCharPointer(strModelRoot);
    NiAVObject* pkRoot = pkActorManager->GetNIFRoot();
    NiAVObject* pkNewRoot = pkRoot->GetObjectByName(pcModelRoot);

    if (pkNewRoot == NULL)
    {
        SetLastErrorCode(MANIMATION_ERR_MODEL_ROOT_NIF_MISMATCH);
        pkData->Unlock();
        return pkConflictingNodeNames;
    }

    NiControllerSequence* pkSequence = pkMSequence->GetControllerSequence();
    
    for (unsigned int j = 0; j < pkSequence->GetArraySize(); j++)
    {
        NiInterpolator* pkInterp = pkSequence->GetInterpolatorAt(j);
        if (!pkInterp)
            continue;
        NiControllerSequence::IDTag* pkTag = pkSequence->GetIDTag(j);
        if (pkTag == NULL || pkTag->GetAVObjectName() == NULL)
            continue;

        NiAVObject* pkObj = pkNewRoot->GetObjectByName(
            pkTag->GetAVObjectName());
        if (pkObj == NULL)
        {
            String* strName = new String(pkTag->GetAVObjectName());
            if (!pkConflictingNodeNames->Contains(strName))
                pkConflictingNodeNames->Add(strName);  
        }
    }

    MFreeCharPointer(pcModelRoot);
    pkData->Unlock();

    return pkConflictingNodeNames;
}
//---------------------------------------------------------------------------
MSequence* MAnimation::AddSequence(unsigned int uiSequenceID, String* strName,
    String* strFilename, int iAnimIndex)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }

    const char* pcName = MStringToCharPointer(strName);
    const char* pcFilename = MStringToCharPointer(strFilename);
    NiKFMTool::KFM_RC eRC = pkKFMTool->AddSequence(uiSequenceID, pcName,
        pcFilename, iAnimIndex);
    MFreeCharPointer(pcName);
    MFreeCharPointer(pcFilename);
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        pkData->Unlock();
        return NULL;
    }

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (pkActorManager && !pkActorManager->LoadSequence(uiSequenceID))
    {
        eRC = pkKFMTool->RemoveSequence(uiSequenceID);
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        assert(eRC == NiKFMTool::KFM_SUCCESS);
        pkData->Unlock();
        return NULL;
    }
    else if (pkActorManager == NULL)
    {
        pkActorManager = CreateActorManager();
        if (!pkActorManager)
        {
            SetLastErrorCode(MANIMATION_ERR_CREATE_ACTOR_MANAGER_FAILED);
            pkData->Unlock();
            return NULL;
        }
    }
    
    m_bNeedToSave = true;
    pkData->Unlock();

    AddToSequenceArray(new MSequence(this, pkKFMTool->GetSequence(uiSequenceID),
        pkActorManager->GetSequence(uiSequenceID)), true);

    MSequence* pkSequence = GetSequence(uiSequenceID);
    assert(pkSequence);

    MLogger::LogGeneral(String::Concat("Adding Sequence: ", pkSequence->Name));

    OnSequenceAdded(pkSequence);
    AddDefaultTransitionsForSequence(pkSequence);

    return pkSequence;
}
//---------------------------------------------------------------------------
void MAnimation::AddDefaultTransitionsForSequence(MSequence* pkSequence)
{
    unsigned int uiSrcID = pkSequence->SequenceID;
    for (int i = 0; i < this->Sequences->Count; i++)
    {
        MSequence* pkDesSequence = static_cast<MSequence*>(
            this->Sequences->Item[i]);
        unsigned int uiDesID = pkDesSequence->SequenceID;
        if (uiDesID != uiSrcID)
        {
            if (pkSequence->CanSyncTo(pkDesSequence))
            {
                if (pkSequence->GetTransition(uiDesID) == NULL)
                {
                    AddTransition(uiSrcID, uiDesID,
                        MTransition::TransitionType::Trans_DefaultSync,
                        this->DefaultSyncTransDuration);
                }
                if (pkDesSequence->GetTransition(uiSrcID) == NULL)
                {
                    AddTransition(uiDesID, uiSrcID,
                        MTransition::TransitionType::Trans_DefaultSync,
                        this->DefaultSyncTransDuration);
                }
            }
            else
            {
                if (pkSequence->GetTransition(uiDesID) == NULL)
                {
                    AddTransition(uiSrcID, uiDesID,
                        MTransition::TransitionType::Trans_DefaultNonSync,
                        this->DefaultNonSyncTransDuration);
                }
                if (pkDesSequence->GetTransition(uiSrcID) == NULL)
                {
                    AddTransition(uiDesID, uiSrcID,
                        MTransition::TransitionType::Trans_DefaultNonSync,
                        this->DefaultNonSyncTransDuration);
                }
            }

            SetInitialTransitionTimeRowCol(pkSequence);
        }
    }

    MLogger::LogGeneral(String::Concat("Adding default transitions"
        " for sequence ", pkSequence->Name));

}
//---------------------------------------------------------------------------
void MAnimation::RemoveSequence(unsigned int uiSequenceID)
{
    MSequence* pkSequence = GetSequence(uiSequenceID);
    if (!pkSequence)
    {
        SetLastErrorCode(MANIMATION_ERR_SEQUENCE_DOES_NOT_EXIST);
        return;
    }

    RemoveTransitionsContainingSequence(uiSequenceID);

    for (int i = 0; i < m_aSequenceGroups->Count; i++)
    {
        MSequenceGroup* pkTemp = dynamic_cast<MSequenceGroup*>(
            m_aSequenceGroups->get_Item(i));
        pkTemp->RemoveSequence(uiSequenceID);
    }

    SetPlaybackMode(PlaybackMode::None, NULL);

    RemoveFromSequenceArray(pkSequence);
    pkSequence->DeleteContents();

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    assert(pkKFMTool);
    NiKFMTool::KFM_RC eRC = pkKFMTool->RemoveSequence(uiSequenceID);
    assert(eRC == NiKFMTool::KFM_SUCCESS);

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (pkActorManager)
    {
        pkActorManager->UnloadSequence(uiSequenceID);
    }

    m_bNeedToSave = true;
    pkData->Unlock();

    OnSequenceRemoved(uiSequenceID);

    if (Sequences == NULL || Sequences->Count == 0)
        ReloadNIF();
}
//---------------------------------------------------------------------------
void MAnimation::RemoveTransitionsContainingSequence(
    unsigned int uiSequenceID)
{
    if (m_aSequences == NULL)
    {
        return;
    }

    ArrayList* aToRemove = new ArrayList();
    for (int i = 0; i < m_aSequences->Count; i++)
    {
        MSequence* pkSequence = dynamic_cast<MSequence*>(
            m_aSequences->Item[i]);
        if (pkSequence->Transitions == NULL)
        {
            continue;
        }
        for (int j = 0; j < pkSequence->Transitions->Count; j++)
        {
            MTransition* pkTransition = pkSequence->Transitions[j];
            assert(pkTransition != NULL);
            if (pkTransition->SrcID == uiSequenceID ||
                pkTransition->DesID == uiSequenceID)
            {
                aToRemove->Add(pkTransition);
            }
            else if (pkTransition->Type ==
                MTransition::TransitionType::Trans_Chain)
            {
                if (pkTransition->ChainInfo == NULL)
                {
                    continue;
                }
                for (int k = 0; k < pkTransition->ChainInfo->Count; k++)
                {
                    MTransition::MChainInfo* pkChainInfo =
                        pkTransition->ChainInfo[k];
                    if (pkChainInfo->SequenceID == uiSequenceID)
                    {
                        aToRemove->Add(pkTransition);
                        break;
                    }
                }
            }
        }
    }

    for (int i = 0; i < aToRemove->Count; i++)
    {
        MTransition* pkTransToRemove = dynamic_cast<MTransition*>(
            aToRemove->Item[i]);
        RemoveTransition(pkTransToRemove->SrcID, pkTransToRemove->DesID);
    }
}
//---------------------------------------------------------------------------
void MAnimation::RemoveChainsContainingTransitions(
    unsigned int uiSrcID, unsigned int uiDesID)
{
    if (m_aSequences == NULL)
    {
        return;
    }

    ArrayList* aToRemove = new ArrayList();
    for (int i = 0; i < m_aSequences->Count; i++)
    {
        MSequence* pkSequence = dynamic_cast<MSequence*>(
            m_aSequences->Item[i]);
        if (pkSequence->Transitions == NULL)
        {
            continue;
        }
        for (int j = 0; j < pkSequence->Transitions->Count; j++)
        {
            MTransition* pkTransition = pkSequence->Transitions[j];
            assert(pkTransition != NULL);

            if (pkTransition->Type != 
                MTransition::TransitionType::Trans_Chain)
                continue;

            unsigned int uiChainCnt = pkTransition->ChainInfo->Count;

            if (uiChainCnt == 0)
                continue;

            // Now cycle through the chain to see if we can find 
            // the transition.

            // check first...
            if (pkTransition->SrcID == uiSrcID)
            {
                if (pkTransition->ChainInfo[0]->SequenceID == uiDesID)
                {
                    aToRemove->Add(pkTransition);
                    continue;
                }
            }

            // check last...
            if (pkTransition->ChainInfo[uiChainCnt-1]->SequenceID == uiSrcID)
            {
                if (pkTransition->DesID == uiDesID)
                {
                    aToRemove->Add(pkTransition);
                    continue;
                }
            }

            // check inbetween...
            for (unsigned int k = 1; k < uiChainCnt-1; k++)
            {
                MTransition::MChainInfo* pkChainInfo =
                    pkTransition->ChainInfo[k];

                // If we find the same pair, report this chain
                if (pkChainInfo->SequenceID == uiSrcID)
                {                        
                    if (pkTransition->ChainInfo[k+1]->SequenceID == uiDesID)
                    {
                        aToRemove->Add(pkTransition);
                        break;
                    }
                }
            }
        }
    }

    for (int l = 0; l < aToRemove->Count; l++)
    {
        MTransition* pkTransToRemove = dynamic_cast<MTransition*>(
            aToRemove->Item[l]);
        RemoveTransition(pkTransToRemove->SrcID, pkTransToRemove->DesID);
    }
}
//---------------------------------------------------------------------------
NiKFMTool::Transition* MAnimation::ChangeTransitionType(unsigned int uiSrcID,
    unsigned int uiDesID, NiKFMTool::Transition* pkTransition,
    NiKFMTool::TransitionType eNewType)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }

    NiKFMTool::KFM_RC eRC = pkKFMTool->UpdateTransition(uiSrcID, uiDesID,
        eNewType, pkTransition->GetDuration());
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        pkData->Unlock();
        return NULL;
    }

    pkTransition = pkKFMTool->GetTransition(uiSrcID, uiDesID);
    if (!pkTransition)
    {
        SetLastErrorCode(MANIMATION_ERR_TRANSITION_DOES_NOT_EXIST);
        pkData->Unlock();
        return NULL;
    }

    pkData->Unlock();

    return pkTransition;
}
//---------------------------------------------------------------------------
MTransition* MAnimation::AddTransition(unsigned int uiSrcID,
    unsigned int uiDesID, MTransition::TransitionType eType, float fDuration)
{
    MSequence* pkSrcSequence = GetSequence(uiSrcID);
    MSequence* pkDesSequence = GetSequence(uiDesID);
    if (!pkSrcSequence || !pkDesSequence)
    {
        SetLastErrorCode(MANIMATION_ERR_SRC_OR_DEST_DOES_NOT_EXIST);
        return NULL;
    }

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }

    NiKFMTool::KFM_RC eRC = pkKFMTool->AddTransition(uiSrcID, uiDesID,
        MTransition::TranslateTransitionType(eType), fDuration);
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        pkData->Unlock();
        return NULL;
    }

    m_bNeedToSave = true;
    pkData->Unlock();

    pkSrcSequence->RebuildTransitionsArray();
    MTransition* pkTransition = pkSrcSequence->GetTransition(uiDesID);
    assert(pkTransition != NULL);

    if (eType == MTransition::Trans_DelayedBlend)
    {
        pkTransition->StoredType = eType;
    }

    OnTransitionAdded(pkTransition);
    return pkTransition;
}
//---------------------------------------------------------------------------
void MAnimation::RemoveTransition(unsigned int uiSrcID, unsigned int uiDesID)
{
    MSequence* pkSrcSequence = GetSequence(uiSrcID);
    if (!pkSrcSequence)
    {
        SetLastErrorCode(MANIMATION_ERR_SRC_SEQUENCE_DOES_NOT_EXIST);
        return;
    }

    MTransition* pkTransition = pkSrcSequence->GetTransition(uiDesID);
    if (!pkTransition)
    {
        SetLastErrorCode(MANIMATION_ERR_TRANSITION_DOES_NOT_EXIST);
        return;
    }
   
    if (pkTransition->Type != MTransition::TransitionType::Trans_Chain)
    {
        RemoveChainsContainingTransitions(
            pkTransition->SrcID, pkTransition->DesID);
    }

    m_bNeedToSave = true;
    OnTransitionRemoved(pkTransition);

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    assert(pkKFMTool);
    NiKFMTool::KFM_RC eRC = pkKFMTool->RemoveTransition(uiSrcID, uiDesID);
    assert(eRC == NiKFMTool::KFM_SUCCESS);
    
    pkData->Unlock();

    pkSrcSequence->RebuildTransitionsArray();
}
//---------------------------------------------------------------------------
MSequenceGroup* MAnimation::AddSequenceGroup(unsigned int uiGroupID,
    String* strName)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }

    const char* pcName = MStringToCharPointer(strName);
    NiKFMTool::KFM_RC eRC = pkKFMTool->AddSequenceGroup(uiGroupID, pcName);
    MFreeCharPointer(pcName);
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        pkData->Unlock();
        return NULL;
    }

    m_bNeedToSave = true;
    pkData->Unlock();

    AddToSequenceGroupArray(new MSequenceGroup(this,
        pkKFMTool->GetSequenceGroup(uiGroupID)), true);
    MSequenceGroup* pkGroup = GetSequenceGroup(uiGroupID);
    assert(pkGroup);

    OnSequenceGroupAdded(pkGroup);
    MLogger::LogGeneral(String::Concat("Adding Sequence Group: ", 
        pkGroup->Name));
    return pkGroup;
}
//---------------------------------------------------------------------------
void MAnimation::RemoveSequenceGroup(unsigned int uiGroupID)
{
    MSequenceGroup* pkGroup = GetSequenceGroup(uiGroupID);
    if (!pkGroup)
    {
        return;
    }

    MLogger::LogGeneral(String::Concat("Removing Sequence Group: ", 
        pkGroup->Name));
    SetPlaybackMode(PlaybackMode::None, NULL);

    RemoveFromSequenceGroupArray(pkGroup);
    OnSequenceGroupRemoved(pkGroup);

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    assert(pkKFMTool);
    NiKFMTool::KFM_RC eRC = pkKFMTool->RemoveSequenceGroup(uiGroupID);
    assert(eRC == NiKFMTool::KFM_SUCCESS);

    m_bNeedToSave = true;
    pkGroup->DeleteContents();
    pkData->Unlock();
}
//---------------------------------------------------------------------------
MSequence* MAnimation::GetSequence(unsigned int uiSequenceID)
{
    if (m_mapIDToSequence == NULL)
    {
        return NULL;
    }

    return dynamic_cast<MSequence*>(m_mapIDToSequence->Item
        [__box(uiSequenceID)]);
}
//---------------------------------------------------------------------------
MSequence* MAnimation::GetSequenceByName(String* strName)
{
    if ( m_aSequences != NULL)
    {
        for (int i = 0; i < m_aSequences->Count; i++)
        {
            MSequence* pkSequence = dynamic_cast<MSequence*>(
                m_aSequences->get_Item(i));
            if (pkSequence && pkSequence->Name->CompareTo(strName) == 0)
                return pkSequence;
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
MSequenceGroup* MAnimation::GetSequenceGroup(unsigned int uiGroupID)
{
    if (m_mapIDToSequenceGroup == NULL)
    {
        return NULL;
    }

    return dynamic_cast<MSequenceGroup*>(m_mapIDToSequenceGroup->Item
        [__box(uiGroupID)]);
}
//---------------------------------------------------------------------------
bool MAnimation::SetPlaybackMode(PlaybackMode eMode, Object* pkModeData)
{
    float fMinTime = 0;

    PlaybackMode eOldMode = m_eMode;
    Object* pkOldModeData = m_pkModeData;

    switch (eMode)
    {
        case PlaybackMode::None:
            if (pkModeData != NULL)
            {
                return false;
            }
            ResetAnimations();
            break;
        case PlaybackMode::Sequence:
        {
            MSequence* pkSequence = dynamic_cast<MSequence*>(pkModeData);
            if (pkSequence == NULL)
            {
                return false;
            }
            ResetAnimations();
            bool bSuccess = ActivateSequence(pkSequence->SequenceID);
            if (!bSuccess)
            {
                return false;
            }
            fMinTime = pkSequence->BeginKeyTime;
            break;
        }
        case PlaybackMode::SequenceGroup:
            if (dynamic_cast<MSequenceGroup*>(pkModeData) == NULL)
            {
                return false;
            }
            ResetAnimations();
            break;
        case PlaybackMode::Transition:
        {
            MTransition* pkTransition = dynamic_cast<MTransition*>(
                pkModeData);
            if (pkTransition == NULL)
            {
                return false;
            }
            ResetAnimations(true);
            bool bSuccess = SetTargetAnimation(pkTransition->SrcID);
            if (!bSuccess)
            {
                return false;
            }
            MSequence* pkSrcSequence = GetSequence(pkTransition->SrcID);
            MSequence* pkDesSequence = GetSequence(pkTransition->DesID);
            MAssert(pkSrcSequence != NULL && pkDesSequence != NULL,
                "Transition sequence not found.");

            if (eMode != eOldMode || pkModeData != pkOldModeData)
            {
                // We assume that the worst case for a frame is
                // at IncrementTime - we subtract off this amount
                // to ensure that the transition will get triggered.
                //m_fTransitionStartTime =
                //    (pkSrcSequence->EndKeyTime / pkSrcSequence->Frequency) -
                //    IncrementTime;
            }

            fMinTime = pkSrcSequence->BeginKeyTime;
            break;
        }
        case PlaybackMode::Interactive:
            if (pkModeData != NULL)
            {
                return false;
            }
            ResetAnimations();
            break;
    }

    m_eMode = eMode;
    m_pkModeData = pkModeData;
    m_fLastTime = -NI_INFINITY;
    m_fStartTime = -NI_INFINITY;
    m_pkClock->ResetTime(fMinTime);
    Update(fMinTime);

    if (m_eMode != eOldMode || m_pkModeData != pkOldModeData)
    {
        if (m_eMode != PlaybackMode::Transition)
            m_fTransitionStartTime = INVALID_TIME;

        OnPlaybackModeChanged(m_eMode);
    }

    return true;
}
//---------------------------------------------------------------------------
bool MAnimation::ActivateSequence(unsigned int uiSequenceID)
{
    return ActivateSequence(uiSequenceID, 0, 1.0f, 0.0f);
}
//---------------------------------------------------------------------------
bool MAnimation::ActivateSequence(unsigned int uiSequenceID, int iPriority,
    float fWeight, float fEaseInTime)
{
    return ActivateSequence(uiSequenceID, iPriority, fWeight, fEaseInTime,
        NiKFMTool::SYNC_SEQUENCE_ID_NONE);
}
//---------------------------------------------------------------------------
bool MAnimation::ActivateSequence(unsigned int uiSequenceID, int iPriority,
    float fWeight, float fEaseInTime, unsigned int uiSyncToSequenceID)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return false;
    }
    bool bSuccess = pkActorManager->ActivateSequence(uiSequenceID, iPriority,
        true, fWeight, fEaseInTime, uiSyncToSequenceID);
    pkData->Unlock();

    OnSequenceActivated(dynamic_cast<MSequence*>(m_mapIDToSequence->Item
        [__box(uiSequenceID)]));

    return bSuccess;
}
//---------------------------------------------------------------------------
bool MAnimation::DeactivateSequence(unsigned int uiSequenceID)
{
    return DeactivateSequence(uiSequenceID, 0.0f);
}
//---------------------------------------------------------------------------
bool MAnimation::DeactivateSequence(unsigned int uiSequenceID,
    float fEaseOutTime)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return false;
    }
    bool bSuccess = pkActorManager->DeactivateSequence(uiSequenceID,
        fEaseOutTime);
    pkData->Unlock();

    OnSequenceDeactivated(dynamic_cast<MSequence*>(m_mapIDToSequence->Item
        [__box(uiSequenceID)]));

    return bSuccess;
}
//---------------------------------------------------------------------------
bool MAnimation::SetTargetAnimation(unsigned int uiSequenceID)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return false;
    }
    bool bSuccess = pkActorManager->SetTargetAnimation(uiSequenceID);
    pkData->Unlock();

    OnTargetAnimationSet(dynamic_cast<MSequence*>(m_mapIDToSequence->Item
        [__box(uiSequenceID)]));

    return bSuccess;
}
//---------------------------------------------------------------------------
void MAnimation::RunUpTime(float fTime)
{
    m_pkClock->RunUpTime(fTime);
}
//---------------------------------------------------------------------------
void MAnimation::ResetAnimations()
{
    ResetAnimations(false);
}
//---------------------------------------------------------------------------
void MAnimation::ResetAnimations(bool bResetAccum)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return;
    }
    pkActorManager->Reset();
    pkActorManager->ClearAllRegisteredCallbacks();
    pkActorManager->SetCallbackObject(NULL);
    if (bResetAccum)
    {
        pkActorManager->GetControllerManager()->ClearCumulativeAnimations();
    }
    pkData->Unlock();

    OnResetAnimations();
}
//---------------------------------------------------------------------------
bool MAnimation::ChangeSequenceID(unsigned int uiOldID, unsigned int uiNewID)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return false;
    }
    NiKFMTool::KFM_RC eRC = pkActorManager->ChangeSequenceID(uiOldID,
        uiNewID);

    // We must now cycle through the MTransitions and update them
    ArrayList* pkSeqList = get_Sequences();
    if (pkSeqList != NULL)
    {
        for (int i = 0; i < pkSeqList->Count; i++)
        {
            MSequence* pkSeq = dynamic_cast<MSequence*>(
                pkSeqList->get_Item(i));
            if (pkSeq == NULL)
            {
                continue;
            }

            // Now get the MTransition list
            MTransition* pkTranList[] = pkSeq->get_Transitions();

            for (int t=0; t<pkTranList->Count; t++)
            {
                MTransition* pkTran = dynamic_cast<MTransition*>(
                    pkTranList->get_Item(t));

                if (pkTran == NULL)
                {
                    continue;
                }

                pkTran->ChangeSequenceID(uiOldID, uiNewID);
            }
        }
    }


    pkData->Unlock();
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString( NiKFMTool::LookupReturnCode(eRC));
        return false;
    }

    m_bNeedToSave = true;
    MSequence* pkMSequence = dynamic_cast<MSequence*>(m_mapIDToSequence->Item
        [__box(uiOldID)]);
    m_mapIDToSequence->Remove(__box(uiOldID));
    m_mapIDToSequence->Add(__box(uiNewID), pkMSequence);
    MLogger::LogGeneral(String::Concat("Changing Sequence ID: ", 
        pkMSequence->Name));

    return true;
}
//---------------------------------------------------------------------------
bool MAnimation::ChangeGroupID(unsigned int uiOldID, unsigned int uiNewID)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return false;
    }
    NiKFMTool::KFM_RC eRC = pkKFMTool->UpdateGroupID(uiOldID, uiNewID);
    pkData->Unlock();
    if (eRC != NiKFMTool::KFM_SUCCESS)
    {
        SetLastErrorCode(MANIMATION_ERR_KFMTOOL_ERROR);
        SetLastErrorString(pkKFMTool->LookupReturnCode(eRC));
        return false;
    }

    m_bNeedToSave = true;
    MSequenceGroup* pkMGroup = dynamic_cast<MSequenceGroup*>(
        m_mapIDToSequenceGroup->Item[__box(uiOldID)]);
    m_mapIDToSequenceGroup->Remove(__box(uiOldID));
    m_mapIDToSequenceGroup->Add(__box(uiNewID), pkMGroup);
    MLogger::LogGeneral(String::Concat("Changing Group ID: ", 
        pkMGroup->Name));

    return true;
}
//---------------------------------------------------------------------------
unsigned int MAnimation::FindUnusedGroupID()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return 0;
    }
    unsigned int uiGroupID = pkKFMTool->FindUnusedGroupID();
    pkData->Unlock();
    return uiGroupID;
}
//---------------------------------------------------------------------------
unsigned int MAnimation::FindUnusedSequenceID()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return 0;
    }
    unsigned int uiID = pkKFMTool->FindUnusedSequenceID();
    pkData->Unlock();
    return uiID;
}
//---------------------------------------------------------------------------
String* MAnimation::FindUnusedSequenceName(String* strBaseName)
{
    Object* pkClone = strBaseName->Clone();
    String* strNewName = dynamic_cast<String*>(pkClone);
    int iPostScript = 1;
    if (m_aSequences != NULL && strBaseName != NULL)
    {
        bool bFoundUnique = false;
        while (!bFoundUnique)
        {
            bool bFoundMatch = false;
            int iCount = m_aSequences->Count;
            for (int i = 0; i < iCount; i++)
            {
                if (dynamic_cast<MSequence*>(m_aSequences->get_Item(i)) != NULL)
                {
                    if (String::Compare(dynamic_cast<MSequence*>(m_aSequences->
                        get_Item(i))->Name, strNewName) == 0)
                    {
                        strNewName = String::Concat(strBaseName, " ", 
                            iPostScript.ToString());
                        bFoundMatch = true;
                        iPostScript++;
                        break;
                    }
                }
            }

            if (!bFoundMatch)
                bFoundUnique = true;
        }
    }

    return strNewName;
}
//---------------------------------------------------------------------------
String* MAnimation::FindUnusedSequenceGroupName(String* strBaseName)
{
    Object* pkClone = strBaseName->Clone();
    String* strNewName = dynamic_cast<String*>(pkClone);
    int iPostScript = 1;
    if (m_aSequenceGroups != NULL && strBaseName != NULL)
    {
        bool bFoundUnique = false;
        while (!bFoundUnique)
        {
            bool bFoundMatch = false;
            int iCount = m_aSequenceGroups->Count;
            for (int i = 0; i < iCount; i++)
            {
                if (dynamic_cast<MSequenceGroup*>(m_aSequenceGroups->get_Item(i)) != NULL)
                {
                    if (String::Compare(dynamic_cast<MSequenceGroup*>(
                        m_aSequenceGroups->get_Item(i))->Name, strNewName) == 0)
                    {
                        strNewName = String::Concat(strBaseName, " ", 
                            iPostScript.ToString());
                        iPostScript++;
                        bFoundMatch = true;
                        break;
                    }
                }
            }

            if (!bFoundMatch)
                bFoundUnique = true;
        }
    }

    return strNewName;
}
//---------------------------------------------------------------------------
void MAnimation::AddToSequenceArray(MSequence* pkSequence, 
    bool bTrimToSize)
{
    m_aSequences->Add(pkSequence);
    if (bTrimToSize)
        m_aSequences->TrimToSize();
    m_mapIDToSequence->Add(__box(pkSequence->SequenceID), pkSequence);
}
//---------------------------------------------------------------------------
void MAnimation::AddToSequenceGroupArray(MSequenceGroup* pkSequenceGroup,
    bool bTrimToSize)
{
    m_aSequenceGroups->Add(pkSequenceGroup);
    if (bTrimToSize)
        m_aSequenceGroups->TrimToSize();
    m_mapIDToSequenceGroup->Add(__box(pkSequenceGroup->GroupID), 
        pkSequenceGroup);
}
//---------------------------------------------------------------------------
void MAnimation::RemoveFromSequenceArray(MSequence* pkSequence)
{
    m_aSequences->Remove(pkSequence);
    m_aSequences->TrimToSize();
    m_mapIDToSequence->Remove(__box(pkSequence->SequenceID));
    
}
//---------------------------------------------------------------------------
void MAnimation::RemoveFromSequenceGroupArray(MSequenceGroup* pkSequenceGroup)
{
    m_aSequenceGroups->Remove(pkSequenceGroup);
    m_aSequenceGroups->TrimToSize();
    m_mapIDToSequenceGroup->Remove(__box(pkSequenceGroup->GroupID));
}
//---------------------------------------------------------------------------
void MAnimation::BuildSequenceArray()
{
    ClearSequenceArray();
    m_mapIDToSequence->Clear();

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return;
    }

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        SetLastErrorCode(MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST);
        pkData->Unlock();
        return;
    }

    unsigned int* puiSequenceIDs;
    unsigned int uiNumIDs;
    pkKFMTool->GetSequenceIDs(puiSequenceIDs, uiNumIDs);

    m_aSequences = new ArrayList(uiNumIDs);
    for (unsigned int ui = 0; ui < uiNumIDs; ui++)
    {
        unsigned int uiSequenceID = puiSequenceIDs[ui];
        NiKFMTool::Sequence* pkSequence = pkKFMTool->GetSequence(
            uiSequenceID);
        assert(pkSequence);
        NiControllerSequence* pkControllerSequence = pkActorManager
            ->GetSequence(uiSequenceID);
        assert(pkControllerSequence);
        MSequence* pkMSequence = new MSequence(this, pkSequence,
            pkControllerSequence);
        AddToSequenceArray(pkMSequence, false);
    }
    m_aSequences->TrimToSize();
    pkData->Unlock();

    delete[] puiSequenceIDs;
}
//---------------------------------------------------------------------------
void MAnimation::SetInitialTransitionTimeRowCol(MSequence* pkSequence)
{
    // This function is used when adding a new kf file incrementally.
    // If a number of kf's have been added all at once, then the
    // SetIntialTransitionTimes function should be used.
    SetInitialTransitionTimeRow(pkSequence);
    SetInitialTransitionTimeCol(pkSequence);
}
//---------------------------------------------------------------------------
void MAnimation::SetInitialTransitionTimeCol(MSequence* pkSequence)
{

    if (m_aSequences == NULL)
    {
        return;
    }

    for (int i = 0; i < m_aSequences->Count; i++)
    {
        MSequence* pkSrcSeq = dynamic_cast<MSequence*>(
            m_aSequences->Item[i]);

        for (int j=0; j < pkSrcSeq->Transitions->Count; j++)
        {
            MTransition* pkTransition = pkSrcSeq->Transitions[j];
            assert(pkTransition != NULL);

            if (pkTransition->Source == NULL)
                continue;

            if (pkTransition->Destination->SequenceID != 
                pkSequence->SequenceID)
                continue;

            pkTransition->DefaultTransitionTime = 
                pkTransition->Source->Length;
        }
    }
}
//---------------------------------------------------------------------------
void MAnimation::SetInitialTransitionTimeRow(MSequence* pkSequence)
{
    if (pkSequence->Transitions == NULL)
        return;

    for (int j=0; j < pkSequence->Transitions->Count; j++)
    {
        MTransition* pkTransition = pkSequence->Transitions[j];
        assert(pkTransition != NULL);

        if (pkTransition->Source == NULL)
            return;

        pkTransition->DefaultTransitionTime = pkSequence->Length;
    }
}
//---------------------------------------------------------------------------
void MAnimation::SetInitialTransitionTimes()
{
    // This function is used when adding a number of kf's at once.
    // If adding only one kf at at time, then SetInitialTransitionTimeRowCol
    // should be used.

    if (m_aSequences == NULL)
    {
        return;
    }

    for (int i = 0; i < m_aSequences->Count; i++)
    {
        MSequence* pkSequence = dynamic_cast<MSequence*>(
            m_aSequences->Item[i]);

        SetInitialTransitionTimeRow(pkSequence);
    }
}
//---------------------------------------------------------------------------
void MAnimation::BuildSequenceGroupArray()
{
    ClearSequenceGroupArray();
    m_mapIDToSequenceGroup->Clear();

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return;
    }

    unsigned int* puiGroupIDs;
    unsigned int uiNumIDs;
    pkKFMTool->GetGroupIDs(puiGroupIDs, uiNumIDs);

    m_aSequenceGroups = new ArrayList(uiNumIDs);
    for (unsigned int ui = 0; ui < uiNumIDs; ui++)
    {
        unsigned int uiGroupID = puiGroupIDs[ui];
        NiKFMTool::SequenceGroup* pkGroup = pkKFMTool->GetSequenceGroup(
            uiGroupID);
        assert(pkGroup);
        MSequenceGroup* pkMGroup = new MSequenceGroup(this, pkGroup);
        AddToSequenceGroupArray(pkMGroup, false);
    }
    m_aSequenceGroups->TrimToSize();
    pkData->Unlock();

    delete[] puiGroupIDs;
}
//---------------------------------------------------------------------------
void MAnimation::ClearSequenceArray()
{
    if (m_aSequences == NULL)
    {
        return;
    }

    for (int i = 0; i < m_aSequences->Count; i++)
    {
        MSequence* pkSeq = dynamic_cast<MSequence*>(
            m_aSequences->get_Item(i));

        if (pkSeq)
            pkSeq->DeleteContents();
    }
    m_aSequences->Clear();
}
//---------------------------------------------------------------------------
void MAnimation::ClearSequenceGroupArray()
{
    if (m_aSequenceGroups == NULL)
    {
        return;
    }

    for (int i = 0; i < m_aSequenceGroups->Count; i++)
    {
        MSequenceGroup* pkGroup = dynamic_cast<MSequenceGroup*>(
            m_aSequenceGroups->get_Item(i));

        if (pkGroup)
            pkGroup->DeleteContents();
    }
    m_aSequenceGroups->Clear();
}
//---------------------------------------------------------------------------
float MAnimation::FindTimeForAnimationToComplete(
    MSequence* pkSequence, float fBeginTime)
{
    assert(pkSequence);
    assert(fBeginTime > pkSequence->AdjustedEndKeyTime);

    if (fBeginTime < pkSequence->AdjustedEndKeyTime)
        return (pkSequence->AdjustedEndKeyTime - fBeginTime);

    return 0;
}
//---------------------------------------------------------------------------
MCompletionInfo* MAnimation::FindTimeForAnimationToCompleteTransition(
    MTransition* pkTransition, float fBeginTime, float fDesiredTransitionTime)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        pkData->Unlock();
        return NULL;
    }
    NiActorManager::CompletionInfoPtr spCompletionInfo = pkActorManager
        ->FindTimeForAnimationToCompleteTransition(
        pkTransition->SrcID, pkTransition->DesID,
        pkTransition->GetTransition(), fBeginTime, fDesiredTransitionTime);

    pkData->Unlock();

    if (spCompletionInfo != NULL)
    {
        return new MCompletionInfo(spCompletionInfo);
    }

    return NULL;
}
//---------------------------------------------------------------------------
void MAnimation::OnRunUpTime(float fEndTime)
{
    if (m_fStartTime == -NI_INFINITY)
    {
        return;
    }

    // Update at start time.
    float fStartTime = m_fStartTime;
    switch (m_eMode)
    {
        case PlaybackMode::Sequence:
            // Reset last time.
            m_fLastTime = -NI_INFINITY;
            break;
        case PlaybackMode::Transition:
        {
            // Reset playback mode.
            bool bSuccess = SetPlaybackMode(PlaybackMode::Transition,
                m_pkModeData);
            MAssert(bSuccess);
            break;
        }
    }
    Update(fStartTime);

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    // Restore accumulation.
    switch (m_eMode)
    {
        case PlaybackMode::Sequence:
            static_cast<MSequence*>(m_pkModeData)->RestoreAccum();
            break;
    }

    pkData->Unlock();

    // Update at rest of times.
    for (float fTime = m_fStartTime + m_fTimeIncrement; fTime < fEndTime;
        fTime += m_fTimeIncrement)
    {
        Update(fTime);
    }
    Update(fEndTime);
}
//---------------------------------------------------------------------------
float MAnimation::GetSequenceWeight(unsigned int uiSequenceID)
{
    float fWeight = 0.0f;
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (pkActorManager)
    {
        NiControllerSequence* pkSequence = pkActorManager->GetSequence(
            (NiActorManager::SequenceID) uiSequenceID);
        if (pkSequence)
        {
            fWeight = pkSequence->GetSequenceWeight();
        }
    }
    pkData->Unlock();
    return fWeight;
}
//---------------------------------------------------------------------------
void MAnimation::SetSequenceWeight(unsigned int uiSequenceID, float fWeight)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (pkActorManager)
    {
        NiControllerSequence* pkSequence = pkActorManager->GetSequence(
            (NiActorManager::SequenceID) uiSequenceID);
        if (pkSequence)
        {
            NiControllerManager* pkControllerManager = 
                pkActorManager->GetControllerManager();
            if (pkControllerManager)
                pkControllerManager->SetSequenceWeight(pkSequence, fWeight);

        }
    }
    pkData->Unlock();
}
//---------------------------------------------------------------------------
void MAnimation::HandleUnresolvedSequences()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();

    // Collect all unresolved sequences
    m_aUnresolvedSequences = new ArrayList();
    if (pkKFMTool && pkActorManager)
    {
        unsigned int* puiSequenceIDs = NULL;
        unsigned int uiNumIDs = 0;

        pkKFMTool->GetSequenceIDs(puiSequenceIDs, uiNumIDs);
        for (unsigned int ui = 0; ui < uiNumIDs; ui++)
        {
            unsigned int uiSeqID = puiSequenceIDs[ui];
            NiControllerSequence* pkSeq = 
                pkActorManager->GetSequence(uiSeqID);
            
            if (pkSeq == NULL)
            {
                NiKFMTool::Sequence* pkKFMSequence = pkKFMTool->GetSequence(
                    uiSeqID);
                assert(pkKFMSequence);

                MSequence::MInvalidSequenceInfo* pkInfo = new 
                    MSequence::MInvalidSequenceInfo();
                pkInfo->SequenceID = uiSeqID;
                pkInfo->Name = pkKFMSequence->GetName();
                pkInfo->Filename = pkKFMTool->GetFullKFFilename(uiSeqID);
                pkInfo->OriginalFilename = pkKFMTool->GetFullKFFilename(uiSeqID);
                pkInfo->AnimIndex = pkKFMSequence->GetAnimIndex();
                m_aUnresolvedSequences->Add(pkInfo);  
            }
        }
        delete[] puiSequenceIDs;
    }

    // Allow the user to find the missing kf files
    bool bCancel = false;
    if (m_aUnresolvedSequences->Count != 0)
    {
        KFFFailedLoadArgs* pkArgs = new KFFFailedLoadArgs();
        pkArgs->aMissingSequences = m_aUnresolvedSequences;
        pkArgs->bCancel = false;

        OnKFLoadFailed(pkArgs);

        bCancel = pkArgs->bCancel;
    }

    // Try to reload if possible, otherwise remove the sequence
    ArrayList* pkSuccessfullyReloaded = new ArrayList();
    for (int ij = 0; ij < m_aUnresolvedSequences->Count; ij++)
    {
        MSequence::MInvalidSequenceInfo* pkInfo = 
            dynamic_cast<MSequence::MInvalidSequenceInfo*>(
            m_aUnresolvedSequences->get_Item(ij));
        if (pkInfo)
        {
            bool bRemove = true;
            if (!bCancel && String::Compare(pkInfo->Filename,
                pkInfo->OriginalFilename) != 0)
            {
                NiKFMTool::Sequence* pkKFMSequence = pkKFMTool->GetSequence(
                    pkInfo->SequenceID);
                assert(pkKFMSequence);

                const char* pcNewFilename = MStringToCharPointer(pkInfo->Filename);
                pkKFMSequence->SetFilename(pcNewFilename);
                MFreeCharPointer(pcNewFilename);

                if (pkActorManager->LoadSequence(pkInfo->SequenceID))
                {
                    pkSuccessfullyReloaded->Add(pkInfo);
                    bRemove = false;
                }
            }

            if (bRemove)
            {
                unsigned int uiSeqID = pkInfo->SequenceID;
                NiKFMTool::KFM_RC eRC = pkKFMTool->RemoveSequence(uiSeqID);
                assert(eRC == NiKFMTool::KFM_SUCCESS);
            }
        }
    }

    // If we successfully reloaded a file, remove it from
    // the unresolved list
    for (int k = 0; k < pkSuccessfullyReloaded->Count; k++)
    {
        m_aUnresolvedSequences->Remove(pkSuccessfullyReloaded->get_Item(k));
    }

    m_aUnresolvedSequences->TrimToSize();
    pkData->Unlock();
}
//---------------------------------------------------------------------------
void MAnimation::ThrowSequenceGroupModifiedEvent(
    MSequenceGroupEventArgs* pkArgs, MSequenceGroup* pkSequenceGroup)
{
    m_bNeedToSave = true;
    OnSequenceGroupModified(pkArgs, pkSequenceGroup);
}
//---------------------------------------------------------------------------
void MAnimation::ThrowSequenceGroupSequenceInfoModifiedEvent(
    MSequenceGroup::MSequenceInfo::PropertyType ePropChanged, 
    MSequenceGroup::MSequenceInfo* pkSequenceInfo, MSequenceGroup* pkSequenceGroup)
{
    m_bNeedToSave = true;
    OnSequenceGroup_SequenceInfoModifiedEvent(ePropChanged, 
        pkSequenceInfo, pkSequenceGroup);
}
//---------------------------------------------------------------------------
void MAnimation::ThrowSequenceModifiedEvent(MSequence::PropertyType ePropType,
    MSequence* pkSequence)
{
    m_bNeedToSave = true;
    OnSequenceModified(ePropType, pkSequence);
}
//---------------------------------------------------------------------------
void MAnimation::ThrowTransitionModifiedEvent(MTransition::PropertyType ePropChanged,
            MTransition* pkTransition)
{
    m_bNeedToSave = true;
    OnTransitionModified(ePropChanged, pkTransition);
}
//---------------------------------------------------------------------------
MAnimation::MANIMATION_RC MAnimation::GetLastErrorCode()
{
    return m_LastErrorCode;
}
//---------------------------------------------------------------------------
void MAnimation::SetLastErrorCode(MANIMATION_RC rc)
{
    m_LastErrorCode = rc;
    SetLastErrorString(LookupReturnCode(rc));
}
//---------------------------------------------------------------------------
String* MAnimation::GetLastErrorString()
{
    return m_LastErrorString;
}
//---------------------------------------------------------------------------
void MAnimation::SetLastErrorString(String* strError)
{
    m_LastErrorString = strError;
    MLogger::LogWarning(strError);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Properties
//---------------------------------------------------------------------------
ArrayList* MAnimation::get_Sequences()
{
    return m_aSequences;
}
//---------------------------------------------------------------------------
ArrayList* MAnimation::get_SequenceGroups()
{
    return m_aSequenceGroups;
}
//---------------------------------------------------------------------------
String* MAnimation::get_ModelPath()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }
    String* strModelPath = pkKFMTool->GetModelPath();
    pkData->Unlock();

    return strModelPath;
}
//---------------------------------------------------------------------------
String* MAnimation::get_FullModelPath()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }
    String* strFullModelPath = pkKFMTool->GetFullModelPath();
    pkData->Unlock();

    return strFullModelPath;
}
//---------------------------------------------------------------------------
String* MAnimation::get_ModelRoot()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }
    String* strModelRoot = pkKFMTool->GetModelRoot();
    pkData->Unlock();

    return strModelRoot;
}
//---------------------------------------------------------------------------
String* MAnimation::get_KFMFilename()
{
    return m_strKFMFilename;
}
//---------------------------------------------------------------------------
String* MAnimation::get_BaseKFMPath()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }
    String* strKFMPath = pkKFMTool->GetBaseKFMPath();
    pkData->Unlock();
    return strKFMPath;
}
//---------------------------------------------------------------------------
void MAnimation::set_BaseKFMPath(String* strPath)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return;
    }
    m_bNeedToSave = true;
    const char* pcPath = MStringToCharPointer(strPath);
    pkKFMTool->SetBaseKFMPath(pcPath);
    MFreeCharPointer(pcPath);
    pkData->Unlock();
}
//---------------------------------------------------------------------------
float MAnimation::get_DefaultSeqGroupEaseIn()
{
    return m_fDefaultSeqGroupEaseIn;
}
//---------------------------------------------------------------------------
float MAnimation::get_DefaultSeqGroupEaseOut()
{
    return m_fDefaultSeqGroupEaseOut;
}
//---------------------------------------------------------------------------
unsigned int MAnimation::get_DefaultSeqGroupPriority()
{
    return m_uiDefaultSeqGroupPriority;
}
//---------------------------------------------------------------------------
float MAnimation::get_DefaultSeqGroupWeight()
{
    return m_fDefaultSeqGroupWeight;
}
//---------------------------------------------------------------------------
MAnimation::PlaybackMode MAnimation::get_Mode()
{
    return m_eMode;
}
//---------------------------------------------------------------------------
float MAnimation::get_CurrentTime()
{
    float fCurrentTime = 0.0f;
    switch (m_eMode)
    {
        case PlaybackMode::Sequence:
            fCurrentTime = m_pkClock->CurrentTime - m_fStartTime;
            break;
        case PlaybackMode::Transition:
            fCurrentTime = m_pkClock->CurrentTime;
            break;
    }

    return fCurrentTime;
}
//---------------------------------------------------------------------------
void MAnimation::set_CurrentTime(float fCurrentTime)
{
    switch (m_eMode)
    {
        case PlaybackMode::Sequence:
            m_pkClock->CurrentTime = m_fStartTime + fCurrentTime;
            break;
        case PlaybackMode::Transition:
            m_pkClock->CurrentTime = fCurrentTime;
            break;
    }
}
//---------------------------------------------------------------------------
float MAnimation::get_IncrementTime()
{
    return m_fTimeIncrement;
}
//---------------------------------------------------------------------------
void MAnimation::set_IncrementTime(float fTime)
{
    m_fTimeIncrement = fTime;
}
//---------------------------------------------------------------------------
MSequence* MAnimation::get_ActiveSequence()
{
    if (m_eMode != PlaybackMode::Sequence)
    {
        return NULL;
    }

    return static_cast<MSequence*>(m_pkModeData);
}
//---------------------------------------------------------------------------
MSequenceGroup* MAnimation::get_ActiveSequenceGroup()
{
    if (m_eMode != PlaybackMode::SequenceGroup)
    {
        return NULL;
    }

    return static_cast<MSequenceGroup*>(m_pkModeData);
}
//---------------------------------------------------------------------------
MTransition* MAnimation::get_ActiveTransition()
{
    if (m_eMode != PlaybackMode::Transition)
    {
        return NULL;
    }

    return static_cast<MTransition*>(m_pkModeData);
}
//---------------------------------------------------------------------------
float MAnimation::get_TransitionStartTime()
{
    if (m_eMode != PlaybackMode::Transition)
    {
        MAssert(false, "Invalid PlaybackMode for TransitionStartTime "
            "access", "TransitionStartTime can only be accessed in "
            "Transition playback mode.");
        return INVALID_TIME;
    }

    return m_fTransitionStartTime;
}
//---------------------------------------------------------------------------
ArrayList* MAnimation::get_UnresolvedSequenceInfo()
{
    return m_aUnresolvedSequences;
}
//---------------------------------------------------------------------------
void MAnimation::set_TransitionStartTime(float fTransitionStartTime)
{
    if (m_eMode != PlaybackMode::Transition)
    {
        MAssert(false, "Invalid PlaybackMode for TransitionStartTime "
            "access", "TransitionStartTime can only be accessed in "
            "Transition playback mode.");
        return;
    }

    m_fTransitionStartTime = fTransitionStartTime;
}
//---------------------------------------------------------------------------
unsigned int MAnimation::get_LoopCounterRange()
{
    return m_pkCallbackObject->GetCounterRange();
}
//---------------------------------------------------------------------------
void MAnimation::set_LoopCounterRange(unsigned int uiLoopCounterRange)
{
    m_pkCallbackObject->SetCounterRange(uiLoopCounterRange);
}
//---------------------------------------------------------------------------
MTransition::TransitionType MAnimation::get_DefaultSyncTransType()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    MTransition::TransitionType eType = MTransition::TranslateTransitionType(
        pkData->GetKFMTool()->GetDefaultSyncTransType(), NULL);
    pkData->Unlock();

    return eType;
}
//---------------------------------------------------------------------------
void MAnimation::set_DefaultSyncTransType(MTransition::TransitionType eType)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    NiKFMTool::KFM_RC eRC = pkData->GetKFMTool()->SetDefaultSyncTransType(
        MTransition::TranslateTransitionType(eType));
    assert(eRC == NiKFMTool::KFM_SUCCESS);
    pkData->Unlock();

    m_bNeedToSave = true;
    OnDefaultTransitionSettingsChanged(MTransition::Trans_DefaultSync);
}
//---------------------------------------------------------------------------
MTransition::TransitionType MAnimation::get_DefaultNonSyncTransType()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    MTransition::TransitionType eType = MTransition::TranslateTransitionType(
        pkData->GetKFMTool()->GetDefaultNonSyncTransType(), NULL);
    pkData->Unlock();

    return eType;
}
//---------------------------------------------------------------------------
void MAnimation::set_DefaultNonSyncTransType(
    MTransition::TransitionType eType)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    NiKFMTool::KFM_RC eRC = pkData->GetKFMTool()->SetDefaultNonSyncTransType(
        MTransition::TranslateTransitionType(eType));
    assert(eRC == NiKFMTool::KFM_SUCCESS);
    pkData->Unlock();

    m_bNeedToSave = true;
    OnDefaultTransitionSettingsChanged(MTransition::Trans_DefaultNonSync);
}
//---------------------------------------------------------------------------
float MAnimation::get_DefaultSyncTransDuration()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    float fDuration = pkData->GetKFMTool()->GetDefaultSyncTransDuration();
    pkData->Unlock();

    return fDuration;
}
//---------------------------------------------------------------------------
void MAnimation::set_DefaultSyncTransDuration(float fDuration)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    pkData->GetKFMTool()->SetDefaultSyncTransDuration(fDuration);
    pkData->Unlock();

    m_bNeedToSave = true;
    OnDefaultTransitionSettingsChanged(MTransition::Trans_DefaultSync);
}
//---------------------------------------------------------------------------
float MAnimation::get_DefaultNonSyncTransDuration()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    float fDuration = pkData->GetKFMTool()->GetDefaultNonSyncTransDuration();
    pkData->Unlock();

    return fDuration;
}
//---------------------------------------------------------------------------
void MAnimation::set_DefaultNonSyncTransDuration(float fDuration)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    assert(pkData->GetKFMTool());
    pkData->GetKFMTool()->SetDefaultNonSyncTransDuration(fDuration);
    pkData->Unlock();

    m_bNeedToSave = true;
    OnDefaultTransitionSettingsChanged(MTransition::Trans_DefaultNonSync);
}
//---------------------------------------------------------------------------
MSequence* MAnimation::get_TargetAnimation()
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiActorManager* pkActorManager = pkData->GetActorManager();
    if (!pkActorManager)
    {
        pkData->Unlock();
        return NULL;
    }
    unsigned int uiSequenceID = pkActorManager->GetTargetAnimation();
    pkData->Unlock();

    return GetSequence(uiSequenceID);
}
//---------------------------------------------------------------------------
bool MAnimation::get_NeedToSave()
{
    return m_bNeedToSave;
}
//---------------------------------------------------------------------------
bool MAnimation::get_CanSave()
{
    return this->m_bCanSave;
}
//---------------------------------------------------------------------------
inline const char* MAnimation::LookupReturnCode(
    MAnimation::MANIMATION_RC eReturnCode)
{
    switch (eReturnCode)
    {
        case MANIMATION_ERR_KFMTOOL_ERROR:
            return "KFMTool Error";
        case MANIMATION_ERR_CREATE_ACTOR_MANAGER_FAILED:
            return "The actor manager could not be created.";
            // SetLastError("Failed to create NiActorManager!");
        case MANIMATION_ERR_FILENAME_EMPTY:
            return "The filename is empty.";
        case MANIMATION_ERR_KF_FILENAME_EMPTY:
            return "The KF filename was empty.";
        case MANIMATION_ERR_NO_NIF_ROOT_EXIST:
            return "The NIF root does not exist.";
        case MANIMATION_ERR_NO_KFMTOOL:
            return "The KFMTool does not exist.";
        case MANIMATION_ERR_MODEL_PATH_EMPTY:
            return "The model path is empty.";
        case MANIMATION_ERR_FAILED_LOADING_NIF:
            return "Unable to load NIF file.";
        case MANIMATION_ERR_NIF_OBJECT_NOT_NIOBJECTNET:
            return "First object in NIF file is not an NiObjectNET.";
        case MANIMATION_ERR_NIF_NIF_OBJECT_NO_NAME_FOR_FILE:
            return "First object in NIF file does not have a name.";
        case MANIMATION_ERR_FAILED_TO_RELOAD_NIF:
            return "Failed to reload the NIF file.";
        case MANIMATION_ERR_MODEL_ROOT_NIF_MISMATCH:
            return "Model root does not match NIF file";
        case MANIMATION_ERR_SEQUENCE_DOES_NOT_EXIST:
            return "The sequence did not exist";
        case MANIMATION_ERR_SRC_SEQUENCE_DOES_NOT_EXIST:
            return "The source sequence did not exist";
        case MANIMATION_ERR_SRC_OR_DEST_DOES_NOT_EXIST:
            return "The source or destination sequences do not exist.";
        case MANIMATION_ERR_TRANSITION_DOES_NOT_EXIST:
            return "The transition does not exist";
        case MANIMATION_ERR_ACTORMANAGER_DOES_NOT_EXIST:
            return "The actor manager does not exist.";

        case MANIMATION_ERR_FAILED_TO_LOAD_CHARACTER_NIF:
            return "Unable to load character NIF file";
        case MANIMATION_ERR_SEQUENCE_CAN_NOT_BE_LOADED:
            return "Sequence could not be loaded";
    }
    // unknown type
    MAssert(false);
    return NULL;
}
//---------------------------------------------------------------------------
String* MAnimation::GetFullKFFilename(unsigned int uiSequenceID)
{
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    NiKFMTool* pkKFMTool = pkData->GetKFMTool();
    if (!pkKFMTool)
    {
        SetLastErrorCode(MANIMATION_ERR_NO_KFMTOOL);
        pkData->Unlock();
        return NULL;
    }
    String* strFullKFFilename = pkKFMTool->GetFullKFFilename(uiSequenceID);
    pkData->Unlock();

    return strFullKFFilename;
}
//---------------------------------------------------------------------------
