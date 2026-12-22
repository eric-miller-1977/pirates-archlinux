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
#include "Room_Sound.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "MadLabUtils.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
// Animation node names
char* Room_Sound::m_apszAnimationNodes[RMSOUND_ANIMNODE_COUNT] = {
        "node_sound_boogie-man",        //RMSOUND_ANIMNODE_BOGGIELIGHT
        "node_anim_spark",              //RMSOUND_ANIMNODE_SPARK,
        "node_anim_phonograph"          //RMSOUND_ANIMNODE_PHONOGRAPH
    };

#if !defined(NO_SOUND)
char* Room_Sound::ms_apszSoundFiles[RMSOUND_SOUNDS_COUNT] = {
        "SOUNDS/WINDOW.WAV",            //RMSOUND_SOUNDS_WINDOW
        "SOUNDS/PLAN_ARC.WAV",          //RMSOUND_SOUNDS_JACOBSLADDER
        "SOUNDS/SAN.WAV"                //RMSOUND_SOUNDS_PHONOGRAPH
    };
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_Sound::Room_Sound(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_SOUND)
{
    // Safety check
    assert((int) RMSOUND_ANIMNODE_COUNT == (int) RMSOUND_SOUNDS_COUNT);

#if !defined(NO_SOUND)
    m_uiSoundCount = RMSOUND_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_Sound::~Room_Sound()
{
    /***/
}
//---------------------------------------------------------------------------
Room* Room_Sound::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_SOUND);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_Sound* pkRoom_Sound = new Room_Sound(Room::ROOM_TYPE_SOUND);
    if (!pkRoom_Sound)
        return 0;

    pkRoom_Sound->SetName(pszName);

    pkRoom = (Room*)pkRoom_Sound;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_Sound::Initialize(NiRenderer* pkRenderer)
{
    if (!Room_SingleDoor::Initialize(pkRenderer))
        return false;

    // Grab the animation nodes...
    // Grab the animation nodes...
    if (!FindAnimationNodes(RMSOUND_ANIMNODE_COUNT, m_apszAnimationNodes,
        true, false, true))
    {
        return false;
    }

#if !defined(NO_SOUND)
    // Create the sounds
    m_uiSoundCount = RMSOUND_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
    CreateSounds();
    PlayAllSounds();

    return true;
}
//---------------------------------------------------------------------------
void Room_Sound::CreateSounds()
{
#if !defined(NO_SOUND)
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    NiPoint3 kPtTranslate = NiPoint3(-200.0f, 0.0f, 0.0f);

    NiPoint3* pkTempTrans;
    NiNode* pkNode;

    for (unsigned int ui = 0; ui < RMSOUND_SOUNDS_COUNT; ui++)
    {
        pkTempTrans = 0;

        switch (ui)
        {
        case RMSOUND_SOUNDS_WINDOW:
            pkTempTrans = &kPtTranslate;
            pkNode = m_pspAnimationNodes[RMSOUND_ANIMNODE_BOGGIELIGHT];
            break;
        case RMSOUND_SOUNDS_JACOBSLADDER:
            pkNode = m_pspAnimationNodes[RMSOUND_ANIMNODE_SPARK];
            break;
        case RMSOUND_SOUNDS_PHONOGRAPH:
            pkNode = m_pspAnimationNodes[RMSOUND_ANIMNODE_PHONOGRAPH];
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(
            NiAudioSource::TYPE_3D,
            ms_apszSoundFiles[ui], pkNode, false, 1.0f, 100.0f, 
            1500.0f, 40.0f, NiAudioSource::LOOP_INFINITE, pkTempTrans);
    }

    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------

