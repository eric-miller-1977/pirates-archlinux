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
#include "NiD3DRendererPCH.h"

#include "NiD3DUtility.h"

#include <NiSystem.h>

#include <NiGeometry.h>
#include <NiTriShape.h>
#include <NiTriShapeData.h>
#include <NiTriStrips.h>
#include <NiTriStripsData.h>

bool NiD3DUtility::ms_bLogEnabled = true;

//---------------------------------------------------------------------------
NiD3DUtility::NiD3DUtility()
{
}
//---------------------------------------------------------------------------
NiD3DUtility::~NiD3DUtility()
{
}
//---------------------------------------------------------------------------
void NiD3DUtility::Log(char* pszFmt, ...)
{
    if (!ms_bLogEnabled)
        return;

    char    szMessage[1024];

    va_list args;
    va_start(args, pszFmt);
    vsprintf(szMessage, pszFmt, args);
    va_end(args);

    NiOutputDebugString(szMessage);
}
//---------------------------------------------------------------------------
bool NiD3DUtility::GetLogEnabled()
{
    return ms_bLogEnabled;
}
//---------------------------------------------------------------------------
void NiD3DUtility::SetLogEnabled(bool bEnabled)
{
    ms_bLogEnabled = bEnabled;
}
//---------------------------------------------------------------------------
// THIS FUNCTION ASSUMES THE FOLLOWING:
//  pszDrive can hold _MAX_DRIVE
//  pszDir   can hold _MAX_PATH
//  pszFname can hold _MAX_PATH
//  pszExt   can hold _MAX_EXT
bool NiD3DUtility::GetSplitPath(const char* pszFilename, char* pszDrive, 
    char* pszDir, char* pszFname, char* pszExt)
{
    _splitpath(pszFilename, pszDrive, pszDir, pszFname, pszExt);
    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::GetFilePath(const char* pszFilename, char* pszPath,
    unsigned int uiMaxLen)
{
    char szDrive[_MAX_DRIVE];
    char szDir[_MAX_PATH];
    char szFileName[_MAX_FNAME];
    char szFileExt[_MAX_EXT];

    _splitpath(pszFilename, szDrive, szDir, szFileName, szFileExt);

    if ((strlen(szDrive) + strlen(szDir) + 1) > uiMaxLen)
        return false;

    sprintf(pszPath, "%s%s", szDrive, szDir);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::GetFileName(const char* pszFilename, char* pszName,
    unsigned int uiMaxLen)
{
    char szDrive[_MAX_DRIVE];
    char szDir[_MAX_PATH];
    char szFileName[_MAX_FNAME];
    char szFileExt[_MAX_EXT];

    if ((strlen(szFileName) + + 1) > uiMaxLen)
        return false;

    _splitpath(pszFilename, szDrive, szDir, szFileName, szFileExt);

    sprintf(pszName, "%s", szFileName);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::GetFileExtension(const char* pszFilename, char* pszExt, 
    unsigned int uiMaxLen)
{
    char szDrive[_MAX_DRIVE];
    char szDir[_MAX_PATH];
    char szFileName[_MAX_FNAME];
    char szFileExt[_MAX_EXT];

    _splitpath(pszFilename, szDrive, szDir, szFileName, szFileExt);

    strncpy(pszExt, szFileExt, uiMaxLen);

    return true;
}
//---------------------------------------------------------------------------
void NiD3DUtility::SetString(char*& pszDest, const char* pszSrc)
{
    if (pszSrc && strcmp(pszSrc, ""))
    {
        if (pszDest)
        {
            // See if the length is ok
            if (strlen(pszDest) <= strlen(pszSrc))
            {
                delete [] pszDest;
                pszDest = 0;
            }
        }

        if (!pszDest)
            pszDest = new char[strlen(pszSrc) + 1];

        strcpy(pszDest, pszSrc);
    }
    else
    {
        delete [] pszDest;
        pszDest = 0;
    }
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteString(NiBinaryStream& kStream, const char* pszString)
{
    unsigned int uiLen;
    
    if (!pszString)
        uiLen = 0;
    else
        uiLen = strlen(pszString);

    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiWrote = kStream.Write(&uiLen, uiSize);
    if (uiWrote != uiSize)
        return false;

    if (uiLen)
    {
        uiWrote = kStream.Write(pszString, uiLen);
        if (uiWrote != uiLen)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteUInt(NiBinaryStream& kStream, unsigned int uiValue)
{
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiWrote = kStream.Write(&uiValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteUInts(NiBinaryStream& kStream, unsigned int* puiValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(unsigned int) * uiCount;

    unsigned int uiWrote = kStream.Write(puiValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteFloat(NiBinaryStream& kStream, float fValue)
{
    unsigned int uiSize = sizeof(float);
    unsigned int uiWrote = kStream.Write(&fValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteFloats(NiBinaryStream& kStream, float* pfValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(float) * uiCount;

    unsigned int uiWrote = kStream.Write(pfValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::WriteData(NiBinaryStream& kStream, void* pvData, 
    unsigned int uiSize)
{
    if (!NiD3DUtility::WriteUInt(kStream, uiSize))
        return false;

    if (uiSize)
    {
        unsigned int uiWrote = kStream.Write(pvData, uiSize);
        if (uiWrote != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadString(NiBinaryStream& kStream, char* pszString,
    unsigned int& uiMaxLen)
{
    unsigned int uiLen;
    
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiLen, uiSize);
    if (uiRead != uiSize)
        return false;

    if (uiLen >= (uiMaxLen + 1))
    {
        uiMaxLen = uiLen + 1;
        return false;
    }

    uiRead = kStream.Read(pszString, uiLen);
    pszString[uiLen] = 0;
    if (uiRead != uiLen)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::AllocateAndReadString(NiBinaryStream& kStream, 
    char*& pszString)
{
    unsigned int uiLen;
    
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiLen, uiSize);
    if (uiRead != uiSize)
        return false;

    if (uiLen)
    {
        delete [] pszString;
        pszString = new char[uiLen + 1];
        assert(pszString);

        uiRead = kStream.Read(pszString, uiLen);
        pszString[uiLen] = 0;
        if (uiRead != uiLen)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadUInt(NiBinaryStream& kStream, unsigned int& uiValue)
{
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadUInts(NiBinaryStream& kStream, unsigned int* puiValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(unsigned int) * uiCount;
    unsigned int uiRead = kStream.Read(puiValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadFloat(NiBinaryStream& kStream, float& fValue)
{
    unsigned int uiSize = sizeof(float);
    unsigned int uiRead = kStream.Read(&fValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadFloats(NiBinaryStream& kStream, float* pfValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(float) * uiCount;
    unsigned int uiRead = kStream.Read(pfValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ReadData(NiBinaryStream& kStream, void*& pvData,
    unsigned int& uiSize)
{
    unsigned int uiReadSize;
    if (!NiD3DUtility::ReadUInt(kStream, uiReadSize))
        return false;

    if (uiReadSize > uiSize)
    {
        uiSize = uiReadSize;
        return false;
    }

    if (uiSize)
    {
        unsigned int uiRead = kStream.Read(pvData, uiSize);
        if (uiRead != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::AllocateAndReadData(NiBinaryStream& kStream, void*& pvData)
{
    unsigned int uiSize;
    if (!NiD3DUtility::ReadUInt(kStream, uiSize))
        return false;

    if (uiSize == 0)
    {
        pvData = 0;
    }
    else
    {
        pvData = new unsigned char[uiSize];
        assert(pvData);

        unsigned int uiRead = kStream.Read(pvData, uiSize);
        if (uiRead != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertCHARToWCHAR(WCHAR* pwDestination, 
    const char* pcSource, unsigned int uiDestChar)
{
    if (pwDestination == NULL || pcSource == NULL || uiDestChar == 0)
        return false;

    int iResult = MultiByteToWideChar(CP_ACP, 0, pcSource, -1, pwDestination, 
        uiDestChar);
    pwDestination[uiDestChar - 1] = 0;
    
    return (iResult != 0);
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertWCHARToCHAR(char* pcDestination, 
    const WCHAR* pwSource, unsigned int uiDestChar)
{
    if (pcDestination == NULL || pwSource == NULL || uiDestChar == 0)
        return false;

    int iResult = WideCharToMultiByte(CP_ACP, 0, pwSource, -1, pcDestination, 
        uiDestChar*sizeof(char), NULL, NULL);
    pcDestination[uiDestChar - 1] = 0;
    
    return (iResult != 0);
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertTCHARToCHAR(char* pcDestination, 
    const TCHAR* ptSource, unsigned int uiDestChar)
{
    if (pcDestination == NULL || ptSource == NULL || uiDestChar == 0)
        return false;

#ifdef _UNICODE
    return ConvertWCHARToCHAR(pcDestination, ptSource, uiDestChar);
#else
    strncpy(pcDestination, ptSource, uiDestChar);
    pcDestination[uiDestChar - 1] = '\0';
    return true;
#endif   
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertTCHARToWCHAR(WCHAR* pwDestination, 
    const TCHAR* ptSource, unsigned int uiDestChar)
{
    if ( pwDestination == NULL || ptSource == NULL || uiDestChar == 0)
        return false;

#ifdef _UNICODE
    wcsncpy(pwDestination, ptSource, uiDestChar);
    pwDestination[uiDestChar - 1] = '\0';
    return true;
#else
    return ConvertCHARToWCHAR(pwDestination, ptSource, uiDestChar);
#endif    
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertCHARToTCHAR(TCHAR* ptDestination, 
    const char* pcSource, unsigned int uiDestChar)
{
    if ( ptDestination == NULL || pcSource==NULL || uiDestChar == 0)
        return false;
        
#ifdef _UNICODE
    return ConvertCHARToWCHAR(ptDestination, pcSource, uiDestChar);
#else
    strncpy(ptDestination, pcSource, uiDestChar);
    ptDestination[uiDestChar - 1] = L'\0';
    return true;
#endif    
}
//---------------------------------------------------------------------------
bool NiD3DUtility::ConvertWCHARToTCHAR(TCHAR* ptDestination, 
    const WCHAR* pwSource, unsigned int uiDestChar)
{
    if (ptDestination == NULL || pwSource == NULL || uiDestChar == 0)
        return false;

#ifdef _UNICODE
    wcsncpy(ptDestination, pwSource, uiDestChar);
    ptDestination[uiDestChar - 1] = L'\0';    
    return S_OK;
#else
    return ConvertWCHARToCHAR(ptDestination, pwSource, uiDestChar);
#endif
}
//---------------------------------------------------------------------------
