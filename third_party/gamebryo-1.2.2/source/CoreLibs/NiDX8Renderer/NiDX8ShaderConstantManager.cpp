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

#include "NiDX8ShaderConstantManager.h"

//---------------------------------------------------------------------------
NiDX8ShaderConstantManager::NiDX8ShaderConstantManager(
    NiD3DRenderer* pkD3DRenderer, const D3DCAPS8& kD3DCaps8) :
    NiD3DShaderConstantManager(pkD3DRenderer)

{
    m_uiNumFloatVSConstants = kD3DCaps8.MaxVertexShaderConst;


    // Special-case software vertex shaders
    if (m_uiNumFloatVSConstants == 0 && pkD3DRenderer->GetSWVertexCapable())
    {
        m_bSoftwareOnlyVP = true;
        m_uiNumFloatVSConstants = 96;
    }
    else
    {
        m_bSoftwareOnlyVP = false;
    }

    unsigned int uiPixelShaderVersion = kD3DCaps8.PixelShaderVersion;

    unsigned int uiMajorPSVersion = 
        D3DSHADER_VERSION_MAJOR(uiPixelShaderVersion);

    if (uiMajorPSVersion == 1)
        m_uiNumFloatPSConstants = 8;

    // Mark all registers as clean
    m_uiFirstDirtyFloatVSReg = m_uiNumFloatVSConstants;
    m_uiFirstDirtyFloatPSReg = m_uiNumFloatPSConstants;

    if (m_uiNumFloatVSConstants > 0)
    {
        unsigned int uiNumElements = m_uiNumFloatVSConstants * 4;
        m_pfFloatVSConstantData = new float[uiNumElements];
        memset(m_pfFloatVSConstantData, 0, 
            uiNumElements * sizeof(*m_pfFloatVSConstantData));

        m_pfSavedFloatVSConstantData = new float[uiNumElements];
        memset(m_pfSavedFloatVSConstantData, 0, 
            uiNumElements * sizeof(*m_pfSavedFloatVSConstantData));
    }

    if (m_uiNumFloatPSConstants > 0)
    {
        unsigned int uiNumElements = m_uiNumFloatPSConstants * 4;
        m_pfFloatPSConstantData = new float[uiNumElements];
        memset(m_pfFloatPSConstantData, 0, 
            uiNumElements * sizeof(*m_pfFloatPSConstantData));

        m_pfSavedFloatPSConstantData = new float[uiNumElements];
        memset(m_pfSavedFloatPSConstantData, 0, 
            uiNumElements * sizeof(*m_pfSavedFloatPSConstantData));
    }

    // DX8 had no provisions for Int or Bool shader constants.
}
//---------------------------------------------------------------------------
NiDX8ShaderConstantManager::~NiDX8ShaderConstantManager()
{ /* */ }
//---------------------------------------------------------------------------
NiDX8ShaderConstantManager* NiDX8ShaderConstantManager::Create(
    NiD3DRenderer* pkRenderer, const D3DCAPS8& kD3DCaps8)
{
    return new NiDX8ShaderConstantManager(pkRenderer, kD3DCaps8);
}
//---------------------------------------------------------------------------
void NiDX8ShaderConstantManager::CommitChanges()
{
    if (m_bSoftwareOnlyVP &&
        m_pkD3DRenderer->GetRenderState()->GetSoftwareVertexProcessing() == 
        false)
    {
        // Do not update VS constants if not doing SW vertex processing
        m_uiFirstDirtyFloatVSReg = m_uiNumFloatVSConstants;
        m_uiFirstCleanFloatVSReg = 0;
    }

    if (m_uiFirstDirtyFloatVSReg < m_uiFirstCleanFloatVSReg)
    {
        HRESULT hr = m_pkD3DDevice->SetVertexShaderConstant(
            m_uiFirstDirtyFloatVSReg, 
            m_pfFloatVSConstantData + m_uiFirstDirtyFloatVSReg * 4,
            m_uiFirstCleanFloatVSReg - m_uiFirstDirtyFloatVSReg);
        assert (SUCCEEDED(hr));
    }

    if (m_uiFirstDirtyFloatPSReg < m_uiFirstCleanFloatPSReg)
    {
        HRESULT hr = m_pkD3DDevice->SetPixelShaderConstant(
            m_uiFirstDirtyFloatPSReg, 
            m_pfFloatPSConstantData + m_uiFirstDirtyFloatPSReg * 4,
            m_uiFirstCleanFloatPSReg - m_uiFirstDirtyFloatPSReg);
        assert (SUCCEEDED(hr));
    }

    // DX8 had no provisions for Int or Bool shader constants.

    // Mark all registers as clean
    m_uiFirstDirtyFloatVSReg = m_uiNumFloatVSConstants;
    m_uiFirstDirtyFloatPSReg = m_uiNumFloatPSConstants;
    m_uiFirstCleanFloatVSReg = 0;
    m_uiFirstCleanFloatPSReg = 0;
}
//---------------------------------------------------------------------------
