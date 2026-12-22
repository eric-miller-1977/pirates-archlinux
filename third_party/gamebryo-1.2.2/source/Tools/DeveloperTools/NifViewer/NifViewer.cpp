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

#include "NifViewer.h"
#include "NiMenu.h"
#include "NiStats.h"
#include "NiTextureBrowser.h"
#include "NiTGAWriter.h"

#include <NiAnimation.h>
#include <NiCollision.h>
#include <NiOldParticle.h>
#include <NiParticle.h>
#include <NiPortal.h>

#ifdef PS2
#include <NiPS2Renderer.h>
#endif

#if defined(NGC) && defined(ONTARGET) && defined(SNSYS)
#include "NiNGCHostFile.h"
#include <libsn.h>
#endif

#if defined(_XBOX)
    #include <NiXBoxRenderer.h>
    #include "XboxShaderToolkit.h"
#endif  //#if defined(_XBOX)

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new NifViewer;
}

//---------------------------------------------------------------------------
NifViewer::NifViewer() : 
    NiApplication("NifViewer", 640, 480)
{
    m_bMaxImmerseMode = false;
    m_bSaveNifEnable = false;
    m_fAppNear = -1.0f;
    m_fAppFar = -1.0f;
    m_pkMenu = NULL;
    m_pspNifObjects = 0;
    m_uiNifObjCnt = 0;
    m_acFileName[0] = 0;
    m_bCompress = false;
    m_pkTextureBrowser = NULL;
    m_uiFramesTilCapture = 0;

#if defined(PS2)
    SetMediaPath("");
    m_bSmartMip = false;
#endif

    m_pkStats = NULL;
}

//---------------------------------------------------------------------------
bool NifViewer::Initialize()
{
    if (!CreateRenderer())
        return false;

    if (GetCommand())
    {
        //  support for setting near and far clip planes
        GetCommand()->Float("near", m_fAppNear);
        GetCommand()->Float("far", m_fAppFar);

        char acBGString[256];

        if (GetCommand()->String("bg", acBGString))
        {
            NiColor kBackground;

#if defined(NGC) && defined(ONTARGET) && defined(SNSYS)
            sscanf(acBGString, "%f#%f#%f",
                &kBackground.r,
                &kBackground.g,
                &kBackground.b);
#else
            sscanf(acBGString, "%f,%f,%f",
                &kBackground.r,
                &kBackground.g,
                &kBackground.b);
#endif

            m_spRenderer->SetBackgroundColor(kBackground);
        }

        GetCommand()->Boolean("MaxImmerse", m_bMaxImmerseMode);
        GetCommand()->Boolean("compress", m_bCompress);
        GetCommand()->Boolean("lk", m_bSaveNifEnable);
        GetCommand()->Filename(m_acFileName);
#if defined(PS2)
        GetCommand()->Boolean("smartmip", m_bSmartMip);
#endif
    }

    if (m_acFileName[0] == 0)
    {
        NiOutputDebugString("ERROR: Must supply a filename.\n");
        return false;
    }

    m_fRotSpeed = m_fTrnSpeed = 1.0f;
    m_iRotSpeed = m_iTrnSpeed = 0;
    m_fAnimationSpeed = 1.0f;
    m_bTumble = false;
    m_bFreeze = false;

#if defined(_XBOX)
    NiD3DRenderer* pkD3DRenderer = NiSmartPointerCast(NiD3DRenderer,
        m_spRenderer);
    XboxShaderToolkit::Create(pkD3DRenderer);
#endif  //#if defined(_XBOX)

    if (!CreateScreenSpaceCamera())
        return false;

    if (!CreateInputSystem())
        return false;

    m_spScene = new NiNode;
    assert(m_spScene != NULL);
    m_spCenterNode = new NiNode;
    assert(m_spCenterNode != NULL);
    m_spScene->SetSelectiveUpdate(true);
    m_spCenterNode->SetSelectiveUpdate(true);
    m_spScene->SetSelectiveUpdateRigid(false);
    m_spCenterNode->SetSelectiveUpdateRigid(false);

    m_spScene->AttachChild(m_spCenterNode);

    m_spAlphaAccumulator = new NiAlphaAccumulator;
    m_spTextureAccumulator = new NiTextureAccumulator;

#ifdef PS2
    if (m_bField)
    {
#endif
        m_spFontTexture = 
            NiSourceTexture::Create(ConvertMediaFilename("COURIER10.TGA"));
        m_uiFontWidth = 8;
        m_uiFontHeight = 16;
        m_uiFontColumns = 12;
#ifdef PS2
    }
    else
    {
        m_spFontTexture =
            NiSourceTexture::Create(ConvertMediaFilename("COURIER8.TGA"));
        m_uiFontWidth = 7;
        m_uiFontHeight = 11;
        m_uiFontColumns = 18;
    }
#endif

    if (!CreateScene(m_acFileName))
        return false;

    m_spWireframe = new NiWireframeProperty;
    m_spScene->AttachProperty(m_spWireframe);

    m_spDither = new NiDitherProperty;
    m_spScene->AttachProperty(m_spDither);

    CreateTextureBrowser();

    CreateMenu();

    m_pkStats = new NiStats(m_spRenderer, m_spFontTexture, m_uiFontWidth,
        m_uiFontHeight, m_uiFontColumns);
    m_bStatsEnabled = false;

    SelectCamera(0);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    return true;
}

//---------------------------------------------------------------------------
void NifViewer::Terminate()
{
    // Clear screen before exiting.
#ifdef PS2
    NiSmartPointerCast(NiPS2Renderer, m_spRenderer)->SetVSync(true);
#endif

    if (m_spRenderer != NULL)
    {
        m_spRenderer->ClearBuffer(NULL, NiRenderer::CLEAR_BACKBUFFER | 
            NiRenderer::CLEAR_ZBUFFER);
        m_spRenderer->SwapBuffers();
    }

#ifdef PS2
    // If we destroy renderer before VSync, the above clear won't happen.
    // So wait for VSync to be sure screen has been cleared.
    sceGsSyncV(0);
#endif
#if defined(_XBOX)
    // Wait for the GPU to finish rendering
    NiXBoxRenderer* pkXBoxRenderer = NiSmartPointerCast(NiXBoxRenderer,
        m_spRenderer);
    if (pkXBoxRenderer)
        pkXBoxRenderer->WaitForGPU();
#endif  //#if defined(_XBOX)

    m_spFontTexture = NULL;

    delete m_pkStats;
    m_pkStats = NULL;

    NiApplication::Terminate();
    CloseScene();

    m_spCenterNode = NULL;
    m_spWireframe = NULL;
    m_spDither = NULL;

#if defined(_XBOX)
    XboxShaderToolkit::Shutdown();
#endif  //#if defined(_XBOX)
}

//---------------------------------------------------------------------------
void NifViewer::OnIdle()
{
#if defined(NGC) && defined(ONTARGET) && defined(SNSYS)
    snPollHost();
#endif

    // Always update the input system
    UpdateInput();

    // Always handle User Input
    ProcessInput();

    NiCamera *pkCamera = GetCamera(m_uiActiveCamera);
    pkCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spRenderer->BeginPaint();

    if (SceneIsOpen())
    {
        float fCurrentTime = NiGetCurrentTimeInSec();
        if (!m_bFreeze)
        {
            float fDeltaTime = 
                m_fAnimationSpeed * (fCurrentTime - m_fLastTime);
            m_fAccumTime += fDeltaTime;

            if (m_bLoop && m_fAccumTime > m_fLoopTime)
            {
                m_fAccumTime = 0.0f;
            }
        }

        bool bTurretRead = m_kTurret.Read();

        if (bTurretRead) 
        {
            NiAVObject* pkObject = 
                (m_bTumble ? (NiAVObject*) m_spScene : pkCamera);
            pkObject->Update(m_fAccumTime);
        }

        if (!m_bFreeze && !(bTurretRead && m_bTumble))
        {
            m_spScene->UpdateSelected(m_fAccumTime);
        }

        m_spRenderer->SetCameraData(pkCamera->GetWorldTranslate(),
            pkCamera->GetWorldDirection(), pkCamera->GetWorldUpVector(),
            pkCamera->GetWorldRightVector(), pkCamera->GetViewFrustum(),
            pkCamera->GetViewPort());

        NiAccumulator* pkAccum = m_spRenderer->GetSorter();

        if (pkAccum != NULL)
        {
            pkAccum->StartAccumulating(pkCamera);
            m_spScene->CullShow(pkCamera);
            pkAccum->FinishAccumulating();
        }
        else
        {
            m_spScene->CullShow(pkCamera);
        }

        m_fLastTime = fCurrentTime;
    }

    if (m_pkMenu->GetActive())
    {
        m_pkMenu->Draw(m_spRenderer);
    }

    if (m_pkTextureBrowser->GetActive())
    {
        m_pkTextureBrowser->Draw(m_spRenderer);
    }

    if (m_bStatsEnabled)
    {
        m_pkStats->Draw(m_spRenderer);
    }

    m_spRenderer->EndPaint();

    if (m_spScreenSpaceCamera)
    {
        m_spScreenSpaceCamera->Click();
    }

    pkCamera->SwapBuffers();

    if (m_uiFramesTilCapture > 0)
    {
        if (--m_uiFramesTilCapture == 0)
        {
            ScreenCapture();
            // Re-open the menu.
            m_pkMenu->SetActive(true);
        }
    }
}
//---------------------------------------------------------------------------
void NifViewer::ProcessInput()
{
    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);
    if (!pkGamePad)
        return;

    unsigned int uiButtons = pkGamePad->GetCurrentButtons();
    unsigned int uiNewButtons = pkGamePad->GetNewButtons();

    if (m_pkTextureBrowser->GetActive())
    {
        bool bExit;

        m_pkTextureBrowser->ButtonPress(uiNewButtons, uiButtons, bExit);
        if (bExit)
        {
            DeactivateTextureBrowser();
        }
    }

    if (uiNewButtons == 0)
        return;

    if (m_pkMenu->GetActive())
    {
        m_pkMenu->ButtonPress(uiNewButtons, uiButtons);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_START)
    {
        if (uiButtons == NiInputGamePad::NIGP_MASK_START)
        {
            m_pkMenu->SetActive(!m_pkMenu->GetActive());

            if (m_pkMenu->GetActive())
            {
                DeactivateTextureBrowser();
            }
        }
    }

    return;
}
//---------------------------------------------------------------------------

bool NifViewer::CreateScene(const char* pcFileName)
{
    NiStream kStream;
    unsigned int i;
    
    CloseScene();

    bool bLoad;

#if defined(NGC) && defined(ONTARGET) && defined(SNSYS)
    if (m_bMaxImmerseMode)
    {
        PCinit();
        NiNGCHostFile* pkHostFile = new NiNGCHostFile(pcFileName,
            NiFile::READ_ONLY);
        bLoad = kStream.Load(pkHostFile);

        // Should delete pkHostFile, but that makes the app crash.  
        // For now, let it leak.
    }
#else
    bLoad = kStream.Load(ConvertMediaFilename(pcFileName));
#endif

    if (!bLoad)
    {
        NiMessageBox::DisplayMessage(kStream.GetLastErrorMessage(),
            pcFileName);
        return false;
    }

    NiOutputDebugString(pcFileName);
    NiOutputDebugString(": Load succeeded.\n");

    if (kStream.GetObjectCount())
    {
        m_pspNifObjects = new NiObjectPtr[kStream.GetObjectCount()];
        assert(m_pspNifObjects);
    }
    m_uiNifObjCnt = 0;
    
    unsigned int uiChild = 0;
    for (i = 0; i < kStream.GetObjectCount(); i++)
    {
        NiObject *pkObject;

        pkObject = kStream.GetObjectAt(i);
        
        m_pspNifObjects[i] = pkObject;
        m_uiNifObjCnt++;
        
        if (NiIsKindOf(NiNode, pkObject) || NiIsKindOf(NiGeometry, pkObject))
        {
            NiAVObject* pkChild = (NiAVObject*) pkObject;
            m_spCenterNode->SetAt(uiChild++, pkChild);
        }
        else if (NiIsKindOf(NiCamera, pkObject))
        {
            NiCamera* pkCamera = (NiCamera*) pkObject;
            AddCamera(pkCamera);
        }
        else if (NiIsKindOf(NiLight, pkObject))
        {
            NiLight *pkLight = (NiLight*) pkObject;
            pkLight->Update(0.0f);
            m_kLights.Add(pkLight);
        }
    }

    assert(m_uiNifObjCnt == kStream.GetObjectCount());
    
    CreateCameraList(m_spScene);
    
#if defined(NGC)
    // GameCube's requirements for geometry precaching are unique.  The
    // traversal function for that platform is maintained in a separate
    // file -- NGC/PrecacheTraverse.cpp -- so that other applications can 
    // link and use it directly as necessary
    extern void PrecacheTraverse(NiAVObject* pkObject, NiRenderer* pkRenderer,
        bool bCompress);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    PrecacheTraverse(m_spScene, m_spRenderer, m_bCompress);
#else
    Precache(m_spScene, 0);
#endif

    bool bNeedAlphaSort = false;
    m_bLoop = true;
    m_fLoopTime = 0.0f;
    Traverse(m_spScene, bNeedAlphaSort);
    if (bNeedAlphaSort)
    {
        m_spRenderer->SetSorter(m_spAlphaAccumulator);
    }
    
    m_spScene->SetTranslate(NiPoint3::ZERO);
    m_spScene->SetRotate(NiMatrix3::IDENTITY);
    m_spCenterNode->SetTranslate(NiPoint3::ZERO);
    m_spScene->Update(0.0f);
    m_spScene->UpdateNodeBound();

    // Center the scene so that tumble node rotates the scene
    // about its center. Undo the translate at m_spScene
    // so that the scene is still in the same position relative
    // to cameras.
    NiPoint3 kCenter = m_spScene->GetWorldBound().GetCenter();
    m_spCenterNode->SetTranslate(-kCenter);
    m_spScene->SetTranslate(kCenter);

    CreateDefaultCamera();

    for (i = 0; i < m_kCameras.GetSize(); i++)
    {
        NiCamera *pkCamera = GetCamera(i);

        if (m_fAppNear != -1.0f || m_fAppFar != -1.0f)
        {
            const NiFrustum& kFr = pkCamera->GetViewFrustum();
            NiFrustum kFr2 = kFr;
            if (m_fAppNear != -1.0f)
                kFr2.m_fNear = m_fAppNear;
            if (m_fAppFar != -1.0f)
                kFr2.m_fFar = m_fAppFar;
            pkCamera->SetViewFrustum(kFr2);
        }
        pkCamera->SetRenderer(m_spRenderer);
        pkCamera->SetScene(m_spScene);
        pkCamera->Update(0.0f);
    }

    ResetAnimationTime(false);

    return true;
}

//---------------------------------------------------------------------------
void NifViewer::Precache(NiAVObject* pkObject, unsigned int uiPrecacheFlags)
{
    // GameCube's requirements for geometry precaching are unique.  The
    // traversal function for that platform is maintained in a separate
    // file -- NGC/PrecacheTraverse.cpp -- so that other applications can 
    // link and use it directly as necessary
    
#ifdef PS2
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*)
        pkObject->GetProperty(NiProperty::TEXTURING);

    if (pkTexProp != NULL)
    {
        uiPrecacheFlags = NiPS2Renderer::GetPrecacheFlags(pkTexProp);
    }
#endif

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                Precache(pkChild, uiPrecacheFlags);
            }
        }
    }
    else if (NiIsKindOf(NiTriBasedGeom, pkObject))
    {
        // Precache geometry data and free unneeded data.

        NiTriBasedGeom* pkGeom = (NiTriBasedGeom*) pkObject;
        NiGeometryData* pkModelData = pkGeom->GetModelData();

        NiSkinInstance* pkSkinInstance = pkGeom->GetSkinInstance();
        bool bStatic;

        bStatic = (pkSkinInstance == NULL ||
            pkSkinInstance->GetSkinPartition() != NULL);

        if (!bStatic)
        {
            pkModelData->SetConsistency(NiGeometryData::VOLATILE);
        }

        // We might need to override KEEP flags or COMPRESS flags for
        // precaching, but we want the original values to be saved if the NIF
        // is saved, so save the original values and restore them after
        // precaching. An app that doesn't allow the NIF to be saved wouldn't
        // have to bother with this.

        unsigned int uiKeepFlags = pkModelData->GetKeepFlags();
        unsigned int uiCompressFlags = pkModelData->GetCompressFlags();

        if (m_bSaveNifEnable)
        {
            // Can't throw away original geometry if we might have to save the
            // NIF file.
            pkModelData->SetKeepFlags(NiGeometryData::KEEP_ALL);
        }
            
        if (m_bCompress)
        {
            pkModelData->SetCompressFlags(NiGeometryData::COMPRESS_ALL);
        }
            
        m_spRenderer->PrecacheGeometry(pkGeom, uiPrecacheFlags, NULL);

        pkModelData->SetCompressFlags(uiCompressFlags);
        pkModelData->SetKeepFlags(uiKeepFlags);

#ifdef PS2
        NiPS2Renderer::ComputeTextureRange(pkGeom);
#endif
    }
}

//---------------------------------------------------------------------------
void NifViewer::Traverse(NiAVObject* pkObject, bool& bNeedAlphaSort)
{
    // Old versions of MAX plugin created NiDitherProperty objects. Remove
    // them so they don't interfere with our code to toggle dithering.
    pkObject->RemoveProperty(NiProperty::DITHER);

    // Iterate over an object's properties looking for controllers.
    // Some incidental logic occurs in this loop to avoid grabbing the
    // same constoller twice.
    NiTimeController* pkCon;

    NiPropertyList& kList = pkObject->GetPropertyList();

    NiTListIterator kIter = kList.GetHeadPos();
    while (kIter)
    {
        NiProperty* pkProperty = kList.GetNext(kIter);
        if (pkProperty)
        {
            NiAlphaProperty* pkAlpha = 
                NiDynamicCast(NiAlphaProperty, pkProperty);
            if (pkAlpha != NULL && pkAlpha->GetAlphaBlending())
            {
                bNeedAlphaSort = true;
            }

            for (pkCon = pkProperty->GetControllers(); pkCon; pkCon = 
                pkCon->GetNext())
            {
                if (pkCon->GetCycleType() == NiTimeController::LOOP)
                {
                    // Don't manually loop time fed to animation sysytem if scene
                    // contains any controllers that loop automatically.
                    m_bLoop = false;
                }

                float fEndTime = pkCon->GetEndKeyTime();
                m_fLoopTime = NiMax(m_fLoopTime, fEndTime);
            }
        }
    }

    
    for (pkCon = pkObject->GetControllers(); pkCon; pkCon = pkCon->GetNext())
    {
        if (pkCon->GetCycleType() == NiTimeController::LOOP)
        {
            // Don't manually loop time fed to animation sysytem if scene
            // contains any controllers that loop automatically.
            m_bLoop = false;
        }

        float fEndTime = pkCon->GetEndKeyTime();
        m_fLoopTime = NiMax(m_fLoopTime, fEndTime);
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                Traverse(pkChild, bNeedAlphaSort);
            }
        }
    }
}

//---------------------------------------------------------------------------
void NifViewer::CloseScene()
{
    unsigned int i;

    DestroyMenu();

    DestroyTextureBrowser();

    delete[] m_pspNifObjects;
    m_pspNifObjects = NULL;
    m_uiNifObjCnt = 0;
    
    if (m_spCenterNode != NULL)
    {
        for (i = 0; i < m_spCenterNode->GetArrayCount(); i++)
        {
            m_spCenterNode->DetachChildAt(i);
        }
    }

    m_kCameras.RemoveAll();
    m_kCameras.Realloc(); // destroy smart pointer references to cameras.

    for (i = 0; i < 3; i++)
    {
        m_kTurret.SetTrnObject(i, NULL);
        m_kTurret.SetRotObject(i, NULL);
    }

    m_uiActiveCamera = 0;
    m_kLights.RemoveAll();
}

//---------------------------------------------------------------------------
bool NifViewer::SceneIsOpen() const
{
    return (m_spCenterNode->GetChildCount() > 0);
}

//---------------------------------------------------------------------------
void NifViewer::CreateDefaultCamera()
{
    NiCamera *pkCamera = new NiCamera;
    assert(pkCamera != NULL);
    pkCamera->SetName("NifViewer");

    CalcCameraFrustum(pkCamera);
    CalcInitialCameraTransform(pkCamera);

    AddCamera(pkCamera);
}

//---------------------------------------------------------------------------
void NifViewer::CalcCameraFrustum(NiCamera *pkCamera) const
{
    float fSceneRadius = m_spScene->GetWorldBound().GetRadius();
    float fRight, fTop;

    fRight = fTop = 1.0f / NiSqrt(3.0f);

    if (GetAppWindow()->GetWidth() > GetAppWindow()->GetHeight())
    {
        fRight *= (float) GetAppWindow()->GetWidth() / 
            (float) GetAppWindow()->GetHeight();
    }
    else
    {
        fTop *= (float) GetAppWindow()->GetHeight() / 
            (float) GetAppWindow()->GetWidth();
    }

    NiCamera::Frustum kFr(-fRight, fRight, fTop, -fTop,
        0.05f  * fSceneRadius, 40.0f * fSceneRadius);

    pkCamera->SetViewFrustum(kFr);
}

//---------------------------------------------------------------------------
void NifViewer::CalcInitialCameraTransform(NiCamera *pkCamera) const
{
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = m_spScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    // Rotate and position the camera so that we are looking down the world
    // y-axis and z is up.

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x, 
        kSceneCenter.y - 2.0f * fSceneRadius, 
        kSceneCenter.z
   );

    NiMatrix3 kRot(NiPoint3(0.0f, 1.0f, 0.0f),
                   NiPoint3(0.0f, 0.0f, 1.0f),
                   NiPoint3(1.0f, 0.0f, 0.0f));
    
    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
}

//---------------------------------------------------------------------------
void NifViewer::SelectCamera(unsigned int uiCamera)
{
    m_pkCameraEntry->GetSubEntry(m_uiActiveCamera)->SetCheck(false);
    m_uiActiveCamera = uiCamera;
    m_pkCameraEntry->GetSubEntry(m_uiActiveCamera)->SetCheck(true);
    AttachGamePad();
}

//---------------------------------------------------------------------------
void NifViewer::AddCamera(NiCamera *pkCamera)
{
    for (unsigned int i = 0; i < m_kCameras.GetSize(); i++)
    {
        if (m_kCameras.GetAt(i).m_spCamera == pkCamera)
            return;
    }

    Camera kCamera;

    kCamera.m_spCamera = pkCamera;
    kCamera.m_kInitialRot = pkCamera->GetRotate();
    kCamera.m_kInitialPos = pkCamera->GetTranslate();
    m_kCameras.Add(kCamera);
}

//---------------------------------------------------------------------------
NiCamera *NifViewer::GetCamera(unsigned int i) const
{
    assert(i < m_kCameras.GetSize());
    return m_kCameras.GetAt(i).m_spCamera;
}

//---------------------------------------------------------------------------
void NifViewer::ViewReset()
{
    NiCamera *pkCamera;

    pkCamera = GetCamera(m_uiActiveCamera);
    pkCamera->SetRotate(m_kCameras.GetAt(m_uiActiveCamera).m_kInitialRot);
    pkCamera->SetTranslate(m_kCameras.GetAt(m_uiActiveCamera).m_kInitialPos);
    pkCamera->Update(0.0f);

    m_spScene->SetRotate(NiMatrix3::IDENTITY);
    m_spScene->Update(m_fAccumTime);

    AttachGamePad();
}

//---------------------------------------------------------------------------
void NifViewer::ToggleWireframe(NiMenu::Entry* pkEntry)
{
    bool bWire = !m_spWireframe->GetWireframe();
    m_spWireframe->SetWireframe(bWire);
    pkEntry->SetCheck(bWire);
}

#ifdef PS2
//---------------------------------------------------------------------------
void NifViewer::ToggleDither()
{
    bool bDither = !m_spDither->GetDithering();
    m_spDither->SetDithering(bDither);
    m_pkDither->SetCheck(bDither);
}

//---------------------------------------------------------------------------
void NifViewer::ToggleVSync(NiMenu::Entry* pkEntry)
{
    NiPS2Renderer* pkRenderer = NiSmartPointerCast(
        NiPS2Renderer, m_spRenderer);
    bool bVSync = !pkRenderer->GetVSync();
    pkRenderer->SetVSync(bVSync);
    pkEntry->SetCheck(bVSync);
}
//---------------------------------------------------------------------------
void NifViewer::ToggleSmartMip(NiMenu::Entry* pkEntry)
{
    m_bSmartMip ^= 1;
    pkEntry->SetCheck(m_bSmartMip);
    SetSmartMip(m_spScene, m_bSmartMip);
}
#endif

//---------------------------------------------------------------------------
void NifViewer::ResetAnimationTime(bool bUpdate)
{
    if (bUpdate)
        m_spScene->Update(0.0f);

    m_fAccumTime = 0.0f;
    m_fLastTime = (float) NiGetCurrentTimeInSec();
}

//---------------------------------------------------------------------------
void NifViewer::ToggleTumbleMode(NiMenu::Entry* pkEntry)
{
    m_bTumble = !m_bTumble;
    pkEntry->SetCheck(m_bTumble);

    if (SceneIsOpen())
    {
        AttachGamePad();
    }
}

//---------------------------------------------------------------------------
void NifViewer::AdjustRotationSpeed(bool bFaster)
{
    float fFactor;

    if (bFaster)
    {
        fFactor = 2.0f;
        m_iRotSpeed++;
    }
    else
    {
        fFactor = 0.5f;
        m_iRotSpeed--;
    }

    m_fRotSpeed *= fFactor;

    for (int i = 0; i < 3; i++)
    {
        float fRotSpeed = fFactor * m_kTurret.GetRotSpeed(i);
        m_kTurret.SetRotSpeed(i, fRotSpeed);
    }

    char acLabel[20];
    sprintf(acLabel, "Rotate (%d)", m_iRotSpeed);
    m_pkRotateSpeedEntry->SetLabel(acLabel);
}

//---------------------------------------------------------------------------
void NifViewer::AdjustTranslationSpeed(bool bFaster)
{
    float fFactor;

    if (bFaster)
    {
        fFactor = 2.0f;
        m_iTrnSpeed++;
    }
    else
    {
        fFactor = 0.5f;
        m_iTrnSpeed--;
    }

    m_fTrnSpeed *= fFactor;

    for (int i = 0; i < 3; i++)
    {
        float fTrnSpeed = fFactor * m_kTurret.GetTrnSpeed(i);
        m_kTurret.SetTrnSpeed(i, fTrnSpeed);
    }

    char acLabel[20];
    sprintf(acLabel, "Translate (%d)", m_iTrnSpeed);
    m_pkTranslateSpeedEntry->SetLabel(acLabel);
}

//---------------------------------------------------------------------------
void NifViewer::AdjustAnimationSpeed(float fAnimationSpeed)
{
    m_fAnimationSpeed = fAnimationSpeed;
    int iPercent = (int) (100.0f * m_fAnimationSpeed);
    char acLabel[20];
    sprintf(acLabel, "Speed (%d%%)", iPercent);
    m_pkAnimateSpeedEntry->SetLabel(acLabel);
}

//---------------------------------------------------------------------------
void NifViewer::SwitchCamera(int iIncrement)
{
    unsigned int uiCameraCount;
    int iCamera;
    
    uiCameraCount = m_kCameras.GetSize();
    iCamera = (m_uiActiveCamera + uiCameraCount + iIncrement) % uiCameraCount;
    SelectCamera(iCamera);
}

//---------------------------------------------------------------------------
void NifViewer::AttachGamePad()
{
    NiCamera *pkCamera;
    unsigned int i;

    pkCamera = GetCamera(m_uiActiveCamera);

    if (m_bTumble)
    {
        for (i = 0; i < 3; i++)
        {
            m_kTurret.SetTrnObject(i, NULL);
            m_kTurret.SetRotObject(i, m_spScene);
            m_kTurret.SetRotUseUpdateAxes(i, true, false);
            m_kTurret.SetRotSpeed(i, 0.02f * -m_fRotSpeed);
            m_kTurret.SetRotModifiers(i, NiInputGamePad::NIGP_MASK_R1);
        }

        m_kTurret.SetRotButtonsStickDirGP(0, 
            NiInputGamePad::NIGP_STICK_RIGHT, 
            NiInputGamePad::NIGP_STICK_AXIS_H);
        m_kTurret.SetRotButtonsStickDirGP(1, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_H);
        m_kTurret.SetRotButtonsStickDirGP(2, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_V);

        m_kTurret.SetAxes(pkCamera->GetWorldRotate());
    }
    else
    {
        float fTrnSpeed = 0.025f * m_fTrnSpeed * 
            m_spScene->GetWorldBound().GetRadius();
        
        for (i = 0; i < 3; i++)
        {
            m_kTurret.SetTrnObject(i, pkCamera);
            m_kTurret.SetTrnModifiers(i, 0);
            m_kTurret.SetRotObject(i, pkCamera);
            m_kTurret.SetRotModifiers(i, NiInputGamePad::NIGP_MASK_R1);
            m_kTurret.SetRotUseUpdateAxes(i, true, true);
        }

        m_kTurret.SetTrnSpeed(0, -fTrnSpeed);
        m_kTurret.SetTrnSpeed(1, -fTrnSpeed);
        m_kTurret.SetTrnSpeed(2, fTrnSpeed);

        m_kTurret.SetTrnButtonsStickDirGP(0, 
            NiInputGamePad::NIGP_STICK_RIGHT, 
            NiInputGamePad::NIGP_STICK_AXIS_V);
        m_kTurret.SetTrnButtonsStickDirGP(1, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_V);
        m_kTurret.SetTrnButtonsStickDirGP(2, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_H);

        m_kTurret.SetRotSpeed(0, 0.02f * -m_fRotSpeed);
        m_kTurret.SetRotSpeed(1, 0.02f * m_fRotSpeed);
        m_kTurret.SetRotSpeed(2, 0.02f * m_fRotSpeed);

        m_kTurret.SetRotButtonsStickDirGP(0, 
            NiInputGamePad::NIGP_STICK_RIGHT, 
            NiInputGamePad::NIGP_STICK_AXIS_H);
        m_kTurret.SetRotButtonsStickDirGP(1, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_H);
        m_kTurret.SetRotButtonsStickDirGP(2, 
            NiInputGamePad::NIGP_STICK_LEFT, 
            NiInputGamePad::NIGP_STICK_AXIS_V);

        m_kTurret.SetAxes(pkCamera->GetRotate());
    }    
}

//---------------------------------------------------------------------------
void NifViewer::ActivateTextureBrowser()
{
    m_pkTextureBrowser->SetActive(true);
    m_pkMenu->SetActive(false);
}

//---------------------------------------------------------------------------
void NifViewer::DeactivateTextureBrowser()
{
    m_pkTextureBrowser->SetActive(false);
}

//---------------------------------------------------------------------------
void NifViewer::CreateMenu()
{
    assert(m_pkMenu == NULL);

    const unsigned int uiMaxPages = 6;
#if defined(_XBOX)
    const unsigned int uiPosX = 32;
#else   //#if defined(_XBOX)
    const unsigned int uiPosX = 8;
#endif  //#if defined(_XBOX)
#ifdef PS2
    const unsigned int uiPosY = 8;
#else
    const unsigned int uiPosY = 32;
#endif
        
    m_pkMenu = new NiMenu(m_spFontTexture, uiMaxPages, m_uiFontWidth,
        m_uiFontHeight, m_uiFontColumns, uiPosX, uiPosY, MenuExecuteCallback,
        this);
        
    CreateMenuFile();
    CreateMenuView();
    CreateMenuAnimation();
    CreateMenuGamepad();

#ifdef PS2
    CreateMenuBuffers();
#endif
}
//---------------------------------------------------------------------------
void NifViewer::CreateMenuFile()
{
    const unsigned uiEntries = 3;
    
    NiMenu::Page* pkPage = m_pkMenu->AddPage(" File ", uiEntries);

#if defined(PS2) && defined(LK_EDIT)
    // When running from MAX or Maya, this entry will write the
    // current L&K values back into the MAX/Maya scene. When running
    // standalone, this entry will modify the NIF file.
    NiMenu::Entry* pkEntry = pkPage->AddEntry("LK-Save", LKSAVE);

    if (!m_bMaxImmerseMode && !m_bSaveNifEnable ||
        !m_pkTextureBrowser->HasEntries())
    {
        pkEntry->SetEnable(false);
    }
#endif

    pkPage->AddEntry("Screen Shot", SCREEN_SHOT);
    pkPage->AddEntry("Exit", EXIT);
}

#ifdef PS2
//---------------------------------------------------------------------------
void NifViewer::CreateMenuBuffers()
{
    const unsigned int uiEntries = 5;

    NiMenu::Page* pkPage = m_pkMenu->AddPage(" Buffers ", uiEntries);

    m_pkZ24 = pkPage->AddEntry("24-bit Z", Z24);
    m_pkZ16 = pkPage->AddEntry("16-bit Z", Z16);
    (m_uiZBPSM == SCE_GS_PSMZ24 ? m_pkZ24 : m_pkZ16)->SetCheck(true);

    m_pkColor32 = pkPage->AddEntry("32-bit Color", COLOR32);
    m_pkColor16 = pkPage->AddEntry("16-bit Color", COLOR16);
    m_pkColor32->SetCheck(true);
    m_pkColor32->SetDivider(true);

    m_pkDither = pkPage->AddEntry("Dither", DITHER);
    m_pkDither->SetDivider(true);
    m_pkDither->SetEnable(false);
    m_pkDither->SetCheck(m_spDither->GetDithering());
}
#endif

//---------------------------------------------------------------------------
void NifViewer::CreateMenuView()
{
    const unsigned int uiEntries = 9;

    NiMenu::Page* pkPage = m_pkMenu->AddPage(" View ", uiEntries);

    m_pkCameraEntry = pkPage->AddEntry("Camera", ~0);
    unsigned int uiCameras = m_kCameras.GetSize();

    m_pkCameraEntry->AllocateSubEntries(uiCameras);
    for (unsigned int i = 0; i < uiCameras; i++)
    {
        enum
        {
            MAX_LEN = 20
        };
        char acLabel[MAX_LEN];
        sprintf(acLabel, "%d: ", i);
        char *p = &acLabel[strlen(acLabel)];

        NiCamera* pkCamera = m_kCameras.GetAt(i).m_spCamera;
        const char *pcName = pkCamera->GetName();
        if (pcName == NULL)
        {
            NiNode* pkParent = pkCamera->GetParent();

            if (pkParent != NULL)
            {
                pcName = pkParent->GetName();
            }

            if (pcName == NULL)
            {
                pcName = "<noname>";
            }
        }

        while (*pcName != 0 && p < &acLabel[MAX_LEN] - 1)
        {
            *p++ = *pcName++;
        }

        *p = 0;
        NiMenu::Entry* pkEntry = m_pkCameraEntry->AddSubEntry(acLabel,
            SELECT_CAMERA + i);

        if (i == m_uiActiveCamera)
        {
            pkEntry->SetCheck(true);
        }
    }

    NiMenu::Entry* pkTextureEntry = pkPage->AddEntry("Textures...", LKEDIT);

    if (!m_pkTextureBrowser->HasEntries())
    {
        pkTextureEntry->SetEnable(false);
    }

    pkPage->AddEntry("Wireframe", WIRE);
    pkPage->AddEntry("Reset", VIEW_RESET);
#if defined(NIPROFILE)
    const char* pcLabel = "Stats";
#else
    const char* pcLabel = "FPS";
#endif
    pkPage->AddEntry(pcLabel, STATS);

#ifdef PS2
    pkPage->AddEntry("VRAM", VRAM);
    NiMenu::Entry* pkVSyncEntry = pkPage->AddEntry("VSync", VSYNC);
    NiPS2Renderer* pkRenderer = NiSmartPointerCast(
        NiPS2Renderer, m_spRenderer);
    pkVSyncEntry->SetCheck(pkRenderer->GetVSync());

    NiMenu::Entry* pkSmartMip = pkPage->AddEntry("Smart Mip", SMART_MIP);
    pkSmartMip->SetCheck(m_bSmartMip);
    SetSmartMip(m_spScene, m_bSmartMip);
#endif

    NiMenu::Entry* pkSorterEntry = pkPage->AddEntry("Sorter", ~0);
    pkSorterEntry->AllocateSubEntries(3);
    m_pkSorterNoneEntry = pkSorterEntry->AddSubEntry("None", SORTER_NONE);
    m_pkSorterAlphaEntry = pkSorterEntry->AddSubEntry("Alpha", SORTER_ALPHA);
    m_pkSorterTextureEntry = pkSorterEntry->AddSubEntry("Texture",
        SORTER_TEXTURE);

    assert(m_spRenderer->GetSorter() == NULL ||
        m_spRenderer->GetSorter() == m_spAlphaAccumulator);

    ((m_spRenderer->GetSorter() == NULL) ?
        m_pkSorterNoneEntry : m_pkSorterAlphaEntry)->
        SetCheck(true);
}

//---------------------------------------------------------------------------
void NifViewer::CreateMenuAnimation()
{
    const unsigned int uiEntries = 4;

    NiMenu::Page* pkPage = m_pkMenu->AddPage(" Animation ", uiEntries);

    NiMenu::Entry* pkFreezeEntry = pkPage->AddEntry("Freeze", FREEZE);
    pkFreezeEntry->SetCheck(m_bFreeze);

    pkPage->AddEntry("Reset Time", ANIMATION_TIME_RESET);

    NiMenu::Entry* pkLoopEntry = pkPage->AddEntry("Loop", LOOP);
    pkLoopEntry->SetCheck(m_bLoop);

    m_pkAnimateSpeedEntry = pkPage->AddEntry("Speed (100%) ", ~0);
    m_pkAnimateSpeedEntry->AllocateSubEntries(3);
    m_pkAnimateSpeedEntry->AddSubEntry("Slower", ANIMATE_SLOWER);
    m_pkAnimateSpeedEntry->AddSubEntry("Faster", ANIMATE_FASTER);
    m_pkAnimateSpeedEntry->AddSubEntry("Reset", ANIMATE_SPEED_RESET);
}

//---------------------------------------------------------------------------
void NifViewer::CreateMenuGamepad()
{
    const unsigned int uiEntries = 3;

    NiMenu::Page* pkPage = m_pkMenu->AddPage(" Gamepad ", uiEntries);

    NiMenu::Entry* pkTumbleEntry = pkPage->AddEntry("Tumble", TUMBLE);
    pkTumbleEntry->SetCheck(m_bTumble);

    m_pkRotateSpeedEntry = pkPage->AddEntry("Rotate (0)  ", ~0);
    m_pkRotateSpeedEntry->AllocateSubEntries(2);
    m_pkRotateSpeedEntry->AddSubEntry("Slower", ROTATE_SLOWER);
    m_pkRotateSpeedEntry->AddSubEntry("Faster", ROTATE_FASTER);

    m_pkTranslateSpeedEntry = pkPage->AddEntry("Translate (0)  ", ~0);
    m_pkTranslateSpeedEntry->AllocateSubEntries(2);
    m_pkTranslateSpeedEntry->AddSubEntry("Slower", TRANSLATE_SLOWER);
    m_pkTranslateSpeedEntry->AddSubEntry("Faster", TRANSLATE_FASTER);
}

//---------------------------------------------------------------------------
void NifViewer::MenuExecuteCallback(NiMenu::Entry* pkEntry,
    void* pvCallbackData)
{
    NifViewer* pkViewer = (NifViewer*) pvCallbackData;
    pkViewer->OnMenuCommand(pkEntry);
}

//---------------------------------------------------------------------------
void NifViewer::OnMenuCommand(NiMenu::Entry* pkEntry)
{
    unsigned int uiCommand = pkEntry->GetCommand();

    switch (uiCommand)
    {
#ifdef PS2
        case LKSAVE:
            if (m_bMaxImmerseMode)
            {
#ifdef LK_EDIT
                m_pkTextureBrowser->WriteBack();
#endif
            }
            else
            {
                SaveScene();
            }
            break;

        case VSYNC:
            ToggleVSync(pkEntry);
            break;

        case VRAM:
            ToggleVRAMBrowseMode();
            pkEntry->SetCheck(m_bBrowsingVRAM);
            break;

        case SMART_MIP:
            ToggleSmartMip(pkEntry);
            break;

        case Z24:
            SetZBPSM(SCE_GS_PSMZ24);
            ConfigureVRAM();
            break;
        case Z16:
            SetZBPSM(SCE_GS_PSMZ16S);
            ConfigureVRAM();
            break;

        case COLOR32:
            SetFBPSM(SCE_GS_PSMCT32);
            ConfigureVRAM();
            break;
        case COLOR16:
            SetFBPSM(SCE_GS_PSMCT16S);
            ConfigureVRAM();
            break;

        case DITHER:
            ToggleDither();
            break;
#endif
        case SCREEN_SHOT:
            RequestScreenCapture();
            break;

        case LKEDIT:
            ActivateTextureBrowser();
            break;

        case EXIT:
            QuitApplication();
            break;
        
        case WIRE:
            ToggleWireframe(pkEntry);
            break;

        case VIEW_RESET:
            ViewReset();
            break;

        case STATS:
            m_bStatsEnabled ^= 1;
            pkEntry->SetCheck(m_bStatsEnabled);
            break;

        case SORTER_NONE:
            m_spRenderer->SetSorter(NULL);
            m_pkSorterNoneEntry->SetCheck(true);
            m_pkSorterAlphaEntry->SetCheck(false);
            m_pkSorterTextureEntry->SetCheck(false);
            break;

        case SORTER_ALPHA:
            m_spRenderer->SetSorter(m_spAlphaAccumulator);
            m_pkSorterNoneEntry->SetCheck(false);
            m_pkSorterAlphaEntry->SetCheck(true);
            m_pkSorterTextureEntry->SetCheck(false);
            break;
        
        case SORTER_TEXTURE:
            m_spRenderer->SetSorter(m_spTextureAccumulator);
            m_pkSorterNoneEntry->SetCheck(false);
            m_pkSorterAlphaEntry->SetCheck(false);
            m_pkSorterTextureEntry->SetCheck(true);
            break;

        case FREEZE:
            m_bFreeze = !m_bFreeze;
            pkEntry->SetCheck(m_bFreeze);
            break;

        case ANIMATION_TIME_RESET:
            ResetAnimationTime(m_bFreeze);
            break;

        case ANIMATE_FASTER:
            AdjustAnimationSpeed(m_fAnimationSpeed * 1.2f);
            break;

        case ANIMATE_SLOWER:
            AdjustAnimationSpeed(m_fAnimationSpeed * (1.0f / 1.2f));
            break;

        case ANIMATE_SPEED_RESET:
            AdjustAnimationSpeed(1.0f);
            break;

        case LOOP:
            m_bLoop = !m_bLoop;
            pkEntry->SetCheck(m_bLoop);
            break;

        case TUMBLE:
            ToggleTumbleMode(pkEntry);
            break;

        case ROTATE_FASTER:
            AdjustRotationSpeed(true);
            break;

        case ROTATE_SLOWER:
            AdjustRotationSpeed(false);
            break;
        
        case TRANSLATE_FASTER:
            AdjustTranslationSpeed(true);
            break;
        
        case TRANSLATE_SLOWER:
            AdjustTranslationSpeed(false);
            break;
        
        default:
            assert(uiCommand >= SELECT_CAMERA &&
                uiCommand < SELECT_CAMERA + m_kCameras.GetSize());
            unsigned int uiCamera = uiCommand - SELECT_CAMERA;
            SelectCamera(uiCamera);
            break;
    }
}

//---------------------------------------------------------------------------
void NifViewer::DestroyMenu()
{
    delete m_pkMenu;
    m_pkMenu = NULL;
}

//---------------------------------------------------------------------------
void NifViewer::CreateTextureBrowser()
{
    assert(m_pkTextureBrowser == NULL);

#ifdef PS2
    unsigned int uiPosY = 8;
#else
    unsigned int uiPosY = 32;
#endif
    
    m_pkTextureBrowser = new NiTextureBrowser(m_spFontTexture,
        m_uiFontWidth, m_uiFontHeight, m_uiFontColumns, 340, uiPosY,
        m_spScene);
        
    assert(m_pkTextureBrowser != NULL);
}

//---------------------------------------------------------------------------
void NifViewer::DestroyTextureBrowser()
{
    delete m_pkTextureBrowser;
    m_pkTextureBrowser = NULL;
}

#ifdef PS2
//---------------------------------------------------------------------------
void NifViewer::SetFBPSM(unsigned int uiFBPSM)
{
    m_uiFBPSM = uiFBPSM;
    bool b32 = (uiFBPSM == SCE_GS_PSMCT32);
    m_pkColor32->SetCheck(b32);
    m_pkColor16->SetCheck(!b32);
    m_pkDither->SetEnable(!b32);
}

//---------------------------------------------------------------------------
void NifViewer::SetZBPSM(unsigned int uiZBPSM)
{
    m_uiZBPSM = uiZBPSM;
    bool bZ24 = (uiZBPSM == SCE_GS_PSMZ24);
    m_pkZ24->SetCheck(bZ24);
    m_pkZ16->SetCheck(!bZ24);
}

//---------------------------------------------------------------------------
void NifViewer::ConfigureVRAM()
{
    NiPS2Renderer* pkRenderer = NiSmartPointerCast(NiPS2Renderer,
        m_spRenderer);

    const unsigned int uiWidth = 640;
    unsigned int uiHeight = m_bField ? 448 : 224;

    pkRenderer->ConfigureVRAM(uiWidth, uiHeight, m_uiFBPSM, m_uiZBPSM, true,
        !m_bField, m_bBlend, m_iClut8Pages, m_iClut4Pages, NULL);
}

//---------------------------------------------------------------------------
void NifViewer::SaveScene()
{
    NiStream kOS;

    for (unsigned int ui = 0; ui < m_uiNifObjCnt; ui++)
        kOS.InsertObject(m_pspNifObjects[ui]);

    NiOutputDebugString(m_acFileName);

    if (kOS.Save(m_acFileName))
        NiOutputDebugString(": Save succeeded.\n");
    else
        NiOutputDebugString(": Save failed.\n");
}
//---------------------------------------------------------------------------
void NifViewer::SetSmartMip(NiAVObject* pkObject, bool bSmartMip)
{
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*)
        pkObject->GetProperty(NiProperty::TEXTURING);

    if (pkTexProp != NULL)
    {
        const NiTArray<NiTexturingProperty::Map*>& kMaps =
            pkTexProp->GetMaps();
        
        for (unsigned int i = 0; i < kMaps.GetSize(); i++)
        {
            NiTexturingProperty::Map* pkMap = kMaps.GetAt(i);
            
            if (pkMap != NULL)
            {
                pkMap->SetSmartMip(bSmartMip);
            }
        }
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                SetSmartMip(pkChild, bSmartMip);
            }
        }
    }
}
#endif

//---------------------------------------------------------------------------
void NifViewer::CreateCameraList(NiAVObject* pkObject)
{
    if (NiIsKindOf(NiCamera, pkObject))
    {
        NiCamera* pkCamera = (NiCamera*) pkObject;
        AddCamera(pkCamera);
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                CreateCameraList(pkChild);
            }
        }
    }    
}
//---------------------------------------------------------------------------
void NifViewer::RequestScreenCapture()
{
    m_pkMenu->SetActive(false);

#if defined(PS2)
    // PS2 has an extra frame of latency, so we need to render two frames 
    // after closing the menu to get a screen shot that does not have the menu
    // displayed.
    m_uiFramesTilCapture = 2;
#else
    m_uiFramesTilCapture = 1;
#endif
}
//---------------------------------------------------------------------------
void NifViewer::ScreenCapture()
{
    static unsigned int suiFrame = 0;

    char acName[20];
    sprintf(acName, "screen%03d.tga", suiFrame++);

    NiOutputDebugString("Begin dump ");
    NiOutputDebugString(acName);
    NiOutputDebugString(".\n");

    NiFile kFile(ConvertMediaFilename(acName), NiFile::WRITE_ONLY);

    if (!kFile)
    {
        NiMessageBox::DisplayMessage("File open failed", acName);
        return;
    }

    NiPixelData* pkPixelData = m_spRenderer->TakeScreenShot(NULL);
    assert(pkPixelData != NULL);

    if (!NiTGAWriter::Dump(pkPixelData, kFile))
    {
        NiMessageBox::DisplayMessage("File dump failed", acName);
    }

    NiOutputDebugString("Dump finished.\n");

    delete pkPixelData;
}
//---------------------------------------------------------------------------

