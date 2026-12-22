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

#include <NiRenderedTexture.h>

#include "MirrorTexture.h"

#include <NiCamera.h>

//---------------------------------------------------------------------------
MirrorTexture::MirrorTexture(NiRenderer* pkRenderer, NiNode* pkScene)
{
    m_spCamera = new NiCamera;

    m_spCamera->SetScene(pkScene);
    m_spCamera->SetRenderer(pkRenderer);
    
    m_spRenderer = pkRenderer;

#if defined(WIN32)
//    m_spRenderedTexture = NiRenderedTexture::Create(256, 256, pkRenderer);
    m_spRenderedTexture = NiRenderedTexture::Create(512, 256, pkRenderer);
#else   //#if defined(WIN32)
    m_spRenderedTexture = NiRenderedTexture::Create(256, 128, pkRenderer);
#endif  //#if defined(WIN32)
    
    m_kCenter = NiPoint3::ZERO;
    m_kDir = NiPoint3::UNIT_X; 
    m_kUp = NiPoint3::UNIT_Y;
    m_kRight = NiPoint3::UNIT_Z;
    m_fWidth = 1.0f;
    m_fHeight = 1.0f;
}
//---------------------------------------------------------------------------
MirrorTexture::~MirrorTexture()
{
    m_spCamera->SetScene(0);
    m_spCamera->SetRenderer(0);
}
//---------------------------------------------------------------------------
NiTexture* MirrorTexture::GetImage()
{
    return NiSmartPointerCast(NiTexture,m_spRenderedTexture);
}
//---------------------------------------------------------------------------
void MirrorTexture::Update(NiCamera* pkCam)
{
    if (!m_spRenderedTexture)
        return;

    // set the mirror camera's rotation matrix
    NiMatrix3 kRot;
    kRot.SetCol(0, m_kDir);
    kRot.SetCol(1, m_kUp);
    kRot.SetCol(2, m_kRight);

    m_spCamera->SetRotate(kRot);

    NiPoint3 kLoc = pkCam->GetWorldTranslate();

    const NiPoint3 kLmC = kLoc - m_kCenter;

    // reflect loc across the plane = L - 2((L - C) DOT N) N
    kLoc -= 2.0f * m_kDir * (m_kDir * kLmC);

    m_spCamera->SetTranslate(kLoc);

    NiFrustum kFr;

    kFr.m_fFar = pkCam->GetViewFrustum().m_fFar;
    kFr.m_fNear = m_kDir * kLmC;
    kFr.m_fLeft = (-kLmC * m_kRight - m_fWidth) / kFr.m_fNear;
    kFr.m_fRight = (-kLmC * m_kRight + m_fWidth) / kFr.m_fNear;
    kFr.m_fBottom = (-kLmC * m_kUp - m_fHeight) / kFr.m_fNear;
    kFr.m_fTop = (-kLmC * m_kUp + m_fHeight) / kFr.m_fNear;

    m_spCamera->SetViewFrustum(kFr);

    m_spRenderer->SetRenderTarget(m_spRenderedTexture);
    m_spCamera->Update(0.0f);
    m_spCamera->Clear(NiRenderer::CLEAR_ZBUFFER | 
        NiRenderer::CLEAR_BACKBUFFER);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();

    m_spRenderer->SetRenderTarget();
}
//---------------------------------------------------------------------------
void MirrorTexture::SetPlane(const NiPoint3& kCenter, const NiPoint3& kDir, 
    const NiPoint3& kUp, float fWidth, float fHeight)
{
    m_kCenter = kCenter;
    m_kDir = kDir; 
    m_kUp = kUp;
    m_kRight = m_kDir.UnitCross(m_kUp);
    m_fWidth = fWidth;
    m_fHeight = fHeight;
}
//---------------------------------------------------------------------------
