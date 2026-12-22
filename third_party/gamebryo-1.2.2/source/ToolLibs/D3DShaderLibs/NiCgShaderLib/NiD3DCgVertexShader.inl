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

//---------------------------------------------------------------------------
inline NiD3DCgVertexShader::NiD3DCgVertexShader(NiD3DRenderer* pkRenderer) :
    NiD3DVertexShader(pkRenderer), 
    m_pcEntryPoint(NULL),
    m_pcShaderTarget(NULL),
    m_kCgProgram(NULL)
{ /* */ }
//---------------------------------------------------------------------------
inline const char* NiD3DCgVertexShader::GetEntryPoint() const
{
    return m_pcEntryPoint;
}
//---------------------------------------------------------------------------
inline void NiD3DCgVertexShader::SetEntryPoint(const char* pcEntryPoint)
{
    if (m_pcEntryPoint == pcEntryPoint)
        return;

    delete[] m_pcEntryPoint;
    if (pcEntryPoint && pcEntryPoint[0] != '\0')
    {
        char* pcNewEntryPoint = new char[strlen(pcEntryPoint) + 1];
        assert (pcNewEntryPoint);
        strcpy(pcNewEntryPoint, pcEntryPoint);
        m_pcEntryPoint = pcNewEntryPoint;
    }
    else
    {
        m_pcEntryPoint = NULL;
    }
}
//---------------------------------------------------------------------------
inline const char* NiD3DCgVertexShader::GetShaderTarget() const
{
    return m_pcShaderTarget;
}
//---------------------------------------------------------------------------
inline void NiD3DCgVertexShader::SetShaderTarget(const char* pcShaderTarget)
{
    if (m_pcShaderTarget == pcShaderTarget)
        return;

    delete[] m_pcShaderTarget;
    if (pcShaderTarget && pcShaderTarget[0] != '\0')
    {
        char* pcNewShaderTarget = new char[strlen(pcShaderTarget) + 1];
        assert (pcNewShaderTarget);
        strcpy(pcNewShaderTarget, pcShaderTarget);
        m_pcShaderTarget = pcNewShaderTarget;
    }
    else
    {
        pcShaderTarget = NULL;
    }
}
//---------------------------------------------------------------------------
inline CGprogram NiD3DCgVertexShader::GetCgProgram() const
{
    return m_kCgProgram;
}
//---------------------------------------------------------------------------
inline void NiD3DCgVertexShader::SetCgProgram(CGprogram kProgram)
{
    m_kCgProgram = kProgram;
}
//---------------------------------------------------------------------------
