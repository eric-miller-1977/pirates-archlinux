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
#include "Room_Clone.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "Anim_Sheep/AnimMngr_Sheep.h"
#include "Anim_Room_Clone/AnimMngr_RoomClone.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

#define INIT_SHEEP_COUNT 6

//---------------------------------------------------------------------------
// Animation node names
char* Room_Clone::m_apszAnimationNodes[RMCLONE_ANIMNODE_COUNT] = {
        "node_anim_machine",    //RMCLONE_ANIMNODE_MACHINE
    };

char* Room_Clone::ms_apszAnimFloor_SeqNames[SHEEPMACHINE_ANIM_COUNT] = {
        "sheepdown",        //SHEEPMACHINE_ANIM_DOWN
        "sheepup",          //SHEEPMACHINE_ANIM_UP
    };

char* Room_Clone::m_pszSheepSpawnNodeName = "node_spawn_sheep";
char* Room_Clone::m_pszSheepModelName = "SHEEP\\SHEEP.NIF";
int Room_Clone::ms_iMaxSheepCount = 32;

#if !defined(NO_SOUND)
char* Room_Clone::ms_apszSoundFiles[RMCLONE_SOUNDS_COUNT] = {
        "SOUNDS/CLO_MAC2.WAV",      //RMCLONE_SOUNDS_CLONINGMACHINE
        "SOUNDS/CLO_HUM.WAV",       //RMCLONE_SOUNDS_CLONINGMACHINEHUM
        "SOUNDS/FLOCK.WAV"          //RMCLONE_SOUNDS_FLOCK
    };
int Room_Clone::ms_iMaxSheepSoundCount = 5;
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Clone::SheepClone::SheepClone()
{
    m_spSheep = 0;
    m_spBipNode = 0;
    m_spKFMngr = 0;
    m_pkRoomClone = 0;

    m_kDirection = NiPoint3(1.0f, 0.0f, 0.0f);

    m_bRotating = false;
    m_fTargetRotation = 0.0f;
    m_fCurrentRotation = 0.0f;

#if !defined(NO_SOUND)
    m_pkSheepSound = NULL;
    m_fNextPlayTime = -1.0f;
#endif  //#if !defined(NO_SOUND)

}
//---------------------------------------------------------------------------
Room_Clone::SheepClone::~SheepClone()
{
#if !defined(NO_SOUND)
    if (m_pkSheepSound)
        m_pkSheepSound->Stop();
    
    NiNode* pkParent;
    NiAVObjectPtr spTemp;
    if (m_pkSheepSound)
    {
        pkParent = m_pkSheepSound->GetParent();
        spTemp = pkParent->DetachChild(m_pkSheepSound);
    }

    spTemp = 0;
#endif

    m_spSheep = 0;
    m_spBipNode = 0;
    m_spKFMngr = 0;
    m_pkRoomClone = 0;
}
//---------------------------------------------------------------------------
NiControllerManager* Room_Clone::SheepClone::GetKFMngr()
{
    return m_spKFMngr;
}
//---------------------------------------------------------------------------
Room_Clone* Room_Clone::SheepClone::GetRoomClone()
{
    return m_pkRoomClone;
}
//---------------------------------------------------------------------------
bool Room_Clone::SheepClone::CreateSheepClone(NiNode* pkSheepSource)
{
    assert(pkSheepSource);

    // Clone the source
    NiObjectNET::SetDefaultCopyType(NiObjectNET::COPY_EXACT);

    m_spSheep = (NiNode*)(pkSheepSource->Clone());
    if (m_spSheep == 0)
        return false;

    m_spBipNode = (NiNode*)m_spSheep->GetObjectByName("Bip01");
    assert(m_spBipNode);

    // Now, retrieve the keyframe manager
    NiTimeController* pkControl;

    for (pkControl = m_spBipNode->GetControllers(); pkControl;
        pkControl = pkControl->GetNext())
    {
        if (NiIsExactKindOf(NiControllerManager, pkControl))
        {
            m_spKFMngr = (NiControllerManager*)pkControl;
            break;
        }
    }

    if (m_spKFMngr == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
void Room_Clone::SheepClone::CreateSheepSound()
{
#if !defined(NO_SOUND)
    // Create the Sheep Sound
    NiAudioSourcePtr spSound = NiAudioSystem::GetAudioSystem()->CreateSource(
        NiAudioSource::TYPE_3D);

    if (NiUnitRandom() >= 0.5f)
    {
        spSound->SetFilename(
            NiApplication::ConvertMediaFilename("SOUNDS/SHEEP.WAV"));
    }
    else
    {
        spSound->SetFilename(
            NiApplication::ConvertMediaFilename("SOUNDS/SHEEP2.WAV"));
    }
    
    spSound->SetStreamed(false);
    spSound->Load();
    
    m_pkSheepSound = spSound;
    m_spBipNode->AttachChild(spSound);

    spSound->SetGain(1.0f);
    spSound->SetMinMaxDistance(100.0f, 1000.0f);
// Reference distance isn'tin the base class
//    spSound->SetReferenceDistance(100.0f);
    spSound->SetLoopCount(1);
    spSound->Update(0.0f);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Clone::SheepClone::UpdateSheepSound(float fTime)
{
#if !defined(NO_SOUND)
    if (fTime >= m_fNextPlayTime)
    {
        m_pkSheepSound->Play();
        m_fNextPlayTime = fTime + 2.0f + (5.0f * NiUnitRandom());
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Clone::Room_Clone(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_CLONE)
{
    m_pkDoorTrigger = 0;
    m_pkAnimMngr_Sheep = 0;
    m_pkAnimMngr_RoomClone = 0;
    m_spSheepSpawnNode = 0;
    m_spSheepSource = 0;
    m_spScreenConsole = 0;
    m_pkFrameRate = 0;
    m_iCurrentSheepCount = 0;
    m_pkSheepClones = 0;
    m_bForceScreenConsoleUpdate = false;
    m_spSheepPen = 0;
    m_pkSheepPenTrigger = 0;

#if !defined(NO_SOUND)
    m_uiSoundCount = RMCLONE_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Clone::~Room_Clone()
{
    ShutdownCloneArray();

    m_spSheepPen = 0;
    delete m_pkSheepPenTrigger;
    m_pkSheepPenTrigger = 0;

    m_spSheepSpawnNode = 0;
    m_spScreenConsole = 0;

    m_spSheepSource = 0;

    delete m_pkAnimMngr_RoomClone;
    m_pkAnimMngr_RoomClone = 0;
    delete m_pkAnimMngr_Sheep;
    m_pkAnimMngr_Sheep = 0;
    m_pkFrameRate = 0;
}
//---------------------------------------------------------------------------
Room* Room_Clone::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_CLONE);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_Clone* pkRoom_Clone = new Room_Clone(Room::ROOM_TYPE_CLONE);
    if (!pkRoom_Clone)
        return 0;

    pkRoom_Clone->SetName(pszName);

    pkRoom = (Room*)pkRoom_Clone;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Clone::Initialize(NiRenderer* pkRenderer)
{
    Room_SingleDoor::Initialize(pkRenderer);

    m_spCamera = MadLab::GetMadLab()->GetCamera();
    m_uiUpdateClicks = 0;
    m_pkFrameRate = MadLab::GetMadLab()->GetFrameRateInstance();
    m_iNumTrisPerSheep = 0;
    m_iNumVertsPerSheep = 0;
    m_iNumBonesPerSheep = 0;

    m_bInitialSheepDropped = false;
    m_fLastSheepDropTime = 0.0f;

    // Grab the animation nodes...
    if (!FindAnimationNodes(RMCLONE_ANIMNODE_COUNT, m_apszAnimationNodes, 
        false, false, false))
    {
        return false;
    }

    // Grab the sheep spawning node
    if (!FindSheepSpawnNode())
        return false;

    // Load the sheep source model
    if (!LoadSheepSource())
        return false;

    // Create the animation manager
    if (!InitializeAnimationManager())
        return false;

    // Initialize the clone array
    if (!InitializeCloneArray())
        return false;

    InitScreenConsole();

    m_bMorpherAnimating = false;

#if !defined(NO_SOUND)
    CreateSounds();
#endif  //#if !defined(NO_SOUND)

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::PrePrecacheProcess(void)
{
    Room_SingleDoor::PrePrecacheProcess();

    FindSheepPen();

    return true;
}
//---------------------------------------------------------------------------
int Room_Clone::UpdateRoom(float fTime)
{
    // Update the animation manager
    if (m_pkAnimMngr_RoomClone)
        m_pkAnimMngr_RoomClone->Update(fTime);
    
    if (m_pkAnimMngr_Sheep)
        m_pkAnimMngr_Sheep->Update(fTime);

    if (!m_bMorpherAnimating && !m_bInitialSheepDropped)
    {
        if (m_iCurrentSheepCount < INIT_SHEEP_COUNT)
        {
            // Drop a sheep!
            if ((m_fLastSheepDropTime - fTime) < -6.0f)
            {
                MadLab* pkMadLab = MadLab::GetMadLab();
                float fTime = pkMadLab->GetAccumTime();
                ActivateAnimation(SHEEPMACHINE_ANIM_DOWN, fTime);
                StartAnimationMorpher(fTime);
                m_fLastSheepDropTime = fTime;
#if !defined(NO_SOUND)
                PlaySound(RMCLONE_SOUNDS_CLONINGMACHINE);
#endif  //#if !defined(NO_SOUND)
            }
        }
        else
        {
            m_bInitialSheepDropped = true;
        }
    }

    Room_SingleDoor::UpdateRoom(fTime);

    m_uiUpdateClicks++;
    if (ScreenConsoleNeedsUpdate())
        UpdateScreenConsole();

#if !defined(NO_SOUND)
    // Update the sounds for the first 4 sheep
    for(int iLoop = 0; (iLoop < m_iCurrentSheepCount) && 
        (iLoop < ms_iMaxSheepSoundCount); iLoop++)
    {
        m_pkSheepClones[iLoop].UpdateSheepSound(fTime);
    }
#endif  //#if !defined(NO_SOUND)

    return 0;
}
//---------------------------------------------------------------------------
// Input-handling overrides
//---------------------------------------------------------------------------
void Room_Clone::ProcessInput()
{

    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_UP) &&
            !m_bMorpherAnimating)
        {
            // Drop a sheep!
            MadLab* pkMadLab = MadLab::GetMadLab();
            float fTime = pkMadLab->GetAccumTime();
            ActivateAnimation(SHEEPMACHINE_ANIM_DOWN, fTime);
            StartAnimationMorpher(fTime);
#if !defined(NO_SOUND)
            PlaySound(RMCLONE_SOUNDS_CLONINGMACHINE);
#endif  //#if !defined(NO_SOUND)
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_DOWN))
        {
            KillSheep();
        }
    }




    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP) &&
            !m_bMorpherAnimating)
        {
            // Drop a sheep!
            MadLab* pkMadLab = MadLab::GetMadLab();
            float fTime = pkMadLab->GetAccumTime();
            ActivateAnimation(SHEEPMACHINE_ANIM_DOWN, fTime);
            StartAnimationMorpher(fTime);
#if !defined(NO_SOUND)
            PlaySound(RMCLONE_SOUNDS_CLONINGMACHINE);
#endif  //#if !defined(NO_SOUND)
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
        {
            KillSheep();
        }
    }

    Room_SingleDoor::ProcessInput();
}
//---------------------------------------------------------------------------
bool Room_Clone::SpawnSheep(float fTime)
{
    // Spawn a sheep!
    if (m_iCurrentSheepCount + 1 > ms_iMaxSheepCount)
    {
        NiOutputDebugString("SpawnSheep - TOO MANY SHEEP!\n");
        return false;
    }

    NiOutputDebugString("SpawnSheep - Here it comes!\n");

    SheepClone* pkCurrSheep = &(m_pkSheepClones[m_iCurrentSheepCount]);
    assert(pkCurrSheep);

    NiMatrix3 kmatRot;

    kmatRot.MakeZRotation(MadLabUtils::DegToRad(-180.0f));
    NiQuatTransform kGlobalTransform;
    kGlobalTransform.SetRotate(kmatRot);
    kGlobalTransform.SetTranslate(NiPoint3::ZERO);
    pkCurrSheep->GetKFMngr()->SetAccumulatedTransform(kGlobalTransform);

    NiNode* pkSheep = pkCurrSheep->GetSheep();
    m_spSheepSpawnNode->AttachChild(pkSheep);

    pkSheep->Update(0.0f);
    pkSheep->UpdateProperties();
    pkSheep->UpdateEffects();

    if (m_pkAnimMngr_Sheep->ActivateSheepSequence(m_iCurrentSheepCount,
        AnimMngr_Sheep::SHEEP_ANIM_DROP, 
        MadLab::GetMadLab()->GetAccumTime(), true))
    {
        m_iCurrentSheepCount++;
    }
    else
    {
        m_spSheepSpawnNode->DetachChild(pkCurrSheep->GetSheep());
        m_spSheepSpawnNode->Update(MadLab::GetMadLab()->GetAccumTime());
        m_spSheepSpawnNode->UpdateProperties();
        m_spSheepSpawnNode->UpdateEffects();
        return false;
    }

#if !defined(NO_SOUND)
    // Start the flock sound when there are ms_iMaxSheepSoundCount or 
    // more sheep
    if (m_iCurrentSheepCount >= ms_iMaxSheepSoundCount)
        PlaySound(RMCLONE_SOUNDS_FLOCK);
#endif  //#if !defined(NO_SOUND)

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::KillSheep(void)
{
    // Spawn a sheep!
    if (m_iCurrentSheepCount <= 0)
    {
        NiOutputDebugString("KillSheep - NO SHEEP!\n");
        return false;
    }

    SheepClone* pkCurrSheep = &(m_pkSheepClones[m_iCurrentSheepCount - 1]);
    if (!pkCurrSheep)
        return false;

    m_pkAnimMngr_Sheep->DeactivateSheepSequence(pkCurrSheep->GetIndex());
    m_spSheepSpawnNode->DetachChild(pkCurrSheep->GetSheep());
    m_spSheepSpawnNode->Update(MadLab::GetMadLab()->GetAccumTime());
    m_spSheepSpawnNode->UpdateProperties();
    m_spSheepSpawnNode->UpdateEffects();

    pkCurrSheep->m_bRotating = false;
    pkCurrSheep->m_fCurrentRotation = 0.0f;
    pkCurrSheep->m_fTargetRotation = 0.0f;
    
    m_iCurrentSheepCount--;

#if !defined(NO_SOUND)
    // Disasable the flock sound when there are less then 
    // ms_iMaxSheepSoundCount sheep
    if (m_iCurrentSheepCount < ms_iMaxSheepSoundCount)
        StopSound(RMCLONE_SOUNDS_FLOCK);
#endif  //#if !defined(NO_SOUND)
    return true;
}
//---------------------------------------------------------------------------
// Animation functions
//---------------------------------------------------------------------------
bool Room_Clone::ActivateAnimation(Animations_SheepMachine eAnim, 
    float fTime)
{
    if (!m_pkAnimMngr_RoomClone)
        return false;

    if (eAnim >= SHEEPMACHINE_ANIM_COUNT)
        return false;

    return m_pkAnimMngr_RoomClone->ActivateSequence(
        ms_apszAnimFloor_SeqNames[eAnim], fTime);
}
//---------------------------------------------------------------------------
bool Room_Clone::DeactivateAnimation(Animations_SheepMachine eAnim)
{
    if (!m_pkAnimMngr_RoomClone)
        return false;

    if (eAnim >= SHEEPMACHINE_ANIM_COUNT)
        return false;

    return m_pkAnimMngr_RoomClone->DeactivateSequence(
        ms_apszAnimFloor_SeqNames[eAnim]);
}
//---------------------------------------------------------------------------
void Room_Clone::AnimClampCB(float fTime, void* pvContext, 
    unsigned int uiContext)
{
    Room_Clone* pkRmClone = (Room_Clone*)pvContext;

    assert(MadLab::GetMadLab());

    switch (uiContext)
    {
    case SHEEPMACHINE_ANIM_DOWN:
        {
        NiOutputDebugString("Down anim completed\n");
        // We want to signal a sheep drop now!!!!
        pkRmClone->SpawnSheep(fTime);
        pkRmClone->ActivateAnimation(SHEEPMACHINE_ANIM_UP, fTime);
        break;
        }
    case SHEEPMACHINE_ANIM_UP:
        {
        NiOutputDebugString("Up anim completed\n");
        pkRmClone->StopAnimationMorpher();
        // If there are any pending sheep spawns, do them now...
        break;
        }
    }
}
//---------------------------------------------------------------------------
bool Room_Clone::StartAnimationMorpher(float fTime)
{
    NiTimeController::StartAnimations(m_pspAnimationNodes[0], fTime);
    m_bMorpherAnimating = true;

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::StopAnimationMorpher(void)
{
    NiTimeController::StopAnimations(m_pspAnimationNodes[0]);
    m_bMorpherAnimating = false;

    return true;
}
//---------------------------------------------------------------------------
void Room_Clone::SheepAnimCB(float fTime, void* pvContext, 
    unsigned int uiContext)
{
    SheepClone* pkSheepClone = (SheepClone*)pvContext;
    Room_Clone* pkRmClone = pkSheepClone->GetRoomClone();

    assert(MadLab::GetMadLab());

    unsigned int uiNextAnim = AnimMngr_Sheep::SHEEP_ANIM_DROP;
    float fRotationAngle = 0.0f;

    if (uiContext == AnimMngr_Sheep::SHEEP_ANIM_DROP)
    {
        // The drop is the only animation that AUTOMATICALLY goes to another
        // animation sequence - WALK in this case.
        pkRmClone->m_pkAnimMngr_Sheep->ActivateSheepSequence(
            pkSheepClone->GetIndex(), AnimMngr_Sheep::SHEEP_ANIM_WALK, 
            MadLab::GetMadLab()->GetAccumTime());
    }
    else
    {
        // If we are rotating, but not yet done, continue rotating
        if (pkSheepClone->m_bRotating)
        {
            // We are rotating...
            if (uiContext == AnimMngr_Sheep::SHEEP_ANIM_TURN_LEFT)
                pkSheepClone->m_fCurrentRotation += 20.0f;
            else
            if (uiContext == AnimMngr_Sheep::SHEEP_ANIM_TURN_RIGHT)
                pkSheepClone->m_fCurrentRotation -= 20.0f;

            if (pkSheepClone->m_fCurrentRotation !=
                pkSheepClone->m_fTargetRotation)
            {
                // We are not done rotating!
                uiNextAnim = uiContext;
            }
            else
            {
                pkSheepClone->m_bRotating = false;
            }
        }

        if (uiNextAnim == AnimMngr_Sheep::SHEEP_ANIM_DROP)
        {
            pkRmClone->SelectNextSequence(uiContext, pkSheepClone, 
                uiNextAnim, fRotationAngle);
        }
    }

    if (uiNextAnim != AnimMngr_Sheep::SHEEP_ANIM_DROP)
    {
        // Activate the next sequence
        pkRmClone->m_pkAnimMngr_Sheep->ActivateSheepSequence(
            pkSheepClone->GetIndex(), uiNextAnim, 
            MadLab::GetMadLab()->GetAccumTime());
    }
}
//---------------------------------------------------------------------------
int Room_Clone::GetMaxSheepCount()
{
    return ms_iMaxSheepCount;
}
//---------------------------------------------------------------------------
bool Room_Clone::FindSheepSpawnNode(void)
{
    if ((m_pszSheepSpawnNodeName) && (strcmp(m_pszSheepSpawnNodeName, "")))
    {
        m_spSheepSpawnNode = (NiNode*)m_spNode_Root->GetObjectByName(
            m_pszSheepSpawnNodeName);
    }
    
    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::FindSheepPen(void)
{
    if (m_spNode_Root == 0)
        return false;

    NiNode* pkNode = (NiNode*)m_spNode_Root->GetObjectByName(
        "node_Sheep Pen");
    if (!pkNode)
        return false;

    m_spSheepPen = (NiTriShape*)pkNode->GetAt(0);
    if (m_spSheepPen == 0)
        return false;

    m_pkSheepPenTrigger = Trigger::Create(m_spSheepPen);

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::LoadSheepSource(void)
{
    NiStream kStream;
    
    if (!kStream.Load(NiApplication::ConvertMediaFilename(
        m_pszSheepModelName)))
    {
        return false;
    }

    assert(kStream.GetObjectCount() > 0);

    NiNode* pkNode = (NiNode*)kStream.GetObjectAt(0);
    if (!pkNode)
        return false;

    m_spSheepSource = (NiNode*)pkNode->GetObjectByName("Scene Root");
    if (m_spSheepSource == 0)
        return false;

    m_iNumTrisPerSheep = 0;
    m_iNumVertsPerSheep = 0;
    m_iNumBonesPerSheep = 0;

    MadLabUtils::CalculateGeometryTotalsForObject(m_spSheepSource,
        m_iNumVertsPerSheep, m_iNumTrisPerSheep, m_iNumBonesPerSheep);

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::InitializeAnimationManager(void)
{
    if (!m_spSheepSource)
        return false;

    // Create the cloning machine animation manager
    m_pkAnimMngr_RoomClone = 
        (AnimMngr_RoomClone*)AnimMngr_RoomClone::Create(
            m_pspAnimationNodes[0]);
    if (!m_pkAnimMngr_RoomClone)
        return false;

    // Setup the callbacks for the animation sequences
    m_pkAnimMngr_RoomClone->SetSequenceCallbackAndContext(
        SHEEPMACHINE_ANIM_DOWN, AnimClampCB, this, SHEEPMACHINE_ANIM_DOWN);
    m_pkAnimMngr_RoomClone->SetSequenceCallbackAndContext(
        SHEEPMACHINE_ANIM_UP, AnimClampCB, this, SHEEPMACHINE_ANIM_UP);

    NiNode* pkBipNode = (NiNode*)m_spSheepSource->GetObjectByName("Bip01");
    assert(pkBipNode);

    m_pkAnimMngr_Sheep = (AnimMngr_Sheep*)AnimMngr_Sheep::Create(
        pkBipNode);

    if (!m_pkAnimMngr_Sheep)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::ShutdownAnimationManager(void)
{
    return false;
}
//---------------------------------------------------------------------------
bool Room_Clone::InitializeCloneArray(void)
{
    if (m_spSheepSource == 0)
        return false;

    m_iCurrentSheepCount = 0;
    m_pkSheepClones = new SheepClone[ms_iMaxSheepCount];
    assert(m_pkSheepClones);

    int ii;
    for (ii = 0; ii < ms_iMaxSheepCount; ii++)
    {
        if (!m_pkSheepClones[ii].Initialize(ii, m_spSheepSource))
        {
            NiOutputDebugString("Failed to create sheep clone entry!\n");
        }
        else
        {
            m_pkSheepClones[ii].m_pkRoomClone = this;

            NiControllerManager* pkKFMngr = m_pkSheepClones[ii].GetKFMngr();

            // Prep the sheep animation array...
            m_pkAnimMngr_Sheep->AddSheep(ii, pkKFMngr, SheepAnimCB, 
                (void*)(&m_pkSheepClones[ii]), ii);

#if !defined(NO_SOUND)
            // Only create sounds for the first couple sheep
            if (ii < ms_iMaxSheepSoundCount)
                m_pkSheepClones[ii].CreateSheepSound();
#endif  //#if !defined(NO_SOUND)
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool Room_Clone::ShutdownCloneArray(void)
{
    delete [] m_pkSheepClones;
    m_pkSheepClones = 0;
    m_iCurrentSheepCount = 0;

    return true;
}
//---------------------------------------------------------------------------
void Room_Clone::SelectNextSequence(unsigned int uiCurrSequence, 
    SheepClone* pkSheep, unsigned int& uiNextSequence, float& fRotAngle)
{
    float fRand = NiUnitRandom();

    if (fRand < 0.50f)
    {
        uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_WALK;
    }
    else
    {
        if ((fRand >= 0.50f) && (fRand < 0.60f))
        {
            // Turn left a random amount...
            pkSheep->m_fCurrentRotation = 0.0f;
            int iTurn = (int)(NiUnitRandom() * 360.0f);
            iTurn = (iTurn % 20) * 20;
            if (iTurn == 360)
                iTurn = 0;
            pkSheep->m_fTargetRotation = (float)iTurn;

            NiMatrix3 kRot;

            kRot.MakeZRotation(pkSheep->m_fTargetRotation);
            pkSheep->m_kDirection = pkSheep->m_kDirection * kRot;

#if defined(_LOG_SHEEP_INFO_)
            MadLabUtils::LogMessage("Sheep %d - Dir = %8.5f,%8.5f,%8.5f\n",
                pkSheep->GetIndex(), pkSheep->m_kDirection.x, 
                pkSheep->m_kDirection.y, pkSheep->m_kDirection.z);
#endif  //#if defined(_LOG_SHEEP_INFO_)

            pkSheep->m_bRotating = true;
            uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_TURN_LEFT;
        }
        else
        if ((fRand >= 0.60f) && (fRand < 0.70f))
        {
            // Turn right a random amount...
            pkSheep->m_fCurrentRotation = 0.0f;
            int iTurn = (int)(NiUnitRandom() * 360.0f);
            iTurn = (iTurn % 20) * 20;
            if (iTurn == 360)
                iTurn = 0;
            iTurn = -iTurn;
            pkSheep->m_fTargetRotation = (float)iTurn;

            NiMatrix3 kRot;

            kRot.MakeZRotation(pkSheep->m_fTargetRotation);
            pkSheep->m_kDirection = pkSheep->m_kDirection * kRot;

#if defined(_LOG_SHEEP_INFO_)
            MadLabUtils::LogMessage("Sheep %d - Dir = %8.5f,%8.5f,%8.5f\n",
                pkSheep->GetIndex(), pkSheep->m_kDirection.x, 
                pkSheep->m_kDirection.y, pkSheep->m_kDirection.z);
#endif  //#if defined(_LOG_SHEEP_INFO_)

            pkSheep->m_bRotating = true;
            uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_TURN_RIGHT;
        }
        else
        if ((fRand >= 0.70f) && (fRand < 0.80f))
        {
            uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_IDLE1;
        }
        else
        if ((fRand >= 0.80f) && (fRand < 0.90f))
        {
            uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_IDLE2;
        }
        else
        {
            uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_IDLE3;
        }
    }

    // Pick a direction to face...
    if (uiNextSequence == AnimMngr_Sheep::SHEEP_ANIM_WALK)
    {
        // If the sheep is outside the pen, the turn him towards the center
        NiPoint3 kPoint;

        kPoint = pkSheep->m_spBipNode->GetWorldTranslate();
        if (!m_pkSheepPenTrigger->PointInTrigger(kPoint))
        {
            // It's outside the 'pen'
            NiOutputDebugString("SHEEP OUTSIDE PEN!\n");

            float fAngle = 0.0f;
            bool bLeft = true;
            
            DetermineSheepToCenterTurn(pkSheep, fAngle, bLeft);
            
            if (fAngle != 0.0f)
            {
                pkSheep->m_fTargetRotation = fAngle;
                pkSheep->m_fCurrentRotation = 0.0f;

                NiMatrix3 kRot;

                kRot.MakeZRotation(pkSheep->m_fTargetRotation);
                pkSheep->m_kDirection = pkSheep->m_kDirection * kRot;

                if (bLeft)
                    uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_TURN_LEFT;
                else
                    uiNextSequence = AnimMngr_Sheep::SHEEP_ANIM_TURN_RIGHT;
            }
        }
        else
        {
            fRotAngle = MadLabUtils::DegToRad(NiUnitRandom() * 360.0f);
        }
    }
    else
    {
        fRotAngle = 0.0f;
    }
}
//---------------------------------------------------------------------------
void Room_Clone::DetermineSheepToCenterTurn(SheepClone* pkSheep, 
    float& fAngle, bool& bLeft)
{
    NiNode* pkNode = pkSheep->GetSheep();

    NiPoint3 kSheepPos = pkNode->GetWorldTranslate();
    NiPoint3 kCenterPos = m_spNode_Center->GetWorldTranslate();
    
    float fDiffX = kSheepPos.x - kCenterPos.x;
    float fDiffY = kSheepPos.y - kCenterPos.y;

    NiPoint3 kSheepToCenter;

    kSheepToCenter.x = fDiffX;
    kSheepToCenter.y = fDiffY;
    kSheepToCenter.z = pkSheep->m_kDirection.z;

    kSheepToCenter.Unitize();

    fAngle = kSheepToCenter.Dot(pkSheep->m_kDirection);
    if (fAngle > 0)
        bLeft = true;
    fAngle = NiACos(fAngle);

    float fDegs = MadLabUtils::RadToDeg(fAngle);

    int iTurn = (int)(fDegs);
    iTurn = (iTurn % 20) * 20;
    if (iTurn == 360)
        iTurn = 0;

    iTurn = (int) NiAbs((float)iTurn);

    fDegs = (float)iTurn;
    if (fDegs < 45.0f)
        fAngle = 0.0f;
    else
        fAngle = MadLabUtils::DegToRad(fDegs);
}
//---------------------------------------------------------------------------
void Room_Clone::CreateSounds()
{
#if !defined(NO_SOUND)
    // Create the pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    NiNode* pkNode;

    unsigned int uiType = NiAudioSource::TYPE_3D;
    float fGain;
    float fMinDistance;
    float fMaxDistance;
    float fReferenceDistance;
    int iLoopCount = 1;

    for (unsigned int ui = 0; ui < RMCLONE_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
        case RMCLONE_SOUNDS_CLONINGMACHINE:
            pkNode = m_pspAnimationNodes[RMCLONE_ANIMNODE_MACHINE];
            fGain = 0.5f;
            fMinDistance = 500.0f;
            fMaxDistance = 1000.0f;
            fReferenceDistance = 500.0f;
            break;
        case RMCLONE_SOUNDS_CLONINGMACHINEHUM:
            pkNode = m_pspAnimationNodes[RMCLONE_ANIMNODE_MACHINE];
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.5f;
            fMinDistance = 50.0f;
            fMaxDistance = 1000.0f;
            fReferenceDistance = 50.0f;
            break;
        case RMCLONE_SOUNDS_FLOCK:
            pkNode = m_pspAnimationNodes[RMCLONE_ANIMNODE_MACHINE];
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fMaxDistance = 1000.0f;
            fReferenceDistance = 100.0f;
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(uiType,
            ms_apszSoundFiles[ui], pkNode, false, fGain, fMinDistance, 
            fMaxDistance, fReferenceDistance, iLoopCount);
        if (m_ppkSounds[ui] == 0)
        {
            // missing/failed sound
        }
    }

    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Clone::PlayAllSounds()
{
#if !defined(NO_SOUND)
    PlaySound(RMCLONE_SOUNDS_CLONINGMACHINEHUM);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Clone::InitScreenConsole()
{
    MadLab* pkMadLab = MadLab::GetMadLab();

    m_spScreenConsole = new NiScreenConsole;
    m_spScreenConsole->SetCamera(pkMadLab->GetScreenSpaceCamera());
    NiScreenConsole::SetDefaultFontPath(
        NiApplication::ConvertMediaFilename(""));
#if defined(_XBOX) || defined(NGC)
    m_spScreenConsole->SetDimensions(NiPoint2(640.0f, 480.0f));
    m_spScreenConsole->SetOrigin(NiPoint2(32.0f, 24.0f));
#else   //#if defined(_XBOX)
    m_spScreenConsole->SetDimensions(NiPoint2(800.0f, 600.0f));
    m_spScreenConsole->SetOrigin(NiPoint2(9.0f, 0.0f));
#endif  //#if defined(_XBOX)
    m_spScreenConsole->SetFont(m_spScreenConsole->CreateConsoleFont());
    UpdateScreenConsole();
    m_spScreenConsole->Enable(true);
}
//---------------------------------------------------------------------------
void Room_Clone::UpdateScreenConsole()
{
    char acOut[512];
    unsigned int uiLineNo = 0;
    unsigned int uiFrameRate = m_pkFrameRate->GetFrameRate();;
    unsigned int uiObjectsDrawn, uiTrianglesDrawn, uiVerticesDrawn;

    uiObjectsDrawn = (unsigned int) m_iCurrentSheepCount;

    uiTrianglesDrawn = m_iCurrentSheepCount * m_iNumTrisPerSheep;       
    uiVerticesDrawn = m_iCurrentSheepCount * m_iNumVertsPerSheep;

    unsigned int uiBonesDrawn =  m_iNumBonesPerSheep * m_iCurrentSheepCount 
        * uiFrameRate;

    sprintf(acOut, "FPS..%3d - Sheep drawn..%d", uiFrameRate, 
        uiObjectsDrawn);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    sprintf(acOut, "Bones Per Sheep...%d (%d calculated per second)", 
        m_iNumBonesPerSheep,uiBonesDrawn);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    sprintf(acOut, "Triangles drawn...%d (%d per second)", uiTrianglesDrawn, 
        uiTrianglesDrawn * uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    sprintf(acOut, "Vertices drawn...%d (%d per second)", uiVerticesDrawn, 
         uiVerticesDrawn * uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    m_spScreenConsole->RecreateText();

    m_bForceScreenConsoleUpdate = false;
}
//---------------------------------------------------------------------------
bool Room_Clone::ScreenConsoleNeedsUpdate()
{
    if (m_bForceScreenConsoleUpdate)
    {
        return true;
    }
    else 
    {
        // Update every 2 seconds, unless sampled framerate is zero,
        // in which case update every 100 frames.
        unsigned int uiMod = 2 * m_pkFrameRate->GetFrameRate();
        if (uiMod == 0)
            uiMod = 100;
        return (m_uiUpdateClicks % uiMod == 0);
    }
    return false;
}
//---------------------------------------------------------------------------
