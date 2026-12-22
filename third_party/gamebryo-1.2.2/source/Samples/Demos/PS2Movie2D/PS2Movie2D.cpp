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

#include "PS2Movie2D.h"

#include "NiPS2BltSourceData.h"
#include <eeregs.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new PS2Movie;
}

//---------------------------------------------------------------------------
PS2Movie::PS2Movie() : NiApplication("PS2Movie", 640, 480)
{
}

//---------------------------------------------------------------------------
bool PS2Movie::CreateScene()
{
    if (!m_kMovie.Create("../1_6.ipu"))
        return false;

    NiPixelData* pkPixelData = m_kMovie.GetPixelData();

    m_spBlt = NiBltSource::Create(pkPixelData);

    NiPS2BltSourceData* pkData = (NiPS2BltSourceData*)
        m_spBlt->GetRendererData();
    m_pkTxfr = pkData->SetIPU(false);

    m_uiX = (m_spRenderer->GetBackbufferWidth() - pkPixelData->GetWidth())
        / 2;
    m_uiY = (m_spRenderer->GetBackbufferHeight() - pkPixelData->GetHeight())
        / 2;
    
    // create empty scene graph
    m_spScene = new NiNode;

    return true;
}

//---------------------------------------------------------------------------
void PS2Movie::OnIdle()
{
    m_kMovie.NextFrame(m_pkTxfr);
    m_spRenderer->ClearBuffer(NULL, NiRenderer::CLEAR_BACKBUFFER);
    m_spRenderer->ImageBlt(m_spBlt, NULL, m_uiX, m_uiY);
    m_spRenderer->SwapBuffers();
}

//---------------------------------------------------------------------------
void PS2Movie::Terminate()
{
    m_spBlt = 0;
    NiApplication::Terminate();
}