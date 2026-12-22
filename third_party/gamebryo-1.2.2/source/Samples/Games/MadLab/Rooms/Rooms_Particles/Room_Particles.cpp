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
#include "Room_Particles.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "MadLabUtils.h"
#include "RoomManager.h"
#include "Utilities/Trigger.h"

#include <NiCameraController.h>
#include <NiPSysEmitterCtlr.h>
#include <NiControllerManager.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
// Emitter placement node names
char* Room_Particles::m_apszEmitterPlacementNodes[PTROOM_EMITTER_COUNT] = {
        "node_spark",               //PTROOM_EMITTER_SPARK1,
        "",                         //PTROOM_EMITTER_SPARK2,
        "node_steam",               //PTROOM_EMITTER_STEAM,
        "node_computer",            //PTROOM_EMITTER_COMPUTER1,
        "",                         //PTROOM_EMITTER_COMPUTER2,
        "node_butterfly",           //PTROOM_EMITTER_BUTTERFLY
        "node_center_brainjar",     //PTROOM_EMITTER_BRAIN
        "",                         //PTROOM_EMITTER_BRAIN2
    };
// Emitter animation node names
char* Room_Particles::m_apszAnimationNodes[PTROOM_EMITTER_COUNT] = {
        "node_anim_sparkmachine",   //PTROOM_EMITTER_SPARK1,
        "",                         //PTROOM_EMITTER_SPARK2,
        "node_anim_steam01",        //PTROOM_EMITTER_STEAM,
        "",                         //PTROOM_EMITTER_COMPUTER1,
        "",                         //PTROOM_EMITTER_COMPUTER2,
        "node_anim_box",            //PTROOM_EMITTER_BUTTERFLY
        "node_anim_brainjar",       //PTROOM_EMITTER_BRAIN
        "",                         //PTROOM_EMITTER_BRAIN2
    };
// Emitter controller parent nodes
char* Room_Particles::m_apszEmitterControllerNodes[PTROOM_EMITTER_COUNT] = {
        "1spark01",                 //PTROOM_EMITTER_SPARK1,
        "1spark02",                 //PTROOM_EMITTER_SPARK2,
        "steam",                    //PTROOM_EMITTER_STEAM,
        "2spark03",                 //PTROOM_EMITTER_COMPUTER1,
        "2spark04",                 //PTROOM_EMITTER_COMPUTER2,
        "ButterflySpray01",         //PTROOM_EMITTER_BUTTERFLY
        "bubble_spray01",           //PTROOM_EMITTER_BRAIN
        "bubble_spray02",           //PTROOM_EMITTER_BRAIN2
    };
char* Room_Particles::ms_pkJarSequenceFile = "PTROOM\\FULLSPIN.KF";

#if !defined(NO_SOUND)
char* Room_Particles::ms_apszSoundFiles[PTROOM_SOUNDS_COUNT] = {
        "SOUNDS/PLAN_ARC.WAV",      //PTROOM_SOUNDS_SPARK
        "SOUNDS/BOILING.WAV",       //PTROOM_SOUNDS_STEAM
        "SOUNDS/FIRE.WAV",          //PTROOM_SOUNDS_FIRE
        "SOUNDS/BRAIN.WAV"          //PTROOM_SOUNDS_BRAIN
    };
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Particles::Room_Particles(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_PARTICLES)
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
    {
        m_aspEmitterPlacementNodes[ui] = 0;
        m_aspEmitterControllers[ui] = 0;
    }

    m_pkJarController = 0;

#if !defined(NO_SOUND)
    m_uiSoundCount = PTROOM_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Particles::~Room_Particles()
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
    {
        m_aspEmitterPlacementNodes[ui] = 0;
        m_aspEmitterControllers[ui] = 0;
    }

    // Since this is attached to the node it is passed on creation, it will
    // be deleted by the shutdown of that node.
    m_pkJarController = 0;
}
//---------------------------------------------------------------------------
Room* Room_Particles::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_PARTICLES);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_Particles* pkRoom_Particles = new Room_Particles(
        Room::ROOM_TYPE_PARTICLES);
    if (!pkRoom_Particles)
        return 0;

    pkRoom_Particles->SetName(pszName);

    pkRoom = (Room*)pkRoom_Particles;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Particles::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);
    if (!bResult)
        return false;

    // Setup the emitter effects
    // First, find the placement nodes
    if (!FindEmitterPlacementNodes())
        return false;

    // Grab the animation nodes...
    if (!FindAnimationNodes(PTROOM_EMITTER_COUNT, m_apszAnimationNodes,
        true, false, false))
    {
        return false;
    }

    // Grab the particle system controllers
    if (!FindEmitters())
        return false;

    // Create the Sounds
    CreateSounds();

    return bResult;
}
//---------------------------------------------------------------------------
bool Room_Particles::PostPrecacheProcess(void)
{
    Room_SingleDoor::PostPrecacheProcess();

    StartAllEmitters(0.0f);

    if (!ActivateJar())
        return false;

    return true;
}
//---------------------------------------------------------------------------
int Room_Particles::PreUpdateRoom(float fTime)
{
    CheckPeriodSounds(fTime);
    return 0;
}
//---------------------------------------------------------------------------
bool Room_Particles::StartEmitter(ParticleEffect eEffect, float fTime)
{
    if (eEffect >= PTROOM_EMITTER_COUNT)
        return false;


    if (eEffect != PTROOM_EMITTER_BRAIN)
    {
        if (m_pspAnimationNodes[eEffect])
        {
            MadLabUtils::ResetAnimation(
                m_pspAnimationNodes[eEffect], true, false);
            NiTimeController::StartAnimations(
                m_pspAnimationNodes[eEffect], fTime);
        }
    }

    if (m_aspEmitterControllers[eEffect])
        m_aspEmitterControllers[eEffect]->Start(fTime);
    if (eEffect == PTROOM_EMITTER_SPARK1)
    {
        if (m_aspEmitterControllers[eEffect + 1])
            m_aspEmitterControllers[eEffect + 1]->Start(fTime);
    }
    else
    if (eEffect == PTROOM_EMITTER_BRAIN)
    {
        if (m_aspEmitterControllers[eEffect + 1])
            m_aspEmitterControllers[eEffect + 1]->Start(fTime);
    }

    return true;
}
//---------------------------------------------------------------------------
bool Room_Particles::StopEmitter(ParticleEffect eEffect)
{
    if (eEffect >= PTROOM_EMITTER_COUNT)
        return false;

    if (m_pspAnimationNodes[eEffect])
    {
        MadLabUtils::ResetAnimation(m_pspAnimationNodes[eEffect],
            true, false);
        NiTimeController::StopAnimations(m_pspAnimationNodes[eEffect]);
    }

    if (m_aspEmitterControllers[eEffect])
        m_aspEmitterControllers[eEffect]->Stop();
    if (eEffect == PTROOM_EMITTER_SPARK1)
    {
        if (m_aspEmitterControllers[eEffect + 1])
            m_aspEmitterControllers[eEffect + 1]->Stop();
    }
    else
    if (eEffect == PTROOM_EMITTER_BRAIN)
    {
        if (m_aspEmitterControllers[eEffect + 1])
            m_aspEmitterControllers[eEffect + 1]->Stop();
    }

    return true;
}
//---------------------------------------------------------------------------
bool Room_Particles::StartAllEmitters(float fTime)
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
        StartEmitter((ParticleEffect)ui, fTime);

    return true;
}
//---------------------------------------------------------------------------
bool Room_Particles::StopAllEmitters(void)
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
        StopEmitter((ParticleEffect)ui);

    return true;
}
//---------------------------------------------------------------------------
bool Room_Particles::FindEmitterPlacementNodes(void)
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
    {
        if ((m_apszEmitterPlacementNodes[ui]) &&
            (strcmp(m_apszEmitterPlacementNodes[ui], "")))
        {
            m_aspEmitterPlacementNodes[ui] = (NiNode*)
                m_spNode_Root->GetObjectByName(
                    m_apszEmitterPlacementNodes[ui]);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool Room_Particles::FindEmitters(void)
{
    unsigned int ui;
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
    {
        if ((m_apszEmitterControllerNodes[ui]) &&
            (strcmp(m_apszEmitterControllerNodes[ui], "")))
        {
            NiNode* pkNode = (NiNode*)m_spNode_Root->GetObjectByName(
                m_apszEmitterControllerNodes[ui]);

            if (pkNode)
            {
                NiParticleSystem* pkParticles = 
                    (NiParticleSystem*)pkNode->GetObjectByName("SuperSpray");
                if (pkParticles)
                {
                    NiTimeController* pkCtrl;
                    for (pkCtrl = pkParticles->GetControllers(); 
                        pkCtrl != NULL; pkCtrl = pkCtrl->GetNext())
                    {
                        if (NiIsExactKindOf(NiPSysEmitterCtlr, pkCtrl))
                        {
                            m_aspEmitterControllers[ui] = 
                                (NiPSysEmitterCtlr*)pkCtrl;
                            m_aspEmitterControllers[ui]->Stop();
                            pkParticles->ResetParticleSystem();
                        }
                    }
                }
            }
        }
    }

    // Start the emitters
    float fTime = MadLab::GetMadLab()->GetAccumTime();
    for (ui = 0; ui < PTROOM_EMITTER_COUNT; ui++)
        StartEmitter((ParticleEffect)ui, fTime);

    return true;
}
//---------------------------------------------------------------------------
void Room_Particles::CreateSounds()
{
#if !defined(NO_SOUND)
    // Create the pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    // Determine the next time to play the spark
    float fCycleTime = 
        ((m_aspEmitterControllers[PTROOM_EMITTER_SPARK1]->GetEndKeyTime() -
        m_aspEmitterControllers[PTROOM_EMITTER_SPARK1]->GetBeginKeyTime()) / 
        3.0f);

    float fAccumTime = MadLab::GetMadLab()->GetAccumTime();
    float fCurrentCycle = fAccumTime / fCycleTime;
    int iWholeCycle = (int)fCurrentCycle;
    float fFractionFinished = fCurrentCycle - (float)iWholeCycle;
    float fFractionRemaining = 1.0f - fFractionFinished;

    NiBoolInterpolator* pkActiveInterp = m_aspEmitterControllers[
        PTROOM_EMITTER_SPARK1]->GetEmitterActiveInterpolator();
    assert(pkActiveInterp);
    unsigned int uiNumActiveKeys;
    NiBoolKey::KeyType eKeyType;
    unsigned char ucKeySize;
    NiBoolKey* pkActiveKeys = pkActiveInterp->GetKeys(uiNumActiveKeys,
        eKeyType, ucKeySize);
    float fStartTime = 0.0f;
    for (unsigned int uiKey = 0; uiKey < uiNumActiveKeys; uiKey++)
    {
        if (pkActiveKeys->GetKeyAt(uiKey, ucKeySize)->GetBool())
        {
            fStartTime = pkActiveKeys->GetKeyAt(uiKey, ucKeySize)->GetTime();
            break;
        }
    }
    m_fNextSparkTime = fAccumTime + (fFractionRemaining * fCycleTime) + 
        fStartTime;

    NiNode* pNode = (NiNode*)m_spNode_Root->GetObjectByName(
        "spark-dynamic light");
    NiPointLight* pLight = (NiPointLight*)pNode->GetAt(0);

    NiNode* pkNode;

    for (unsigned int ui = 0; ui < PTROOM_SOUNDS_COUNT; ui++)
    {
        int iLoopCount = NiAudioSource::LOOP_INFINITE;

        switch (ui)
        {
        case PTROOM_SOUNDS_SPARK:
            pkNode = m_aspEmitterPlacementNodes[PTROOM_EMITTER_SPARK1];
            iLoopCount = 1;
            break;
        case PTROOM_SOUNDS_STEAM:
            pkNode = m_aspEmitterPlacementNodes[PTROOM_EMITTER_STEAM];
            break;
//        case PTROOM_SOUNDS_FIRE:
//            pkNode = m_aspEmitterPlacementNodes[PTROOM_EMITTER_FIRE];
            break;
        case PTROOM_SOUNDS_BRAIN:
            pkNode = m_aspEmitterPlacementNodes[PTROOM_EMITTER_BRAIN];
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(
            NiAudioSource::TYPE_3D,
            ms_apszSoundFiles[ui], pkNode, false, 1.0f, 10.0f, 
            1000.0f, 10.0f, iLoopCount);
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
void Room_Particles::PlayAllSounds()
{
#if !defined(NO_SOUND)
    // The SPARK is periodic... don't just start it!
    // That is why we have to override the default behavior.
    PlaySound(PTROOM_SOUNDS_STEAM);
//    PlaySound(PTROOM_SOUNDS_FIRE);
    PlaySound(PTROOM_SOUNDS_BRAIN);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Particles::CheckPeriodSounds(float fTime)
{
#if !defined(NO_SOUND)
    if(m_fNextSparkTime <= fTime)
    {
        PlaySound(PTROOM_SOUNDS_SPARK);

        NiPSysEmitterCtlr* pkPSController = 
            m_aspEmitterControllers[PTROOM_EMITTER_SPARK1];
        
        m_fNextSparkTime += ((pkPSController->GetEndKeyTime() -
            pkPSController->GetBeginKeyTime()) / 3.0f);
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
bool Room_Particles::ActivateJar(void)
{   
    NiNode* pkNode = m_spNode_Center;
    m_pkJarController = new NiControllerManager(pkNode);
    
    NiControllerSequence* pkSequence = m_pkJarController->AddSequenceFromFile(
        NiApplication::ConvertMediaFilename(ms_pkJarSequenceFile), 0);

    if (!pkSequence)
    {
        NiMessageBox("File does not contain a sequence at 0.","Error");
        return false;
    }

    m_pkJarController->ActivateSequence(pkSequence);
    return true;
}
//---------------------------------------------------------------------------
