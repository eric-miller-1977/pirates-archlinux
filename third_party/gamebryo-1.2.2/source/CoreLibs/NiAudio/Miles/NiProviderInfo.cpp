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

#include "NiProviderInfo.h"
#include <Mss.h>

//---------------------------------------------------------------------------    
NiProviderInfo::NiProviderInfo(const char* cName,
    const unsigned int uiNumber)
{
    m_cProviderString = new char[strlen(cName) + 1];
    strcpy(m_cProviderString, cName);
    m_uiProviderNumber = uiNumber;
    m_bIsOpen = false;
}
//---------------------------------------------------------------------------    
NiProviderInfo::~NiProviderInfo()
{
    if (m_bIsOpen)
    {
        AIL_close_3D_provider(m_uiProviderNumber);
        m_uiProviderNumber = 0;
    }

    delete [] m_cProviderString;
}
//---------------------------------------------------------------------------    
bool NiProviderInfo::OpenProvider()
{
    DWORD result = AIL_open_3D_provider((HPROVIDER)m_uiProviderNumber);
    if (result == M3D_NOERR)
    {
        AIL_set_3D_speaker_type(m_uiProviderNumber, AIL_3D_2_SPEAKER);
        m_bIsOpen = true;
        return true;
    }
    else
    {
        return false;
    }
}
//--------------------------------------------------------------------------- 
bool NiProviderInfo::CloseProvider()   
{
    if (m_bIsOpen)
    {
        AIL_close_3D_provider(m_uiProviderNumber);
        m_uiProviderNumber=0;
        return true;
    }
    else 
    {
        return false;
    }
}
//--------------------------------------------------------------------------- 
const unsigned int NiProviderInfo::GetNumberActiveSamples()
{
    if (!m_bIsOpen)
        return 0;

    return AIL_active_3D_sample_count(m_uiProviderNumber);
}
//--------------------------------------------------------------------------- 
