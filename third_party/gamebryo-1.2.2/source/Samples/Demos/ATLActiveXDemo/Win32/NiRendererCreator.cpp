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

#include "StdAfx.h"
#include "NiRendererCreator.h"

#if defined(_DX8)
    #include "NiDX8Renderer.h"
    #pragma comment(lib, "NiDX8Renderer.lib")
#elif defined(_DX9)
    #include "NiDX9Renderer.h"
    #pragma comment(lib, "NiDX9Renderer.lib")
#endif

//---------------------------------------------------------------------------
NiRendererCreator::NiRendererCreator ()
{
}
//---------------------------------------------------------------------------
NiRendererPtr NiRendererCreator::Create (HWND hWnd)
{   
    char pErrorStr[512] = "No Error";

    // create a renderer
#if defined(_DX8)
    NiRendererPtr spRenderer = NiDX8Renderer::Create(0, 0,
        NiDX8Renderer::USE_16BITBUFFERS, hWnd, NULL);
#elif defined(_DX9)
    NiRendererPtr spRenderer = NiDX9Renderer::Create(0, 0,
        NiDX9Renderer::USE_16BITBUFFERS, hWnd, NULL);
#endif

    if (!spRenderer)
    {
        OutputDebugString("Direct3D renderer creation error: ");
        OutputDebugString(NiRenderer::GetLastErrorString());
        OutputDebugString("\n");
        return NULL;
    }
    spRenderer->SetBackgroundColor(NiColor(0.5f, 0.5f, 0.5f));
    return spRenderer;
}
//---------------------------------------------------------------------------
void NiRendererCreator::Shutdown ()
{
    /* */
}
//---------------------------------------------------------------------------

