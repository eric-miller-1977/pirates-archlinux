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

#ifndef NIREGISTRY_H
#define NIREGISTRY_H

#if !defined(WIN32)
#error Win32-specific source code!
#endif  //#if !defined(WIN32)

#include <windows.h>

// NiRegistry is intended to provide a simple interface to the Windows
// registry for storage of application information that is intended to
// be shared. Currently, the class is just intended for opening a single
// key, accessing it, then closing it. It will NOT handle looking at
// multiple keys at once.
// It also assumes that the location of the key will be 
//  HKEY_LOCAL_MACHINE\Numerical Design Ltd.\
//
class NiRegistry
{
protected:
    static char* ms_pszRegistryBaseKey;

    NiRegistry();
public:
    ~NiRegistry();

    static NiRegistry* Create(char* pszAppName);

    void SetAppName(char* pszAppName);
    bool OpenKey();
    bool CloseKey();

    void RegSet_Bool(char* pszSubKey, BOOL dwValue); 
    void RegSet_DWORD(char* pszSubKey, DWORD dwValue); 
    void RegSet_String(char* pszSubKey, char* pszValue); 
    void RegSet_GUID(char* pszSubKey, GUID* pkGUID); 
    bool RegQuery_Bool(char* pszSubKey, bool& bValue); 
    bool RegQuery_DWORD(char* pszSubKey, unsigned int& uiValue); 
    bool RegQuery_String(char* pszSubKey, char* pszValue); 
    bool RegQuery_GUID(char* pszSubKey, GUID* pkGUID); 

protected:
    char m_szAppName[_MAX_PATH];
    HKEY m_hRootKey;
    HKEY m_hAppKey;
    HKEY m_hkey;
};

#endif  //#ifndef NIREGISTRY_H
