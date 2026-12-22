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

#include "CubeMapCamera.h"

#include <NiCamera.h>
#include <NiNode.h>
#include <NiRenderer.h>
#include <NiRenderedCubeMap.h>

//---------------------------------------------------------------------------
CubeMapCamera* CubeMapCamera::Create(NiRenderedCubeMap* pkMap, 
    NiRenderer* pkRenderer, NiNode* pkScene, NiAVObject* pkReference)
{
    if (!(pkMap && pkRenderer && pkScene && pkReference))
        return NULL;

    CubeMapCamera* pkThis = new CubeMapCamera;

    pkThis->m_spCamera = new NiCamera;
    NiFrustum kFr = pkThis->m_spCamera->GetViewFrustum();
    kFr.m_fLeft = -1.0f;
    kFr.m_fRight = 1.0f;
    kFr.m_fBottom = -1.0f;
    kFr.m_fTop = 1.0f;
    kFr.m_fNear = 1.0f;
    kFr.m_fFar = 10000.0f;
    pkThis->m_spCamera->SetViewFrustum(kFr);

    pkThis->m_spCamera->SetScene(pkScene);
    pkThis->m_spCamera->SetRenderer(pkRenderer);

    pkThis->m_spRenderer = pkRenderer;

    pkThis->m_spRenderedTexture = pkMap;

    pkThis->m_spReference = pkReference;

    pkThis->m_uiCamerasPerUpdate = 6;
    pkThis->m_uiLastUpdatedCamera = 5;

    return pkThis;
}
//---------------------------------------------------------------------------
CubeMapCamera::~CubeMapCamera()
{
    /* */
}
//---------------------------------------------------------------------------
void CubeMapCamera::RenderFaces()
{
    m_spCamera->SetTranslate(m_spReference->GetWorldTranslate());

    m_spRenderer->SetLeftRightSwap(true);

    unsigned int i;
    for (i = 0; i < m_uiCamerasPerUpdate; i++)
    {
        m_uiLastUpdatedCamera++;

        if (m_uiLastUpdatedCamera >= NiRenderedCubeMap::FACE_NUM)
            m_uiLastUpdatedCamera = 0;

        NiMatrix3 kMat;

        // Orient the camera
        switch((NiRenderedCubeMap::FaceID)m_uiLastUpdatedCamera)
        {
            case NiRenderedCubeMap::FACE_POS_X:
                kMat.SetRow(0, 1.0f, 0.0f, 0.0f);
                kMat.SetRow(1, 0.0f, 1.0f, 0.0f);
                kMat.SetRow(2, 0.0f, 0.0f, 1.0f);
                break;
            case NiRenderedCubeMap::FACE_NEG_X:
                kMat.SetRow(0, -1.0f, 0.0f, 0.0f);
                kMat.SetRow(1, 0.0f, 1.0f, 0.0f);
                kMat.SetRow(2, 0.0f, 0.0f, -1.0f);
                break;
            case NiRenderedCubeMap::FACE_POS_Y:
                kMat.SetRow(0, 0.0f, 0.0f, -1.0f);
                kMat.SetRow(1, 1.0f, 0.0f, 0.0f);
                kMat.SetRow(2, 0.0f, -1.0f, 0.0f);
                break;
            case NiRenderedCubeMap::FACE_NEG_Y:
                kMat.SetRow(0, 0.0f, 0.0f, -1.0f);
                kMat.SetRow(1, -1.0f, 0.0f, 0.0f);
                kMat.SetRow(2, 0.0f, 1.0f, 0.0f);
                break;
            case NiRenderedCubeMap::FACE_POS_Z:
                kMat.SetRow(0, 0.0f, 0.0f, -1.0f);
                kMat.SetRow(1, 0.0f, 1.0f, 0.0f);
                kMat.SetRow(2, 1.0f, 0.0f, 0.0f);
                break;
            case NiRenderedCubeMap::FACE_NEG_Z:
                kMat.SetRow(0, 0.0f, 0.0f, 1.0f);
                kMat.SetRow(1, 0.0f, 1.0f, 0.0f);
                kMat.SetRow(2, -1.0f, 0.0f, 0.0f);
                break;
        }

        m_spCamera->SetRotate(kMat);
        m_spCamera->Update(0.0f);

        // Set the correct cube face and render target
        m_spRenderedTexture->SetCurrentCubeFace(
            (NiRenderedCubeMap::FaceID)m_uiLastUpdatedCamera);
        m_spRenderer->SetRenderTarget(m_spRenderedTexture);

        // Render the reflection
        m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
            NiRenderer::CLEAR_ZBUFFER);
        m_spCamera->Click();
        m_spCamera->SwapBuffers();
    }

    m_spRenderer->SetRenderTarget();
    m_spRenderer->SetLeftRightSwap(false);
}
//---------------------------------------------------------------------------

