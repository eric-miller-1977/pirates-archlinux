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

#include "NiD3DVertexShader.h"
#include "NiD3DShaderProgramFactory.h"

//---------------------------------------------------------------------------
NiD3DVertexShader::~NiD3DVertexShader()
{
    NiD3DShaderProgramFactory::ReleaseVertexShader(this);
    DestroyRendererData();

#if defined(_DX8) || defined(_XBOX)
    delete [] m_hDecl;
#endif  //#if defined(_DX8) || defined(_XBOX)
}
//---------------------------------------------------------------------------
void NiD3DVertexShader::DestroyRendererData()
{
    if (m_hShader)
        m_pkD3DRenderer->PurgeVertexShader(this);
}
//---------------------------------------------------------------------------
void NiD3DVertexShader::RecreateRendererData()
{
    NiD3DShaderProgramFactory::RecreateVertexShader(this);
}
//---------------------------------------------------------------------------
bool NiD3DVertexShader::SetVertexShaderConstant(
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
            return m_pkD3DRenderState->SetVertexShaderConstantB(
                pkEntry->GetShaderRegister(), (const BOOL*)pvDataSource, 
                uiRegisterCount);
        }
        else if (pkEntry->IsUnsignedInt())
        {
            return m_pkD3DRenderState->SetVertexShaderConstantI(
                pkEntry->GetShaderRegister(), (const int*)pvDataSource, 
                uiRegisterCount);
        }
#endif //#if defined(_DX9)

        return m_pkD3DRenderState->SetVertexShaderConstantF(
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
                bSuccess = m_pkD3DRenderState->SetVertexShaderConstantB(i,
                    (const BOOL*)pvDataSource, uiExpectedRegCount);
            }
            else if (pkEntry->IsUnsignedInt())
            {
                bSuccess = m_pkD3DRenderState->SetVertexShaderConstantI(i,
                    (const int*)pvDataSource, uiExpectedRegCount);
            }
            else
#endif //#if defined(_DX9)

                bSuccess = m_pkD3DRenderState->SetVertexShaderConstantF(i, 
                    (const float*)pvDataSource, uiExpectedRegCount);

            if (bSuccess == false)
                return false;
        }
        return true;
    }
}
//---------------------------------------------------------------------------
bool NiD3DVertexShader::SetVertexShaderConstantArray(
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
        bool bSuccess = m_pkD3DRenderState->SetVertexShaderConstantF(
            uiRegister, ((const float*)pvDataSource) + 
            (usNewIndex * uiRegistersPerEntry * 4), uiRegistersPerEntry);
        if (bSuccess = false)
            return false;
        uiRegister += uiRegistersPerEntry;
    }

    return true;
}
//---------------------------------------------------------------------------
