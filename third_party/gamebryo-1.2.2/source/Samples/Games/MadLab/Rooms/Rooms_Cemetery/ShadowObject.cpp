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

#include <NiApplication.h>
#include <NiSystem.h>

#include "ShadowObject.h"
//---------------------------------------------------------------------------
ShadowObject::ShadowObject()
{
    // The subset of the main scene graph used to cast a shadow
    m_spCaster = 0;

    // the direction of the infinite light casting the shadow
    m_kDir = NiPoint3(0.0f, -1.0f, 0.0f);

    // the camera used to project the shadow caster to create the shadow mask
    // this camera is a distant perspective camera with a narrow FOV, to 
    // approximate a parallel camera.
    m_spCamera = new NiCamera;
    m_spCamera->SetTranslate(0.0f, 5000.0f, 0.0f);
    m_spCamera->Update(0.0f);

    NiFrustum kFrust = m_spCamera->GetViewFrustum();
    kFrust.m_fFar  = 10000.0f;
    kFrust.m_fNear =   100.0f;
    m_spCamera->SetViewFrustum(kFrust);

    // The following (master) properties are attached to the caster scene
    // prior to rendering the shadow mask (and detached immediately 
    // afterwards).  These properties ensure that the shadow caster appears
    // opaque and flat, the color of the desired shadow.  If these were not
    // attached, the shadow could contain surface colors of the caster's
    // textures, which would look incorrect.
    m_spPropertyState = new NiPropertyState;

    NiVertexColorProperty* pkVC = new NiVertexColorProperty;
    pkVC->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    m_spPropertyState->SetProperty(pkVC);

    NiMaterialPropertyPtr pkMat = new NiMaterialProperty;
    pkMat->SetEmittance(NiColor(0.25f, 0.25f, 0.25f));
    pkMat->SetAlpha(0.25f);
    m_spPropertyState->SetProperty(pkMat);

    NiTexturingProperty* pkTex = new NiTexturingProperty;
    m_spPropertyState->SetProperty(pkTex);

    NiShadeProperty* pkShade = new NiShadeProperty;
    pkShade->SetSmooth(false);
    m_spPropertyState->SetProperty(pkShade);
}
//---------------------------------------------------------------------------
ShadowObject* ShadowObject::Create(NiRenderer* pkRenderer, 
    unsigned int uiDetail)
{
    ShadowObject* pkThis = new ShadowObject;

    pkThis->m_spRenderer = pkRenderer;

    if(!pkThis->m_spRenderer)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_spCamera->SetRenderer(pkThis->m_spRenderer);

    // the offscreen renderer used to render the shadow mask.  The 
    // frontbuffer of this renderer is a texture, and is used as the shadow 
    // mask.  Note that the detail level controls the size of the texture
    // A larger backbuffer will increase the shadow quality, at the price
    // of lowered performance due to increased fill rate demands upon the
    // hardware

    NiTexture::FormatPrefs kPrefs;
    if (pkRenderer->GetBackbufferBitsPerPixel() == 16)
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::HIGH_COLOR_16;
    else
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;

    unsigned int uiTexWidth = 1 << uiDetail;
    pkThis->m_spRenderedTexture = NiRenderedTexture::Create(uiTexWidth, 
        uiTexWidth, pkThis->m_spRenderer, kPrefs);

    if(!pkThis->m_spRenderedTexture)
    {
        NiOutputDebugString("Cannot create offscreen framebuffer\n");
        delete pkThis;
        return NULL;
    }

    // Create the parallel projected shadow effect that will be the visual
    // representation of the shadow in the main scene
    pkThis->m_spShadow = new NiTextureEffect;
    pkThis->m_spShadow->SetEffectTexture(pkThis->m_spRenderedTexture);
    pkThis->m_spShadow->SetTextureFilter(
        NiTexturingProperty::FILTER_BILERP);
    pkThis->m_spShadow->SetTextureClamp(
        NiTexturingProperty::CLAMP_S_CLAMP_T);
    pkThis->m_spShadow->SetTextureType(NiTextureEffect::PROJECTED_SHADOW);
    pkThis->m_spShadow->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);

    // update the background color to the renderer
    const NiColor kColor(1.0f, 1.0f, 1.0f);
    pkThis->m_spRenderer->SetBackgroundColor(kColor);

    // Clear shadow texture
    pkThis->m_spRenderer->SetRenderTarget(pkThis->m_spRenderedTexture);
    pkThis->m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    pkThis->m_spRenderer->SetRenderTarget();

    // Set camera port so that outer texels are never drawn to.
    float fFraction = 2.0f / ((float)uiTexWidth);
    NiRect<float> kPort(fFraction, 1.0f - fFraction, 
        1.0f - fFraction, fFraction);

    pkThis->m_spCamera->SetViewPort(kPort);

    return pkThis;
}
//---------------------------------------------------------------------------
ShadowObject::~ShadowObject()
{
    if (m_spCamera)
    {
        m_spCamera->SetScene(0);
        m_spCamera->SetRenderer(0);
        m_spRenderedTexture = 0;
        m_spCaster = 0;
        m_spCamera = 0;
        m_spPropertyState = 0;
        m_spRenderer = 0;
    }
}
//---------------------------------------------------------------------------
void ShadowObject::ClickAndStuff(float fTime)
{
    if(!(m_spRenderer && m_spCaster && m_spRenderedTexture))
        return;

    // move the shadow camera (and thus the apparent light)
    UpdateShadowCamera(fTime);

    m_spRenderer->SetRenderTarget(m_spRenderedTexture);

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    // renderer camera port settings
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());

    m_spRenderer->BeginPaint();

    NiAccumulatorPtr spSorter = m_spRenderer->GetSorter();
    m_spRenderer->SetSorter(NULL);

    assert(NiIsKindOf(NiNode, m_spCaster));
    NiNodePtr spCasterNode = NiSmartPointerCast(NiNode, m_spCaster);

    //Render 3 batches, static objects, the skinned neck, and the skinned
    //lower spine.
    for(unsigned int i = 0; i < spCasterNode->GetArrayCount(); i++)
    {
        m_spRenderer->BeginBatch(m_spPropertyState, NULL);
        NiAVObjectPtr spChildNode = spCasterNode->GetAt(i);
        RecursiveBatchRender(spChildNode);
        spChildNode = 0;
        m_spRenderer->EndBatch();
    }
    
    m_spRenderer->EndPaint();

    m_spCamera->SwapBuffers();
    m_spRenderer->SetSorter(spSorter);

    m_spRenderer->SetRenderTarget();

    // update the drawn representations of the shadows
    UpdateProjection();
}
//---------------------------------------------------------------------------
void ShadowObject::UpdateShadowCamera(float fTime)
{
    // this function moves the shadow camera so that it appears to view the
    // target (caster) from infinity, facing a fixed direction.  This is done
    // by  moving the camera so the the desired fixed direction vector is
    // always coincident with the line through the caster's bounding volume
    // center and the camera location
    if(!m_spCamera)
        return;

    // get the "look at" point
    NiPoint3 target = m_spCaster->GetWorldBound().GetCenter();

    // translate the camera to a distant point such that the camera is looking
    // directly at the target point
    m_spCamera->SetTranslate(target - (m_kDir*5000.0f));

    m_spCamera->Update(fTime);

    // find a perpendicular vector to the camera direction and use it as the 
    // camera's new up vector.  Make the camera look at the target point with
    // the given up vector
    float fXSqr = m_kDir.x*m_kDir.x;
    float fYSqr = m_kDir.y*m_kDir.y;
    float fZSqr = m_kDir.z*m_kDir.z;
    if(fXSqr < fYSqr)
    {
        if(fZSqr < fXSqr)
            m_spCamera->LookAtWorldPoint(target, NiPoint3::UNIT_Z);
        else
            m_spCamera->LookAtWorldPoint(target, NiPoint3::UNIT_X);
    }
    else
    {
        if(fZSqr < fYSqr)
            m_spCamera->LookAtWorldPoint(target, NiPoint3::UNIT_Z);
        else
            m_spCamera->LookAtWorldPoint(target, NiPoint3::UNIT_Y);
    }

    m_spCamera->Update(fTime);

    // set the field of view of the camera to enclose the bounding sphere of 
    // the caster object.  The FOV is enlarged by a further 5% on each edge
    // to ensure that the edge pixels of the shadow mask are the background
    // color.  If any edge pixel is not the background color, the clamped
    // texture addressing will cause these dark pixels to be stretched across
    // then entire scene.
    float fFOV = m_spCaster->GetWorldBound().GetRadius() / 
        (target - m_spCamera->GetWorldLocation()).Length() * 1.05f;

    NiFrustum kFrust = m_spCamera->GetViewFrustum();
    kFrust.m_fLeft = -fFOV;
    kFrust.m_fRight = fFOV;
    kFrust.m_fTop = fFOV;
    kFrust.m_fBottom = -fFOV;
    m_spCamera->SetViewFrustum(kFrust);
}
//---------------------------------------------------------------------------
void ShadowObject::UpdateProjection()
{
    // note: this treats the shadow projector as a parallel projector, even
    // though the shadow camera is perspective.  We get away with this in
    // most cases because the camera center is so far away

    if(!(m_spCamera && m_spCaster))
        return;

    // the width of the entire shadow volume is equal to the diameter
    // of the world bound of the shadow caster, plus 5% on each end
    float fWidth = m_spCaster->GetWorldBound().GetRadius() * 2.1f;
    
    // this is a right parallel projection - we only need to compute the 
    // dot product of each point with the two projection plane basis
    // vectors.  Note that these are scaled by the width of the shadow
    // volume to avoid having to do the multiply for each vertex
    // Note also that we have to invert the Y axis to handle the flipped
    // nature of the shadow mask
    NiPoint3 VPU = -m_spCamera->GetWorldUpVector()/fWidth;
    NiPoint3 VPR = m_spCamera->GetWorldRightVector()/fWidth;

    // the shift by 0.5 is to move the range of texture coords inside the
    // shadow volume from [-0.5,0.5] to [0.0,1.0]
    // these origin calculations allow us to avoid subtracting VRL from 
    // each vertex in the loop
    const NiPoint3& VRL = m_spCamera->GetWorldLocation();
    float fXOrigin = VRL*VPR - 0.5f;
    float fYOrigin = VRL*VPU - 0.5f;

    NiMatrix3 mat;

    mat.SetRow( 0, VPR );
    mat.SetRow( 1, VPU );
    mat.SetRow( 2, NiPoint3::ZERO );

    NiPoint3 trans(-fXOrigin, -fYOrigin, 0.0f);

    m_spShadow->SetModelProjectionMatrix(mat);
    m_spShadow->SetModelProjectionTranslation(trans);
    m_spShadow->Update(0.0f);
}
//---------------------------------------------------------------------------
void ShadowObject::RecursiveBatchRender(NiAVObject* pkObject)
{
    if (NiIsKindOf(NiGeometry, pkObject) && !pkObject->GetAppCulled())
    {
        if (NiIsExactKindOf(NiTriShape, pkObject))
        {
            m_spRenderer->BatchRenderShape((NiTriShape*)pkObject); 
        }
        else if (NiIsExactKindOf(NiTriStrips, pkObject))
        {
            m_spRenderer->BatchRenderStrips((NiTriStrips*)pkObject);
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursiveBatchRender(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
