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

#ifndef NID3DSHADERPROGRAMCREATORCGOBJ_H
#define NID3DSHADERPROGRAMCREATORCGOBJ_H

#include "NiCgShaderLibType.h"

#include "NiD3DShaderProgramCreatorCg.h"

class NICGSHADERLIB_ENTRY NiD3DShaderProgramCreatorCgObj : 
    public NiD3DShaderProgramCreatorCg
{
public:
    virtual ~NiD3DShaderProgramCreatorCgObj();

    // *** begin NDL internal use only ***

    static void _SDMInit();
    static void _SDMShutdown();

    static NiD3DShaderProgramCreatorCgObj* GetInstance();
    static void Shutdown();

    // *** end NDL internal use only ***

protected:
    NiD3DShaderProgramCreatorCgObj();

    virtual bool LoadShaderCodeFromFile(const char* pcFileName, 
        const char* pcEntryPoint, CGprofile eProfile, void*& pvCode, 
        unsigned int& uiCodeSize, void*& pvConstantData, 
        unsigned int& uiConstantSize, CGprogram& kProgram);
    virtual bool LoadShaderCodeFromBuffer(const void* pvBuffer, 
        const char* pcEntryPoint, CGprofile eProfile, void*& pvCode, 
        unsigned int& uiCodeSize, void*& pvConstantData, 
        unsigned int& uiConstantSize, CGprogram& kProgram);

    static NiD3DShaderProgramCreatorCgObj* ms_pkCreator;
};

#include "NiD3DShaderProgramCreatorCgObj.inl"

#endif  //NID3DSHADERPROGRAMCREATORCGOBJ_H
