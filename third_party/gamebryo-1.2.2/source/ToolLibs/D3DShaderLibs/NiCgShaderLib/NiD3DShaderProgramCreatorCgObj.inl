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
inline NiD3DShaderProgramCreatorCgObj::NiD3DShaderProgramCreatorCgObj()
{ /* */ }
//---------------------------------------------------------------------------
inline NiD3DShaderProgramCreatorCgObj::~NiD3DShaderProgramCreatorCgObj()
{ /* */ }
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCgObj::_SDMInit()
{
    ms_pkCreator = new NiD3DShaderProgramCreatorCgObj();

    NiD3DShaderProgramFactory::RegisterShaderCreator("cgo", ms_pkCreator);
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCgObj::_SDMShutdown()
{
    Shutdown();
}
//---------------------------------------------------------------------------
inline NiD3DShaderProgramCreatorCgObj* 
    NiD3DShaderProgramCreatorCgObj::GetInstance()
{
    return ms_pkCreator;
}
//---------------------------------------------------------------------------
inline void NiD3DShaderProgramCreatorCgObj::Shutdown()
{
    if (ms_pkCreator)
        NiD3DShaderProgramFactory::UnregisterShaderCreator(ms_pkCreator);
    delete ms_pkCreator;
    ms_pkCreator = NULL;
}
//---------------------------------------------------------------------------
