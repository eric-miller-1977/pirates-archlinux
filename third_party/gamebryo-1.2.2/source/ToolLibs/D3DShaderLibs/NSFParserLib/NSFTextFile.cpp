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

#include "NSFTextFile.h"

#include <NiSystem.h>

//---------------------------------------------------------------------------
NSFTextFile::NSFTextFile() :
    m_pcFilename(0), 
    m_pcData(0), 
    m_uiSize(0), 
    m_uiPos(0)
{
}
//---------------------------------------------------------------------------
NSFTextFile::~NSFTextFile()
{
    delete [] m_pcData;
    delete [] m_pcFilename;
}
//---------------------------------------------------------------------------
int NSFTextFile::Load(const char* pszFilename)
{
    FILE* pf = fopen(pszFilename, "rb");
    if (!pf) 
        return 1;

    m_pcFilename = new char[strlen(pszFilename) + 1];
    assert(m_pcFilename);
    strcpy(m_pcFilename, pszFilename);

    fseek(pf, 0, SEEK_END);
    m_uiSize = ftell(pf);
    m_uiPos = 0;
    fseek(pf, 0, SEEK_SET);
    
    m_pcData = new char[m_uiSize + 1];
    fread(m_pcData, 1, m_uiSize, pf);
    m_pcData[m_uiSize] = 0;

    fclose(pf);
    
    return 0;
}
//---------------------------------------------------------------------------
