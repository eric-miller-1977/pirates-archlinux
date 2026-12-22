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
#include "Room_Mirror.h"
#include "Rooms_Hub/Room_Hub.h"
#include "RoomManager.h"
#include "MadLab.h"
#include "MadLabUtils.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>
#include <NiControllerManager.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

#define ANIMATION_REPEAT 4.0f

char* Room_Mirror::ms_pBoyModelFilename = "MIRROR\\FBSETUP.NIF";
char* Room_Mirror::ms_pGhostModelFilename = "MIRROR\\GHOST.NIF";
char* Room_Mirror::m_apszBoyModelAnimationFilenames[RMMIRROR_BOYANIM_COUNT] =
    {
        "MIRROR\\FBRR.KF"
    };
//---------------------------------------------------------------------------
// Animation node names
char* Room_Mirror::m_apszAnimationNodes[RMMIRROR_ANIMNODE_COUNT] = {
        ""
    };

//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
// Sound file names
char* Room_Mirror::ms_apszSoundFiles[RMMIRROR_SOUNDS_COUNT] = {
        "SOUNDS/FOOTSTEP.WAV",      //RMMIRROR_SOUNDS_FOOTSTEPS
        "SOUNDS/SCREAM.WAV",        //RMMIRROR_SOUNDS_SCREAM
        "SOUNDS/SCREAM2.WAV",       //RMMIRROR_SOUNDS_SCREAM2
        "SOUNDS/RUN.WAV",           //RMMIRROR_SOUNDS_RUN
    };
#endif  //#if !defined(NO_SOUND)
//---------------------------------------------------------------------------
Room_Mirror::Room_Mirror(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_MIRROR)
{
    m_pkMirror = 0;
    m_spBoy = 0;

#if !defined(NO_SOUND)
    m_uiSoundCount = RMMIRROR_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
    m_fBoyNextPlayTime = 0.0f;
    m_fGhostNextPlayTime = 0.0f;
}
//---------------------------------------------------------------------------
Room_Mirror::~Room_Mirror()
{
    delete m_pkMirror;
    m_pkMirror = 0;
    m_spMirror = 0;
    m_spGhost = 0;
    m_spBoy = 0;
}
//---------------------------------------------------------------------------
Room* Room_Mirror::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_MIRROR);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_Mirror* pkRoom_Mirror = new Room_Mirror(Room::ROOM_TYPE_MIRROR);
    if (!pkRoom_Mirror)
        return 0;

    pkRoom_Mirror->SetName(pszName);

    pkRoom = (Room*)pkRoom_Mirror;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Mirror::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);
    if (!bResult)
        return false;

    // Grab the animation nodes...
    if (!FindAnimationNodes(RMMIRROR_ANIMNODE_COUNT, m_apszAnimationNodes,
        true, false, true))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool Room_Mirror::PrePrecacheProcess(void)
{
    Room_SingleDoor::PrePrecacheProcess();

    if (!CreateBoy())
        return false;
    if (!CreateGhost())
        return false;
    if (!CreateMirror())
        return false;

    CreateSounds();
    return true;
}
//---------------------------------------------------------------------------
int Room_Mirror::PreUpdateRoom(float fTime)
{
    if (m_spBoy)
    {
        if (m_iCurrentSequence != -1 && RMMIRROR_BOYANIM_COUNT > 1)
        {
            float fDeltaTime = fTime - m_fTimeSequenceStarted;

            if (fDeltaTime >= (ANIMATION_REPEAT * 
                m_afSequenceDurations[m_iCurrentSequence]))
            {
                m_pkManager->DeactivateSequence(m_apSequences[m_iCurrentSequence]);
                m_iCurrentSequence++;
                if (m_iCurrentSequence >= RMMIRROR_BOYANIM_COUNT)
                    m_iCurrentSequence = 0;

                m_pkManager->ActivateSequence(m_apSequences[m_iCurrentSequence]);
                m_fTimeSequenceStarted = fTime;
            }
        }
        else if (RMMIRROR_BOYANIM_COUNT > 0)
        {
            m_iCurrentSequence = 0;
            m_pkManager->ActivateSequence(m_apSequences[m_iCurrentSequence]);
            m_fTimeSequenceStarted = fTime;
        }
    }

    // Update the ghost
    if (m_pkMirror)
    {
        if (m_spGhost)
            m_spGhost->Update(fTime);
    }

    // Check for starting sounds
    CheckPeriodSounds(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int Room_Mirror::UpdateRoom(float fTime)
{
    int iRet = Room_SingleDoor::UpdateRoom(fTime);

    if (m_pkMirror)
    {
        if (m_spGhost)
            m_spGhost->SetAppCulled(false);

        NiCamera* pkCamera = MadLab::GetMadLab()->GetCamera();

        // Hide the mirror itself
        m_spMirror->SetAppCulled(true);
        m_spMirror->UpdateProperties();

        m_pkMirror->Update(pkCamera);

        // Show the mirror again
        m_spMirror->SetAppCulled(false);
        m_spMirror->UpdateProperties();

        if (m_spGhost)
            m_spGhost->SetAppCulled(true);
    }

    return iRet;
}
//---------------------------------------------------------------------------
bool Room_Mirror::CreateMirror(void)
{
    NiRenderer* pkRenderer = MadLab::GetMadLab()->GetRenderer();

    // Grab the mirror node
    m_spMirror = (NiNode*)m_spNode_Root->GetObjectByName("node_mirror");
    if (!m_spMirror)
        return false;

    // Create the mirror texture
    m_pkMirror = new MirrorTexture(pkRenderer, m_spNode_Root);
    if (!m_pkMirror)
        return false;

    // Find the mirror geometry in the scene, and attach the texture
    NiNode* pkMirrorNode = (NiNode*)m_spMirror->GetObjectByName(
        "mirror portal01");
    if (!pkMirrorNode)
        return false;

    NiGeometry* pkMirrorGeom = (NiGeometry*)pkMirrorNode->GetObjectByName(
        "Editable Mesh");
    if (!pkMirrorGeom)
        return false;

    // Set the texture
    NiTexturingProperty* pkTP = (NiTexturingProperty*)pkMirrorGeom->
        GetProperty(NiProperty::TEXTURING);
    if (!pkTP)
        return false;

    pkTP->SetBaseTexture(m_pkMirror->GetImage());
       
    NiPoint3 kMirrorCenter = m_spMirror->GetWorldTranslate();
    NiMatrix3 kMirrorCenterRotate = m_spMirror->GetWorldRotate();

    // Set the mirror plane
    m_pkMirror->SetPlane(kMirrorCenter, 
        kMirrorCenterRotate * NiPoint3::UNIT_Z, 
        kMirrorCenterRotate * NiPoint3::UNIT_Y, 128.0f, 64.0f);

    return true;
}
//---------------------------------------------------------------------------
bool Room_Mirror::CreateBoy(void)
{
    // Load character from file
    NiStream stream;

    assert(RMMIRROR_BOYANIM_COUNT > 0);

    if (! stream.Load(NiApplication::ConvertMediaFilename(ms_pBoyModelFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return false;
    }

    assert(stream.GetObjectCount() > 0);
    
    // Find root of scene graph and the animated camera
    NiObject* pObject = stream.GetObjectAt(0);

    NiNode* pkBoyAttachmentNode = (NiNode*)
        m_spNode_Center->GetObjectByName("BoyInsertionPoint");

    if (! pkBoyAttachmentNode)
        return false;

    if (NiIsKindOf(NiNode, pObject))
    {
        // Set first node as root
        m_spBoy = (NiNode*)pObject;
        m_spBoy->Update(0.0f);
        float fRadius = m_spBoy->GetWorldBound().GetRadius();
        float fRoomRadius = m_spNode_Root->GetWorldBound().GetRadius();
        float fScale = (0.15f * fRoomRadius)/fRadius;
        m_spBoy->SetScale(fScale);
        NiObject* pkTempBoyRoot = m_spBoy->GetObjectByName("Bip01");
        NiNode* pkBoyRoot = NULL;

        if (NiIsKindOf(NiNode, pkTempBoyRoot))
        {
            pkBoyRoot = (NiNode*) pkTempBoyRoot;
        }
        else
        {
            NiMessageBox("Didn't find a node named Bip01.","Error");
            return false;
        }

        m_pkManager = new NiControllerManager(pkBoyRoot, true);
        memset(m_apSequences, 0,  sizeof(NiControllerSequence*)*RMMIRROR_BOYANIM_COUNT);
        m_iCurrentSequence = -1;

        for(unsigned int ui = 0; ui < RMMIRROR_BOYANIM_COUNT; ui++)
        {
            char* fname = m_apszBoyModelAnimationFilenames[ui];
            NiControllerSequence* pkSequence =
                m_pkManager->AddSequenceFromFile(
                NiApplication::ConvertMediaFilename(fname), 0);

            if (!pkSequence)
            {
                NiMessageBox("File does not contain a sequence at 0.","Error");
                return false;
            }

            m_apSequences[ui] = pkSequence;
            float fStart = pkSequence->GetBeginKeyTime() ;
            float fFinish = pkSequence->GetEndKeyTime() ;
            m_afSequenceDurations[ui] = fFinish - fStart;
        }
        m_spBoy->Update(0.0f);
        m_spBoy->UpdateProperties();
        m_spBoy->UpdateEffects();

        assert(m_pkManager->GetCumulativeAnimations() == true);
        pkBoyAttachmentNode->AttachChild(m_spBoy);
        return true;
    }
    
    return false;
    
}
//---------------------------------------------------------------------------

bool Room_Mirror::CreateGhost(void)
{
    NiObject* pkTempBoyRoot = m_spBoy->GetObjectByName("Bip01");
    NiNode* pkBoyRoot = NULL;
    if (NiIsKindOf(NiNode, pkTempBoyRoot))
    {
        pkBoyRoot = (NiNode*) pkTempBoyRoot;
    }
    else
    {
        NiMessageBox("Didn't find a node named Bip01.","Error");
        return false;
    }

    // Load character from file
    NiStream stream;
    if (! stream.Load(NiApplication::ConvertMediaFilename(ms_pGhostModelFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return false;
    }

    assert(stream.GetObjectCount() > 0);
    
    // Find root of scene graph and the animated camera
    NiObject* pObject = stream.GetObjectAt(0);

    if (NiIsKindOf(NiNode, pObject))
    {
        m_spGhost = (NiNode*) pObject;
        m_spGhost->Update(0.0f);
        m_spGhost->UpdateProperties();
        m_spGhost->UpdateEffects();

        float fRadius = m_spGhost->GetWorldBound().GetRadius();
        float fBoyRadius = m_spBoy->GetWorldBound().GetRadius();
        float fScale = (fRadius/fBoyRadius)*0.33f;
        m_spGhost->SetScale(fScale);
        m_spGhost->SetTranslate(NiPoint3(0.0f, 2.0f*fScale*fRadius, 1.33f*fScale*fRadius));
        ActivateTimeControllers(m_spGhost);
        pkBoyRoot->AttachChild(m_spGhost);
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------

void Room_Mirror::ActivateTimeControllers(NiAVObject* pkObj)
{
    NiTimeController* pkController = pkObj->GetControllers();
    
    while(pkController)
    {
        pkController->Start(0.0f);
        pkController = pkController->GetNext();
    }

    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*) pkObj;

        for(unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
                ActivateTimeControllers(pkChild);
        }
    }

}
//---------------------------------------------------------------------------
void Room_Mirror::CreateSounds()
{
#if !defined(NO_SOUND)
    // Initialize the sound pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    unsigned int uiType = NiAudioSource::TYPE_3D;
    float fMaxDistance = 1500.0f;
    int iLoopCount = 1;

    float fGain;
    float fMinDistance;
    float fReferenceDistance;
    NiNode* pkNode;

    for (unsigned int ui = 0; ui < RMMIRROR_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
        case RMMIRROR_SOUNDS_FOOTSTEPS:
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.5f;
            fMinDistance = 25.0f;
            fReferenceDistance = 25.0f;
            pkNode = m_spBoy;
            break;
        case RMMIRROR_SOUNDS_SCREAM:
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fReferenceDistance = 100.0f;
            pkNode = m_spBoy;
            break;
        case RMMIRROR_SOUNDS_SCREAM2:
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fReferenceDistance = 100.0f;
            pkNode = m_spBoy;
            break;
        case RMMIRROR_SOUNDS_RUN:
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 100.0f;
            fReferenceDistance = 100.0f;
            pkNode = m_spGhost;
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(
            NiAudioSource::TYPE_3D,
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
void Room_Mirror::PlayAllSounds()
{
#if !defined(NO_SOUND)
    // Only play the footsteps
    PlaySound(RMMIRROR_SOUNDS_FOOTSTEPS);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Mirror::CheckPeriodSounds(float fTime)
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds)
        return;

    if (!m_ppkSounds[RMMIRROR_SOUNDS_FOOTSTEPS])
        return;

    if (m_fBoyNextPlayTime < fTime)
    {
        // Choose between the two screams
        if (NiUnitRandom() <= 0.5)
            PlaySound(RMMIRROR_SOUNDS_SCREAM);
        else
            PlaySound(RMMIRROR_SOUNDS_SCREAM2);
        m_fBoyNextPlayTime = fTime + 5.0f + (5.0f * NiUnitRandom());
    }

    if (m_fGhostNextPlayTime < fTime)
    {
        PlaySound(RMMIRROR_SOUNDS_RUN);
        m_fGhostNextPlayTime = fTime + 15.0f + (10.0f * NiUnitRandom());
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
