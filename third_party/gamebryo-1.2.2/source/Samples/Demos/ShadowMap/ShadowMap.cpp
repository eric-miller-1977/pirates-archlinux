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

#include "ShadowMap.h"
#include "ShaderOverrideSorter.h"

#include <NiAnimation.h>
#include <NiD3DShaderFactory.h>
#include <NiD3DShaderProgramFactory.h>

#if defined(_LIB_BUILD)
    #define _LIB
        #include <NiD3DXEffectShaderLib.h>
    #undef _LIB

    #if defined(_DX9)
        #pragma comment(lib, "NiD3DXEffectShaderLibDX9.lib")
    #endif
#endif  //#if defined(_LIB_BUILD)

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new ShadowMap;
}
//---------------------------------------------------------------------------
ShadowMap::ShadowMap() : 
    NiApplication("ShadowMap",640,480),
    m_fFrameTime(0.0f),
    m_pkCameraParent(NULL),
    m_pkCameraNode(NULL),
    m_pkLightParent(NULL),
    m_pkLightNode(NULL),
    m_pkLightCone(NULL),
    m_pkShadowLightCamera(NULL),
    m_eCurrentMode(CAMERALIGHT),
    m_pkMotionTarget(NULL),
    m_pkLookUpTarget(NULL),
    m_uiSMSize(1024),
#if defined(_DX9)
    m_pkShadowMapRenderTarget(NULL),
#endif //#if defined(_DX9)
    m_fPerTexelWidth(0.0f),
    m_fPerTexelHeight(0.0f),
    m_fSpotLightAngle(0.0f)
{
}
//---------------------------------------------------------------------------
ShadowMap::~ShadowMap()
{
    /* */
}
//---------------------------------------------------------------------------
bool ShadowMap::CreateScene()
{
#if defined(_DX9)
    // Be sure we can perform this effect
    NiDX9Renderer* pkD3DRenderer = NiDynamicCast(NiDX9Renderer, m_spRenderer);
    assert (pkD3DRenderer);

    HRESULT hr = pkD3DRenderer->GetDirect3D()->CheckDeviceFormat(
        pkD3DRenderer->GetAdapter(), pkD3DRenderer->GetDevType(),
        pkD3DRenderer->GetPresentParams()->BackBufferFormat,
        D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, D3DFMT_R32F);

    if (FAILED(hr))
    {
        // FAILED
        NiMessageBox("This hardware does not have the ability to create "
            "a floating point render target, which this sample requires.",
            "Error - Incompatible Hardware");
        return false;
    }

    if (!RegisterShaderLibrary())
        return false;

    // Text
    m_spFont = NiFont::Create(m_spRenderer, 
        NiApplication::ConvertMediaFilename("CourierNew10.NFF"));

    NiColorA kColor(0.5f, 1.0f, 0.5f, 1.0f);
    m_spText = new NiString2D(m_spFont, NiFontString::COLORED, 512, 
        NULL, kColor, 32, 32);

    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    m_spScene = new NiNode();

    // Load models
    NiStream kStream;
    kStream.Load(NiApplication::ConvertMediaFilename("Room.NIF"));
    NiAVObject* pkRoom = (NiAVObject*)kStream.GetObjectAt(0);
    m_spScene->AttachChild(pkRoom);

    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename(
        "skelleton_Show off muscles.nif"));
    NiAVObject* pkSkeleton = (NiAVObject*)kStream.GetObjectAt(0);
    m_spScene->AttachChild(pkSkeleton);

    // Insert m_pkCameraNode between m_pkCameraParent and m_spCamera
    // m_pkCameraParent gets all translation and left/right rotation,
    // and m_pkCameraNode gets all up/down rotation.
    m_pkCameraParent = (NiNode*)pkRoom->GetObjectByName("Camera01");
    m_spCamera = (NiCamera*)m_pkCameraParent->GetAt(0);
    m_pkCameraNode = new NiNode();
    m_pkCameraParent->AttachChild(m_pkCameraNode);
    m_pkCameraNode->AttachChild(m_spCamera);

    // Push camera transforms into parent node
    // This allows the camera and light to share input code
    NiMatrix3 kTotalRot = m_pkCameraParent->GetRotate() * 
        m_spCamera->GetRotate();
    NiPoint3 kTotalTrans = m_pkCameraParent->GetRotate() * 
        m_spCamera->GetTranslate() + m_pkCameraParent->GetTranslate();
    float fTotalScale = m_pkCameraParent->GetScale() * 
        m_spCamera->GetScale();

    NiMatrix3 kParentRot;
    NiMatrix3 kNodeRot;
    SeparateUpDownMatrix(kTotalRot, kParentRot, kNodeRot);

    m_pkCameraParent->SetRotate(kParentRot);
    m_pkCameraParent->SetTranslate(kTotalTrans);
    m_pkCameraParent->SetScale(fTotalScale);

    m_pkCameraNode->SetRotate(kNodeRot);
    m_pkCameraNode->SetTranslate(NiPoint3::ZERO);
    m_pkCameraNode->SetScale(1.0f);

    m_spCamera->SetRotate(NiMatrix3::IDENTITY);
    m_spCamera->SetTranslate(NiPoint3::ZERO);
    m_spCamera->SetScale(1.0f);

    // Load flashlight scene to act as light source for shadow
    kStream.RemoveAllObjects();
    kStream.Load(NiApplication::ConvertMediaFilename("Flashlight.nif"));
    assert (NiIsKindOf(NiNode, kStream.GetObjectAt(0)));
    m_pkLightNode = (NiNode*)kStream.GetObjectAt(0);

    // Save light cone for special treatments
    m_pkLightCone = (NiAVObject*)m_pkLightNode->GetObjectByName("fade");
    assert (m_pkLightCone);
    m_pkLightCone->SetAppCulled(true);

    // Place flashlight into scene
    m_pkLightParent = new NiNode;
    m_spScene->AttachChild(m_pkLightParent);
    m_pkLightParent->AttachChild(m_pkLightNode);

    // Create NiCamera for light
    m_pkShadowLightCamera = new NiCamera;
    m_pkShadowLightCamera->SetScene(m_spScene);
    m_pkShadowLightCamera->SetRenderer(m_spRenderer);

    // Set frustum for camera
    m_fSpotLightAngle = NI_PI / 4.0f;
    float fOffset = 1.0f / tanf(m_fSpotLightAngle);
    NiFrustum kFrustum(-fOffset, fOffset, fOffset, -fOffset, 10.0f, 1000.0f);
    m_pkShadowLightCamera->SetViewFrustum(kFrustum);

    // Attach light-source camera to scene
    NiNode* pkLight = NiDynamicCast(NiNode, m_pkLightNode->GetAt(0));
    assert (pkLight);
    pkLight->SetName("LightSource");
    pkLight->AttachChild(m_pkShadowLightCamera);

    // Move light from m_pkLightNode to m_pkCameraNode and position it
    NiMatrix3 kRot;
    kRot.SetRow(0, 0.99f,       0.14106736f, 0.0f);
    kRot.SetRow(1,-0.14106796f, 0.99f,       0.0f);
    kRot.SetRow(2, 0.0f,        0.0f,        1.0f);
    pkLight->SetRotate(kRot);
    pkLight->SetTranslate(NiPoint3(39, -6.0f, 12.0f));
    m_pkCameraNode->AttachChild(pkLight, true);

    // Create rendered texture
    LPDIRECT3DDEVICE9 pkDevice = pkD3DRenderer->GetD3DDevice();
    LPDIRECT3DTEXTURE9 pkD3DShadowTexture = CreateShadowMapTexture(pkDevice);
    assert(pkD3DShadowTexture);

    // Create NiTexture from rendered texture
    m_spShadowMapTexture = pkD3DRenderer->CreateNiTextureFromD3DTexture(
        pkD3DShadowTexture);

    m_pkShadowMapRenderTarget = CreateShadowMapRenderTarget(
        pkD3DShadowTexture, pkDevice);

    // Manually load shaders
    NiShaderFactory* pkShaderFactory = NiShaderFactory::GetInstance();
    assert (pkShaderFactory);
    NiShader* pkShadowMapShader = 
        pkShaderFactory->RetrieveShader("ShadowMapRenderShadow", 0);
    NiShader* pkShadowMapSkinnedShader = 
        pkShaderFactory->RetrieveShader("ShadowMapRenderShadowSkinned", 0);
    m_spSceneShader = 
        pkShaderFactory->RetrieveShader("ShadowMapRenderScene", 0);
    m_spSceneSkinnedShader = 
        pkShaderFactory->RetrieveShader("ShadowMapRenderSceneSkinned", 0);

    // Create override Sorter to automatically override shaders
    m_spOverrideSorter = new ShaderOverrideSorter();
    m_spOverrideSorter->SetShader(pkShadowMapShader);
    m_spOverrideSorter->SetSkinnedShader(pkShadowMapSkinnedShader);

    RecursiveModifyScene(m_spScene);
    pkD3DRenderer->PerformPrecache();

    m_fPerTexelWidth = 1.0f / (float)m_uiSMSize;
    m_fPerTexelHeight = 1.0f / (float)m_uiSMSize;

    // Update shadow map parameters
    float fShadowMapSize = (float)m_uiSMSize;
    float fShadowMapSizeInverse = 1.0f / fShadowMapSize;

    NiD3DShaderFactory::UpdateGlobalShaderConstant("fShadowMapSize",
        sizeof(float), &fShadowMapSize);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("fShadowMapSizeInverse",
        sizeof(float), &fShadowMapSizeInverse);

    float fCosTheta = cosf(m_fSpotLightAngle);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("fCosTheta",
        sizeof(float), &fCosTheta);

    // Set reset notification function
    pkD3DRenderer->AddResetNotificationFunc(
        ShadowMap::ResetNotificationFunction, this);

    m_spScene->Update(0.0f);

    SetCurrentMode(CAMERALIGHT);

    return true;
#else //#if defined(_DX9)
    NiMessageBox("This sample requires the NiDX9Renderer to operate.", 
        "Error - DX9 Required");
    return false;
#endif //#if defined(_DX9)
}
//---------------------------------------------------------------------------
bool ShadowMap::CreateCamera()
{
    // The camera is loaded from the scene; no need to create one.
    return true;
}
//---------------------------------------------------------------------------
void ShadowMap::Terminate()
{
    m_spSceneShader = 0;
    m_spSceneSkinnedShader = 0;
    m_spOverrideSorter = 0;

    if (m_pkShadowLightCamera)
        m_pkShadowLightCamera->SetScene(NULL);

    m_spText = 0;
    m_spFont = 0;

#if defined(_DX9)
    delete m_pkShadowMapRenderTarget;

    NiDX9Renderer* pkRenderer = 
        NiSmartPointerCast(NiDX9Renderer, m_spRenderer);
    if (pkRenderer)
    {
        pkRenderer->RemoveResetNotificationFunc(
            ShadowMap::ResetNotificationFunction);
    }
#endif //#if defined(_DX9)

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void ShadowMap::OnIdle()
{
    float fLastFrame = m_fLastFrame;
    if (MeasureTime() == false)
        return;

    m_fFrameTime = fLastFrame - m_fAccumTime;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    m_spScene->Update(m_fAccumTime);

    RenderFrame();
}
//---------------------------------------------------------------------------
void ShadowMap::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void ShadowMap::HandleKeyboard()
{
    // Check that the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    
    if (!pkKeyboard)
        return;

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
        SetCurrentMode((InputMode)((m_eCurrentMode + 1) % NUM_INPUT_MODES));

    float fTrnFactor = m_fFrameTime * 100.0f;
    float fRotFactor = m_fFrameTime * NI_HALF_PI;

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT))
    {
        fTrnFactor *= 2.0f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_W))
        TranslateX(-fTrnFactor, m_pkMotionTarget);
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_S))
        TranslateX(fTrnFactor, m_pkMotionTarget);
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_A))
        TranslateZ(fTrnFactor, m_pkMotionTarget);
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_D))
        TranslateZ(-fTrnFactor, m_pkMotionTarget);

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_R))
        TranslateY(-fTrnFactor, m_pkMotionTarget);
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_F))
        TranslateY(fTrnFactor, m_pkMotionTarget);

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_I))
        RotateZ(fRotFactor, m_pkLookUpTarget);
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_K))
        RotateZ(-fRotFactor, m_pkLookUpTarget);

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_J))
        RotateZ(fRotFactor, m_pkMotionTarget);
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_L))
        RotateZ(-fRotFactor, m_pkMotionTarget);

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        NiOutputDebugString("Exiting ShadowMap!\n");
        QuitShadowMap();
    }
}
//---------------------------------------------------------------------------
void ShadowMap::HandleGamePad()
{
    // Check the gamepad exists
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    
    if (!pkGamePad)
        return;

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        SetCurrentMode((InputMode)((m_eCurrentMode + 1) % NUM_INPUT_MODES));

    float fTrnFactor = m_fFrameTime * 100.0f;
    float fRotFactor = m_fFrameTime * NI_HALF_PI;

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_RDOWN))
    {
        fTrnFactor *= 2.0f;
    }

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            RotateZ(fRotFactor, m_pkLookUpTarget);
        else
            TranslateX(-fTrnFactor, m_pkMotionTarget);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            RotateZ(-fRotFactor, m_pkLookUpTarget);
        else
            TranslateX(fTrnFactor, m_pkMotionTarget);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            RotateZ(fRotFactor, m_pkMotionTarget);
        else
            TranslateZ(fTrnFactor, m_pkMotionTarget);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            RotateZ(-fRotFactor, m_pkMotionTarget);
        else
            TranslateZ(-fTrnFactor, m_pkMotionTarget);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
        TranslateY(-fTrnFactor, m_pkMotionTarget);
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L2))
        TranslateY(fTrnFactor, m_pkMotionTarget);

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting ShadowMap!\n");
        QuitShadowMap();
    }
}
//---------------------------------------------------------------------------
void ShadowMap::QuitShadowMap()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
void ShadowMap::RenderFrame()
{
    // Generate shadow map texture

#if defined(_DX9)
    // First render scene to a shadow map from the light POV.
    NiDX9Renderer* pkRenderer = 
        NiSmartPointerCast(NiDX9Renderer, m_spRenderer);
    pkRenderer->SetRenderDepthTarget(m_pkShadowMapRenderTarget);

    m_pkShadowLightCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
    m_spRenderer->SetSorter(m_spOverrideSorter);
    m_pkShadowLightCamera->Click();
    m_spRenderer->SetSorter(NULL);

    // Update light position and direction in camera space
    NiPoint3 kWSLightPos = m_pkShadowLightCamera->GetWorldTranslate();
    NiPoint3 kWSLightDir = m_pkShadowLightCamera->GetWorldDirection();

    // Model-to-world transform of camera
    NiTransform kView = m_spCamera->GetWorldTransform();

    // World-to-camera transform
    NiTransform kInvView;
    kView.Invert(kInvView);

    // To get a DX view space from a Gamebryo view space,
    // swap the Z and X coordinates
    NiTransform kDXtoGB;
    kDXtoGB.m_Rotate.SetRow(0, 0.0f, 0.0f, 1.0f);
    kDXtoGB.m_Rotate.SetRow(1, 0.0f, 1.0f, 0.0f);
    kDXtoGB.m_Rotate.SetRow(2, 1.0f, 0.0f, 0.0f);
    kDXtoGB.m_Translate = NiPoint3::ZERO;
    kDXtoGB.m_fScale = 1.0f;

    NiTransform kDXInvView = kDXtoGB * kInvView;

    NiPoint3 kLightPos = kDXInvView * kWSLightPos;
    NiPoint3 kLightDir = kDXInvView.m_Rotate * kWSLightDir;

    NiD3DShaderFactory::UpdateGlobalShaderConstant("kLightPos",
        sizeof(kLightPos), &kLightPos);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("kLightDir",
        sizeof(kLightDir), &kLightDir);

    // Update camera-to-light-projection matrix
    // Light camera is still the source of the active view, 
    // projection matrices on the renderer
    D3DXALIGNEDMATRIX kWorldToLightView = pkRenderer->GetD3DView();
    D3DXALIGNEDMATRIX kLightViewToProj = pkRenderer->GetD3DProj();
    D3DXALIGNEDMATRIX kWorldToLightProj = 
        kWorldToLightView * kLightViewToProj;

    D3DXALIGNEDMATRIX kViewToWorld(
        m_spCamera->GetWorldRightVector().x,
        m_spCamera->GetWorldRightVector().y,
        m_spCamera->GetWorldRightVector().z,
        0.0f,
        m_spCamera->GetWorldUpVector().x,
        m_spCamera->GetWorldUpVector().y,
        m_spCamera->GetWorldUpVector().z,
        0.0f,
        m_spCamera->GetWorldDirection().x,
        m_spCamera->GetWorldDirection().y,
        m_spCamera->GetWorldDirection().z,
        0.0f,
        m_spCamera->GetWorldLocation().x,
        m_spCamera->GetWorldLocation().y,
        m_spCamera->GetWorldLocation().z,
        1.0f);

    D3DXALIGNEDMATRIX kViewToLightProj = kViewToWorld * kWorldToLightProj;

    NiD3DShaderFactory::UpdateGlobalShaderConstant("kViewToLightProj",
        sizeof(kViewToLightProj), &kViewToLightProj);
    
    // Then render scene using shadow map
    pkRenderer->SetRenderDepthTarget(NULL);

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    // Break-out rendering
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(), 
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(), 
        m_spCamera->GetViewPort());

    m_spRenderer->BeginPaint();

    // The scene had better exist!
    assert (m_spScene && m_spScene->IsVisualObject());

    // No sorter currently set; go ahead and render the scene
    m_spScene->CullShow(m_spCamera);

    // Draw the light cone last, with no shaders
    m_pkLightCone->SetAppCulled(false);
    m_pkLightCone->CullShow(m_spCamera);
    m_pkLightCone->SetAppCulled(true);

    // Draw text
    m_spText->Draw(m_spRenderer);

    m_spRenderer->EndPaint();

    m_spCamera->SwapBuffers();
#endif //#if defined(_DX9)
}
//---------------------------------------------------------------------------
void ShadowMap::RecursiveModifyScene(NiAVObject* pkObject)
{
    // Set att time controllers to loop - can't export this out of Max.
    NiTimeController* pkController = pkObject->GetControllers();
    while (pkController)
    {
        pkController->SetCycleType(NiTimeController::LOOP);
        pkController = pkController->GetNext();
    }

    // Add shadow map as shader map 0 to the texturing property
    NiTexturingProperty* pkTex = 
        (NiTexturingProperty*)pkObject->GetProperty(NiProperty::TEXTURING);

    if (!pkTex && NiIsKindOf(NiGeometry, pkObject))
    {
        pkTex = new NiTexturingProperty;
        pkObject->AttachProperty(pkTex);
    }

    if (pkTex)
    {
        NiTexturingProperty::ShaderMap* pkShaderMap = pkTex->GetShaderMap(0);
        if (pkShaderMap)
        {
            pkShaderMap->SetTexture(m_spShadowMapTexture);
        }
        else
        {
            pkShaderMap = new NiTexturingProperty::ShaderMap(
                m_spShadowMapTexture, 0, NiTexturingProperty::CLAMP_S_CLAMP_T,
                NiTexturingProperty::FILTER_NEAREST, 0);
            pkTex->SetShaderMap(0, pkShaderMap);
        }
    }

    // Apply the "Scene" shader to the geometry
    if (NiIsKindOf(NiGeometry, pkObject))
    {
        if (!pkObject->GetAppCulled())
        {
            NiGeometry* pkGeom = (NiGeometry*)pkObject;
            // Apply correct shader, depending on whether we're skinned
            // or not
            if (pkGeom->GetSkinInstance())
            {
                NiShaderFactory::AttachShader(pkGeom, m_spSceneSkinnedShader);

                NiSkinPartition* pkNewPartition = new NiSkinPartition;
                pkNewPartition->MakePartitions(
                    (NiTriBasedGeomData*)pkGeom->GetModelData(),
                    pkGeom->GetSkinInstance()->GetSkinData(), 
                    20, 4, true);
                pkGeom->GetSkinInstance()->SetSkinPartition(pkNewPartition);
                m_spRenderer->PrecacheGeometry(pkGeom, 0, NULL, 20, 4);
                return;
            }
            else
            {
                NiShaderFactory::AttachShader(pkGeom, m_spSceneShader);
            }

            // Precache geometry with the current shader, to ensure that
            // the Shadow Map shader (with fewer vertex requirements) does
            // not dictate the packing of the geometry.

            // We know that there are no software skinned or other 
            // vertex-altering behaviors anywhere in the scene
            m_spRenderer->PrecacheGeometry(pkGeom, 0, NULL);
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        // Recurse to children
        NiNode* pkNode = (NiNode*)pkObject;
        unsigned int uiChildCount = pkNode->GetArrayCount();
        for (unsigned int i = 0; i < uiChildCount; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursiveModifyScene(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void ShadowMap::TranslateX(float fFactor, NiAVObject* pkTarget)
{
    NiPoint3 kTrn(fFactor, 0.0f, 0.0f);

    pkTarget->SetTranslate(pkTarget->GetTranslate() + 
        pkTarget->GetRotate() * kTrn);
}
//---------------------------------------------------------------------------
void ShadowMap::TranslateY(float fFactor, NiAVObject* pkTarget)
{
    NiPoint3 kTrn(0.0f, fFactor, 0.0f);

    pkTarget->SetTranslate(pkTarget->GetTranslate() + 
        pkTarget->GetRotate() * kTrn);
}
//---------------------------------------------------------------------------
void ShadowMap::TranslateZ(float fFactor, NiAVObject* pkTarget)
{
    NiPoint3 kTrn(0.0f, 0.0f, fFactor);

    pkTarget->SetTranslate(pkTarget->GetTranslate() + 
        pkTarget->GetRotate() * kTrn);
}
//---------------------------------------------------------------------------
void ShadowMap::RotateX(float fAngle, NiAVObject* pkTarget)
{
    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, NiPoint3::UNIT_X);

    pkTarget->SetRotate(kRot * pkTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShadowMap::RotateY(float fAngle, NiAVObject* pkTarget)
{
    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, NiPoint3::UNIT_Y);

    pkTarget->SetRotate(kRot * pkTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShadowMap::RotateZ(float fAngle, NiAVObject* pkTarget)
{
    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, NiPoint3::UNIT_Z);

    pkTarget->SetRotate(kRot * pkTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShadowMap::SeparateUpDownMatrix(const NiMatrix3& kInMatrix, 
    NiMatrix3& kLeftRightMatrix, NiMatrix3& kUpDownMatrix)
{
    kLeftRightMatrix = kInMatrix;

    kLeftRightMatrix.SetCol(1, 0.0f, 0.0f, 1.0f);
    kLeftRightMatrix.SetEntry(2, 0, 0.0f);
    kLeftRightMatrix.SetEntry(2, 2, 0.0f);
    kLeftRightMatrix.Reorthogonalize();

    NiMatrix3 kTemp;
    kLeftRightMatrix.Inverse(kTemp);

    kUpDownMatrix = kTemp * kInMatrix;
}
//---------------------------------------------------------------------------
void ShadowMap::SetCurrentMode(InputMode eMode)
{
    NiAVObject* pkLight = NULL;

    switch (eMode)
    {
    case CAMERALIGHT:
        // Attach light to camera node
        pkLight = m_pkLightNode->GetObjectByName("LightSource");
        if (pkLight)
        {
            // Move light from m_pkLightNode to m_pkCameraNode;
            NiTransform kWorldLight = pkLight->GetWorldTransform();
            NiTransform kNewNode = m_pkCameraNode->GetWorldTransform();
            NiTransform kInvNode;
            kNewNode.Invert(kInvNode);

            NiTransform kNewLight = kInvNode * kWorldLight;

            pkLight->SetRotate(kNewLight.m_Rotate);
            pkLight->SetTranslate(kNewLight.m_Translate);
            pkLight->SetScale(kNewLight.m_fScale); 

            m_pkCameraNode->AttachChild(pkLight, true);
        }

        // Move camera using input
        m_pkMotionTarget = m_pkCameraParent;
        m_pkLookUpTarget = m_pkCameraNode;

        // Set the appropriate text
        m_spText->sprintf("Camera and light locked together\n"
            "Press SPACE or SELECT to toggle.");

        break;
    case CAMERA:
        // Detach light from camera node
        pkLight = m_pkCameraNode->GetObjectByName("LightSource");
        if (pkLight)
        {
            // Move light from m_pkCameraNode to m_pkLightNode, and
            // put all translation and left/right rotation onto 
            // m_pkLightParent, with all up/down rotation onto
            // m_pkLightNode
            NiTransform kWorldLight = pkLight->GetWorldTransform();
            NiTransform kNewBase = 
                m_pkLightParent->GetParent()->GetWorldTransform();
            NiTransform kInvBase;
            kNewBase.Invert(kInvBase);

            NiTransform kNewLight = kInvBase * kWorldLight;
            NiMatrix3 kParentRot;
            NiMatrix3 kNodeRot;
            SeparateUpDownMatrix(kNewLight.m_Rotate, kParentRot, 
                kNodeRot);

            m_pkLightParent->SetRotate(kParentRot);
            m_pkLightParent->SetTranslate(kNewLight.m_Translate);
            m_pkLightParent->SetScale(kNewLight.m_fScale);

            m_pkLightNode->SetRotate(kNodeRot);
            m_pkLightNode->SetTranslate(NiPoint3::ZERO);
            m_pkLightNode->SetScale(1.0f);

            pkLight->SetRotate(NiMatrix3::IDENTITY);
            pkLight->SetTranslate(NiPoint3::ZERO);
            pkLight->SetScale(1.0f); 

            m_pkLightNode->AttachChild(pkLight, true);
        }        
        // Move camera using input
        m_pkMotionTarget = m_pkCameraParent;
        m_pkLookUpTarget = m_pkCameraNode;

        // Set the appropriate text
        m_spText->sprintf("Moving camera alone\n"
            "Press SPACE or SELECT to toggle.");

        break;
    case LIGHT:
        // Move light using input
        m_pkMotionTarget = m_pkLightParent;
        m_pkLookUpTarget = m_pkLightNode;

        // Set the appropriate text
        m_spText->sprintf("Moving light alone\n"
            "Press SPACE or SELECT to toggle.");

        break;
    default:
        assert (false);
        break;
    }
    m_eCurrentMode = eMode;
}
#if defined(_DX9)
//---------------------------------------------------------------------------
LPDIRECT3DTEXTURE9 ShadowMap::CreateShadowMapTexture(
    LPDIRECT3DDEVICE9 pkDevice)
{
    LPDIRECT3DTEXTURE9 pkD3DShadowTexture;
    HRESULT hr = E_FAIL;
    
    hr = pkDevice->CreateTexture(m_uiSMSize, m_uiSMSize, 1, 
        D3DUSAGE_RENDERTARGET, D3DFMT_R32F, D3DPOOL_DEFAULT, 
        &pkD3DShadowTexture, NULL);

    if (SUCCEEDED(hr))
        return pkD3DShadowTexture;
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget* ShadowMap::CreateShadowMapRenderTarget(
    LPDIRECT3DTEXTURE9 pkD3DShadowTexture, LPDIRECT3DDEVICE9 pkDevice)
{
    // Determine depth surface format
    LPDIRECT3DSURFACE9 pkDSSurface;
    HRESULT hr = pkDevice->GetDepthStencilSurface(&pkDSSurface);
    assert(SUCCEEDED(hr) && pkDSSurface);

    D3DSURFACE_DESC kSurfDesc;
    pkDSSurface->GetDesc(&kSurfDesc);
    D3D_POINTER_RELEASE(pkDSSurface);

    // Create texture/depth surface pair
    NiDX9TextureRenderTarget* pkTextureRenderTarget = 
        NiDX9TextureRenderTarget::Create(pkD3DShadowTexture, 
        kSurfDesc.Format, pkDevice);

    return pkTextureRenderTarget;
}
//---------------------------------------------------------------------------
bool ShadowMap::ResetNotificationFunction(bool bBeforeReset, void* pvData)
{
    ShadowMap* pkEffect = (ShadowMap*)pvData;
    return pkEffect->HandleReset(bBeforeReset);
}
//---------------------------------------------------------------------------
bool ShadowMap::HandleReset(bool bBeforeReset)
{
    if (bBeforeReset)
    {
        // Release D3D texture
        m_spRenderer->PurgeTexture(m_spShadowMapTexture);

        // Release render target
        delete m_pkShadowMapRenderTarget;
        m_pkShadowMapRenderTarget = NULL;

        return true;
    }
    else
    {
        // Recreate D3D texture
        NiDX9Renderer* pkRenderer = 
            NiSmartPointerCast(NiDX9Renderer, m_spRenderer);
        LPDIRECT3DTEXTURE9 pkD3DShadowTexture = CreateShadowMapTexture(
            pkRenderer->GetD3DDevice());
        if (pkD3DShadowTexture == NULL)
            return false;

        bool bSuccess = pkRenderer->RecreateNiTextureFromD3DTexture(
            m_spShadowMapTexture, pkD3DShadowTexture);

        if (!bSuccess)
            return false;

        // Recreate render target
        m_pkShadowMapRenderTarget = CreateShadowMapRenderTarget(
            pkD3DShadowTexture, pkRenderer->GetD3DDevice());

        return (m_pkShadowMapRenderTarget != NULL);
    }
}
#endif //#if defined(_DX9)
//---------------------------------------------------------------------------
bool ShadowMap::RegisterShaderLibrary()
{
    // Load the shader library
#if defined(_DX9) && defined(_LIB_BUILD)
    // Register callback
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_DX9) && defined(_LIB_BUILD)

    const char* const acShaderLibName = "NiD3DXEffectShaderLibDX912"

#if (_MSC_VER == 1200) //VC6.0
        "VC60"
#elif (_MSC_VER == 1310) //VC7.1
        "VC71"
#endif //_MSC_VER

#if defined(_DEBUG)
        ".dl"
#else //#if defined(_DEBUG)
        ".nl"
#endif //#if defined(_DEBUG)

        "9";

    char* pcLibPath = (char*)NiApplication::ConvertMediaFilename("Shaders");

    if (!NiShaderFactory::LoadAndRegisterShaderLibrary(
        acShaderLibName, 1, &pcLibPath, true))
    {
        NiMessageBox("Failed to load shader library!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool ShadowMap::LibraryClassCreate(const char* pcLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

#if defined(_DX9) && defined(_LIB_BUILD)
    // Create the Shader Library...
    return NiD3DXEffectShaderLib_LoadShaderLibrary(pkRenderer, 
        iDirectoryCount, apcDirectories, bRecurseSubFolders, ppkLibrary);
#endif //#if defined(_DX9) && defined(_LIB_BUILD)

    return false;
}
//---------------------------------------------------------------------------
