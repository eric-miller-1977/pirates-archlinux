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

#ifndef NSFLOADER_H
#define NSFLOADER_H

#include <NiMain.h>

class NiShaderLibraryDesc;

class NSFLoader
{
protected:
    NSFLoader();

public:
    ~NSFLoader();

    static NSFLoader* Create();
    static void Destroy();

    unsigned int ParseAllNSFFiles(const char* pszDirectory, 
        bool bRecurseDirectories);

    unsigned int GetTextFileCount();
    const char* GetFirstTextFile();
    const char* GetNextTextFile();

protected:
    void FindAllNSFTextFiles(const char* pszDirectory, 
        bool bRecurseDirectories);

    unsigned int LoadAllNSFFilesInDirectory(const char* pszDirectory, 
        const char* pszExt, bool bRecurseDirectories,
        NiTPointerList<char*>* pkFileList);
    bool ProcessNSFFile(const char* pszFilename, const char* pszExt,
        NiTPointerList<char*>* pkFileList);

    unsigned int LoadAllNSFTextFiles();

    static NSFLoader* ms_pkLoader;

    NiTListIterator m_kNSFTextIter;
    NiTPointerList<char*> m_kNSFTextList;
};

#endif  //NSFLOADER_H
