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

#include <NiSystem.h>
#include <NiVersion.h>
#include "NiMilesListener.h"
#include "NiMilesAudioSystem.h"
#include "NiMilesSource.h"
#include <NiBool.h>
#include <NiMaterialProperty.h>
#include <NiNode.h>
#include <NiTriShape.h>
#include <Mss.h>

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED =
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiAudio);
//---------------------------------------------------------------------------

#define MAXPROVIDERS 32


NiImplementRTTI(NiMilesAudioSystem, NiAudioSystem);

//---------------------------------------------------------------------------
NiMilesAudioSystem* NiMilesAudioSystem::GetAudioSystem()
{
    return (NiMilesAudioSystem*)ms_pAudioSystem;
}
//---------------------------------------------------------------------------
NiMilesAudioSystem::NiMilesAudioSystem()
{
    m_hWnd = 0;
    m_spListener = new NiMilesListener;
    assert(m_spListener);

    assert(m_pSources);

    m_pProviders = new NiTPointerList<NiProviderInfo*>;
    assert(m_pProviders);

    m_fUnitsPerMeter = 1.0;     // set units to meters
    m_uFlags = 0;
    m_pDIG = 0;
}
//---------------------------------------------------------------------------
NiMilesAudioSystem::~NiMilesAudioSystem()
{
    Shutdown();
    delete m_pProviders;
}
//---------------------------------------------------------------------------
void NiMilesAudioSystem::SetHWnd(HWND hWnd)
{
    m_hWnd = hWnd;
}
//---------------------------------------------------------------------------
HWND NiMilesAudioSystem::GetHWnd()
{
    return m_hWnd;
}
//---------------------------------------------------------------------------
bool NiMilesAudioSystem::Startup(const char* pcDirectoryname)
{
    // set Miles redistribution directory
    AIL_set_redist_directory(pcDirectoryname);

    AIL_startup();
    
    // call this before calling any other AIL functions
    if (!AIL_quick_startup(1, 0, 0, 0, 0))
        return false;

    AIL_quick_handles((HDIGDRIVER*)&m_pDIG, NULL, NULL);
    
    // need to create a provider list!

    HPROENUM next = HPROENUM_FIRST;
        
    char * pTempStr;
    
    unsigned int uiTempNum;
    
    
    // IMPORTANT NOT ALL PROVIDERS ARE VALID
    //
    // Some of them may crash when you open so the user will need to be 
    // careful which they select. Miles suggest "(this is why we recommend 
    // everyone use Miles Fast 2D, and then allow the user to choose another 
    // provider, but nothing automatically"
    while (AIL_enumerate_3D_providers(&next,(HPROVIDER*)&uiTempNum, &pTempStr))
    {
        // generate a new provider
        NiProviderInfo* pProvider = 
            new NiProviderInfo(pTempStr, uiTempNum);
        
        // can add it to the list
        m_pProviders->AddTail(pProvider);
        
        // close for now
        AIL_close_3D_provider((HPROVIDER)uiTempNum);
    }
    
    assert(m_spListener);

    return true;
}
//---------------------------------------------------------------------------
void NiMilesAudioSystem::Shutdown() 
{
    // Unload all of the Sources    
    if (m_pSources)
    {
        //
        // Any sources that have already released themselves will have been
        // removed from this list.
        //
        NiTListIterator pos = m_pSources->GetHeadPos();
        while (pos)
        {
            NiMilesSource* pSource = (NiMilesSource*)m_pSources->GetNext(pos);
            pSource->Unload();
        }

        m_pSources->RemoveAll();
    }

    //
    // Release and decrement/destroy the listener
    //
    if (m_spListener)
        NiSmartPointerCast(NiMilesListener,m_spListener)->Release();

    // Shutdown all of the open providers
    if (m_pProviders)
    {
        // 
        // Clean up non-reference counted providers
        //
        NiTListIterator pos = m_pProviders->GetHeadPos();
        while (pos)
        {
            NiProviderInfo* pProv = m_pProviders->GetNext(pos);
            delete pProv;
        }

        m_pProviders->RemoveAll();
    }

    AIL_waveOutClose((HDIGDRIVER)m_pDIG);

    AIL_quick_shutdown();
    AIL_shutdown();
}
//---------------------------------------------------------------------------   
NiMilesListener* NiMilesAudioSystem::GetListener()
{
    // Overload to cast to the correct type
    return (NiMilesListener*)NiAudioSystem::GetListener();
}
//---------------------------------------------------------------------------   
NiAudioSource* NiMilesAudioSystem::CreateSource(
    unsigned int uiType /* = NiAudioSource::TYPE_DEFAULT*/)
{
    return (NiAudioSource*)new NiMilesSource(uiType);
}
//---------------------------------------------------------------------------   
NiAudioSystem::SpeakerType NiMilesAudioSystem::GetSpeakerType()
{
    return GetSpeakerType(m_pkDefaultProvider);
}
//---------------------------------------------------------------------------   
NiAudioSystem::SpeakerType 
    NiMilesAudioSystem::GetSpeakerType(NiProviderInfo* pProvider)
{
    return (SpeakerType)AIL_3D_speaker_type(pProvider->GetProviderNumber());
}
//---------------------------------------------------------------------------   
bool NiMilesAudioSystem::SetSpeakerType(unsigned int uiType)
{
    // Set the Speaker type using the default provider
    return SetSpeakerType(m_pkDefaultProvider, uiType);
}
//---------------------------------------------------------------------------   
bool NiMilesAudioSystem::SetSpeakerType(NiProviderInfo* pProvider, 
    unsigned int uiType)
{
    if ((pProvider) && (pProvider->GetIsOpen())) {
        AIL_set_3D_speaker_type(pProvider->GetProviderNumber(), uiType);

        S32 result;
        result = AIL_3D_speaker_type(pProvider->GetProviderNumber());

        if (AIL_3D_speaker_type(pProvider->GetProviderNumber()) == 
            (int) uiType)
        {
            return true;
        }
        else 
        {
            return false;
        }
    }
    return false;
}
//---------------------------------------------------------------------------   
bool NiMilesAudioSystem::SetBestSpeakerTypeAvailable()
{
    return SetBestSpeakerTypeAvailable(m_pkDefaultProvider);
}
//---------------------------------------------------------------------------   
bool NiMilesAudioSystem::SetBestSpeakerTypeAvailable(NiProviderInfo* pProvider)
{
    // Try each of the speaker types to see if it sticks
    for (SpeakerType kSpeakerType = (NiAudioSystem::SpeakerType)(TYPE_3D_SPEAKER_TYPE_COUNT - 1);
        kSpeakerType >= TYPE_3D_2_SPEAKER; 
        kSpeakerType = (NiAudioSystem::SpeakerType)(kSpeakerType - 1))
    {
        if (SetSpeakerType(pProvider, kSpeakerType))
            return true;
    }
    
    return false;
}
//---------------------------------------------------------------------------   
char* NiMilesAudioSystem::GetLastError() 
{
    char* ptemp = AIL_last_error();
    return ptemp;  
}
//---------------------------------------------------------------------------  
NiMilesSource* NiMilesAudioSystem::GetFirstSource(NiTListIterator& iter)
{
        // Overload to cast directly to the correcty type
    return (NiMilesSource*)NiAudioSystem::GetFirstSource(iter);
}
//---------------------------------------------------------------------------  
NiMilesSource* NiMilesAudioSystem::GetNextSource(NiTListIterator& iter)
{
        // Overload to cast directly to the correcty type
    return (NiMilesSource*)NiAudioSystem::GetNextSource(iter);
}
//---------------------------------------------------------------------------
NiMilesSource* NiMilesAudioSystem::FindDuplicateSource(
    NiAudioSource* pkOriginal)
{
    // Check to see if there is already a source with the same filename.
    // If so, duplicate the source rather than create a new one.  
    // Unlike the base class Miles Duplicates need to be of the same type
    NiTListIterator iter;
    NiAudioSource* pkSource = GetFirstSource(iter);

    while (pkSource)
    {
        if ((pkOriginal != pkSource) && pkSource->GetAllowSharing() &&
            (pkSource->GetType() == pkOriginal->GetType()) &&
            pkSource->GetLocalName() && 
            (!strcmp(pkOriginal->GetLocalName(), pkSource->GetLocalName())))
        {
            return (NiMilesSource*)pkSource;
        }
        pkSource = GetNextSource(iter);
    }

    return NULL;
}
//---------------------------------------------------------------------------
bool NiMilesAudioSystem::IsUniqueSource(NiMilesSource* pkOriginal)
{
    // Check to see if there is a source which uses the same File Image
    NiTListIterator iter;
    NiMilesSource* pkSource = (NiMilesSource*)GetFirstSource(iter);

    while (pkSource)
    {
        if ((pkOriginal != pkSource) && 
            pkOriginal->GetFileImage() == pkSource->GetFileImage())
        {
            return false;
        }
        pkSource = (NiMilesSource*)GetNextSource(iter);
    }

    return true;
}
//---------------------------------------------------------------------------  
bool NiMilesAudioSystem::SetUnitsPerMeter(float fUnits)
{
    if (!NiAudioSystem::SetUnitsPerMeter(fUnits))
        return false;

    // Change the units for the default provider
    NiTListIterator kIter;

    kIter = m_pProviders->GetHeadPos();

    while(kIter != NULL)
    {
        if (m_pProviders->Get(kIter)->GetIsOpen()) 
        {
            AIL_set_3D_distance_factor(m_pProviders->Get(kIter)->GetProviderNumber(), 
                1.0f / fUnits);
        }
        kIter = m_pProviders->GetNextPos(kIter);
    }

    return true;
}
//---------------------------------------------------------------------------
NiProviderInfo* NiMilesAudioSystem::GetFirstProvider(NiTListIterator& iter) 
{
    if (m_pProviders)
    {
        iter = m_pProviders->GetHeadPos();
        return (iter ? m_pProviders->GetNext(iter) : 0);
    }
    else
    {
        return 0;
    }
}
//---------------------------------------------------------------------------
NiProviderInfo* NiMilesAudioSystem::GetNextProvider(NiTListIterator& iter)
{
    if (m_pProviders)
        return (iter ? m_pProviders->GetNext(iter) : 0);
    else
        return 0;
}
//--------------------------------------------------------------------------- 
NiProviderInfo* NiMilesAudioSystem::GetDefaultProvider()
{
    assert(m_pkDefaultProvider);
    return m_pkDefaultProvider;
}
//--------------------------------------------------------------------------- 
void NiMilesAudioSystem::SetDefaultProvider(NiProviderInfo* pkDefault)
{
    m_pkDefaultProvider = pkDefault;
}
//--------------------------------------------------------------------------- 
void NiMilesAudioSystem::SetProviderPreference(NiProviderInfo* pProvider,
    char* cPreferenceName, void* PreferenceValue)
{
    if (!pProvider)
        return;
    
    AIL_set_3D_provider_preference((HPROVIDER) pProvider->GetProviderNumber(), 
        cPreferenceName, PreferenceValue);
}
//---------------------------------------------------------------------------  
void NiMilesAudioSystem::GetProviderPreference(NiProviderInfo* pProvider, 
    char* cPreferenceName, void* PreferenceValue)
{
    if (!pProvider)
        return;

    AIL_3D_provider_attribute((HPROVIDER) pProvider->GetProviderNumber(), 
        cPreferenceName, PreferenceValue);
}
//---------------------------------------------------------------------------  
bool NiMilesAudioSystem::GetReverbAvailable()
{
    // reverb requires a provider with Miles
    assert(false);
    return false;
}
//---------------------------------------------------------------------------  
bool NiMilesAudioSystem::GetReverbAvailable(NiProviderInfo * pProvider)
{
    if (!pProvider)
        return false;

    if (!pProvider->GetIsOpen())
    {
        return (AIL_3D_room_type(pProvider->GetProviderNumber()) != -1);
    }
    else // provider is not open
    {
        pProvider->OpenProvider();
        bool bResult = 
            (AIL_3D_room_type(pProvider->GetProviderNumber()) != -1);
        pProvider->CloseProvider();

        return bResult;
    }
}
//---------------------------------------------------------------------------  
bool NiMilesAudioSystem::SetCurrentRoomReverb(unsigned int dwPreset)
{
    // Set the Reverb using the default provider
    return SetCurrentRoomReverb(m_pkDefaultProvider, dwPreset);
}
//---------------------------------------------------------------------------  
bool NiMilesAudioSystem::SetCurrentRoomReverb(NiProviderInfo* pProvider, 
    DWORD dwPreset)
{
    if (!pProvider)
        return false;

    AIL_set_3D_room_type((HPROVIDER) pProvider->GetProviderNumber(), 
        dwPreset);

    return 
        (AIL_3D_room_type((HPROVIDER) pProvider->GetProviderNumber()) != -1);
}
//---------------------------------------------------------------------------
unsigned int NiMilesAudioSystem::GetCurrentRoomReverb()
{
    // get reverb using the default privider
    return GetCurrentRoomReverb(m_pkDefaultProvider);
}
//---------------------------------------------------------------------------
DWORD NiMilesAudioSystem::GetCurrentRoomReverb(NiProviderInfo *pProvider)
{
    if (!pProvider)
        return 0;

    return AIL_3D_room_type((HPROVIDER) pProvider->GetProviderNumber());
}
//---------------------------------------------------------------------------
void* NiMilesAudioSystem::GetDigitalDriver()
{
    return m_pDIG;
}
//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiMilesAudioSystem::CreateObject()
{
    return NiMilesAudioSystem::GetAudioSystem();
}
//---------------------------------------------------------------------------
void NiMilesAudioSystem::LoadBinary (NiStream& stream)
{
    NiObject::LoadBinary(stream);
    float fVal1;
    NiStreamLoadBinary(stream, fVal1);
    SetUnitsPerMeter(fVal1);
    NiStreamLoadBinary(stream, m_uFlags);
}
//---------------------------------------------------------------------------
void NiMilesAudioSystem::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiMilesAudioSystem::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    
    return true;
}
//---------------------------------------------------------------------------
void NiMilesAudioSystem::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fUnitsPerMeter);
    NiStreamSaveBinary(stream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiMilesAudioSystem::IsEqual(NiObject* pObject)
{
    if (!NiAudioSystem::IsEqual(pObject))
        return false;

    NiMilesAudioSystem* pSS = (NiMilesAudioSystem*)pObject;

    return true;
}
//---------------------------------------------------------------------------
