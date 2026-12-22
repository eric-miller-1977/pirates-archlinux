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
//---------------------------------------------------------------------------
#include "ColorPicker.h"

#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderFactory.h>

#if defined(_XBOX)
#include <XGraphics.h>
#endif

//---------------------------------------------------------------------------
unsigned int ColorPicker::ms_uiDefaultPickW = 16;
unsigned int ColorPicker::ms_uiDefaultPickH = 16;
//---------------------------------------------------------------------------
ColorPicker::ColorPicker(NiRenderer* pkRenderer, unsigned int uiScreenW, 
    unsigned int uiScreenH) : NiRefObject(),
    m_uiScreenWidth(uiScreenW),
    m_uiScreenHeight(uiScreenH),
    m_eFormat(D3DFMT_UNKNOWN),
    m_uiLastPickX(0xFFFFFFFF),
    m_uiLastPickY(0xFFFFFFFF)
{
    m_spRenderer = pkRenderer;

    NiD3DRenderer* pkD3DRenderer = 
        NiSmartPointerCast(NiD3DRenderer, m_spRenderer);
    m_pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    assert(m_pkD3DDevice);
    D3D_POINTER_REFERENCE(m_pkD3DDevice);

    // Set reset notification function
#if !defined(_XBOX)
    pkD3DRenderer->AddResetNotificationFunc(
        ColorPicker::ResetNotificationFunction, this);
#endif  //#if !defined(_XBOX)

    CreateRenderTarget();
    CreatePropertyAndEffectStates();
    CreateShader();
}
//---------------------------------------------------------------------------
ColorPicker::~ColorPicker()
{
    if (m_pkD3DReadTexture)
        D3D_POINTER_RELEASE(m_pkD3DReadTexture);
    D3D_POINTER_RELEASE(m_pkD3DDevice);

    m_pkD3DTexture = 0;
    m_pkD3DReadTexture = 0;
    m_pkD3DDevice = 0;
}
//---------------------------------------------------------------------------
void ColorPicker::StartPick(NiCamera* pkCamera, unsigned int uiPickX, 
    unsigned int uiPickY)
{
    m_spObjPickShader->ResetGeometryIndex();

    m_spCamera = pkCamera;

    m_spRenderer->SetRenderTarget(m_spRenderTexture);

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);

    m_uiLastPickX = uiPickX;
    m_uiLastPickY = uiPickY;

    m_kSaveFrustum = pkCamera->GetViewFrustum();
    NiFrustum kNewFrustum;

    m_fScaleHorz = (m_kSaveFrustum.m_fRight - m_kSaveFrustum.m_fLeft) / 
        m_uiScreenWidth;
    m_fScaleVert = (m_kSaveFrustum.m_fTop - m_kSaveFrustum.m_fBottom) / 
        m_uiScreenHeight;

    kNewFrustum.m_fNear = m_kSaveFrustum.m_fNear;
    kNewFrustum.m_fFar = m_kSaveFrustum.m_fFar;

    float fCenterH = m_fScaleHorz * uiPickX;
    float fCenterV = m_fScaleVert * uiPickY;
    float fOffsetH = m_fScaleHorz * (ms_uiDefaultPickW / 2);
    float fOffsetV = m_fScaleVert * (ms_uiDefaultPickH / 2);

    kNewFrustum.m_fLeft = m_kSaveFrustum.m_fLeft + (fCenterH - fOffsetH);
    kNewFrustum.m_fRight = kNewFrustum.m_fLeft + (fOffsetH * 2);
    kNewFrustum.m_fTop = m_kSaveFrustum.m_fTop - (fCenterV - fOffsetV);
    kNewFrustum.m_fBottom = kNewFrustum.m_fTop - (fOffsetV * 2);

    m_spCamera->SetViewFrustum(kNewFrustum);
    m_spCamera->Update(0.0f);

    //  Set the camera data
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);

    m_spRenderer->BeginPaint();

    // Start the batch
    m_spRenderer->BeginBatch(m_spPropertyState, 0);

    m_bFirstObject = true;
}
//---------------------------------------------------------------------------
void ColorPicker::RecursivePickRender(NiAVObject* pkObject)
{
    if (NiIsKindOf(NiTriShape, pkObject))
    {
        NiTriShape* pkTriShape = (NiTriShape*)pkObject;
        NiTriShapeData* pkData = (NiTriShapeData*)pkTriShape->GetModelData();
        NiSkinInstance* pkSkin = pkTriShape->GetSkinInstance();

        if (m_bFirstObject)
        {
            // Batch rendering will use the shader of the first object for 
            // all objects rendered in the batch... Store the first object 
            // and it's shader so we can replace it when we are done. 
            m_bFirstObject = false;
            m_pkFirstGeom = pkTriShape;
            m_spFirstShader = (NiD3DShader*)(m_pkFirstGeom->GetShader());
            NiD3DShaderFactory::AttachShader((NiGeometry*)pkTriShape, 
                m_spObjPickShader);
        }

        m_spRenderer->BatchRenderShape(pkTriShape);
        //  We have to do this after the call to render so that if there are
        //  partitions, they have been definitely been created
        if (!pkSkin)
        {
            m_spObjPickShader->SetCurrentGeometry((NiGeometry*)pkObject);
        }
        else
        {
            //  For each partition in this skin instance, we need to set
            //  the current geometry object...
            NiSkinPartition* pkPartition = pkSkin->GetSkinPartition();
            for (unsigned int ui = 0; ui < pkPartition->GetPartitionCount();
                ui++)
            {
                m_spObjPickShader->SetCurrentGeometry((NiGeometry*)pkObject);
            }
        }
    }
    else if (NiIsKindOf(NiTriStrips, pkObject))
    {
        NiTriStrips* pkTriStrip = (NiTriStrips*)pkObject;
        NiTriStripsData* pkData = (NiTriStripsData*)pkTriStrip->GetModelData();
        NiSkinInstance* pkSkin = pkTriStrip->GetSkinInstance();

        if (m_bFirstObject)
        {
            // Batch rendering will use the shader of the first object for 
            // all objects rendered in the batch... Store the first object 
            // and it's shader so we can replace it when we are done. 
            m_bFirstObject = false;
            m_pkFirstGeom = pkTriStrip;
            m_spFirstShader = (NiD3DShader*)(m_pkFirstGeom->GetShader());
            NiD3DShaderFactory::AttachShader((NiGeometry*)pkTriStrip, 
                m_spObjPickShader);
        }

        m_spRenderer->BatchRenderStrips(pkTriStrip);
        //  We have to do this after the call to render so that if there are
        //  partitions, they have been definitely been created
        if (!pkSkin)
        {
            m_spObjPickShader->SetCurrentGeometry((NiGeometry*)pkObject);
        }
        else
        {
            //  For each partition in this skin instance, we need to set
            //  the current geometry object...
            NiSkinPartition* pkPartition = pkSkin->GetSkinPartition();
            for (unsigned int ui = 0; ui < pkPartition->GetPartitionCount();
                ui++)
            {
                m_spObjPickShader->SetCurrentGeometry((NiGeometry*)pkObject);
            }
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        unsigned int uiNumChildren = pkNode->GetArrayCount();
        for (unsigned int i = 0; i < uiNumChildren; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild && (!pkChild->GetAppCulled()))
                RecursivePickRender(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
const NiAVObject* ColorPicker::EndPick()
{
    const NiAVObject* pkPicked = NULL;

    m_spObjPickShader->ResetGeometryIndex();

    //  End the batch...
    m_spRenderer->EndBatch();

    m_spRenderer->EndPaint();

    // Replace the first objects shader
    if (m_pkFirstGeom)
    {
        NiD3DShaderFactory::DetachShader(m_pkFirstGeom);
        if (m_spFirstShader)
            NiD3DShaderFactory::AttachShader(m_pkFirstGeom, m_spFirstShader);
    }

    m_spRenderer->SetRenderTarget(0);

    //  Now, see what color at the point of the pixel
    D3DLOCKED_RECT kLockRect;
    RECT kCheckRect;

    kCheckRect.left = ms_uiDefaultPickW / 2;
    kCheckRect.top = ms_uiDefaultPickH / 2;
    kCheckRect.right = kCheckRect.left + 1;
    kCheckRect.bottom = kCheckRect.top + 1;

    //  We have to copy the rendered texture to the 'read' texture
#if defined(_XBOX)
    //  For the Xbox, we need to unswizzle the texture, as we need the
    //  pixels in the correct location to determine the pixel-accurate
    //  color.
    D3DLOCKED_RECT kSrcLockRect;
    if (FAILED(m_pkD3DTexture->LockRect(0, &kSrcLockRect, 0, 
        D3DLOCK_READONLY)))
    {
        return 0;
    }

    if (SUCCEEDED(m_pkD3DReadTexture->LockRect(0, &kLockRect, 0, 0)))
    {
        //  WILL ONLY WORK FOR 32-BIT TEXTURES!!
        XGUnswizzleRect(kSrcLockRect.pBits, ms_uiDefaultPickW, 
            ms_uiDefaultPickH, NULL, kLockRect.pBits, kLockRect.Pitch, 0, 4);

        m_pkD3DReadTexture->UnlockRect(0);
    }

    m_pkD3DTexture->UnlockRect(0);
#else   //#if defined(_XBOX)
    // For DX8 and DX9, we will copy the surface appropriately
    D3DSurfacePtr pkSrc, pkDst;

    m_pkD3DTexture->GetSurfaceLevel(0, &pkSrc);
    m_pkD3DReadTexture->GetSurfaceLevel(0, &pkDst);

#if defined(_DX9)
    m_pkD3DDevice->GetRenderTargetData(pkSrc, pkDst);
#elif defined(_DX8)
    m_pkD3DDevice->CopyRects(pkSrc, 0, 0, pkDst, 0);
#endif  //#if defined(_DX9)
    pkSrc->Release();
    pkDst->Release();
#endif  //#if defined(_XBOX)

    //  Now, check the color
    if (SUCCEEDED(m_pkD3DReadTexture->LockRect(0, &kLockRect, &kCheckRect, 
        D3DLOCK_READONLY)))
    {
        //  Find the pixel...
        unsigned int uiColor = 0x00000000;

        // Only support 32-bit rendered texture formats.
        switch (m_eFormat)
        {
        case D3DFMT_X8R8G8B8:
        case D3DFMT_A8R8G8B8:
            uiColor = *((unsigned int*)(kLockRect.pBits));
            break;
        default:
            assert(0);
            break;
        }

        char acTemp[1024];

        sprintf(acTemp, "Color Picked = 0x%08x\n", uiColor);
        NiOutputDebugString(acTemp);

        m_pkD3DReadTexture->UnlockRect(0);

#if defined(_XBOX)
        //  Mask off any potential alpha bits on the Xbox
        uiColor &= 0x00ffffff;
#endif  //#if defined(_XBOX)

        // Use the color to look up the picked object.
        ObjectPickShader::ObjectPickData* pkPickData;

        pkPickData = m_spObjPickShader->GetPickData(uiColor);
        if (pkPickData && pkPickData->m_pkGeometry)
        {
            sprintf(acTemp, "Object Picked      = %s\n",
                pkPickData->m_pkGeometry->GetName());
            NiOutputDebugString(acTemp);

            const NiGeometry* pkGeometry = pkPickData->m_pkGeometry;
            NiAVObject* pkParent = ((NiAVObject*)(pkGeometry))->GetParent();
            pkPicked = pkGeometry;
            if (pkParent)
            {
                sprintf(acTemp, "Object Picked (P)  = %s\n",
                    pkParent->GetName());
                NiOutputDebugString(acTemp);

                NiAVObject* pkGrandParent = pkParent->GetParent();
                if (pkGrandParent)
                {
                    sprintf(acTemp, "Object Picked (GP) = %s\n",
                        pkGrandParent->GetName());
                    NiOutputDebugString(acTemp);
                }
            }
        }
    }

    //  Restore the camera
    m_spCamera->SetViewFrustum(m_kSaveFrustum);
    m_spCamera->Update(0.0f);
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());

    m_spCamera = 0;

    return pkPicked;
}
//---------------------------------------------------------------------------
void ColorPicker::CreateRenderTarget()
{
    m_spRenderTexture = NiRenderedTexture::Create(ms_uiDefaultPickW,
        ms_uiDefaultPickH, m_spRenderer);
    assert(m_spRenderTexture);

    NiD3DRenderedTextureData* pkRenderData = 
        (NiD3DRenderedTextureData*)m_spRenderTexture->GetRendererData();

    m_pkD3DTexture = (D3DTexturePtr)(pkRenderData->GetD3DTexture());

    D3DSURFACE_DESC kSurfDesc;

    m_pkD3DTexture->GetLevelDesc(0, &kSurfDesc);

    //  We also need to create a texture that we can lock and read for 
    //  getting the pixel color out...
    m_eFormat = kSurfDesc.Format;
    m_pkD3DDevice->CreateTexture(kSurfDesc.Width, kSurfDesc.Height,
        1, 0, kSurfDesc.Format, D3DPOOL_SYSTEMMEM, &m_pkD3DReadTexture
#if defined(_DX9)
        , 0);
#else   //#if defined(_DX9)
        );
#endif  //#if defined(_DX9)
    assert(m_pkD3DReadTexture);
}
//---------------------------------------------------------------------------
void ColorPicker::CreatePropertyAndEffectStates()
{
    m_spPropertyState = new NiPropertyState();
    assert(m_spPropertyState);

    NiZBufferProperty* pkZBuffer = new NiZBufferProperty();
    assert(pkZBuffer);
    pkZBuffer->SetZBufferTest(true);
    pkZBuffer->SetZBufferWrite(true);
    m_spPropertyState->SetProperty(pkZBuffer);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty;
    m_spPropertyState->SetProperty(pkTexProp);
}
//---------------------------------------------------------------------------
void ColorPicker::CreateShader()
{
    //  Create the Shader instance
    m_spObjPickShader = new ObjectPickShader();
    assert(m_spObjPickShader);

    m_spObjPickShader->Initialize(NiDynamicCast(NiD3DRenderer, m_spRenderer));
}

//---------------------------------------------------------------------------
bool ColorPicker::ResetNotificationFunction(bool bBeforeReset, 
    void* pvData)
{
    ColorPicker* pkColorPicker = (ColorPicker*)pvData;
    return pkColorPicker->HandleReset(bBeforeReset);
}
//---------------------------------------------------------------------------
bool ColorPicker::HandleReset(bool bBeforeReset)
{
    // Only need to handle what happens after the device is reset
    if (!bBeforeReset)
    {
        // Re-grab cached D3D texture because it has been released and
        // recreated as a result of the device reset
        NiD3DRenderedTextureData* pkRenderData = 
            (NiD3DRenderedTextureData*)m_spRenderTexture->GetRendererData();
        m_pkD3DTexture = (D3DTexturePtr)(pkRenderData->GetD3DTexture());
    }

    return true;
}
//---------------------------------------------------------------------------
