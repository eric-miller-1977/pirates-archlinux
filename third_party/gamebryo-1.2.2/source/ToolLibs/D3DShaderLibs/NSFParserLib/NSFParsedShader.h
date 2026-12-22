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

#ifndef NSFPARSEDSHADER_H
#define NSFPARSEDSHADER_H

#include "NSFParserLibLibType.h"
#include <NSBShader.h>

class NSFPARSERLIB_ENTRY NSFParsedShader
{
public:
    NSFParsedShader();
    ~NSFParsedShader();

    NSBShader* GetShader();

    // *** begin NDL internal use only
    bool Save(char* pszFilename);
    bool SaveBinary(NiBinaryStream& kStream);
    bool Load(char* pszFilename);
    bool LoadBinary(NiBinaryStream& kStream);
    // *** end NDL internal use only

protected:
    NSBShaderPtr m_spNSBShader;
};

#endif  //NSFPARSEDSHADER_H
