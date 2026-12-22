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

#include "NiD3DShaderProgramCreator.h"
#include "NiD3DShaderFactory.h"

#include <D3DX8.h>
#if defined(_DEBUG)
    #pragma comment(lib, "D3DX8dt.lib")
#else//#if defined(_DEBUG)
    #pragma comment(lib, "D3DX8.lib")
#endif //#if defined(_DEBUG)

//---------------------------------------------------------------------------
NiD3DVertexShaderHandle NiD3DShaderProgramCreator::CreateVertexShader(
    void* pvCode, NiD3DVertexDeclaration& hDecl, unsigned int uiUsage, 
    void* pvConstantData, unsigned int uiConstantSize, bool bSoftwareVP)
{
    assert(ms_pkD3DDevice);

    if (bSoftwareVP && ms_pkD3DRenderer->GetSWVertexCapable())
    {
        uiUsage |= D3DUSAGE_SOFTWAREPROCESSING;
    }

    // Copy declaration into new array, adding more room if necessary
    unsigned int uiConstantElements = uiConstantSize / sizeof(DWORD);

    unsigned int uiDeclSize = 1;
    DWORD* pkIterator = hDecl;
    while (*pkIterator++ != D3DVSD_END())
        uiDeclSize++;

    unsigned int uiNewDeclSize = uiDeclSize + uiConstantElements;
    DWORD* pkNewDecl = new DWORD[uiNewDeclSize];
    if (pvConstantData)
    {
        assert (uiConstantSize && (uiConstantSize % sizeof(DWORD) == 0));
        memcpy(pkNewDecl, pvConstantData, uiConstantSize);
    }

    memcpy(pkNewDecl + uiConstantElements, hDecl, 
        uiDeclSize * sizeof(DWORD));

    hDecl = pkNewDecl;

    DWORD dwHandle;
    HRESULT eResult = ms_pkD3DDevice->CreateVertexShader(hDecl, 
        (CONST DWORD*)pvCode, &dwHandle, uiUsage);
    if (FAILED(eResult))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to create vertex shader\nError 0x%08x\n", eResult);
        return 0;
    }

    return (NiD3DVertexShaderHandle)dwHandle;
}
//---------------------------------------------------------------------------
NiD3DPixelShaderHandle NiD3DShaderProgramCreator::CreatePixelShader(
    void* pvCode)
{
    assert(ms_pkD3DDevice);

    DWORD dwHandle;

    HRESULT eResult = ms_pkD3DDevice->CreatePixelShader(
        (const DWORD*)pvCode, &dwHandle);
    if (FAILED(eResult))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to create pixel shader\nError 0x%08x\n", eResult);
        return 0;
    }

    return (NiD3DPixelShaderHandle)dwHandle;
}
//---------------------------------------------------------------------------
