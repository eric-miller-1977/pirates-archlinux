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

#include "NiD3DShaderProgram.h"
#include "NiD3DRendererHeaders.h"

//---------------------------------------------------------------------------
void NiD3DShaderProgram::SetD3DDevice(D3DDevicePtr pkD3DDevice)
{
    if (m_pkD3DDevice)
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    m_pkD3DDevice = pkD3DDevice;
    if (m_pkD3DDevice)
        D3D_POINTER_REFERENCE(m_pkD3DDevice);
}
//---------------------------------------------------------------------------
void NiD3DShaderProgram::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
    {
        SetD3DDevice(m_pkD3DRenderer->GetD3DDevice());
        SetD3DRenderState(m_pkD3DRenderer->GetRenderState());
    }
    else
    {
        SetD3DRenderState(0);
        SetD3DDevice(0);
    }
}
//---------------------------------------------------------------------------
void NiD3DShaderProgram::SetD3DRenderState(NiD3DRenderState* pkRS)
{
    m_pkD3DRenderState = pkRS;
}
//---------------------------------------------------------------------------
NiD3DShaderProgram::NiD3DShaderProgram(NiD3DRenderer* pkRenderer) :
    m_pszName(0), 
    m_pszShaderProgramName(0), 
    m_uiCodeSize(0), 
    m_pvCode(0), 
    m_pkCreator(NULL),
    m_pkD3DDevice(0), 
    m_pkD3DRenderer(0), 
    m_pkD3DRenderState(0)
{
    SetD3DRenderer(pkRenderer);
}
//---------------------------------------------------------------------------
NiD3DShaderProgram::~NiD3DShaderProgram()
{
    delete [] m_pszName;
    delete [] m_pszShaderProgramName;
    delete [] m_pvCode;

    SetD3DRenderer(0);
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgram::SetVertexShaderConstant(
    NiD3DShaderConstantMapEntry*, const void*, unsigned int)
{
    // Do nothing
    return false;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgram::SetVertexShaderConstantArray(
    NiD3DShaderConstantMapEntry*, const void*, unsigned int, unsigned int,
    unsigned short*)
{
    // Do nothing
    return false;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgram::SetPixelShaderConstant(
    NiD3DShaderConstantMapEntry*, const void*, unsigned int)
{
    // Do nothing
    return false;
}
//---------------------------------------------------------------------------
bool NiD3DShaderProgram::SetPixelShaderConstantArray(
    NiD3DShaderConstantMapEntry*, const void*, unsigned int, unsigned int,
    unsigned short*)
{
    // Do nothing
    return false;
}
//---------------------------------------------------------------------------
