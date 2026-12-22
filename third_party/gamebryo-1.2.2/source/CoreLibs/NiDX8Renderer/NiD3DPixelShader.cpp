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

#include "NiD3DPixelShader.h"
#include "NiD3DShaderProgramFactory.h"

//---------------------------------------------------------------------------
NiD3DPixelShader::~NiD3DPixelShader()
{
    NiD3DShaderProgramFactory::ReleasePixelShader(this);
    DestroyRendererData();
    m_hShader = 0;
}
//---------------------------------------------------------------------------
void NiD3DPixelShader::DestroyRendererData()
{
    if (m_hShader)
        m_pkD3DRenderer->PurgePixelShader(this);
}
//---------------------------------------------------------------------------
void NiD3DPixelShader::RecreateRendererData()
{
    NiD3DShaderProgramFactory::RecreatePixelShader(this);
}
//---------------------------------------------------------------------------
bool NiD3DPixelShader::SetPixelShaderConstant(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int uiRegisterCount)
{
    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    if (uiRegisterCount == 0)
    {
        uiRegisterCount = pkEntry->GetRegisterCount();
        if (uiRegisterCount == 0)
            uiRegisterCount = 1;
    }


    unsigned int uiExpectedRegCount = (pkEntry->IsMatrix3() ? 3 : 
        (pkEntry->IsMatrix4() ? 4 : 1));

    if (uiRegisterCount == uiExpectedRegCount)
    {
#if defined(_DX9)
        if (pkEntry->IsBool())
        {
            return m_pkD3DRenderState->SetPixelShaderConstantB(
                pkEntry->GetShaderRegister(), (const BOOL*)pvDataSource, 
                uiRegisterCount);
        }
        else if (pkEntry->IsUnsignedInt())
        {
            return m_pkD3DRenderState->SetPixelShaderConstantI(
                pkEntry->GetShaderRegister(), (const int*)pvDataSource, 
                uiRegisterCount);
        }
#endif //#if defined(_DX9)

        return m_pkD3DRenderState->SetPixelShaderConstantF(
            pkEntry->GetShaderRegister(), (const float*)pvDataSource, 
            uiRegisterCount);
    }
    else
    {
        for (unsigned int i = pkEntry->GetShaderRegister(); 
            i < uiRegisterCount; i += uiExpectedRegCount)
        {
            bool bSuccess = false;
#if defined(_DX9)
            if (pkEntry->IsBool())
            {
                bSuccess = m_pkD3DRenderState->SetPixelShaderConstantB(i,
                    (const BOOL*)pvDataSource, uiExpectedRegCount);
            }
            else if (pkEntry->IsUnsignedInt())
            {
                bSuccess = m_pkD3DRenderState->SetPixelShaderConstantI(i,
                    (const int*)pvDataSource, uiExpectedRegCount);
            }
            else
#endif //#if defined(_DX9)
                bSuccess = m_pkD3DRenderState->SetPixelShaderConstantF(i, 
                    (const float*)pvDataSource, uiExpectedRegCount);

            if (bSuccess == false)
                return false;
        }
        return true;
    }
}
//---------------------------------------------------------------------------
bool NiD3DPixelShader::SetPixelShaderConstantArray(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int uiNumEntries, unsigned int uiRegistersPerEntry,
    unsigned short* pusReorderArray)
{
    // Currently set array for matrices only!
    if (!pkEntry->IsMatrix3() && !pkEntry->IsMatrix4())
        return false;

    unsigned int uiRegister = pkEntry->GetShaderRegister();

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
