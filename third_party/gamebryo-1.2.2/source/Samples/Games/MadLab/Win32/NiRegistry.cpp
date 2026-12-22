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
#include "NiRegistry.h"
#include <NiRTLib.h>

//---------------------------------------------------------------------------
char* NiRegistry::ms_pszRegistryBaseKey = "SOFTWARE\\Numerical Design Ltd.";

//---------------------------------------------------------------------------
NiRegistry::NiRegistry()
{
    strcpy(m_szAppName, "");
    m_hRootKey = 0;
    m_hAppKey = 0;
    m_hkey = 0;
}
//---------------------------------------------------------------------------
NiRegistry::~NiRegistry()
{
    CloseKey();
}
//---------------------------------------------------------------------------
NiRegistry* NiRegistry::Create(char* pszAppName)
{
    NiRegistry* pkRegistry = new NiRegistry();
    if (pkRegistry)
    {
        pkRegistry->SetAppName(pszAppName);
        if (!pkRegistry->OpenKey())
        {
            delete pkRegistry;
            pkRegistry = 0;
        }
    }

    return pkRegistry;
}
//---------------------------------------------------------------------------
void NiRegistry::SetAppName(char* pszAppName)
{
    if (pszAppName)
        strcpy(m_szAppName, pszAppName);
    else
        strcpy(m_szAppName, "");
}
//---------------------------------------------------------------------------
bool NiRegistry::OpenKey()
{
    char acBuff[1024]; 
    DWORD dwDisp; 
    
    strcpy(acBuff, ms_pszRegistryBaseKey);

    // Open the base key - HKEY_LOCAL_MACHINE\Numerical Design Ltd.
    if (RegCreateKeyEx(HKEY_LOCAL_MACHINE, acBuff, 0, NULL, 
        REG_OPTION_NON_VOLATILE, KEY_QUERY_VALUE | KEY_SET_VALUE | 
        KEY_CREATE_SUB_KEY | KEY_ENUMERATE_SUB_KEYS, NULL, 
        &m_hRootKey, &dwDisp)) 
    {
        return FALSE;
    }

    // Now, open the application key
    if (RegCreateKeyEx(m_hRootKey, m_szAppName, 0, NULL, 
        REG_OPTION_NON_VOLATILE, KEY_QUERY_VALUE | KEY_SET_VALUE | 
        KEY_CREATE_SUB_KEY | KEY_ENUMERATE_SUB_KEYS, NULL, 
        &m_hAppKey, &dwDisp)) 
    {
        return FALSE;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiRegistry::CloseKey()
{
    if (m_hAppKey)
        RegCloseKey(m_hAppKey);
    if (m_hRootKey)
        RegCloseKey(m_hRootKey);

    return true;
}
//---------------------------------------------------------------------------
void NiRegistry::RegSet_DWORD(char* pszSubKey, DWORD dwValue) 
{
    if (RegSetValueEx(m_hAppKey, pszSubKey, 0, REG_DWORD, 
        (LPBYTE)&dwValue, 4) != ERROR_SUCCESS)
    {
        // Error...
    }
}
//---------------------------------------------------------------------------
void NiRegistry::RegSet_Bool(char* pszSubKey, BOOL dwValue) 
{
    if (RegSetValueEx(m_hAppKey, pszSubKey, 0, REG_DWORD, 
        (LPBYTE)&dwValue, 4) != ERROR_SUCCESS)
    {
        // Error...
    }
}
//---------------------------------------------------------------------------
void NiRegistry::RegSet_String(char* pszSubKey, char* pszValue) 
{
    if (RegSetValueEx(m_hAppKey, pszSubKey, 0, REG_SZ, 
        (const unsigned char *)pszValue, strlen(pszValue) + 1) != 
        ERROR_SUCCESS)
    {
        // Error...
    }
}
//---------------------------------------------------------------------------
void NiRegistry::RegSet_GUID(char* pszSubKey, GUID* pkGUID) 
{
    char acBuff[40];
    sprintf(acBuff, "{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", 
        pkGUID->Data1, pkGUID->Data2, pkGUID->Data3, pkGUID->Data4[0], 
        pkGUID->Data4[1], pkGUID->Data4[2], pkGUID->Data4[3], pkGUID->Data4[4], 
        pkGUID->Data4[5], pkGUID->Data4[6], pkGUID->Data4[7]);

    if (RegSetValueEx(m_hAppKey, pszSubKey, 0, REG_SZ, 
        (const unsigned char *)acBuff, strlen(acBuff) + 1) != 
        ERROR_SUCCESS)
    {
        // Error...
    }
}
//---------------------------------------------------------------------------
bool NiRegistry::RegQuery_Bool(char* pszSubKey, bool& bValue) 
{
    DWORD dwRC;
    DWORD dwLen;
    DWORD dwType;
 
    dwLen = 4;
    dwRC = RegQueryValueEx(m_hAppKey, pszSubKey, 0, &dwType, 
        (LPBYTE)&bValue, &dwLen);
    if (dwRC != ERROR_SUCCESS)
    {
        if (dwRC == ERROR_FILE_NOT_FOUND)
        {
            bValue = FALSE;
            RegSet_Bool(pszSubKey, bValue);
        }
        else
        {
            return false;
        }
    }
    else
    {
        if (dwType != REG_DWORD)
        {
            // Remove incorrect key
            RegDeleteValue(m_hAppKey, pszSubKey);
            bValue = FALSE;
            RegSet_Bool(pszSubKey, bValue);
            return false;
        }
    }
 
    return true;
}
//---------------------------------------------------------------------------
bool NiRegistry::RegQuery_DWORD(char* pszSubKey, unsigned int& uiValue) 
{
    DWORD dwRC;
    DWORD dwLen;
    DWORD dwType;
 
    dwLen = 4;
    dwRC = RegQueryValueEx(m_hAppKey, pszSubKey, 0, &dwType, 
        (LPBYTE)&uiValue, &dwLen);
    if (dwRC != ERROR_SUCCESS)
    {
        if (dwRC == ERROR_FILE_NOT_FOUND)
        {
            uiValue = 0;
            RegSet_DWORD(pszSubKey, uiValue);
        } 
        else
        { 
            return false;
        } 
    } 
    else
    {
        if (dwType != REG_DWORD)
        {
            // Remove incorrect key
            RegDeleteValue(m_hAppKey, pszSubKey);
            uiValue = 0;
            RegSet_DWORD(pszSubKey, uiValue);
            return false;
        }
    } 
 
    return true; 
}
//---------------------------------------------------------------------------
bool NiRegistry::RegQuery_String(char* pszSubKey, char* pszValue) 
{
    DWORD dwRC;
    DWORD dwLen;
    DWORD dwType;
    char  acBuff[1024];
 
    dwLen = sizeof(acBuff);
    dwRC = RegQueryValueEx(m_hAppKey, pszSubKey, 0, &dwType, (LPBYTE)acBuff, 
        &dwLen); 
    if (dwRC != ERROR_SUCCESS)
    {
        if (dwRC == ERROR_FILE_NOT_FOUND)
        {
            acBuff[0] = 0;
            RegSet_String(pszSubKey, acBuff);
        }
        else
        {
            return false;
        }
    }
    else
    { 
        if (dwType != REG_SZ)
        {
            // Remove incorrect key
            RegDeleteValue(m_hAppKey, pszSubKey);
            acBuff[0] = 0;
            RegSet_String(pszSubKey, acBuff);
            return false;
        }
    } 
 
    strcpy(pszValue, acBuff); 
    return true;
}
//---------------------------------------------------------------------------
bool NiRegistry::RegQuery_GUID(char* pszSubKey, GUID* pkGUID)
{
    DWORD dwRC;
    DWORD dwLen;
    DWORD dwType;
    char  acBuff[40];
 
    dwLen = sizeof(acBuff);
    dwRC = RegQueryValueEx(m_hAppKey, pszSubKey, 0, &dwType, (LPBYTE)acBuff, 
        &dwLen); 
    if (dwRC != ERROR_SUCCESS)
    {
        if (dwRC == ERROR_FILE_NOT_FOUND)
        {
            acBuff[0] = 0;
            RegSet_String(pszSubKey, acBuff);
        }
        else
        {
            return false;
        }
    }
    else
    { 
        if (dwType != REG_SZ)
        {
            // Remove incorrect key
            RegDeleteValue(m_hAppKey, pszSubKey);
            acBuff[0] = 0;
            RegSet_String(pszSubKey, acBuff);
            return false;
        }
    } 

    // Read Data4 into separate array to prevent buffer overrun
    unsigned int uiData4[8];
    sscanf(acBuff, "{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", 
        &pkGUID->Data1, &pkGUID->Data2, &pkGUID->Data3, &uiData4[0], 
        &uiData4[1], &uiData4[2], &uiData4[3], &uiData4[4], &uiData4[5], 
        &uiData4[6], &uiData4[7]);

    for (unsigned int i = 0; i < 8; i++)
        pkGUID->Data4[i] = (char)uiData4[i];

    return true;
}
//---------------------------------------------------------------------------
