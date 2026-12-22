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

// Precompiled Header
#include "NiCgShaderLibPCH.h"

#include <NiCgShaderContext.h>
#include <NiD3DShaderFactory.h>
#include <NiD3DShaderProgramFactory.h>

#include "NiD3DShaderProgramCreatorCgObj.h"

NiD3DShaderProgramCreatorCgObj* 
    NiD3DShaderProgramCreatorCgObj::ms_pkCreator = NULL;

//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorCgObj::LoadShaderCodeFromFile(
    const char* pcFileName, const char* pcEntryPoint, 
    CGprofile eProfile, void*& pvCode, unsigned int& uiCodeSize, 
    void*& pvConstantData, unsigned int& uiConstantSize, CGprogram& kProgram)
{
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

    // Verify the name
    if (pcFileName == NULL || pcFileName[0] == '\0')
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader file name\n");
        return false;
    }

    // Resolve shader program file
    char acShaderPath[_MAX_PATH];
    if (!NiD3DShaderProgramFactory::ResolveShaderFileName(pcFileName, 
        acShaderPath))
    {
        // Can't resolve the shader!
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to find shader program file %s\n", pcFileName);
        return false;
    }

    // Compile the shader from the file
#if defined(_DX8)
    const char* apcOptions[] = 
    {
        cgD3D8GetOptimalOptions(eProfile),
        NULL
    };

    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_OBJECT, acShaderPath, eProfile, pcEntryPoint, apcOptions);
#elif defined(_DX9)
    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_OBJECT, acShaderPath, eProfile, pcEntryPoint, 
        cgD3D9GetOptimalOptions(eProfile));  
#endif 

    CGerror eError = cgGetError();
    if (kProgram == NULL || eError != CG_NO_ERROR)
    {
        const char* pcErr = NULL;
        if (eError != CG_NO_ERROR)
            pcErr = cgGetErrorString(eError);

        if (pcErr)
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to generate shader %s in file %s\nError: %s\n",
                pcEntryPoint, pcFileName, pcErr);
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to generate shader %s in file %s\nError: "
                "NONE REPORTED\n", pcEntryPoint, pcFileName);
        }

        return false;
    }

    const char* pcProgram = cgGetProgramString(kProgram, CG_COMPILED_PROGRAM);
    assert (pcProgram && pcProgram[0] != '\0');

    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Assemble the shader from the file
    unsigned int uiFlags = 
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

#if defined(_DX8)
    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXASM_DEBUG | D3DXASM_SKIPVALIDATION);

    LPD3DXBUFFER pkConstants;

    HRESULT eResult = D3DXAssembleShader(pcProgram, strlen(pcProgram), 
        uiFlags, &pkConstants, &pkCode, &pkErrors);
#elif defined(_DX9)
    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXSHADER_DEBUG | D3DXSHADER_SKIPVALIDATION);

    HRESULT eResult = D3DXAssembleShader(pcProgram, strlen(pcProgram), NULL, 
        NULL, uiFlags, &pkCode, &pkErrors);
#endif
    if (FAILED(eResult))
    {
        char* pcErr = NULL;
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcErr = new char[pkErrors->GetBufferSize()];
                assert (pcErr);
                strcpy(pcErr, (const char*)pvBuff);

                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                    "Failed to assemble shader %s in file %s\nError: %s\n",
                    pcEntryPoint, pcFileName, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader %s in file %s\nError: "
                "NONE REPORTED\n", pcEntryPoint, pcFileName);
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

#if defined(_DX8)
    if (pkConstants)
    {
        uiConstantSize = pkConstants->GetBufferSize();
        if (m_uiConstantBufferSize < uiConstantSize)
        {
            delete[] m_pvConstantBuffer;
            m_pvConstantBuffer = new BYTE[uiConstantSize];
            assert(m_pvConstantBuffer);
            m_uiConstantBufferSize = uiConstantSize;
        }

        memcpy(m_pvConstantBuffer, pkConstants->GetBufferPointer(), 
            uiConstantSize);
        pvConstantData = m_pvConstantBuffer;

        pkConstants->Release();
    }
#endif //#if defined(_DX8)

    assert (pkCode);
    uiCodeSize = pkCode->GetBufferSize();
    pvCode = new BYTE[uiCodeSize];
    assert(pvCode);
    memcpy(pvCode, pkCode->GetBufferPointer(), uiCodeSize);
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorCgObj::LoadShaderCodeFromBuffer(
    const void* pvBuffer, const char* pcEntryPoint, CGprofile eProfile, 
    void*& pvCode, unsigned int& uiCodeSize, void*& pvConstantData, 
    unsigned int& uiConstantSize, CGprogram& kProgram)
{
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

    // Verify the buffer
    if (pvBuffer == NULL || ((char*)pvBuffer)[0] == '\0')
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader buffer\n");
        return false;
    }

    // Compile the shader from the buffer
#if defined(_DX8)
    const char* apcOptions[] = 
    {
        cgD3D8GetOptimalOptions(eProfile),
        NULL
    };

    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_OBJECT, (char*)pvBuffer, eProfile, pcEntryPoint, apcOptions);
#elif defined(_DX9)
    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_OBJECT, (char*)pvBuffer, eProfile, pcEntryPoint, 
        cgD3D9GetOptimalOptions(eProfile));    
#endif 

    CGerror eError = cgGetError();
    if (kProgram == NULL || eError != CG_NO_ERROR)
    {
        const char* pcErr = NULL;
        if (eError != CG_NO_ERROR)
            pcErr = cgGetErrorString(eError);

        if (pcErr)
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to compile shader %s from memory\nError: %s\n",
                pcEntryPoint, pcErr);
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to compile shader %s from memory\nError: "
                "NONE REPORTED\n", pcEntryPoint);
        }

        return false;
    }

    const char* pcProgram = cgGetProgramString(kProgram, CG_COMPILED_PROGRAM);
    assert (pcProgram && pcProgram[0] != '\0');
 
    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Assemble the shader from the file
    unsigned int uiFlags = 
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

#if defined(_DX8)
    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXASM_DEBUG | D3DXASM_SKIPVALIDATION);

    LPD3DXBUFFER pkConstants;

    HRESULT eResult = D3DXAssembleShader(pcProgram, strlen(pcProgram), 
        uiFlags, &pkConstants, &pkCode, &pkErrors);
#elif defined(_DX9)
    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXSHADER_DEBUG | D3DXSHADER_SKIPVALIDATION);

    HRESULT eResult = D3DXAssembleShader(pcProgram, strlen(pcProgram), NULL, 
        NULL, uiFlags, &pkCode, &pkErrors);
#endif
    if (FAILED(eResult))
    {
        char* pcErr = NULL;
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcErr = new char[pkErrors->GetBufferSize()];
                assert (pcErr);
                strcpy(pcErr, (const char*)pvBuff);

                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                    "Failed to assemble shader %s from memory\nError: %s\n",
                    pcEntryPoint, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader %s from memory\nError: "
                "NONE REPORTED\n", pcEntryPoint);
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

#if defined(_DX8)
    if (pkConstants)
    {
        uiConstantSize = pkConstants->GetBufferSize();
        if (m_uiConstantBufferSize < uiConstantSize)
        {
            delete[] m_pvConstantBuffer;
            m_pvConstantBuffer = new BYTE[uiConstantSize];
            assert(m_pvConstantBuffer);
            m_uiConstantBufferSize = uiConstantSize;
        }

        memcpy(m_pvConstantBuffer, pkConstants->GetBufferPointer(), 
            uiConstantSize);
        pvConstantData = m_pvConstantBuffer;

        pkConstants->Release();
    }
#endif //#if defined(_DX8)

    assert (pkCode);
    uiCodeSize = pkCode->GetBufferSize();
    pvCode = new BYTE[uiCodeSize];
    assert(pvCode);
    memcpy(pvCode, pkCode->GetBufferPointer(), uiCodeSize);
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
}
//---------------------------------------------------------------------------
