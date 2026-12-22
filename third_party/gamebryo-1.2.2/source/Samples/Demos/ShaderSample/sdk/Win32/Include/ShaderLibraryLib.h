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

#ifndef SHADERLIBRARYLIB_H
#define SHADERLIBRARYLIB_H

// DLL support
#include "ShaderLibraryLibType.h"
#include <NiShaderLibrary.h>

#if defined(_LIB) || defined(_XBOX)

#if defined(_XBOX)
extern "C" {
#endif  //#if defined(_XBOX)

bool ShaderLibraryLib_LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* apcDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary);

#if defined(_XBOX)
}
#endif  //#if defined(_XBOX)

#endif  //#if defined(_LIB) || defined(_XBOX)

#endif  //#ifndef SHADERLIBRARYLIB_H
