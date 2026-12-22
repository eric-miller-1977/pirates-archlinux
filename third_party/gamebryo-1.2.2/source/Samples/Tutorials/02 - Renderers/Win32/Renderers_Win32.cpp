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

#include "Renderers.h"
#if defined(_DX8)
#include <NiDX8Renderer.h>
#else
#include <NiDX9Renderer.h>
#endif
//---------------------------------------------------------------------------
bool Renderers::CreateRenderer()
{
    // The NiApplication framework provides renderer creation, however, we  
    // can override the default CreateRenderer as we have done here. In this
    // instance, we create a basic renderer for our platform and then  
    // change the background color red to boot.
    //
    // In subsequent tutorials, we won't bother overriding the renderer,
    // as the one provided by the framework is adequate for our purposes and
    // we can always change the background color at a later time.
    
    m_spRenderer = NiD3DRenderer::Create(640, 480,
        NiD3DRenderer::USE_NOFLAGS, GetWindowReference(), 
        GetRenderWindowReference());

    if (m_spRenderer == NULL)
    {
        NiMessageBox("Unable to create a renderer!", "Renderer Failure!");
        QuitApplication();
        return false;
    }
    else
    {
        m_spRenderer->SetBackgroundColor(m_kBackgroundColor);
    }
    
    return true;
}
//---------------------------------------------------------------------------
