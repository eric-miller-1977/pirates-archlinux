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
#ifndef BASESHADER_H
#define BASESHADER_H

// For D3D version
#include <NiApplication.h>

#include <NiD3DShader.h>
#include <NiD3DVertexShader.h>
#include <NiSmartPointer.h>

class NiShaderDeclaration;

class BaseShader : public NiD3DShader
{
    NiDeclareRTTI;
public:
    BaseShader(NiD3DRenderer* pkRenderer,
        NiD3DShaderDeclaration* pkShaderDecl);
    virtual ~BaseShader();

    static void SetDefaultShaderPath(const char* pcPath);
    static char* GetDefaultShaderPath();
    void GeneratePath(char* pcBuffer, const char* pcTarget);

    virtual bool Recreate(NiD3DRenderer* pkRenderer);

    virtual unsigned int GetClassID();

    virtual bool Initialize(NiD3DRenderer* pkRenderer);

protected:
    virtual bool CreateStagesAndPasses();
    virtual bool PresetStages() ;
    virtual bool CreateShaders(NiD3DRenderer* pkRenderer);
    virtual bool CreateTextures();

    static char* ms_pcShaderPath;
    unsigned int m_uiClassID;
};

typedef NiPointer<BaseShader> BaseShaderPtr;

#endif
