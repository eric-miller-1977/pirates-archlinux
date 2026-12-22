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

//-----------------------------------------------------------------------------
inline void NiFile::SetFileLoadingPrefix(const char* pcPrefix)
{
    // use < rather than <= in assertion to leave room for terminating 
    // 0 character.

    assert(strlen(pcPrefix) < MAX_PREFIX_LEN);
    strcpy(ms_acFilePrefix, pcPrefix);
}

//-----------------------------------------------------------------------------
inline const char* NiFile::GetFileLoadingPrefix()
{
    return ms_acFilePrefix;
}

//-----------------------------------------------------------------------------
inline void NiFile::SetFileLoadingSuffix(const char* pcSuffix)
{
    // use < rather than <= in assertion to leave room for terminating 
    // 0 character.

    assert(strlen(pcSuffix) < MAX_SUFFIX_LEN);
    strcpy(ms_acFileSuffix, pcSuffix);
}

//-----------------------------------------------------------------------------
inline const char* NiFile::GetFileLoadingSuffix()
{
    return ms_acFileSuffix;
}

//---------------------------------------------------------------------------
inline NiFile::NiFile(unsigned int uiSector, unsigned int uiBufferSectors,
    sceCdRMode* pkMode)
{
    Open(uiSector, uiBufferSectors, pkMode);
    m_uiReadSkip = 0;
}