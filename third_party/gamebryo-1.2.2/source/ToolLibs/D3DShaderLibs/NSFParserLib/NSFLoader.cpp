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
// Precompiled Header
#include "NSFParserLibPCH.h"

#include "NSFLoader.h"
#include "NSFParsedShader.h"
#include <NiD3DUtility.h>

#include <NiShaderLibraryDesc.h>
#include <NiShaderDesc.h>

//---------------------------------------------------------------------------
NSFLoader* NSFLoader::ms_pkLoader = 0;
extern NiTPointerList<NSFParsedShader*> g_kParsedShaderList;
extern int ParseShader(const char* pszFileName);
extern void ResetParser(); 
extern void CleanupParser();

//---------------------------------------------------------------------------
NSFLoader::NSFLoader()
{
    m_kNSFTextList.RemoveAll();
}
//---------------------------------------------------------------------------
NSFLoader::~NSFLoader()
{
    m_kNSFTextIter = m_kNSFTextList.GetHeadPos();
    while (m_kNSFTextIter)
    {
        char* pszName = m_kNSFTextList.GetNext(m_kNSFTextIter);
        if (pszName)
            delete [] pszName;
    }
    m_kNSFTextList.RemoveAll();
}
//---------------------------------------------------------------------------
NSFLoader* NSFLoader::Create()
{
    if (!ms_pkLoader)
        ms_pkLoader = new NSFLoader();

    return ms_pkLoader;
}
//---------------------------------------------------------------------------
void NSFLoader::Destroy()
{
    if (ms_pkLoader)
        delete ms_pkLoader;

    ms_pkLoader = 0;
}
//---------------------------------------------------------------------------
unsigned int NSFLoader::ParseAllNSFFiles(const char* pszDirectory, 
    bool bRecurseSubDirs)
{
    FindAllNSFTextFiles(pszDirectory, bRecurseSubDirs);
    return LoadAllNSFTextFiles();
}
//---------------------------------------------------------------------------
unsigned int NSFLoader::GetTextFileCount()
{
    return m_kNSFTextList.GetSize();
}
//---------------------------------------------------------------------------
const char* NSFLoader::GetFirstTextFile()
{
    m_kNSFTextIter = m_kNSFTextList.GetHeadPos();
    
    if (m_kNSFTextIter)
        return m_kNSFTextList.GetNext(m_kNSFTextIter);
    return 0;
}
//---------------------------------------------------------------------------
const char* NSFLoader::GetNextTextFile()
{
    if (m_kNSFTextIter)
        return m_kNSFTextList.GetNext(m_kNSFTextIter);
    return 0;
}
//---------------------------------------------------------------------------
void NSFLoader::FindAllNSFTextFiles(const char* pszDirectory, 
    bool bRecurseDirectories)
{
    LoadAllNSFFilesInDirectory(pszDirectory, ".NSF", bRecurseDirectories,
        &m_kNSFTextList);
}
//---------------------------------------------------------------------------
unsigned int NSFLoader::LoadAllNSFFilesInDirectory(
    const char* pszDirectory, const char* pszExt, bool bRecurseDirectories,
    NiTPointerList<char*>* pkFileList)
{
    if (!pszDirectory || (strcmp(pszDirectory, "") == 0))
        return 0;
    if (!pszExt || (strcmp(pszExt, "") == 0))
        return 0;

    unsigned int uiCount    = 0;
    char szFilePath[_MAX_PATH];

    strncpy(szFilePath, pszDirectory, _MAX_PATH);
    int iLen = strlen(szFilePath);
    if ((szFilePath[iLen - 1] != '\\') && (szFilePath[iLen - 1] != '/'))
    {
        szFilePath[iLen] = '\\';
        szFilePath[iLen + 1] = 0;
    }

    NiStandardizeFilePath(szFilePath);

    WIN32_FIND_DATA wfd ;
    HANDLE hFile = NULL;
    char szFileName[_MAX_PATH];
    char szFileName2[_MAX_PATH];
    DWORD dwAttrib;
    bool bDone = false;

    memset(&wfd, 0, sizeof(WIN32_FIND_DATA));

    strcpy(szFileName, pszDirectory);
    iLen = strlen(szFileName);
    if ((szFileName[iLen - 1] != '\\') && (szFileName[iLen - 1] != '/'))
    {
        szFileName[iLen] = '\\';
        szFileName[iLen + 1] = 0;
    }
    // This will cover the case when the directory is a mapped network
    // drive...
    strcat(szFileName, "*");

    NiStandardizeFilePath(szFileName);

    hFile = FindFirstFile(szFileName, &wfd);
    if (INVALID_HANDLE_VALUE != hFile)
    {
        strcpy(szFileName2, szFilePath);
        strcat(szFileName2, wfd.cFileName);

        NiStandardizeFilePath(szFileName2);
        while (!bDone)
        {
            strcpy(szFileName2, szFilePath);
            strcat(szFileName2, wfd.cFileName);

            if (hFile == INVALID_HANDLE_VALUE)
            {
                DWORD dwLastErr = GetLastError();
                NiD3DUtility::Log("Invalid handle on FindXXXXXFile\n");
                bDone = true;
            }
            else
            {
                dwAttrib = GetFileAttributes(szFileName2);
                if ((dwAttrib & FILE_ATTRIBUTE_DIRECTORY))
                {
                    if (strcmp(wfd.cFileName, "."))
                    {
                        if (strcmp(wfd.cFileName, ".."))
                        {
                            // If we are recursing... do it
                            if (bRecurseDirectories)
                            {
                                strcat(szFileName2, "\\");
                                NiD3DUtility::Log("    Recurse directory %s\n",
                                    szFileName2);
                                uiCount += LoadAllNSFFilesInDirectory(
                                    szFileName2, pszExt, bRecurseDirectories,
                                    pkFileList);
                            }
                        }
                    }
                }
                else
                {
                    if (ProcessNSFFile(szFileName2, pszExt, pkFileList))
                        uiCount++;
                }
            }

            if (FindNextFile(hFile, &wfd) == false)
                bDone = true;
        }

        FindClose(hFile);
    }

    return uiCount;
}
//---------------------------------------------------------------------------
bool NSFLoader::ProcessNSFFile(const char* pszFilename, const char* pszExt,
    NiTPointerList<char*>* pkFileList)
{
    if (!pszFilename || (strcmp(pszFilename, "") == 0))
        return false;

    char    szExt[_MAX_EXT];

    NiD3DUtility::GetFileExtension(pszFilename, szExt, _MAX_EXT);
    if (stricmp(szExt, pszExt) == 0)
    {
        NiD3DUtility::Log("        Found %s File %s\n", pszExt, pszFilename);

        // Add it to the list
        char* pszNew = new char[strlen(pszFilename) + 1];
        assert(pszNew);

        strcpy(pszNew, pszFilename);

        pkFileList->AddTail(pszNew);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
unsigned int NSFLoader::LoadAllNSFTextFiles()
{
    ResetParser(); 

    unsigned int uiCount = 0;

    const char* pszFile = GetFirstTextFile();
    while (pszFile)
    {
        NiD3DUtility::Log("Attempting to parse %s\n", pszFile);

        if (ParseShader(pszFile) != 0)
        {
            NiD3DUtility::Log("Failed to parse %s\n", pszFile);
        }
        else
        {
            // We will write the binary format out, and then let the binary
            // loading step actually add it...
            // This will 'auto-recompile' any shader files...
            // However, it requires that text files get loaded
            // prior to the binary list being created.
            char szPath[_MAX_PATH];
            NiD3DUtility::GetFilePath(pszFile, szPath, _MAX_PATH);

            // Grab each shader out of the list
            NSFParsedShader* pkParsedShader;
            NSBShaderPtr spNSB;

            NiTListIterator iter;

            iter = g_kParsedShaderList.GetHeadPos();
            while (iter)
            {
                pkParsedShader = g_kParsedShaderList.GetNext(iter);
                if (!pkParsedShader)
                    continue;

                spNSB = pkParsedShader->GetShader();
                if (spNSB)
                {
                    NiD3DUtility::Log("Parsed Shader %s\n", spNSB->GetName());

                    NiD3DUtility::Log("Storing binary version of shader %s\n",
                        spNSB->GetName());

                    char szBinFilename[_MAX_PATH];

                    sprintf(szBinFilename, "%s%s.NSB", szPath, 
                        spNSB->GetName());

                    if (spNSB->Save(szBinFilename))
                        uiCount++;

                    spNSB = 0;
                }
            }

            iter = g_kParsedShaderList.GetHeadPos();
            while (iter)
            {
                pkParsedShader = g_kParsedShaderList.GetNext(iter);
                if (pkParsedShader)
                    delete pkParsedShader;
            }
            g_kParsedShaderList.RemoveAll();
        }
        pszFile = GetNextTextFile();
    }

    CleanupParser();

    return uiCount;
}
//---------------------------------------------------------------------------
