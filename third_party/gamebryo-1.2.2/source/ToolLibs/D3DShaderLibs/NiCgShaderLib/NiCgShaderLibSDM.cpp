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

#include "NiCgShaderLib.h"
#include "NiCgShaderLibSDM.h"

#include "NiCgShaderContext.h"
#include "NiD3DCgPixelShader.h"
#include "NiD3DCgVertexShader.h"
#include "NiD3DShaderProgramCreatorCg.h"
#include "NiD3DShaderProgramCreatorCgObj.h"

NiImplementSDMConstructor(NiCgShaderLib);

#ifdef NICGSHADERLIB_ENTRY
NiImplementDllMain(NiCgShaderLib);
#endif

//---------------------------------------------------------------------------
void NiCgShaderLibSDM::Init()
{
    NiImplementSDMInitCheck();

    NiCgShaderContext::_SDMInit();

    NiD3DShaderProgramCreatorCg::_SDMInit();
    NiD3DShaderProgramCreatorCgObj::_SDMInit();
}
//---------------------------------------------------------------------------
void NiCgShaderLibSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiD3DShaderProgramCreatorCgObj::_SDMShutdown();
    NiD3DShaderProgramCreatorCg::_SDMShutdown();

#if defined(_DX8)
    cgD3D8SetDevice(NULL);
#elif defined(_DX9)
    cgD3D9SetDevice(NULL);
#endif

    NiCgShaderContext::_SDMShutdown();
}
//---------------------------------------------------------------------------
