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

// ATLCtrl.cpp : Implementation of CATLCtrl

#include "stdafx.h"

#if (_MSC_VER >= 1300)
#include "ATLDemo_h.h"
#else //#if (_MSC_VER >= 1300)
#include "ATLDemo.h"
#endif //#if (_MSC_VER >= 1300)

#include "ATLCtrl.h"

// CATLCtrl
CATLCtrl::CATLCtrl()
{
    m_pRenderCreator = 0;
    m_spCamera = 0;
    m_bFailed = false;
    m_bWindowOnly = TRUE;
}

CATLCtrl::~CATLCtrl()
{
    delete m_pRenderCreator;
    m_spCamera = 0;
    m_spRenderer = 0;

    NiShutdown();
}

LRESULT CATLCtrl::OnSize(UINT uMsg,WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    return 0;
}

HRESULT CATLCtrl::OnDraw(ATL_DRAWINFO& di)
{
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();

    return S_OK;
}

LRESULT CATLCtrl::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    if ( wParam != m_uiTimerID )
        return -1;
    
    if (m_bFailed==false)
    {
        // Our app's callback (OnDraw) doesn't actually use
        // the ATL_DRAWINFO structure, but we pass it one
        // since it is the format of the callback.
        ATL_DRAWINFO di;
        return OnDraw(di); 
    }

    return 0;
}

LRESULT CATLCtrl::OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    NiInit();
    CreateCamera();
    CreateRenderer();
    m_uiTimerID = SetTimer(1,10);
    return 0;
}

bool CATLCtrl::CreateCamera()
{
    // create the default camera
    m_spCamera = new NiCamera;
    assert( m_spCamera );
    if (!m_spCamera)
        return false;

    NiCamera::Frustum fr(-0.7698f,0.7698f,0.57735f,-0.57735f,0.1f,2500.0f);
    NiRect<float> port(0.0f, 1.0f, 1.0f, 0.0f);
    m_spCamera->SetViewFrustum(fr);
    m_spCamera->SetViewPort(port);

    // Add a screen poly for demo sake...
        
    // geometry
    NiPoint3 pPts[4] =
    {
        NiPoint3(0.35f, 0.35f, 0.0f),
        NiPoint3(0.65f, 0.35f, 0.0f),
        NiPoint3(0.65f, 0.65f, 0.0f),
        NiPoint3(0.35f, 0.65f, 0.0f)
    };

    // colors
    NiColorA pCols[4] =
    {
        NiColorA(1.0f, 1.0f, 0.0f, 0.5f),
        NiColorA(0.0f, 1.0f, 1.0f, 0.5f),
        NiColorA(0.0f, 1.0f, 0.0f, 0.5f),
        NiColorA(1.0f, 1.0f, 1.0f, 0.5f)
    };

    NiScreenPolygonPtr spPoly = new NiScreenPolygon(4,pPts,NULL,pCols);

    // use vertex colors
    NiVertexColorProperty* pVertex = new NiVertexColorProperty;
    
    // COLOR_VERTEX => (LIGHT_E, SOURCE_EMISSIVE)
    pVertex->SetSourceMode(NiVertexColorProperty::SourceVertexMode::SOURCE_EMISSIVE);
    pVertex->SetLightingMode(NiVertexColorProperty::LightingMode::LIGHTING_E);

    spPoly->AttachProperty(pVertex);

    m_spCamera->AttachScreenPoly(spPoly);
    return true;
}

bool CATLCtrl::CreateRenderer()
{
    if(!m_hWnd)
        return false;

    RECT r;
    GetClientRect(&r);

    int cx, cy;
    cx = r.right - r.left;
    cy = r.bottom - r.top;
    
    NiFrustum fr = m_spCamera->GetViewFrustum();

    float fAspect = cy / (float)cx;

    fr.m_fTop = fr.m_fRight*fAspect;
    fr.m_fBottom = fr.m_fLeft*fAspect;
    fr.m_fNear = 1.0F;
    fr.m_fFar = 4000.0F;

    m_spCamera->SetViewFrustum(fr);

    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    // create a renderer
    m_pRenderCreator = new NiRendererCreator;
    m_spRenderer = m_pRenderCreator->Create(m_hWnd);

    if (! m_spRenderer)
    {
        m_bFailed = true;
        return false;
    }
    
    m_spRenderer->SetBackgroundColor(NiColor(0.5f,0.1f,0.1f));   
    m_spCamera->SetRenderer(m_spRenderer);    
    return true;
}
