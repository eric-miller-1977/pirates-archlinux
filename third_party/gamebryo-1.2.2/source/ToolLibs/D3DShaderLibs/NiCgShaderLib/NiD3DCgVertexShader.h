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

#ifndef NID3DCGVERTEXSHADER_H
#define NID3DCGVERTEXSHADER_H

#include "NiCgShaderLibType.h"
#include "NiCgHeaders.h"

#include "NiD3DVertexShader.h"

class NICGSHADERLIB_ENTRY NiD3DCgVertexShader : public NiD3DVertexShader
{
public:
    NiD3DCgVertexShader(NiD3DRenderer* pkRenderer);
    virtual ~NiD3DCgVertexShader();

    virtual void DestroyRendererData();
    virtual void RecreateRendererData();

    // Shader constants
    virtual bool SetVertexShaderConstant(NiD3DShaderConstantMapEntry* pkEntry,
        const void* pvDataSource = NULL, unsigned int uiRegisterCount = 0);
    virtual bool SetVertexShaderConstantArray(
        NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
        unsigned int uiNumEntries, unsigned int uiRegistersPerEntry,
        unsigned short* pusReorderArray = NULL);

    virtual const char* GetEntryPoint() const;
    virtual void SetEntryPoint(const char* pcEntryPoint);

    virtual const char* GetShaderTarget() const;
    virtual void SetShaderTarget(const char* pcShaderTarget);

    virtual CGprogram GetCgProgram() const;
    virtual void SetCgProgram(CGprogram kProgram);

protected:
    char* m_pcEntryPoint;
    char* m_pcShaderTarget;

    CGprogram m_kCgProgram;
};

typedef NiPointer<NiD3DCgVertexShader> NiD3DCgVertexShaderPtr;

#include "NiD3DCgVertexShader.inl"

#endif  //#ifndef NID3DCGVERTEXSHADER_H
