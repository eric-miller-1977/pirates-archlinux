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

// Precompiled Header
#include "NiMilesAudioPCH.h"

#include "NiMilesAudioSystem.h"
#include "NiMilesSource.h"
#include <NiSystem.h>
#include <NiStopWatch.h>
#include <Mss.h>

NiImplementRTTI(NiMilesSource,NiAudioSource);

//---------------------------------------------------------------------------
NiMilesSource::NiMilesSource(unsigned int uiType) 
    : NiAudioSource(uiType)
{
    // Clear the provider
    m_pkProvider = 0;
    m_pvSource = 0;
    m_pvMemPtr = 0;

    // Initialize the status
    m_eDoneStatus = NOT_SET;

    // By default we want to Allow Sharing by default
    SetAllowSharing(true);
}
//---------------------------------------------------------------------------
NiMilesSource::~NiMilesSource()
{
    Unload();

    // Clear the provider
    m_pkProvider = 0;
}
//---------------------------------------------------------------------------
void NiMilesSource::Release()
{
    if (m_pvSource)
    {
        if (GetStreamed())
        {
            AIL_pause_stream((HSTREAM)m_pvSource, 1);
            AIL_close_stream((HSTREAM)m_pvSource);
        }
        else if (m_uiInitialType == TYPE_AMBIENT)
        {
            AIL_release_sample_handle((HSAMPLE)m_pvSource);
        }
        else    // must be 3D (default)
        {
            AIL_release_3D_sample_handle((H3DSAMPLE)m_pvSource);
        }
        
        m_pvSource = 0;
    }
}
//--------------------------------------------------------------------------- 
void NiMilesSource::SetAllowSharing(bool bAllowSharing)
{
    // Only change Allow Sharing when the sound isn't loaded
    assert(!GetLoaded());   

    // Only allow duplicate for non streamed
    if (GetStreamed())
        NiAudioSource::SetAllowSharing(false);
    else
        NiAudioSource::SetAllowSharing(bAllowSharing);
}
//--------------------------------------------------------------------------- 
void NiMilesSource::SetStreamed(bool bStream)
{
    // Only change Allow Sharing when the sound isn't loaded
    assert(!GetLoaded());   

    // Only allow Streamed for TYPE_AMBIENT
    if(GetType() != TYPE_AMBIENT)
        NiAudioSource::SetStreamed(false);
    else
    {
        NiAudioSource::SetStreamed(bStream);

            // Streamed sources can't share
        if (bStream)
            SetAllowSharing(false);
    }
}
//--------------------------------------------------------------------------- 
void NiMilesSource::SetFilename(const char* pcFilename)
{
    // Set the File name using the Default Provider with the Miles Sound System
    SetFilename(pcFilename, 
        NiMilesAudioSystem::GetAudioSystem()->GetDefaultProvider());
}
//--------------------------------------------------------------------------- 
void NiMilesSource::SetFilename(const char* pFilename, 
    NiProviderInfo* pProvider) 
{
    assert(pFilename);

    // First check to see if incoming filename is the same as the 
    // existing one.  If they are identical then, assuming the Source 
    // exists, the function can return.
    if (m_pcFilename)
    {
        if (!strcmp(m_pcFilename, pFilename))
        {
            if (m_pvSource)
                return;            
        }
        else
        {
            Unload();
        }
    }

    // New filename will require loading
    SetLoaded(false);

    delete [] m_pcFilename;
    delete [] m_pcLocalName;
    m_pcFilename = 0;
    m_pcLocalName = 0;

    m_pcFilename = new char[strlen(pFilename) + 1];
    assert(m_pcFilename);
    strcpy(m_pcFilename, pFilename);

    // Now set filename only that can be used as a second check 
    // for creating Sharing sources.
    char ext[NI_MAX_PATH];
    char fname[NI_MAX_PATH]; 
    char searchPath[NI_MAX_PATH]; 

    _splitpath(m_pcFilename, NULL, NULL, fname, ext);
    _makepath(searchPath, NULL, NULL, fname, ext);

    m_pcLocalName = new char[strlen(searchPath) + 1];
    assert(m_pcLocalName);
    strcpy(m_pcLocalName, searchPath);

    // set up provider for this source
    m_pkProvider = pProvider;

    // Reset the Done Status
    m_eDoneStatus = NOT_SET;
}
//--------------------------------------------------------------------------- 
bool NiMilesSource::Load() 
{
    // Returns false if data is invalid OR if data is already loaded
    if (GetLoaded())
    {
        NiOutputDebugString("Data already loaded\n");
        return false;
    }

    if (!m_pcFilename)
    {
        NiOutputDebugString("Invalid filename\n");
        return false;
    }

    // Reset the Done Status
    m_eDoneStatus = NOT_SET;

    // Handle Sharing loading
    NiMilesAudioSystem* pSound = NiMilesAudioSystem::GetAudioSystem();
        
    NiMilesSource* pDup = NULL;

    if (GetAllowSharing() && !GetStreamed())
    {
        pDup = pSound->FindDuplicateSource(this);        

        if (pDup && !pDup->GetStreamed())
        {
            m_pvMemPtr = pDup->GetFileImage();
            SetLoaded(true);
            return true;
        }
    }


    switch(m_uiInitialType)
    {
    case TYPE_3D:
        {
            void* pSData;
            void* pDData;
            S32   uiType;
            
            AILSOUNDINFO Info;
            S32 uiSize;
            
            uiSize=AIL_file_size(m_pcFilename);
            pSData=AIL_file_read(m_pcFilename,0);
            
            if (pSData==0)
                return(0);
            
            uiType=AIL_file_type(pSData, uiSize);
            
            switch (uiType)
            {
            case AILFILETYPE_PCM_WAV: 
                m_pvMemPtr = pSData;
                SetLoaded(true);
                return true;

            case AILFILETYPE_ADPCM_WAV:   
                AIL_WAV_info(pSData,&Info);
                AIL_decompress_ADPCM(&Info,&pDData,0);
                AIL_mem_free_lock(pSData);
                m_pvMemPtr = pDData;
                SetLoaded(true);
                return true;

            case AILFILETYPE_MPEG_L3_AUDIO:
                AIL_decompress_ASI(pSData,uiSize,m_pcFilename,&pDData,0,0);
                AIL_mem_free_lock(pSData);
                m_pvMemPtr = pDData;
                SetLoaded(true);
                return true;
            default:
                AIL_mem_free_lock(pSData);
                m_pvMemPtr = 0;
                return false;
            };
        }
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
        {
            SetLoaded(true);
            return true;
        }
        else 
        {
            m_pvMemPtr = AIL_file_read(m_pcFilename, NULL);
            SetLoaded(true);
            return true;
        }
        break;
    default:
        assert(false);  // Unkown Type
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiMilesSource::Unload()
{
    if (!GetLoaded()) 
        return false;

    // avoid potential problems by releasing handle/stopping sound
    Release();  

    // Only free the memory if it is not used by anyone
    if((m_pvMemPtr != NULL) &&
        NiMilesAudioSystem::GetAudioSystem()->IsUniqueSource(this))
    {
        AIL_mem_free_lock(m_pvMemPtr);
    }

    m_pvMemPtr = NULL;
    SetLoaded(false);
    return true;
}
//---------------------------------------------------------------------------
void* NiMilesSource::GetFileImage()
{
    return m_pvMemPtr;
}
//---------------------------------------------------------------------------
void NiMilesSource::SetLoopCount(int iLoopCount)
{
    NiAudioSource::SetLoopCount(iLoopCount);

    if (GetStatus() != PLAYING)
        return;

    // Adjust stuff if the sound is currently playing
    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_set_3D_sample_loop_count((H3DSAMPLE)m_pvSource, m_iLoopCount);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_set_stream_loop_count((HSTREAM)m_pvSource, m_iLoopCount);
        else
        {
            AIL_set_sample_loop_count((HSAMPLE)m_pvSource, m_iLoopCount);
        }
        break;
    default:
        assert(false);
    }

}
//---------------------------------------------------------------------------
bool NiMilesSource::SetConeData(float fAngle1Deg, float fAngle2Deg, 
    float fGain)
{
    NiAudioSource::SetConeData(fAngle1Deg, fAngle2Deg, fGain);

    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return false;

    AIL_set_3D_sample_cone((H3DSAMPLE)m_pvSource,
        fAngle1Deg, fAngle2Deg, fGain);

    return true;
}
//---------------------------------------------------------------------------
void NiMilesSource::GetConeData(float& fAngle1Deg, float& fAngle2Deg, 
    float& fGain)
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
    {
        NiAudioSource::GetConeData(fAngle1Deg, fAngle2Deg, fGain);
        return;
    }

    AIL_3D_sample_cone((H3DSAMPLE)m_pvSource,
        &fAngle1Deg, &fAngle2Deg, &fGain);
}
//--------------------------------------------------------------------------- 
bool NiMilesSource::SetMinMaxDistance(float fMin, float fMax)
{
    NiAudioSource::SetMinMaxDistance(fMin, fMax);

    if (!m_pvSource || m_uiInitialType != TYPE_3D)
    {
        return false;
    }

    AIL_set_3D_sample_distances((H3DSAMPLE)m_pvSource, fMax, fMin);
    
    return true;

}
//---------------------------------------------------------------------------
void NiMilesSource::GetMinMaxDistance(float& fMin, float& fMax)
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
    {
        NiAudioSource::GetMinMaxDistance(fMin, fMax);
        return;
    }

    AIL_3D_sample_distances((H3DSAMPLE)m_pvSource, &fMax, &fMin);

    return;
}
//--------------------------------------------------------------------------- 
bool NiMilesSource::SetGain(float fGain)
{
    NiAudioSource::SetGain(fGain);

    if (!m_pvSource)
        return false;

    if (fGain < 0.0f)
    {
        fGain = 0.0f;
    }
    else if (fGain > 1.0f)
    {
        fGain = 1.0f;
    }

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_set_3D_sample_volume((H3DSAMPLE)m_pvSource, fGain);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_set_stream_volume_levels((HSTREAM)m_pvSource, fGain, fGain);
        else
            AIL_set_sample_volume_levels((HSAMPLE)m_pvSource, fGain, fGain); 
        break;
    default:
        assert(false);
    }

    return true;
}
//---------------------------------------------------------------------------
float NiMilesSource::GetGain()
{
    if (!m_pvSource)
    {
        return NiAudioSource::GetGain();
    }

    float fLeftGain;
    float fRightGain;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
         return AIL_3D_sample_volume((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_stream_volume_levels((HSTREAM)m_pvSource, &fLeftGain, &fRightGain);
        else
            AIL_sample_volume_levels((HSAMPLE)m_pvSource, &fLeftGain, &fRightGain); 
        break;
    default:
        assert(false);
    }
    
    // Currently both the left and right sides are set equally
    return fLeftGain;
}
//---------------------------------------------------------------------------
bool NiMilesSource::SetPlaybackRate(long lRate)
{
    NiAudioSource::SetPlaybackRate(lRate);

    if (!m_pvSource)
        return false;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_set_3D_sample_playback_rate((H3DSAMPLE)m_pvSource, (S32)lRate);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_set_stream_playback_rate((HSTREAM)m_pvSource, (S32)lRate);
        else
            AIL_set_sample_playback_rate((HSAMPLE)m_pvSource, (S32)lRate);
        break;
    default:
        assert(false);
    }

    return true;
}
//---------------------------------------------------------------------------
long NiMilesSource::GetPlaybackRate()
{
    if (!m_pvSource)
        return NiAudioSource::GetPlaybackRate();

    S32 lRate;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        lRate = AIL_3D_sample_playback_rate((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            lRate = AIL_stream_playback_rate((HSTREAM)m_pvSource);
        else
            lRate = AIL_sample_playback_rate((HSAMPLE)m_pvSource);
        break;
    default:
        assert(false);
    }

    return (long)lRate;
}
//---------------------------------------------------------------------------
void NiMilesSource::SetSamplePreference(char* cPreferenceName, 
    void* PreferenceValue)
{
    if (!GetLoaded() || !m_pvSource)
        return;

    AIL_set_3D_sample_preference((H3DSAMPLE)m_pvSource, cPreferenceName, 
        PreferenceValue);
    return;
}
//---------------------------------------------------------------------------
void NiMilesSource::GetSamplePreference(char* cPreferenceName, 
    void* PreferenceValue)
{
    if (!GetLoaded() || !m_pvSource)
        return;

    AIL_3D_sample_attribute((H3DSAMPLE)m_pvSource, cPreferenceName, 
        PreferenceValue);
    return;
}
//---------------------------------------------------------------------------
bool NiMilesSource::Play()
{
    if (!GetLoaded())
        return false;

    CreateHandle();

    if (!m_pvSource)
        return false;

    // Set All of our values because we have a handle
    if (GetCone())
        SetConeData(m_fConeAngle1Deg, m_fConeAngle2Deg, m_fConeGain);

    if (m_fMinDistance > 0.0001f)
        SetMinMaxDistance(m_fMinDistance, m_fMaxDistance);

    SetGain(m_fGain);

    if (m_lPlaybackRate > 0)
        SetPlaybackRate(m_lPlaybackRate);

    if (m_fPlayTime > 0.0001f)
        SetPlayTime(m_fPlayTime);

    if (m_uiPlayPosition > 0)
        SetPlayPosition(m_uiPlayPosition);

    if (m_fRoomEffectLevel > 0.0001f)
        SetRoomEffectLevel(m_fRoomEffectLevel);

    if (m_fOcclusionFactor > 0.0001f)
        SetOcclusionFactor(m_fOcclusionFactor);

    if (m_fObstructionFactor > 0.0001f)
        SetObstructionFactor(m_fObstructionFactor);

    switch(m_uiInitialType)
    {
    case TYPE_3D:

        AIL_set_3D_sample_loop_count((H3DSAMPLE)m_pvSource, m_iLoopCount);
        AIL_start_3D_sample((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
        {
            AIL_set_stream_loop_count((HSTREAM)m_pvSource, m_iLoopCount);
            AIL_start_stream((HSTREAM)m_pvSource);
        }
        else
        {
            AIL_set_sample_loop_count((HSAMPLE)m_pvSource, m_iLoopCount);
            AIL_start_sample((HSAMPLE)m_pvSource);
        }
        break;
    default:
        assert(false);
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiMilesSource::Stop()
{
    if (!GetLoaded() || !m_pvSource)
        return false;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_stop_3D_sample((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_pause_stream((HSTREAM)m_pvSource, 1);
        else
            AIL_stop_sample((HSAMPLE)m_pvSource);
        break;
    default:
        assert(false);
    }

    // Release the m_pvSource because we stopped playing
    Release();
    return true;
}
//---------------------------------------------------------------------------
void NiMilesSource::Rewind()
{
    if (!GetLoaded() || !m_pvSource)
        return;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_set_3D_sample_offset((H3DSAMPLE)m_pvSource, 0);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_set_stream_ms_position((HSTREAM)m_pvSource, 0);
        else
            AIL_set_sample_ms_position((HSAMPLE)m_pvSource, 0);
        break;
    default:
        assert(false);
    }

    return;
}
//--------------------------------------------------------------------------- 
NiMilesSource::Status NiMilesSource::GetStatus()
{
    if (!GetLoaded())
        return NOT_SET;


    // Because we are freeing the handles when we are finished
    // we can't remember with the status that we have finish 
    // playing a song. This member will remember when we are
    // done playing a song
    if (!m_pvSource && (m_eDoneStatus == DONE))
        return DONE;

    U32 uFlag;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        uFlag = AIL_3D_sample_status((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
        {
            uFlag = AIL_stream_status((HSTREAM)m_pvSource);
        }
        else
        {
            uFlag = AIL_sample_status((HSAMPLE)m_pvSource);
        }
        break;
    default:
        assert(false);
    }

    
    switch (uFlag)
    {
    case SMP_DONE:
        return DONE;
    case SMP_PLAYING:
        return PLAYING;
    case SMP_STOPPED:
        return STOPPED;
    case SMP_FREE:
        return FREE;
    case SMP_PLAYINGBUTRELEASED:
        return PLAYINGBUTRELEASED;
    }

    return NOT_SET;
}
//--------------------------------------------------------------------------- 
bool NiMilesSource::SetPlayTime(float fTime)
{
    NiAudioSource::SetPlayTime(fTime);

    if (!GetLoaded() || !m_pvSource)
        return 0;

    // fTime is seconds but Miles wants a byte offset..

    // assume that our data is uncompressed mono
    // offset = time * bytes/sample * #samples/second
    switch(m_uiInitialType)
    {
    case TYPE_3D:
        {
            AILSOUNDINFO Info;
            AIL_WAV_info(m_pvMemPtr,&Info); 
            
            U32 uiOffset = (U32) (fTime * (Info.bits / 8.0) * 
                AIL_3D_sample_playback_rate((H3DSAMPLE)m_pvSource));
            
            AIL_set_3D_sample_offset((H3DSAMPLE)m_pvSource ,uiOffset);
        }
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
        {
            AIL_set_stream_ms_position((HSTREAM)m_pvSource, 
                (S32)(fTime * 1000.0));
        }
        else
        {
            AIL_set_sample_ms_position((HSAMPLE)m_pvSource, 
                (S32)(fTime * 1000.0));
        }
        break;
    default:
        assert(false);
    }

    return true;
}
//---------------------------------------------------------------------------
float NiMilesSource::GetPlayTime() 
{
    if (!GetLoaded() || !m_pvSource)
        return NiAudioSource::GetPlayTime();

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        {
            AILSOUNDINFO Info;
            AIL_WAV_info(m_pvMemPtr,&Info);
            
            U32 uiOffset = AIL_3D_sample_offset((H3DSAMPLE)m_pvSource);
            return (float) (uiOffset * 1 / ((Info.bits / 8.0) * 
                AIL_3D_sample_playback_rate((H3DSAMPLE)m_pvSource)));
        }
        break;
    case TYPE_AMBIENT:
        if (GetStreamed()) 
        {
            S32 iVal;
            AIL_stream_ms_position((HSTREAM)m_pvSource,0,&iVal);
            return (float) (iVal/1000.0);
        }
        else
        {
            S32 iVal;
            AIL_sample_ms_position((HSAMPLE)m_pvSource,0,&iVal);
            return (float) (iVal/1000.0);
        }
        break;
    default:
        assert(false);
        return 0.0f;
    }

}
//---------------------------------------------------------------------------
bool NiMilesSource::GetPlayLength(float& fTime)
{
    if (!GetLoaded())
        return false;


    switch(m_uiInitialType)
    {
    case TYPE_3D:
        {
            AILSOUNDINFO Info;
            AIL_WAV_info(m_pvMemPtr,&Info); 
            
            fTime = (float)Info.samples / (float)Info.rate;
        }
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
        {
            // Until we actually start playing we don't know
            // how long the sound is because it is streamed
            if(m_pvSource == 0)
                return false;

            S32 sOffset = 0;
            AIL_stream_ms_position((HSTREAM)m_pvSource, &sOffset, NULL);
            fTime = (float)sOffset / 1000.0f;
        }
        else
        {
            AILSOUNDINFO Info;
            AIL_WAV_info(m_pvMemPtr,&Info); 
            
            fTime = (float)Info.samples / (float)Info.rate;
        }
        break;
    default:
        assert(false);
    }

    return true;
}
//--------------------------------------------------------------------------- 
bool NiMilesSource::SetPlayPosition(unsigned int dwPos)
{
    NiAudioSource::SetPlayPosition(dwPos);

    if (!GetLoaded() || !m_pvSource)
        return false;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        AIL_set_3D_sample_offset((H3DSAMPLE)m_pvSource, dwPos);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            AIL_set_stream_position((HSTREAM)m_pvSource, dwPos);
        else
            AIL_set_sample_position((HSAMPLE)m_pvSource, dwPos);
        break;
    default:
        assert(false);
    }

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiMilesSource::GetPlayPosition()
{
    if (!GetLoaded() || !m_pvSource)
        return NiAudioSource::GetPlayPosition();

    U32 uiOffset;

    switch(m_uiInitialType)
    {
    case TYPE_3D:
        uiOffset = AIL_3D_sample_offset((H3DSAMPLE)m_pvSource);
        break;
    case TYPE_AMBIENT:
        if (GetStreamed())
            uiOffset = AIL_stream_position((HSTREAM)m_pvSource);
        else
        {
            S32 sOffset;
            AIL_sample_ms_position((HSAMPLE)m_pvSource, NULL, &sOffset);
            uiOffset = sOffset;
        }
        break;
    default:
        assert(false);
    }

    return uiOffset;
}
//---------------------------------------------------------------------------
void NiMilesSource::Update(float fTime)
{
    // Call the base clas update
    NiAudioSource::Update(fTime);

    // Release the m_pvSource because we stopped playing
    // With the Miles 6.5c version 2D sounds never return
    // they are done they only return free
    if((GetStatus() == DONE) || (GetStatus() == FREE))
    {
        // Remember we finished playing this sound
        m_eDoneStatus = DONE;
        Release();
    }
    
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return;

    NiPoint3 worldLoc = GetWorldTranslate();
    NiPoint3 worldVel = GetWorldVelocity();

    // Miles wants meters per millisecond.. 
    float fUnitsPerMeter = NiAudioSystem::GetAudioSystem()->GetUnitsPerMeter();

    float fThousandUPM = (float) 1000.0 * fUnitsPerMeter;
    
    worldVel.x =  worldVel.x / fThousandUPM;
    worldVel.y =  worldVel.y / fThousandUPM;
    worldVel.z = -worldVel.z / fThousandUPM;    // also change from RH->LH
  
    // RH->LH
    worldLoc.z *= -1.0;

    AIL_set_3D_position((H3DSAMPLE)m_pvSource, 
        worldLoc.x, worldLoc.y, worldLoc.z);

    // velocity needs to be specififed as m/ms
    AIL_set_3D_velocity_vector((H3DSAMPLE)m_pvSource, 
        worldVel.x, worldVel.y, worldVel.z);

    if (GetCone())  
    {
        NiPoint3 worldDir = GetWorldRotate() * m_kDirection;
        NiPoint3 worldUp =  GetWorldRotate() * m_kUp;
        worldDir.z *= -1.0; // RH->LH
        worldUp.z  *= -1.0;

        AIL_set_3D_orientation((H3DSAMPLE)m_pvSource, 
            worldDir.x, worldDir.y, worldDir.z, worldUp.x, worldUp.y, 
            worldUp.z);
    }

}
//---------------------------------------------------------------------------
bool NiMilesSource::SetRoomEffectLevel(float fLevel)
{
    NiAudioSource::SetRoomEffectLevel(fLevel);

    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return false; 

    AIL_set_3D_sample_effects_level((H3DSAMPLE)m_pvSource, fLevel);
    return true;
}
//---------------------------------------------------------------------------
float NiMilesSource::GetRoomEffectLevel()
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return NiAudioSource::GetRoomEffectLevel(); 

    F32 fLevel = AIL_3D_sample_effects_level((H3DSAMPLE)m_pvSource);
    return fLevel;
}
//---------------------------------------------------------------------------
bool NiMilesSource::SetOcclusionFactor(float fLevel)
{
    NiAudioSource::SetOcclusionFactor(fLevel);

    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return false; 

    AIL_set_3D_sample_occlusion((H3DSAMPLE)m_pvSource, fLevel);
    return true;
}
//---------------------------------------------------------------------------
float NiMilesSource::GetOcclusionFactor()
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return NiAudioSource::GetOcclusionFactor(); 

    F32 fLevel = AIL_3D_sample_occlusion((H3DSAMPLE)m_pvSource);
    return fLevel;
}
//---------------------------------------------------------------------------
bool NiMilesSource::SetObstructionFactor(float fLevel)
{
    NiAudioSource::SetObstructionFactor(fLevel);

    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return false; 

    AIL_set_3D_sample_obstruction((H3DSAMPLE)m_pvSource, fLevel);
    return true;
}
//---------------------------------------------------------------------------
float NiMilesSource::GetObstructionFactor()
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return NiAudioSource::GetObstructionFactor(); 

    F32 fLevel = AIL_3D_sample_obstruction((H3DSAMPLE)m_pvSource);
    return fLevel;
}
//---------------------------------------------------------------------------
NiPoint3 NiMilesSource::GetPosition()
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return NiPoint3::ZERO;

    NiPoint3 pos;
    
    AIL_3D_position((H3DSAMPLE)m_pvSource, &pos.x, &pos.y, &pos.z);
        
    pos.z *= -1.0;  //LH->RH
    return pos;
}
//---------------------------------------------------------------------------
void NiMilesSource::GetOrientation(NiPoint3& dir, NiPoint3& up)
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return;

    AIL_3D_orientation((H3DSAMPLE)m_pvSource,
        &dir.x, &dir.y, &dir.z,&up.x, &up.y, &up.z);

    dir.z *= -1.0;  //LH->RH
    up.z  *= -1.0;
    return;
}
//---------------------------------------------------------------------------
NiPoint3 NiMilesSource::GetVelocity()
{
    if (!m_pvSource || m_uiInitialType != TYPE_3D)
        return NiPoint3::ZERO;

    NiPoint3 vel;

    AIL_3D_velocity((H3DSAMPLE)m_pvSource,&vel.x, &vel.y, &vel.z);

    float fUnitsPerMeter = NiAudioSystem::GetAudioSystem()->GetUnitsPerMeter();

    float fThousandUPM = (float) 1000.0 * fUnitsPerMeter;

    // convert back to units per second
    vel.x *=  fThousandUPM;
    vel.y *=  fThousandUPM;
    vel.z *= -fThousandUPM; // LH->RH

    return vel;
}
//---------------------------------------------------------------------------
void* NiMilesSource::GetHandle()
{ 
    return m_pvSource;
}
//---------------------------------------------------------------------------
void NiMilesSource::CreateHandle()
{
    // If we alrady have a handle don't create another
    if (m_pvSource)
        return;

    // Can't Create Handles for Sounds not loaded
    if (!GetLoaded())
        return;

    // Attempt to create source in Miles -- will fail if sound system has
    // not been started.  

    switch(GetType())
    {
    case TYPE_3D:
        if(GetStreamed())
        {
            assert(false);     // Miles does not support streamed 3D sounds
            return;
        }

        // check that provider is loaded.. if not load it
        if (!m_pkProvider->GetIsOpen())
        {
            if (!m_pkProvider->OpenProvider())
                return;
        }
        
        // new source
        m_pvSource = AIL_allocate_3D_sample_handle((HPROVIDER)m_pkProvider->
            GetProviderNumber());

        // Check to see if no handle was created    ie out of system resources
        if(m_pvSource == NULL)
            return;


        if (!AIL_set_3D_sample_file((H3DSAMPLE)m_pvSource, m_pvMemPtr))
        {
            // Release the Handle because we couldn't set the sample file
            AIL_release_3D_sample_handle((H3DSAMPLE)m_pvSource);
            m_pvSource = 0;
            return;
        }
        break;

    case TYPE_AMBIENT:
        if(GetStreamed())
        {
            NiMilesAudioSystem* pSound = NiMilesAudioSystem::GetAudioSystem();

            m_pvSource = 
                AIL_open_stream((HDIGDRIVER)pSound->GetDigitalDriver(),
                m_pcFilename, 0);
            if (!m_pvSource)
            {
                NiOutputDebugString("Failed to create stream\n");
            }
        }
        else 
        {
            m_pvSource = 
                AIL_allocate_file_sample((HDIGDRIVER)NiMilesAudioSystem::
                    GetAudioSystem()->GetDigitalDriver(), m_pvMemPtr, 0);

            if (!m_pvSource)
            {
                NiOutputDebugString("Failed to create native source\n");
            }
        }
        break;
    default:
        assert(false);  // Invalid Sound Type
    }
}
//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiMilesSource::CreateClone (
    NiCloningProcess& kCloning)
{
    NiMilesSource* pSource = new NiMilesSource;
    assert(pSource);
    CopyMembers(pSource, kCloning);
    return pSource;
}
//---------------------------------------------------------------------------
void NiMilesSource::CopyMembers(NiMilesSource* pDest,
    NiCloningProcess& kCloning)
{
    NiAudioSource::CopyMembers(pDest, kCloning);

    pDest->m_pkProvider = m_pkProvider;
    pDest->m_pvMemPtr = m_pvMemPtr;    
}
//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiMilesSource::CreateObject()
{
    return new NiMilesSource;
}
//---------------------------------------------------------------------------
void NiMilesSource::LoadBinary (NiStream& stream)
{
    NiAudioSource::LoadBinary(stream);


    if (m_uiInitialType == TYPE_3D)
    {
        NiMilesAudioSystem* pSound = 
            (NiMilesAudioSystem*)NiAudioSystem::GetAudioSystem();

        char* pcProviderName = 0;
        stream.LoadCString(pcProviderName);

        NiTListIterator iter;
        NiProviderInfo * pProvider = pSound->GetFirstProvider(iter); 
        
        while (pProvider)
        {
            if (strstr(pProvider->GetProviderName(), pcProviderName))
            {
                char acFName[NI_MAX_PATH]; 
                strcpy(acFName, m_pcFilename);
                SetFilename(acFName, pProvider);
                break;
            }
            pProvider = pSound->GetNextProvider(iter);
        }

        //
        // if no provider was specified then stick with the default provider
        //
        delete [] pcProviderName;
    }
}
//---------------------------------------------------------------------------
void NiMilesSource::LinkObject(NiStream& stream)
{
    NiAudioSource::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiMilesSource::RegisterStreamables(NiStream& stream)
{
    return NiAudioSource::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiMilesSource::SaveBinary(NiStream& stream)
{
    NiAudioSource::SaveBinary(stream);

    if (m_uiInitialType == TYPE_3D)
        // save provider name for lookup
        stream.SaveCString(m_pkProvider->GetProviderName()); 
}
//---------------------------------------------------------------------------
bool NiMilesSource::IsEqual(NiObject* pObject)
{
    if (!NiAudioSource::IsEqual(pObject))
        return false;

    NiMilesSource* pSource = (NiMilesSource*)pObject;

    if (m_pkProvider != pSource->m_pkProvider)
        return false;

    if (m_pvMemPtr != pSource->m_pvMemPtr)
        return false;

    return true;
}
//---------------------------------------------------------------------------
