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

#include <NiD3DShaderConstantMapEntry.h>
#include <NiD3DRenderState.h>

#include "NiD3DCgPixelShader.h"

//---------------------------------------------------------------------------
NiD3DCgPixelShader::~NiD3DCgPixelShader()
{
    delete[] m_pcEntryPoint;
    delete[] m_pcShaderTarget;

    if (m_kCgProgram)
    {
        cgDestroyProgram(m_kCgProgram);
        m_kCgProgram = NULL;
    }
}
//---------------------------------------------------------------------------
void NiD3DCgPixelShader::DestroyRendererData()
{
    NiD3DPixelShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void NiD3DCgPixelShader::RecreateRendererData()
{
    NiD3DPixelShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
bool NiD3DCgPixelShader::SetPixelShaderConstant(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int uiRegisterCount)
{
    if (m_kCgProgram == NULL || m_pkD3DRenderState == NULL)
        return false;

    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    const char* pcVariableName = pkEntry->GetVariableName();
    if (pcVariableName == NULL)
    {
        // If setting constants here, use register instead of key name?
        pcVariableName = pkEntry->GetKey();
    }

    CGparameter kVariable = cgGetNamedParameter(m_kCgProgram, pcVariableName);
    if (kVariable == NULL)
        return false;

    if (uiRegisterCount == 0)
    {
        uiRegisterCount = pkEntry->GetRegisterCount();
        if (uiRegisterCount == 0)
            uiRegisterCount = 1;
    }

    unsigned int uiExpectedRegCount = (pkEntry->IsMatrix3() ? 3 : 
        (pkEntry->IsMatrix4() ? 4 : 1));

    unsigned int uiRegister = cgGetParameterResourceIndex(kVariable);
    if (uiRegisterCount == uiExpectedRegCount)
    {
#if defined(_DX9)
        // Cg does not use Bool or Int shader constants!
        float afTemp[4];
        if (pkEntry->IsBool())
        {
            afTemp[0] = (*(BOOL*)pvDataSource ? 1.0f : 0.0f);
            afTemp[1] = afTemp[0];
            afTemp[2] = afTemp[0];
            afTemp[3] = afTemp[0];

            pvDataSource = afTemp;
        }
        else if (pkEntry->IsUnsignedInt())
        {
            afTemp[0] = (float)((int*)pvDataSource)[0];
            afTemp[1] = (float)((int*)pvDataSource)[1];
            afTemp[2] = (float)((int*)pvDataSource)[1];
            afTemp[3] = (float)((int*)pvDataSource)[1];

            pvDataSource = afTemp;
        }
#endif //#if defined(_DX9)
        return m_pkD3DRenderState->SetPixelShaderConstantF(
            uiRegister, (const float*)pvDataSource, 
            uiRegisterCount);
    }
    else
    {
#if defined(_DX9)
        // Cg does not use Bool or Int shader constants!
        float afTemp[4];
        if (pkEntry->IsBool())
        {
            assert (uiExpectedRegCount == 1);

            afTemp[0] = (*(BOOL*)pvDataSource ? 1.0f : 0.0f);
            afTemp[1] = afTemp[0];
            afTemp[2] = afTemp[0];
            afTemp[3] = afTemp[0];

            pvDataSource = afTemp;
        }
        else if (pkEntry->IsUnsignedInt())
        {
            assert (uiExpectedRegCount == 1);

            afTemp[0] = (float)((int*)pvDataSource)[0];
            afTemp[1] = (float)((int*)pvDataSource)[1];
            afTemp[2] = (float)((int*)pvDataSource)[1];
            afTemp[3] = (float)((int*)pvDataSource)[1];

            pvDataSource = afTemp;
        }
#endif //#if defined(_DX9)
        for (unsigned int i = uiRegister; 
            i < uiRegisterCount; i += uiExpectedRegCount)
        {
            bool bSuccess = m_pkD3DRenderState->SetPixelShaderConstantF(i, 
                (const float*)pvDataSource, uiExpectedRegCount);

            if (bSuccess == false)
                return false;
        }
        return true;
    }
}
//---------------------------------------------------------------------------
bool NiD3DCgPixelShader::SetPixelShaderConstantArray(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int uiNumEntries, unsigned int uiRegistersPerEntry,
    unsigned short* pusReorderArray)
{
    if (m_kCgProgram == NULL || m_pkD3DRenderState == NULL)
        return false;

    // Currently set array for matrices only!
    if (!pkEntry->IsMatrix3() && !pkEntry->IsMatrix4())
        return false;

    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    const char* pcVariableName = pkEntry->GetVariableName();
    if (pcVariableName == NULL)
    {
        // If setting constants here, use register instead of key name?
        pcVariableName = pkEntry->GetKey();
    }

    CGparameter kVariable = cgGetNamedParameter(m_kCgProgram, pcVariableName);
    if (kVariable == NULL)
        return false;

    unsigned int uiRegister = cgGetParameterResourceIndex(kVariable);

    for (unsigned int i = 0; i < uiNumEntries; i++)
    {
        unsigned short usNewIndex = pusReorderArray[i];
        bool bSuccess = m_pkD3DRenderState->SetPixelShaderConstantF(
            uiRegister, ((const float*)pvDataSource) + 
            (usNewIndex * uiRegistersPerEntry * 4), uiRegistersPerEntry);
        if (bSuccess = false)
            return false;
        uiRegister += uiRegistersPerEntry;
    }

    return true;
}
//---------------------------------------------------------------------------
