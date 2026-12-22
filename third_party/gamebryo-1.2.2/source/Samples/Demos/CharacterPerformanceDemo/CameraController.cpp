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

#include <NiLookAtController.h>
#include "CameraController.h"

//---------------------------------------------------------------------------
CameraController::CameraController(NiCamera* pkCamera)
{
    m_spCamera = pkCamera;

    m_spCameraTranslate = new NiNode;
    m_spCameraTranslate->SetTranslate(m_spCamera->GetTranslate());
    m_spCameraTranslate->SetRotate(m_spCamera->GetRotate());

    // Clear the Camera's Rotations
    m_spCamera->SetTranslate(NiPoint3::ZERO);
    m_spCamera->SetRotate(NiMatrix3::IDENTITY);

    m_spCameraTranslate->AttachChild(m_spCamera);
}
//---------------------------------------------------------------------------
NiNode* CameraController::Initialize(float fRadius)
{
    m_fYRot = NI_PI * 5.0f / 4.0f;
    m_fZRot = NI_PI / 16.0f;
    m_fZoom = fRadius * 2.5f;
    m_fMaxZoom = fRadius * 4.0f;
    m_fMinZoom = fRadius * 0.2f;
    m_fMaxZRot = NI_PI * 15.0f / 32.0f;
    m_fMinZRot = NI_PI / 32.0f;

    UpdateCamera(NiPoint3::ZERO, 0.0f, 0.0f, 1.0f, true);

    return m_spCameraTranslate;
}
//---------------------------------------------------------------------------
void CameraController::UpdateCamera(const NiPoint3& kTarget,
    float fYawVel, float fPitchVel, float fZoomVel, bool bForceUpdate)
{
    // Read gamepad and/or keyboard
    bool bChanged = bForceUpdate;

    // Note - these values are framerate-dependent
    if (fPitchVel != 0.0f)
    {
        m_fZRot += fPitchVel * NI_PI/64.0f;
        if (m_fZRot > m_fMaxZRot)
            m_fZRot = m_fMaxZRot;
        else if (m_fZRot < m_fMinZRot)
            m_fZRot = m_fMinZRot;

        bChanged = true;
    }

    if (fYawVel != 0.0f)
    {
        m_fYRot += fYawVel * NI_PI/64.0f;
        bChanged = true;
    }

    if (fZoomVel != 1.0f)
    {
        m_fZoom *= fZoomVel;
        if (m_fZoom < m_fMinZoom)
            m_fZoom = m_fMinZoom;
        if (m_fZoom > m_fMaxZoom)
            m_fZoom = m_fMaxZoom;
        bChanged = true;
    }

    NiPoint3 kTargetTrans = kTarget;
    if (bChanged)
    {
        if (m_fYRot >= NI_TWO_PI)
            m_fYRot -= NI_TWO_PI;
        else if (m_fYRot < 0.0f)
            m_fYRot += NI_TWO_PI;

        assert (m_fYRot < NI_TWO_PI && m_fYRot >= 0.0f);
    
        NiMatrix3 kXRot;
        NiMatrix3 kYRot;
        NiMatrix3 kZRot;
        kXRot.MakeXRotation(-NI_HALF_PI);
        kYRot.MakeYRotation(m_fYRot);
        kZRot.MakeZRotation(m_fZRot);
        m_spCameraTranslate->SetRotate(kXRot * kYRot * kZRot);
    }

    m_spCameraTranslate->SetTranslate(kTargetTrans +
        (m_spCameraTranslate->GetRotate() * NiPoint3(-m_fZoom, 0.0f, 0.0f)));

    m_spCameraTranslate->Update(0.0f);
}
//---------------------------------------------------------------------------

