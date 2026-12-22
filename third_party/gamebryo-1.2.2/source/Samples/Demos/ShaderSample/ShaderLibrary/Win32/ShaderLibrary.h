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

#ifndef SHADERLIBRARY_H
#define SHADERLIBRARY_H

#include "ShaderLibraryLibType.h"

#include <NiD3DShaderLibrary.h>
#include <NiTPointerList.h>

NiSmartPointer(NiD3DShaderLibraryDesc);
NiSmartPointer(ShaderLibrary);

class SHADERLIBRARYLIB_ENTRY ShaderLibrary : public NiD3DShaderLibrary
{
protected:
    ShaderLibrary();

public:
    virtual ~ShaderLibrary();

    static NiD3DShaderLibrary* Create(int iDirectoryCount, 
        char* pcDirectories[], bool bRecurseSubFolders);
    static void Shutdown();
    static ShaderLibrary* GetLibrary();

    virtual NiShader* GetShader(NiRenderer* pkRenderer, 
        const char* pszName, unsigned int uiImplementation);

    virtual NiShaderLibraryDesc* GetShaderLibraryDesc();

protected:
};

#endif  //SHADERLIBRARY_H
