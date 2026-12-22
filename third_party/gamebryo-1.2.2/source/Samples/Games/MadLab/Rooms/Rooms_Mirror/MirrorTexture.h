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

#ifndef MIRRORTEXTURE_H
#define MIRRORTEXTURE_H

#include <NiPoint3.h>
#include <NiSmartPointer.h>

NiSmartPointer(NiCamera);
NiSmartPointer(NiRenderer);
NiSmartPointer(NiRenderedTexture);

class NiNode;

class MirrorTexture
{
public:
    MirrorTexture(NiRenderer* pkRenderer, NiNode* pkScene);
    ~MirrorTexture();

    NiTexture* GetImage();

    void Update(NiCamera* pkCam);

    void SetPlane(const NiPoint3& kCenter, const NiPoint3& kDir, 
        const NiPoint3& kUp, float fWidth, float fHeight); 
protected:
    NiCameraPtr m_spCamera;

    NiRendererPtr m_spRenderer;
    NiRenderedTexturePtr m_spRenderedTexture;

    NiPoint3 m_kCenter;
    NiPoint3 m_kDir; 
    NiPoint3 m_kUp;
    NiPoint3 m_kRight;
    float m_fWidth;
    float m_fHeight;
};

#endif
