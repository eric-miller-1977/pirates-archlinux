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

#include "PerspectiveMirror.h"

#include <NiCamera.h>

#include "CameraManager.h"

//---------------------------------------------------------------------------
PerspectiveMirror::PerspectiveMirror(NiRenderer* pkRenderer, NiNode* pkScene)
{
    m_spCamera = new NiCamera;

    m_spCamera->SetScene(pkScene);
    m_spCamera->SetRenderer(pkRenderer);
    
    m_spRenderer = pkRenderer;

    m_spRenderedTexture = NiRenderedTexture::Create(512, 512, pkRenderer);
    
    m_kCenter = NiPoint3::ZERO;
    m_kDir = NiPoint3::UNIT_X; 
    m_kUp = NiPoint3::UNIT_Y;
    m_kRight = NiPoint3::UNIT_Z;
}
//---------------------------------------------------------------------------
PerspectiveMirror::~PerspectiveMirror()
{
    m_spCamera->SetScene(0);
    m_spCamera->SetRenderer(0);
}
//---------------------------------------------------------------------------
NiTexture* PerspectiveMirror::GetImage()
{
    return NiSmartPointerCast(NiTexture,m_spRenderedTexture);
}
//---------------------------------------------------------------------------
void PerspectiveMirror::Update(NiCamera* pkCam)
{
    if (!m_spRenderedTexture)
        return;

    // set the mirror camera's rotation matrix
    NiMatrix3 kRot;

    if (!m_pkCameraManager->IsCloned())
        m_pkCameraManager->CalculatePitchAndYaw(pkCam);

    //Invert the pitch here since we will reflect the camera across the plane.
    //Yaw should remain the same.
    kRot = m_pkCameraManager->MakeCameraMatrix(
        -1.0f * m_pkCameraManager->GetPitch(), m_pkCameraManager->GetYaw());

    m_spCamera->SetRotate(kRot);

    NiPoint3 kLoc = pkCam->GetWorldTranslate();

    const NiPoint3 kLmC = kLoc - m_kCenter;

    // reflect loc across the plane = L - 2((L - C) DOT N) N
    kLoc -= 2.0f * m_kDir * (m_kDir * kLmC);

    m_spCamera->SetTranslate(kLoc);

    NiFrustum kFr;

    kFr = pkCam->GetViewFrustum();

    m_spCamera->SetViewFrustum(kFr);

    //Render the mirrored scene
    m_spRenderer->SetRenderTarget(m_spRenderedTexture);
    m_spCamera->Update(0.0f);
    m_spCamera->Clear(NiRenderer::CLEAR_ZBUFFER | 
        NiRenderer::CLEAR_BACKBUFFER);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();

    m_spRenderer->SetRenderTarget();
}
//---------------------------------------------------------------------------
void PerspectiveMirror::SetPlane(const NiPoint3& kCenter, const NiPoint3& kDir, 
    const NiPoint3& kUp)
{
    m_kCenter = kCenter;
    m_kDir = kDir; 
    m_kUp = kUp;
    m_kRight = m_kDir.UnitCross(m_kUp);
}
//---------------------------------------------------------------------------
void PerspectiveMirror::SetCameraManager(CameraManager* pkCameraManager)
{
    m_pkCameraManager = pkCameraManager;
}
//---------------------------------------------------------------------------
