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

#include <NiD3DShaderFactory.h>
#include <NiD3DShaderProgramFactory.h>

#include "NiCgShaderContext.h"
#include "NiD3DShaderProgramCreatorCg.h"
#include "NiD3DCgVertexShader.h"
#include "NiD3DCgPixelShader.h"

NiD3DShaderProgramCreatorCg* 
    NiD3DShaderProgramCreatorCg::ms_pkCreator = NULL;

//---------------------------------------------------------------------------
NiD3DVertexShader* NiD3DShaderProgramCreatorCg::CreateVertexShaderFromFile(
    const char* pcFileName, const char* pcShaderName, const char* pcEntryPoint, 
    const char* pcShaderTarget, NiD3DVertexDeclaration hDecl, 
    unsigned int uiUsage, bool bSoftwareVP)
{
#if defined(_DX8)
    cgD3D8SetDevice(ms_pkD3DDevice);
#elif defined(_DX9)
    cgD3D9SetDevice(ms_pkD3DDevice);
#endif

    NiD3DCgVertexShader* pkVertexShader = 
        new NiD3DCgVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return NULL;

    CGprofile eProfile = GetEnumFromProfileString(pcShaderTarget);
    if (eProfile == CG_PROFILE_UNKNOWN)
#if defined(_DX8)
        eProfile = cgD3D8GetLatestVertexProfile();
#elif defined(_DX9)
        eProfile = cgD3D9GetLatestVertexProfile();
#endif

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;
    CGprogram kProgram = NULL;

    if (!LoadShaderCodeFromFile(pcFileName, pcEntryPoint, eProfile, pvCode, 
        uiCodeSize, pvConstantData, uiConstantSize, kProgram))
    {
        delete pkVertexShader;
        return 0;
    }

    // Now, create the shader
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, hDecl, 
        uiUsage, pvConstantData, uiConstantSize, bSoftwareVP);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(pcFileName);
    pkVertexShader->SetCode(uiCodeSize, pvCode);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle(hShader);
    pkVertexShader->SetUsage(uiUsage);
    pkVertexShader->SetVertexDeclaration(hDecl);
    pkVertexShader->SetSoftwareVertexProcessing(bSoftwareVP);
    pkVertexShader->SetEntryPoint(pcEntryPoint);
    pkVertexShader->SetShaderTarget(pcShaderTarget);
    pkVertexShader->SetCgProgram(kProgram);

    return pkVertexShader;
}
//---------------------------------------------------------------------------
NiD3DVertexShader* NiD3DShaderProgramCreatorCg::CreateVertexShaderFromBuffer(
    const void* pvBuffer, unsigned int uiBufferSize, const char* pcShaderName, 
    const char* pcEntryPoint, const char* pcShaderTarget, 
    NiD3DVertexDeclaration hDecl, unsigned int uiUsage, bool bSoftwareVP)
{
#if defined(_DX8)
    cgD3D8SetDevice(ms_pkD3DDevice);
#elif defined(_DX9)
    cgD3D9SetDevice(ms_pkD3DDevice);
#endif

    NiD3DCgVertexShader* pkVertexShader = 
        new NiD3DCgVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return NULL;

    CGprofile eProfile = GetEnumFromProfileString(pcShaderTarget);
    if (eProfile == CG_PROFILE_UNKNOWN)
#if defined(_DX8)
        eProfile = cgD3D8GetLatestVertexProfile();
#elif defined(_DX9)
        eProfile = cgD3D9GetLatestVertexProfile();
#endif

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;
    CGprogram kProgram = NULL;

    if (!LoadShaderCodeFromBuffer(pvBuffer, pcEntryPoint, eProfile, pvCode, 
        uiCodeSize, pvConstantData, uiConstantSize, kProgram))
    {
        delete pkVertexShader;
        return 0;
    }

    // Now, create the shader
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, hDecl, 
        uiUsage, pvConstantData, uiConstantSize, bSoftwareVP);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(NULL);
    pkVertexShader->SetCode(uiCodeSize, pvCode);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle(hShader);
    pkVertexShader->SetUsage(uiUsage);
    pkVertexShader->SetVertexDeclaration(hDecl);
    pkVertexShader->SetSoftwareVertexProcessing(bSoftwareVP);
    pkVertexShader->SetEntryPoint(pcEntryPoint);
    pkVertexShader->SetShaderTarget(pcShaderTarget);
    pkVertexShader->SetCgProgram(kProgram);

    return pkVertexShader;
}
//---------------------------------------------------------------------------
NiD3DPixelShader* NiD3DShaderProgramCreatorCg::CreatePixelShaderFromFile(
    const char* pcFileName, const char* pcShaderName, const char* pcEntryPoint, 
    const char* pcShaderTarget)
{
#if defined(_DX8)
    cgD3D8SetDevice(ms_pkD3DDevice);
#elif defined(_DX9)
    cgD3D9SetDevice(ms_pkD3DDevice);
#endif

    NiD3DCgPixelShader* pkPixelShader = 
        new NiD3DCgPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return NULL;

    CGprofile eProfile = GetEnumFromProfileString(pcShaderTarget);
    if (eProfile == CG_PROFILE_UNKNOWN)
#if defined(_DX8)
        eProfile = cgD3D8GetLatestPixelProfile();
#elif defined(_DX9)
        eProfile = cgD3D9GetLatestPixelProfile();
#endif

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;
    CGprogram kProgram = NULL;

    if (!LoadShaderCodeFromFile(pcFileName, pcEntryPoint, eProfile, pvCode, 
        uiCodeSize, pvConstantData, uiConstantSize, kProgram))
    {
        delete pkPixelShader;
        return 0;
    }

    // Now, create the shader
    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(pcFileName);
    pkPixelShader->SetCode(uiCodeSize, pvCode);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle(hShader);
    pkPixelShader->SetEntryPoint(pcEntryPoint);
    pkPixelShader->SetShaderTarget(pcShaderTarget);
    pkPixelShader->SetCgProgram(kProgram);

    return pkPixelShader;
}
//---------------------------------------------------------------------------
NiD3DPixelShader* NiD3DShaderProgramCreatorCg::CreatePixelShaderFromBuffer(
    const void* pvBuffer, unsigned int uiBufferSize, const char* pcShaderName, 
    const char* pcEntryPoint, const char* pcShaderTarget)
{
#if defined(_DX8)
    cgD3D8SetDevice(ms_pkD3DDevice);
#elif defined(_DX9)
    cgD3D9SetDevice(ms_pkD3DDevice);
#endif

    NiD3DCgPixelShader* pkPixelShader = 
        new NiD3DCgPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return NULL;

    CGprofile eProfile = GetEnumFromProfileString(pcShaderTarget);
    if (eProfile == CG_PROFILE_UNKNOWN)
#if defined(_DX8)
        eProfile = cgD3D8GetLatestPixelProfile();
#elif defined(_DX9)
        eProfile = cgD3D9GetLatestPixelProfile();
#endif

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;
    CGprogram kProgram = NULL;

    if (!LoadShaderCodeFromBuffer(pvBuffer, pcEntryPoint, eProfile, pvCode, 
        uiCodeSize, pvConstantData, uiConstantSize, kProgram))
    {
        delete pkPixelShader;
        return 0;
    }

    // Now, create the shader
    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(NULL);
    pkPixelShader->SetCode(uiCodeSize, pvCode);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle(hShader);
    pkPixelShader->SetEntryPoint(pcEntryPoint);
    pkPixelShader->SetShaderTarget(pcShaderTarget);
    pkPixelShader->SetCgProgram(kProgram);

    return pkPixelShader;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorCg::RecreateVertexShader(
    NiD3DVertexShader* pkVertexShader)
{
    void* pvCode = pkVertexShader->GetCode();

    if (pvCode == NULL)
        return false;

    NiD3DVertexDeclaration hDecl = pkVertexShader->GetVertexDeclaration();
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, 
        hDecl, pkVertexShader->GetUsage());

    if (hShader == 0)
        return false;
    
    // Set the shader handle
    pkVertexShader->SetShaderHandle(hShader);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorCg::RecreatePixelShader(
    NiD3DPixelShader* pkPixelShader)
{
    void* pvCode = pkPixelShader->GetCode();

    if (pvCode == NULL)
        return false;

    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
        return false;

    // Set the shader handle
    pkPixelShader->SetShaderHandle(hShader);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgramCreatorCg::LoadShaderCodeFromFile(
    const char* pcFileName, const char* pcEntryPoint, 
    CGprofile eProfile, void*& pvCode, unsigned int& uiCodeSize, 
    void*& pvConstantData, unsigned int& uiConstantSize,
    CGprogram& kProgram)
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
    // This code should be parallel between these functions:
    // NiD3DShaderProgramCreatorCg::LoadShaderCodeFromFile
    // NiD3DShaderProgramCreatorCg::LoadShaderCodeFromBuffer
    // NiD3DShaderProgramCreatorCgObj::LoadShaderCodeFromFile
    // NiD3DShaderProgramCreatorCgObj::LoadShaderCodeFromBuffer
#if defined(_DX8)
    const char* apcOptions[] = 
    {
        cgD3D8GetOptimalOptions(eProfile),
        NULL
    };

    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_SOURCE, acShaderPath, eProfile, pcEntryPoint, apcOptions);
#elif defined(_DX9)
    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_SOURCE, acShaderPath, eProfile, pcEntryPoint, 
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
                "Failed to compile shader %s in file %s\nError: %s\n",
                pcEntryPoint, pcFileName, pcErr);
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to compile shader %s in file %s\nError: "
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
bool NiD3DShaderProgramCreatorCg::LoadShaderCodeFromBuffer(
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
        CG_SOURCE, (char*)pvBuffer, eProfile, pcEntryPoint, apcOptions);
#elif defined(_DX9)
    kProgram = cgCreateProgramFromFile(NiCgShaderContext::GetCgContext(), 
        CG_SOURCE, (char*)pvBuffer, eProfile, pcEntryPoint, 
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
CGprofile NiD3DShaderProgramCreatorCg::GetEnumFromProfileString(
    const char* pcShaderTarget)
{
    if (pcShaderTarget == NULL || pcShaderTarget[0] == '\0')
        return CG_PROFILE_UNKNOWN;

    unsigned int uiStrLen = strlen(pcShaderTarget) + 1;
    if (uiStrLen > m_uiShaderTargetTempSize)
    {
        delete[] m_pcShaderTargetTemp;
        m_pcShaderTargetTemp = new char[uiStrLen];
        m_uiShaderTargetTempSize = uiStrLen;
    }

    for (unsigned int i = 0; i < uiStrLen; i++)
        m_pcShaderTargetTemp[i] = tolower(pcShaderTarget[i]);

    return cgGetProfile(m_pcShaderTargetTemp);
}
//---------------------------------------------------------------------------
