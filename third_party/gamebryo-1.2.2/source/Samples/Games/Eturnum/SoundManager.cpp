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

#include "SoundManager.h"

#if defined(NO_SOUND)
// Stub out all functions
//---------------------------------------------------------------------------
SoundManager::SoundManager()
{
    /* */
}
//---------------------------------------------------------------------------
SoundManager::~SoundManager() 
{
    float f = 1.0f;
    /* */
}
//---------------------------------------------------------------------------
NiAVObject* SoundManager::GetListener()
{
    return 0;
}
//---------------------------------------------------------------------------
void SoundManager::Update(float fTime)
{
    /* */
}
//---------------------------------------------------------------------------
bool SoundManager::Initialize()
{
    return true;
}
//---------------------------------------------------------------------------
void SoundManager::ToggleSounds()
{
    /* */
}
//---------------------------------------------------------------------------
void SoundManager::PlayAmbientSound()
{
    /* */
}
//---------------------------------------------------------------------------
void SoundManager::RewindAmbientSound()
{
}
//---------------------------------------------------------------------------
void SoundManager::SetAmbientGain(float fGain)
{
}
//---------------------------------------------------------------------------

#else // NO_SOUND

#include <SoundSystemSpecificInitialization.h>
#include <NiApplication.h>
#include <NiAudio.h>

//---------------------------------------------------------------------------
SoundManager::SoundManager() :
    m_pkAmbientSound(NULL)
{
}
//---------------------------------------------------------------------------
SoundManager::~SoundManager() 
{
    delete m_pkAmbientSound;

    // Shutdown the Sound System
    NiAudioSystem::GetAudioSystem()->Shutdown();
}
//---------------------------------------------------------------------------
NiAVObject* SoundManager::GetListener()
{
    return NiAudioSystem::GetAudioSystem()->GetListener();
}
//---------------------------------------------------------------------------
void SoundManager::Update(float fTime)
{
    //
    // Click the sound system.  'True' parameter indicates
    // that all sources should be updated.
    //
    NiAudioSystem::GetAudioSystem()->Click(fTime, true);
}
//---------------------------------------------------------------------------
bool SoundManager::Initialize()
{
    //
    // Start the sound system
    //
    if (!SoundSystemSpecificInitialization())
        return false;

    NiAudioSystem* pkSS = NiAudioSystem::GetAudioSystem();
    pkSS->SetBestSpeakerTypeAvailable();
    
    // Create the background music
    m_pkAmbientSound =
        pkSS->CreateSource(NiAudioSource::TYPE_AMBIENT);
    m_pkAmbientSound->SetFilename(
        NiApplication::ConvertMediaFilename(
            "Sound/Eturnum.mp3"));
    
    m_pkAmbientSound->SetStreamed(true);
    m_pkAmbientSound->Load();
    
    m_pkAmbientSound->SetGain(1.0f);
    m_pkAmbientSound->SetLoopCount(NiAudioSource::LOOP_INFINITE);
    m_pkAmbientSound->Update(0.0f);

    // Update the sound system for all of the sounds
    pkSS->Click(0.0f, true);

    return true;
}
//---------------------------------------------------------------------------
void SoundManager::ToggleSounds()
{
    assert(m_pkAmbientSound);

    NiAudioSource::Status eStatus = m_pkAmbientSound->GetStatus();
    if (eStatus == NiAudioSource::PLAYING)
        m_pkAmbientSound->Stop();
    else // if (eStatus == NiAudioSource::STOPPED)
        m_pkAmbientSound->Play();
}
//---------------------------------------------------------------------------
void SoundManager::PlayAmbientSound()
{
    assert(m_pkAmbientSound);
    m_pkAmbientSound->Play();
}
//---------------------------------------------------------------------------
void SoundManager::RewindAmbientSound()
{
    m_pkAmbientSound->Rewind();
}
//---------------------------------------------------------------------------
void SoundManager::SetAmbientGain(float fGain)
{
    m_pkAmbientSound->SetGain(fGain);
}
//---------------------------------------------------------------------------
#endif // NO_SOUND
