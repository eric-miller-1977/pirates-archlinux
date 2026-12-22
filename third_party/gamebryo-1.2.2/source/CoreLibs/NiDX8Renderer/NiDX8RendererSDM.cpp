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

#include "NiDX8RendererSDM.h"
#include "NiDX8Renderer.h"
#include "NiD3DShaderDeclaration.h"
#include "NiD3DShader.h"
#include "NiD3DShaderFactory.h"
#include "NiD3DShaderProgramFactory.h"
#include "NiD3DShaderProgramCreator.h"
#include "NiD3DShaderProgramCreatorAsm.h"
#include "NiD3DShaderProgramCreatorObj.h"

NiImplementSDMConstructor(NiDX8Renderer);

#ifdef NIDX8RENDERER_EXPORT
NiImplementDllMain(NiDX8Renderer);
#endif

//---------------------------------------------------------------------------
void NiDX8RendererSDM::Init()
{
    NiImplementSDMInitCheck();

    NiD3DRenderStateGroup::InitializePools();
    NiD3DTextureStageGroup::InitializePools();
    NiD3DShader::InitializePools();

    NiD3DShaderDeclaration::_SDMInit();
    NiD3DShaderFactory::_SDMInit();
    NiD3DShaderProgramFactory::_SDMInit();

    NiD3DShaderProgramCreator::_SDMInit();
    NiD3DShaderProgramCreatorAsm::_SDMInit();
    NiD3DShaderProgramCreatorObj::_SDMInit();
}
//---------------------------------------------------------------------------
void NiDX8RendererSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiD3DShaderProgramCreatorObj::_SDMShutdown();
    NiD3DShaderProgramCreatorAsm::_SDMShutdown();
    NiD3DShaderProgramCreator::_SDMShutdown();

    NiD3DShaderProgramFactory::_SDMShutdown();
    NiD3DShaderFactory::_SDMShutdown();
    NiD3DShaderDeclaration::_SDMShutdown();

    NiD3DShader::ShutdownPools();
    NiD3DRenderStateGroup::ShutdownPools();
    NiD3DTextureStageGroup::ShutdownPools();

    NiDX8Renderer::_SDMShutdown();

}
//---------------------------------------------------------------------------
