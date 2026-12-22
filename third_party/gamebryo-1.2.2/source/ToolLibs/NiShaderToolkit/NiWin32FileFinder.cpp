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

#include "NiWin32FileFinder.h"
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiWin32FileFinder::NiWin32FileFinder(const char* strPath, bool bRecurseSubDirs, 
    const char* pcExtension) : m_kFoundFiles(50,50)
{
    Find(strPath, bRecurseSubDirs, pcExtension);
    ResetIterator();
}
//---------------------------------------------------------------------------
NiWin32FoundFile* NiWin32FileFinder::GetNextFile()
{
    if (HasMoreFiles())
    {
        NiWin32FoundFile* pkFile = m_kFoundFiles.GetAt(m_uiIterator);
        m_uiIterator++;
        return pkFile;
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------
NiWin32FileFinder::~NiWin32FileFinder()
{
    ResetIterator();
    unsigned int uiSize = m_kFoundFiles.GetEffectiveSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        NiWin32FoundFile* pkFile = m_kFoundFiles.RemoveAt(ui);
        delete pkFile;
    }
}
//---------------------------------------------------------------------------
void NiWin32FileFinder::AddFile(const char* strPath, unsigned int uiSize,
    FILETIME kFiletime)
{
    NiWin32FoundFile* pkFile = new NiWin32FoundFile;
    strncpy(pkFile->m_strPath, strPath, MAX_PATH-1);
    pkFile->m_uiSize = uiSize;
    pkFile->ftLastWriteTime = kFiletime;
    m_kFoundFiles.AddFirstEmpty(pkFile);
}
//---------------------------------------------------------------------------
bool NiWin32FileFinder::HasMoreFiles()
{
    if (m_uiIterator < m_kFoundFiles.GetEffectiveSize())
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
void NiWin32FileFinder::ResetIterator()
{
    m_uiIterator = 0;
}
//---------------------------------------------------------------------------
void NiWin32FileFinder::Find(const char* strOriginalPath, bool bRecurseSubDirs, 
    const char* pcExtension)
{
    assert(strlen(strOriginalPath) < MAX_PATH);

    bool bIsFile = false;
    int iFind = strrchr(strOriginalPath, '\\') - strOriginalPath;
    int iFindStar = strrchr(strOriginalPath, '.') - strOriginalPath;
    if (iFindStar > iFind)
        bIsFile = true;

    char strFilePath[MAX_PATH];
    char strPath[MAX_PATH];
    memset(strFilePath, '\0', MAX_PATH);
    memset(strPath, '\0', MAX_PATH);
    strcpy(strPath, strOriginalPath);

    // If we have a directory as a path, add in the search terms
    if ((unsigned int) iFind == strlen(strPath)-1)
    {
        strcpy(strFilePath, strPath);
        strcpy(strPath + strlen(strPath), "*");
    }
    else if (!bIsFile)
    {
        strcpy(strFilePath, strPath);
        strcat(strFilePath, "\\");
        strcpy(strPath + strlen(strPath), "\\*");
    }

    LPWIN32_FIND_DATA lpFindFileData = new WIN32_FIND_DATA;

    HANDLE hFindHandle = FindFirstFile(strPath, lpFindFileData);
    
    if(hFindHandle == INVALID_HANDLE_VALUE)
    {
        delete lpFindFileData;    

//        NiMessageBox("Unable to find file(s)", "Found File Error");
        return;
    }
    if(lpFindFileData->dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY)
    {
        char strFile[MAX_PATH];
        memset(strFile, '\0', MAX_PATH);
        strcpy(strFile, lpFindFileData->cFileName);

        int iExtLength = strlen(pcExtension);
        char strExt[MAX_PATH];
        memset(strExt, '\0', MAX_PATH);
        strcpy(strExt, strFile + strlen(strFile) - iExtLength);

        if (stricmp(strExt, pcExtension) == 0)
        {
            unsigned int uiSize = (lpFindFileData->nFileSizeHigh * 
                MAXDWORD) + lpFindFileData->nFileSizeLow;
            
            char strFull[MAX_PATH];
            memset(strFull, '\0', MAX_PATH);
            strcpy(strFull, strFilePath);
            strcpy(strFull + strlen(strFilePath), strFile);
            AddFile(strFull, uiSize, lpFindFileData->ftLastWriteTime);
        }
    }
    else if(bRecurseSubDirs && lpFindFileData->cFileName[0] != '.' &&
        lpFindFileData->cFileName[1] != '.')
    {
        char strFull[MAX_PATH];
        memset(strFull, '\0', MAX_PATH);
        strcpy(strFull, strFilePath);
        strcpy(strFull + strlen(strFilePath), lpFindFileData->cFileName);
        strcpy(strFull + strlen(strFull), "\\");
            
        Find(strFull, bRecurseSubDirs, pcExtension);
    }

    while(FindNextFile(hFindHandle, lpFindFileData))
    {
        if(lpFindFileData->dwFileAttributes != FILE_ATTRIBUTE_DIRECTORY)
        {
            char strFile[MAX_PATH];
            memset(strFile, '\0', MAX_PATH);
            strcpy(strFile, lpFindFileData->cFileName);
            int iExtLength = strlen(pcExtension);
            char strExt[MAX_PATH];
            memset(strExt, '\0', MAX_PATH);
            int iLength = strlen(strFile);
            strncpy(strExt, strFile + iLength - iExtLength, iLength+1);

            if (stricmp(strExt, pcExtension) == 0)
            {
                unsigned int uiSize = (lpFindFileData->nFileSizeHigh * 
                    MAXDWORD) + lpFindFileData->nFileSizeLow;
                char strFull[MAX_PATH];
                memset(strFull, '\0', MAX_PATH);
                strcpy(strFull, strFilePath);
                strcpy(strFull + strlen(strFilePath), strFile);
                AddFile(strFull, uiSize,lpFindFileData->ftLastWriteTime);
            }
        }
        else if(bRecurseSubDirs && lpFindFileData->cFileName[0] != '.' &&
            lpFindFileData->cFileName[1] != '.')
        {

            char strFull[MAX_PATH];
            memset(strFull, '\0', MAX_PATH);
            strcpy(strFull, strFilePath);
            strcpy(strFull + strlen(strFilePath), lpFindFileData->cFileName);
            strcpy(strFull + strlen(strFull), "\\");
        
            Find(strFull, bRecurseSubDirs, pcExtension);
        }
    }

    FindClose(hFindHandle);
    delete lpFindFileData;    
}
//---------------------------------------------------------------------------
