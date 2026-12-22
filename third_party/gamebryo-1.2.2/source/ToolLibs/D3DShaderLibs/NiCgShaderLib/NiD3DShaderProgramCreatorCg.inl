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
inline NiD3DShaderProgramCreatorCg::NiD3DShaderProgramCreatorCg() :
    m_pcShaderTargetTemp(NULL),
    m_uiShaderTargetTempSize(0),
    m_uiShaderCreationFlags(0),
    m_pvConstantBuffer(NULL),
    m_uiConstantBufferSize(0)
{ /* */ }
//---------------------------------------------------------------------------
inline NiD3DShaderProgramCreatorCg::~NiD3DShaderProgramCreatorCg()
{
    delete[] m_pvConstantBuffer;
    delete[] m_pcShaderTargetTemp;
}
//---------------------------------------------------------------------------
inline unsigned int NiD3DShaderProgramCreatorCg::GetShaderCreationFlags()
    const
{
    return m_uiShaderCreationFlags;
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCg::SetShaderCreationFlags(
    unsigned int uiFlags)
{
    m_uiShaderCreationFlags = uiFlags;
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCg::_SDMInit()
{
    ms_pkCreator = new NiD3DShaderProgramCreatorCg();

    NiD3DShaderProgramFactory::RegisterShaderCreator("cg", ms_pkCreator);
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCg::_SDMShutdown()
{
    Shutdown();
}
//---------------------------------------------------------------------------
inline NiD3DShaderProgramCreatorCg* 
    NiD3DShaderProgramCreatorCg::GetInstance()
{
    return ms_pkCreator;
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCg::Shutdown()
{
    if (ms_pkCreator)
        NiD3DShaderProgramFactory::UnregisterShaderCreator(ms_pkCreator);
    delete ms_pkCreator;
    ms_pkCreator = NULL;
}
//---------------------------------------------------------------------------
