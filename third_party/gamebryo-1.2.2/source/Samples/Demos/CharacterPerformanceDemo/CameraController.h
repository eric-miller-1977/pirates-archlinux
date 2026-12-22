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

#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <NiNode.h>
#include <NiCamera.h>

class CameraController
{
public:
    CameraController(NiCamera* pkCamera);

    NiNode* Initialize(float fRadius);

    void UpdateCamera(const NiPoint3& kTarget, float fYawVel, 
        float fPitchVel, float fZoomVel, bool bForceUpdate = false);

    NiNode* GetTranslationNode();

private:

    NiCameraPtr m_spCamera;
    NiNodePtr m_spCameraTranslate;

    float m_fYRot;
    float m_fZRot;
    float m_fZoom;
    float m_fMaxZoom;
    float m_fMinZoom;
    float m_fMaxZRot;
    float m_fMinZRot;
};

#include "CameraController.inl"

#endif // CAMERACONTROLLER_H