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
#include "NiD3DRendererPCH.h"

#include "NiD3DShaderProgramCreatorAsm.h"
#include "NiD3DShaderFactory.h"
#include "NiD3DShaderProgramFactory.h"

//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorAsm::LoadShaderCodeFromFile(
    const char* pcFileName, void*& pvCode, unsigned int& uiCodeSize, 
    void*& pvConstantData, unsigned int& uiConstantSize)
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

    LPD3DXBUFFER pkConstants;
    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Assemble the shader from the file
    unsigned int uiFlags = 
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXASM_DEBUG | D3DXASM_SKIPVALIDATION);

    HRESULT eResult = D3DXAssembleShaderFromFile(acShaderPath, uiFlags, 
        &pkConstants, &pkCode, &pkErrors);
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
                    "Failed to assemble shader %s\nError: %s\n",
                    pcFileName, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader %s\nError: NONE REPORTED\n",
                pcFileName);
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

    if (pkConstants)
    {
        uiConstantSize = pkConstants->GetBufferSize();
        if (uiConstantSize)
        {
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
        }
        pkConstants->Release();
    }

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
bool NiD3DShaderProgramCreatorAsm::LoadShaderCodeFromBuffer(
    const void* pvBuffer, unsigned int uiBufferSize, void*& pvCode, 
    unsigned int& uiCodeSize, void*& pvConstantData, 
    unsigned int& uiConstantSize)
{
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

    // Verify the buffer
    if (pvBuffer == NULL || uiBufferSize == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader buffer\n");
        return false;
    }

    LPD3DXBUFFER pkConstants;
    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Assemble the shader from the buffer
    unsigned int uiFlags = 
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXASM_DEBUG | D3DXASM_SKIPVALIDATION);

    HRESULT eResult = D3DXAssembleShader((char*)pvBuffer, uiBufferSize,
        uiFlags, &pkConstants, &pkCode, &pkErrors);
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
                    "Failed to assemble shader from memory\nError: %s\n",
                    pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader from memory\n"
                "Error: NONE REPORTED\n");
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

    if (pkConstants)
    {
        uiConstantSize = pkConstants->GetBufferSize();
        if (uiConstantSize)
        {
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
        }
        pkConstants->Release();
    }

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
