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

#ifndef CUBEMAPCAMERA_H
#define CUBEMAPCAMERA_H

#include <NiSmartPointer.h>

class NiNode;

NiSmartPointer(NiCamera);
NiSmartPointer(NiAVObject);
NiSmartPointer(NiRenderedCubeMap);
NiSmartPointer(NiRenderer);

class CubeMapCamera
{
public:
    static CubeMapCamera* Create(NiRenderedCubeMap* pkMap, 
        NiRenderer* pkRenderer, NiNode* pkScene, NiAVObject* pkReference);

    ~CubeMapCamera();

    void RenderFaces();

    unsigned int GetCamerasPerUpdate();
    void SetCamerasPerUpdate(unsigned int uiNum);

protected:
    NiCameraPtr m_spCamera;

    NiRendererPtr m_spRenderer;

    NiRenderedCubeMapPtr m_spRenderedTexture;

    NiAVObjectPtr m_spReference;

    unsigned int m_uiCamerasPerUpdate;
    unsigned int m_uiLastUpdatedCamera;
};
//---------------------------------------------------------------------------
inline unsigned int CubeMapCamera::GetCamerasPerUpdate()
{
    return m_uiCamerasPerUpdate;
}
//---------------------------------------------------------------------------
inline void CubeMapCamera::SetCamerasPerUpdate(unsigned int uiNum)
{
    m_uiCamerasPerUpdate = (uiNum <= 6) ? uiNum : 6;
}
//---------------------------------------------------------------------------
#endif // CUBEMAPCAMERA_H

