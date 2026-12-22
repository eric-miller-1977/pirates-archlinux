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

#include "NiD3DShaderProgramCreator.h"

unsigned int NiD3DShaderProgramCreator::ms_uiUniversalShaderCreationFlags = 0;

D3DDevicePtr NiD3DShaderProgramCreator::ms_pkD3DDevice = NULL;
NiD3DRenderer* NiD3DShaderProgramCreator::ms_pkD3DRenderer = NULL;

//---------------------------------------------------------------------------
void NiD3DShaderProgramCreator::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (ms_pkD3DRenderer)
        SetD3DDevice(ms_pkD3DRenderer->GetD3DDevice());
    else 
        SetD3DDevice(0);
}
//---------------------------------------------------------------------------
void NiD3DShaderProgramCreator::SetD3DDevice(D3DDevicePtr pkD3DDevice)
{
    if (ms_pkD3DDevice)
        D3D_POINTER_RELEASE(ms_pkD3DDevice);
    ms_pkD3DDevice = pkD3DDevice;
    if (ms_pkD3DDevice)
        D3D_POINTER_REFERENCE(ms_pkD3DDevice);
}
//---------------------------------------------------------------------------
