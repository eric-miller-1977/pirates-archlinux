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
#include "Room_Balcony.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
// Animation node names
char* Room_Balcony::m_apszAnimationNodes[RMBALCONY_ANIMNODE_COUNT] = {
        "node_anim_weathermachine",     //RMBALCONY_ANIMNODE_WEATHERMACHINE
    };

//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
// Animation node names
char* Room_Balcony::ms_apszSoundFiles[RMBALCONY_SOUNDS_COUNT] = {
    "SOUNDS/WIND_IN.WAV",       //RMBALCONY_SOUNDS_WIND_INSIDE
    "SOUNDS/WIND_OUT.WAV",      //RMBALCONY_SOUNDS_WIND_LEFT
    "SOUNDS/WIND_OUT.WAV",      //RMBALCONY_SOUNDS_WIND_RIGHT
    "SOUNDS/THUNDER.WAV",       //RMBALCONY_SOUNDS_THUNDER
    "SOUNDS/RAIN.WAV",          //RMBALCONY_SOUNDS_RAIN_LEFT
    "SOUNDS/RAIN.WAV"           //RMBALCONY_SOUNDS_RAIN_RIGHT
};
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Balcony::Room_Balcony(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_BALCONY)
{
    m_fFogDepth = 1.1f;
    m_eFogFcn = NiFogProperty::FOG_Z_LINEAR;
    m_spFog = 0;
    m_pkCameraControllerTranslate = NULL;

#if !defined(NO_SOUND)
    m_uiSoundCount = RMBALCONY_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Balcony::~Room_Balcony()
{
    NiNode* pkSkyDome = ms_spRoomManager->GetSkyDome();
    if (pkSkyDome)
    {
        pkSkyDome->DetachProperty(m_spFog);
        pkSkyDome->UpdateProperties();
    }

    m_spFog = 0;
}
//---------------------------------------------------------------------------
Room* Room_Balcony::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_BALCONY);

    // Bring up the sky dome
    ms_spRoomManager->EnableSkyDome(true);

    Room* pkRoom = 0;

    Room_Balcony* pkRoom_Balcony = new Room_Balcony(Room::ROOM_TYPE_BALCONY);
    if (!pkRoom_Balcony)
        return 0;

    pkRoom_Balcony->SetName(pszName);

    pkRoom = (Room*)pkRoom_Balcony;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Balcony::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);
    if (!bResult)
        return false;

    // Grab the animation nodes...
    if (!FindAnimationNodes(RMBALCONY_ANIMNODE_COUNT, m_apszAnimationNodes,
        true, false, true))
    {
        return false;
    }

    if (!CreateFog())
        return false;

    CreateSounds();

    // Find the Distance from the door to the door to the balcony
    NiPoint3 kDoorWorld = m_spNode_Door->GetWorldTranslate();
    NiPoint3 kBalconyDoorWorld = 
        ((NiNode*)GetCenterNode()->GetObjectByName(
            "door frame11"))->GetWorldTranslate();
    NiPoint3 kDistance = kDoorWorld - kBalconyDoorWorld;
    m_fSqrDistanceToBalcony = kDistance.SqrLength();

    m_pkCameraControllerTranslate = 
        MadLab::GetMadLab()->GetCameraController()->GetTranslateNode();

    float fAccumTime = MadLab::GetMadLab()->GetAccumTime();
    m_fNextThunderTime = fAccumTime + 5.0f + (30.0f * NiUnitRandom());
    return true;
}
//---------------------------------------------------------------------------
bool Room_Balcony::PrePrecacheProcess(void)
{
    Room_SingleDoor::PrePrecacheProcess();
    NiNode* pkSkyDome = ms_spRoomManager->GetSkyDome();
    if (pkSkyDome)
    {
        pkSkyDome->UpdateProperties();
        pkSkyDome->UpdateEffects();
    }

    m_spNode_Root->UpdateProperties();
    m_spNode_Root->UpdateEffects();

    return true;
}
//---------------------------------------------------------------------------
int Room_Balcony::UpdateRoom(float fTime)
{
    Room_SingleDoor::UpdateRoom(fTime);

    CheckBalconyWindSound();
    CheckPeriodSounds(fTime);

    return 0;
}
//---------------------------------------------------------------------------
bool Room_Balcony::CreateFog(void)
{
    // Release it... just in case?
    m_spFog = 0;

    // Create the fog
    m_spFog = new NiFogProperty;
    m_spFog->SetFog(true);
    m_spFog->SetDepth(m_fFogDepth);
    NiColor kColor = NiColor(0.2f, 0.2f, 1.0f);
    m_spFog->SetFogColor(kColor);
    m_spNode_Root->AttachProperty(m_spFog);

    NiNode* pkSkyDome = ms_spRoomManager->GetSkyDome();
    if (pkSkyDome)
    {
        pkSkyDome->AttachProperty(m_spFog);
        pkSkyDome->UpdateProperties();
    }

    return true;
}
//---------------------------------------------------------------------------
void Room_Balcony::OnEnterRoom(void)
{
    Room_SingleDoor::OnEnterRoom();
}
//---------------------------------------------------------------------------
void Room_Balcony::CreateSounds()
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

    for (unsigned int ui = 0; ui < RMBALCONY_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
        case RMBALCONY_SOUNDS_WIND_INSIDE:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName("doorframe");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.15f;
            fMinDistance = 1400.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1400.0f;
            break;
        case RMBALCONY_SOUNDS_WIND_LEFT:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName(
                "GutterPipe04");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.25f;
            fMinDistance = 1400.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1400.0f;
            break;
        case RMBALCONY_SOUNDS_WIND_RIGHT:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName(
                "GutterPipe02");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.25f;
            fMinDistance = 750.0f;
            fMaxDistance = 1000.0f;
            fReferenceDistance = 750.0f;
            break;
        case RMBALCONY_SOUNDS_THUNDER:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName(
                "node_anim_weathermachine");
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 2000.0f;
            fMaxDistance = 3000.0f;
            fReferenceDistance = 2000.0f;
            break;
        case RMBALCONY_SOUNDS_RAIN_LEFT:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName(
                "GutterPipe04");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 1400.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1400.0f;
            break;
        case RMBALCONY_SOUNDS_RAIN_RIGHT:
            pkNode = (NiNode*)GetCenterNode()->GetObjectByName(
                "GutterPipe02");
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 1.0f;
            fMinDistance = 1400.0f;
            fMaxDistance = 1500.0f;
            fReferenceDistance = 1400.0f;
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
void Room_Balcony::PlayAllSounds()
{
#if !defined(NO_SOUND)
    // Only play the inside wind sound, since we start inside the short
    // hallway.
    PlaySound(RMBALCONY_SOUNDS_WIND_INSIDE);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Balcony::CheckBalconyWindSound()
{
#if !defined(NO_SOUND)
    // Check to see if the Camera is near the balcony
    NiPoint3 kDoorWorld = m_spNode_Door->GetWorldTranslate();
    NiPoint3 kCameraWorld = m_pkCameraControllerTranslate->GetWorldTranslate();
    NiPoint3 kDistance = kDoorWorld - kCameraWorld;
    
    if (kDistance.SqrLength() >= m_fSqrDistanceToBalcony)
    {
        if (GetSoundStatus(RMBALCONY_SOUNDS_WIND_LEFT) != NiAudioSource::PLAYING)
        {
            PlaySound(RMBALCONY_SOUNDS_WIND_LEFT);
            PlaySound(RMBALCONY_SOUNDS_WIND_RIGHT);
            PlaySound(RMBALCONY_SOUNDS_RAIN_LEFT);
            PlaySound(RMBALCONY_SOUNDS_RAIN_RIGHT);
        }
    }
    else
    {
        StopSound(RMBALCONY_SOUNDS_WIND_LEFT);
        StopSound(RMBALCONY_SOUNDS_WIND_RIGHT);
        StopSound(RMBALCONY_SOUNDS_RAIN_LEFT);
        StopSound(RMBALCONY_SOUNDS_RAIN_RIGHT);
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_Balcony::CheckPeriodSounds(float fTime)
{
#if !defined(NO_SOUND)
    if (fTime >= m_fNextThunderTime)
    {
        if (!m_ppkSounds[RMBALCONY_SOUNDS_THUNDER])
            return;

        // Set the Thunder sound location
        float fX = NiSymmetricRandom() * 1000.0f;
        float fY = NiSymmetricRandom() * 1000.0f;
        
        
        m_ppkSounds[RMBALCONY_SOUNDS_THUNDER]->SetTranslate(
            NiPoint3(fX, fY, 0.0f));

        m_ppkSounds[RMBALCONY_SOUNDS_THUNDER]->Play();

        m_fNextThunderTime = fTime + 10.0f + (15.0f * NiUnitRandom());
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------

