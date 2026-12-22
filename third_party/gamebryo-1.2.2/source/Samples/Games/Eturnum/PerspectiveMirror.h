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

#ifndef PERSPECTIVEMIRROR_H
#define PERSPECTIVEMIRROR_H

#include <NiPoint3.h>
#include <NiSmartPointer.h>

NiSmartPointer(NiCamera);
NiSmartPointer(NiRenderer);
NiSmartPointer(NiRenderedTexture);

class NiNode;
class CameraManager;

class PerspectiveMirror
{
public:
    PerspectiveMirror(NiRenderer* pkRenderer, NiNode* pkScene);
    ~PerspectiveMirror();

    NiTexture* GetImage();
    void Update(NiCamera* pkCam);
    void SetPlane(const NiPoint3& kCenter, const NiPoint3& kDir, 
        const NiPoint3& kUp); 
    void SetCameraManager(CameraManager* pkCameraManager);

protected:
    NiCameraPtr m_spCamera;

    NiRendererPtr m_spRenderer;
    NiRenderedTexturePtr m_spRenderedTexture;

    //The mirror effect needs to have a camera manager since it is camera
    //relative.
    CameraManager* m_pkCameraManager;

    NiPoint3 m_kCenter;
    NiPoint3 m_kDir; 
    NiPoint3 m_kUp;
    NiPoint3 m_kRight;
};

#endif
