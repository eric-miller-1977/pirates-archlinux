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

#include "NiRendererSharedData.h"

NiImplementRTTI(NiRendererSharedData, NiSharedData);

//---------------------------------------------------------------------------
NiRendererSharedData::NiRendererSharedData()
{
    m_spRenderer = NULL; 
}
//---------------------------------------------------------------------------
NiRendererSharedData::~NiRendererSharedData()
{
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
NiRendererPtr NiRendererSharedData::GetRenderer()
{
    return m_spRenderer;
}
//---------------------------------------------------------------------------
void NiRendererSharedData::SetRenderer(NiRenderer* pkRenderer)
{
    assert(pkRenderer);
    m_spRenderer = pkRenderer;
}
//---------------------------------------------------------------------------
NiColor NiRendererSharedData::GetBackgroundColor()
{
    return m_kBackgroundColor;
}
//---------------------------------------------------------------------------

void NiRendererSharedData::SetBackgroundColor(NiColor kColor)
{
    m_kBackgroundColor = kColor;
}
//---------------------------------------------------------------------------

bool NiRendererSharedData::GetFullscreen()
{
    return m_bFullscreen;
}
//---------------------------------------------------------------------------

void NiRendererSharedData::SetFullscreen(bool bFullscreen)
{
    m_bFullscreen = bFullscreen;
}
//---------------------------------------------------------------------------


NiPoint2 NiRendererSharedData::GetWindowSize()
{
    return m_kWindowSize;
}
//---------------------------------------------------------------------------

void NiRendererSharedData::SetWindowSize(NiPoint2 kSize)
{
    m_kWindowSize = kSize;
}
//---------------------------------------------------------------------------
void NiRendererSharedData::PurgeRendererData(NiAVObject* pkObject)
{
    if (pkObject && m_spRenderer)
        m_spRenderer->PurgeAllRendererData(pkObject);
}