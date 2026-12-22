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

#ifndef NSFTEXTFILE_H
#define NSFTEXTFILE_H

#include "NSFParserLibLibType.h"

class NSFPARSERLIB_ENTRY NSFTextFile
{
public:
    NSFTextFile();
    ~NSFTextFile();
    
    int Load(const char* pszFilename);

    char* GetFilename()
    {
        return m_pcFilename;
    };

    char* GetData()
    {
        return m_pcData;
    };

    unsigned int& GetSize()
    {
        return m_uiSize;
    };

    unsigned int& GetPos()
    {
        return m_uiPos;
    };

protected:
    char* m_pcFilename;
    char* m_pcData;
    unsigned int m_uiSize;
    unsigned int m_uiPos;
};

#endif  //NSFTEXTFILE_H
