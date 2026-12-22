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

#include "stdafx.h"  
#include "NiSceneViewer.h"
#include "NiSceneCommand.h"
#include "NiOrbitCamera.h"

#include <NiShaderToolkit.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
NiSceneViewer::NiSceneViewer(NiRenderer* pkRenderer)
{
    assert(pkRenderer != NULL);
    m_spRenderer = pkRenderer;
    m_pkCameras = new NiTArray<Camera*>(10, 5);
    m_iCameraIndex = -1;
    m_pkCommandQueue = NULL;
    m_fAnimationSpeed = 1.0f;
    m_bAnimationMode = true;
    m_kBackgroundColor = NiColor::BLACK;
    for (int i = 0; i < NUM_LOCK_TARGETS; i++)
        m_abLocks[i] = false;
    m_uiNumCameraClicks = 0;
    m_fLastSampleTime = NiGetCurrentTimeInSec();
    m_fAnimLastTime = m_fLastSampleTime;
    m_fAnimAccumTime = 0.0f;
    m_bGeometryStats = false;
    m_bTextureStats = false;
    m_bFrameRateStats = false;
    m_bCameraConsoleInfo = false;
    m_bForceConsoleRedraw = false;
    m_fCurrentTime = 0.0f;

    m_pkMasterScene = new NiNode();
    m_fWorldRadius = 0.0f;
    m_uiInsertionIndex = 0;
    m_spScreenConsole = new NiScreenConsole();
    m_uiCameraConsoleInfoIndex = m_spScreenConsole->GrabFreeLineNumber();
    m_uiCameraClickCeiling = 60;
    m_bAnimationLooping = false;
    m_fAnimLoopStartTime = 0;
    m_fAnimLoopEndTime = 0;
    m_bAnimateExternally = false;

    m_fMinStartTime = NI_INFINITY;
}
//---------------------------------------------------------------------------
NiSceneViewer::~NiSceneViewer()
{
    NiRenderer* pkRenderer = GetRenderer();
    Lock(RENDERER_LOCK);
    Lock(SCENE_LOCK);
    if (m_spRenderer)
    {
        NiOverdrawIndicatorCommand::CleanUp();
        m_spRenderer->PurgeAllRendererData(m_pkMasterScene);
        m_spScreenConsole = NULL;
    }

    m_pkMasterScene->RemoveAllChildren();
    m_spScreenConsole = NULL;

    EmptyCameraList();
    m_spCamera = NULL;

    Unlock(RENDERER_LOCK);
    Unlock(SCENE_LOCK);
    delete m_pkCameras;
    while (m_pkCommandQueue != NULL && !m_pkCommandQueue->IsEmpty())
        delete m_pkCommandQueue->Remove();
    m_pkMasterScene = NULL;
    delete m_pkCommandQueue;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::SetScene(NiNodePtr spScene)
{
    if (spScene == NULL)
        return false;

    if (GetWorldRadius() == 0.0f)
        SetWorldRadius(spScene->GetWorldBound().GetRadius());

    m_pkScene = spScene;
    m_pkMasterScene->SetAt(m_uiInsertionIndex, NULL);
    m_fMinStartTime = NiParticleSystem::GetMinBeginKeyTime(m_pkScene);
    RunUpScene();

    return m_pkSceneDB->CheckInSceneGraph(m_pkScene);
}
//---------------------------------------------------------------------------
bool NiSceneViewer::SetScene(char* pcFilename)
{
    assert(pcFilename != NULL);
    if (isUnlocked(SCENE_LOCK))
    {
        NiStream kStream;
        kStream.Load(pcFilename);
        return SetScene((NiNode*)(kStream.GetObjectAt(0)));
    }
    else 
    {
        return false;
    }
}
//---------------------------------------------------------------------------
NiNode* NiSceneViewer::GetScene()
{
    if (m_pkScene != NULL)
    {
        return m_pkScene;
    }
    else if (m_pkSceneDB->CheckOutSceneGraph(m_pkScene, false))
    {
        m_pkMasterScene->SetAt(m_uiInsertionIndex, m_pkScene);
        
        return m_pkScene;
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------
NiRenderer* NiSceneViewer::GetRenderer()
{
    return m_spRenderer;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::SelectCamera(unsigned int uiWhichCamera)
{
    unsigned int uiPreviousCamera = GetCurrentCameraID();
    assert(uiWhichCamera >= 0 && uiWhichCamera < m_pkCameras->GetSize());
    m_iCameraIndex = uiWhichCamera;

    Camera* pkCamera = m_pkCameras->GetAt(uiWhichCamera);
    if (pkCamera)
    {
        delete pkCamera->m_pkCameraOrientation;
        pkCamera->m_pkCameraOrientation = 
            new NiViewerCamera(pkCamera->m_spCamera);
    }

    m_spCamera = GetCamera(m_iCameraIndex, true);
    if (m_spCamera != NULL && m_spCamera->GetParent() != NULL)
    {
        m_spScreenConsole->SetCamera(m_spCamera);
    }
    else
    {
        if (!SelectCamera(uiPreviousCamera))
            m_spCamera = NULL;
        return false;
    }
    m_bForceConsoleRedraw = true;
    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::AddCamera(NiCamera* pkCamera)
{
    if (isUnlocked(CAMERA_LOCK))
    {
        if (pkCamera->GetName() == NULL)
        {
            NiNode* pkNode = pkCamera->GetParent();
            // Name the pkCamera after its parents if it is unnamed
            while (pkNode != NULL && pkCamera->GetName() == NULL)
            {
                 if (pkNode->GetName() != NULL)
                     pkCamera->SetName(pkNode->GetName());
                 else
                     pkNode = pkNode->GetParent();
            }

            // Still no name? Give it a default name
            if (pkCamera->GetName() == NULL)
                pkCamera->SetName("Unknown pkCamera");
        }

        SetupCameraExtraData(true, pkCamera);

        Camera* pkCameraHolder = new Camera;
        pkCamera->SetRenderer(m_spRenderer);
        pkCamera->SetScene(m_pkMasterScene);
        pkCameraHolder->m_spCamera = pkCamera;
        pkCameraHolder->m_kInitialRot = pkCamera->GetRotate();
        pkCameraHolder->m_kInitialPos = pkCamera->GetTranslate();
        pkCameraHolder->m_pkCameraOrientation = new NiViewerCamera(pkCamera);
        m_pkCameras->Add(pkCameraHolder);
        m_iCameraIndex = 0;
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
NiCamera* NiSceneViewer::GetCamera(unsigned int uiWhichCamera, bool bReadonly)
{
    assert(uiWhichCamera >= 0 && uiWhichCamera < m_pkCameras->GetSize());
    unsigned int uiCameraSize = m_pkCameras->GetSize();
    Camera* pkCameraHolder = m_pkCameras->GetAt(uiWhichCamera);
    if (pkCameraHolder->m_spCamera->GetParent() != NULL)
        return pkCameraHolder->m_spCamera;
    else
        return NULL;
}
//---------------------------------------------------------------------------
void NiSceneViewer::PrintOutSceneGraph(NiNode* pkScene)
{
    NiNode* pkTraverserNode = pkScene;
    if (pkTraverserNode != NULL)
    {
        const char* pcName = pkTraverserNode->GetName();
        if (pcName != NULL)
            NiOutputDebugString(pcName);
        else
            NiOutputDebugString("This node has no name.");
        NiOutputDebugString("\n");
        
        for (unsigned int ui = 0; ui < pkTraverserNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkTraverserNode->GetAt(ui);
            if (pkChild != NULL)
            {
                assert(NiIsKindOf(NiAVObject, pkChild));
                if (NiIsKindOf(NiNode, pkChild))
                    PrintOutSceneGraph((NiNode*)pkChild);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiSceneViewer::Begin()
{
    m_pkScene = GetScene();

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)GetRenderer();
    NiD3DShaderFactory* pkD3DFactory = 
        NiD3DShaderFactory::GetD3DShaderFactory();

	NiShaderToolkit::UnloadShaders();       
    if (!pkD3DFactory->IsActiveFactory())
    {
        pkD3DFactory->SetAsActiveFactory();
    }
	NiShaderToolkit::ReloadShaders();

    NiShaderHelpers::RegisterShaders(m_pkScene, pkD3DRenderer);

    PrintOutSceneGraph(m_pkMasterScene);
    SetScene(m_pkScene);
}
//---------------------------------------------------------------------------
void NiSceneViewer::MainLoop()
{
    // Do the initial timing calculations for the main loop
    bool bSecondPassed = false;
    float fOldTime =  m_fCurrentTime;
    float fTempTime = NiGetCurrentTimeInSec();
    float fDeltaRealTime = fTempTime - m_fCurrentTime;
    m_fCurrentTime = fTempTime;
    float fDeltaAccumRealTime = m_fCurrentTime  - m_fLastSampleTime;
    m_fFrameRate = ((float)(m_uiNumCameraClicks));
        
    // Update variables that will be used in gathering statistics
    // We revise statistics on a per-second basis
    if (fDeltaAccumRealTime >= 1)
    {
        m_uiNumCameraClicks = 0;
        m_fLastSampleTime = m_fCurrentTime;
        bSecondPassed = true;
    }
    
    // Frame Rate Limiter. We use the ceiling value as the max number of 
    // pkCamera clicks that should occur per second. If the time elapsed since 
    // the last pkCamera click is too small, we wait until the next loop to 
    // render
    if (!bSecondPassed && fDeltaRealTime < 
        (1.0f / ((float)m_uiCameraClickCeiling)))
    {
        //NiNiOutputDebugString("breaking early\n");
        m_fCurrentTime = fOldTime;
        return;
    }

    // Since this framework is meant to be used in threaded sessions, we need 
    // to lock the rendering loop

    Lock(SCENE_LOCK);
    Lock(RENDERER_LOCK);
    Lock(CAMERA_LOCK);
    //NiOutputDebugString("BEGIN Rendering in MainLoopTick\n");
    // If there is no scene to render, we opt out
    if (m_pkScene == NULL || m_spCamera == NULL)
    {
        Unlock(SCENE_LOCK);
        Unlock(RENDERER_LOCK);
        Unlock(CAMERA_LOCK);
        return;
    }

    float fDeltaTime = 0.0;
    // Animation timing is divorced from the actual real time. It is possible
    // to speed up or slow down animation time, and those calculations are 
    // done here
    if (m_bAnimationMode)
    {
        fDeltaTime = m_fAnimationSpeed * (m_fCurrentTime - m_fAnimLastTime);

        m_fAnimAccumTime += fDeltaTime;

        if (GetAnimationLooping() && m_fAnimAccumTime > m_fAnimLoopEndTime)
        {
            ResetAnimations();
        }
    }

    if (m_bAnimateExternally)
    {
        // The scenegraph is updated to reflect the current time
        m_pkMasterScene->UpdateSelected(m_fAnimCurrentTime);

    }
    else if (fDeltaTime != 0.0f)
    {
        // The scenegraph is updated to reflect the current time
        m_pkMasterScene->UpdateSelected(m_fAnimAccumTime);
    }

    // All scene commands that have been gathered from the user interface 
    // are now performed
    HandleSceneCommands();

    // If a second has passed, we update the statistics information
    if (bSecondPassed || m_bForceConsoleRedraw)
    {
        UpdateStats();
    }

    if (IsScreenConsoleEnabled())
    {
        if (bSecondPassed || m_bForceConsoleRedraw)
        {
            m_spScreenConsole->RecreateText();
            m_bForceConsoleRedraw = false;
        }
    }

    m_spCamera->Update(m_fAnimAccumTime);
    // Do the actual rendering
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_STENCIL | NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();
    m_uiNumCameraClicks++;

    // Set the animation last time count for the next loop iteration
    m_fAnimLastTime = m_fCurrentTime;

    // Return the scenegraph resources for external use
    //NiOutputDebugString("END Rendering in MainLoopTick\n");
    Unlock(SCENE_LOCK);
    Unlock(RENDERER_LOCK);
    Unlock(CAMERA_LOCK);
}
//---------------------------------------------------------------------------
void NiSceneViewer::End()
{
    m_pkScene = GetScene();

    NiShaderHelpers::UnRegisterShaders(m_pkScene, 
        (NiD3DRenderer*)GetRenderer());
    SetScene(m_pkScene);
}
//---------------------------------------------------------------------------
void NiSceneViewer::UpdateStats()
{
    if (IsCameraConsoleInfoEnabled() && IsScreenConsoleEnabled())
    {
        char acStr[256];
        char acCamStr[256];

        NiViewerCamera* pkOrientation = GetCurrentCameraOrientation();
        if (NiIsKindOf(NiOrbitCamera, GetCurrentCameraOrientation()))
            strcpy(acCamStr, "Orbit Mode");
        else
            strcpy(acCamStr, "Normal Mode");

        sprintf(acStr, "%s (%s)", m_spCamera->GetName(), acCamStr);
        m_spScreenConsole->SetLine(acStr, m_uiCameraConsoleInfoIndex);

        /*NiPoint3 kRow;
        m_spCamera->GetRotate().GetRow(0, kRow);
        sprintf(acStr, "[%f %f %f]", kRow.x, kRow.y, kRow.z);
        m_spScreenConsole->SetLine(acStr, m_uiCameraConsoleInfoIndex+1);
        m_spCamera->GetRotate().GetRow(1, kRow);
        sprintf(acStr, "[%f %f %f]", kRow.x, kRow.y, kRow.z);
        m_spScreenConsole->SetLine(acStr, m_uiCameraConsoleInfoIndex+2);
        m_spCamera->GetRotate().GetRow(2, kRow);
        sprintf(acStr, "[%f %f %f]", kRow.x, kRow.y, kRow.z);
        m_spScreenConsole->SetLine(acStr, m_uiCameraConsoleInfoIndex+3);
        sprintf(acStr, "Pitch = %f  Roll = %f  Yaw = %f", pkOrientation->GetPitch(),
            pkOrientation->GetRoll(),pkOrientation->GetYaw());
        m_spScreenConsole->SetLine(acStr, m_uiCameraConsoleInfoIndex+4);*/

    }
    else
    {
        m_spScreenConsole->SetLine("\0", m_uiCameraConsoleInfoIndex);
    }

    if (IsGeometryStatsEnabled()) // Geometry stats for performance diagnosis
    {
        //unsigned int uiObjectsDrawn, uiTrianglesDrawn, uiVerticesDrawn;
        char acStr[256];
        acStr[0] = '\0';

        /*NiTriBasedGeom::GetStatistics(uiObjectsDrawn, uiTrianglesDrawn,
                uiVerticesDrawn);
        NiTriBasedGeom::ClearStatistics();
        sprintf(acStr, "Geoms=%u Tris=%u Verts=%u Tris/Geom=%f\n",
                uiObjectsDrawn, uiTrianglesDrawn, uiVerticesDrawn,
                (float)uiTrianglesDrawn/(float)uiObjectsDrawn);*/
        if (IsScreenConsoleEnabled())
            m_spScreenConsole->SetLine(acStr, m_uiGeometryStatsIndex);
        else
            NiOutputDebugString(acStr);
    }

    if (IsTextureStatsEnabled()) // Texture stats for performance diagnosis
    {
    
    }

    if (IsFrameRateStatsEnabled())
    {
        char acStr[256];
        sprintf(acStr, "Frame Rate: %f\n", m_fFrameRate);
        if (IsScreenConsoleEnabled())
            m_spScreenConsole->SetLine(acStr, m_uiFrameRateStatsIndex);
        else
            NiOutputDebugString(acStr);
        
    }
}
//---------------------------------------------------------------------------
void NiSceneViewer::SubmitCommands(NiTQueue<NiSceneCommand*>* pkCommands)
{
    while (!isUnlocked(COMMAND_LOCK))
    {
        // WAIT
    }

    if (m_pkCommandQueue == NULL && pkCommands != NULL)
    {
        m_pkCommandQueue = pkCommands;  
    }
    else if (m_pkCommandQueue != NULL && pkCommands != NULL)
    {
        while (!pkCommands->IsEmpty())
            m_pkCommandQueue->Add(pkCommands->Remove());
        delete pkCommands;
    }
}
//---------------------------------------------------------------------------
bool NiSceneViewer::Lock(LockTarget eTarget)
{
    /*NiOutputDebugString("LOCKING:");
    switch(kTarget)
    {
    case SCENE_LOCK:
        {
            NiOutputDebugString("SCENE...\n");
        }
        break;
    case CAMERA_LOCK:
        {
            NiOutputDebugString("pkCamera...\n");
        }
        break;
    case RENDERER_LOCK:
        {
            NiOutputDebugString("RENDERER...\n");
        }
        break;
    case COMMAND_LOCK:
        {
            NiOutputDebugString("COMMAND...\n");
        }
        break;
    }*/
    if (eTarget == SCENE_LOCK)
    {
        if (GetScene())
        {
            m_abLocks[(int)eTarget] = true;
            return true;
        }
        else
        {
            return false;
        }
    }

    m_akCritSecs[(int)eTarget].Lock();
    m_abLocks[(int)eTarget] = true;
    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::Unlock(LockTarget eTarget)
{
    /*NiOutputDebugString("UNLOCKING:");
    switch(kTarget)
    {
    case SCENE_LOCK:
        {
            NiOutputDebugString("SCENE...\n");
        }
        break;
    case CAMERA_LOCK:
        {
            NiOutputDebugString("pkCamera...\n");
        }
        break;
    case RENDERER_LOCK:
        {
            NiOutputDebugString("RENDERER...\n");
        }
        break;
    case COMMAND_LOCK:
        {
            NiOutputDebugString("COMMAND...\n");
        }
        break;
    }*/
    if (eTarget == SCENE_LOCK)
    {
        if (SetScene(m_pkScene))
        {
            m_abLocks[(int)eTarget] = false;
            return true;
        }
        else
        {
            return false;
        }
    }

    if (m_akCritSecs[(int)eTarget].GetCurrentLockCount() != 0)
    {
        m_akCritSecs[(int)eTarget].Unlock();
    }

    if (m_akCritSecs[eTarget].GetCurrentLockCount() == 0)
    {    
        m_abLocks[(int)eTarget] = false;
    }
    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::isUnlocked(LockTarget kTarget)
{
    return !m_abLocks[(int) kTarget];
}
//---------------------------------------------------------------------------
void NiSceneViewer::HandleSceneCommands()
{
    NiViewerCamera* pkCameraOrientation = GetCurrentCameraOrientation();
    bool bCameraSwitchOccured = false;
    bool bCommandExistsForCurrentCameraState = false;

    NiSceneCommand* pkCommand;
    NiSceneCommand* pkSwitchCameraStateCommand = NULL;

    while (m_pkCommandQueue != NULL && !m_pkCommandQueue->IsEmpty())
    {
        pkCommand = m_pkCommandQueue->Remove();
        if (pkCommand)
        {
            bool bDoCommand = false;
            if ( pkCommand->GetApplyType() == NiSceneCommand::APPLY_ANY)
            {
                bDoCommand = true;
            }
            else if (pkCommand->GetApplyType() == 
                pkCameraOrientation->GetApplyType())
            {
                bDoCommand = true;
            }
            
            if (pkCommand->CanChangeCameraStates())
            {
                // We know that this command is the same type as the current
                // pkCamera state, so we go on
                if (pkCommand->GetApplyType() == 
                    pkCameraOrientation->GetApplyType()) 
                {
                    bCommandExistsForCurrentCameraState = true;
                    bDoCommand = true;
                }
                // We know that this command changes us to a pkCamera state other
                // than what we are currently in. We will change over if the command
                // queue does not contain a command in the previous state type.
                // Note: This is how we revert back to the normal pkCamera when we
                // exit Orbit pkCamera mode.
                else if (pkSwitchCameraStateCommand == NULL)
                {
                    pkSwitchCameraStateCommand = pkCommand;
                    bDoCommand = false;
                }
            }

            if (bDoCommand)
            {
                pkCommand->Apply(this);
                delete pkCommand;
            }
        }
    }

    if (!bCommandExistsForCurrentCameraState || 
        pkSwitchCameraStateCommand != NULL)
    {
        // Switch to something other than the default pkCamera rotate model
        if (pkSwitchCameraStateCommand != NULL)
        {
            pkSwitchCameraStateCommand->Apply(this);
            delete pkSwitchCameraStateCommand;
        }
        /*// Switch to the default pkCamera rotate model
        //else if (!NiIsKindOf(NiViewerCamera, pkCameraOrientation))
        else if (pkCameraOrientation->GetApplyType() != APPLY_ROTATE_CAM)
        {
            SetCurrentCameraOrientation(new NiViewerCamera(m_spCamera));
        }*/
    }

    m_pkScene->UpdateProperties();
    m_pkScene->UpdateEffects();
}
//---------------------------------------------------------------------------
unsigned int NiSceneViewer::GetCurrentCameraID()
{
    return m_iCameraIndex;
}
//---------------------------------------------------------------------------
void NiSceneViewer::CollectCameras(NiNode* pkScene)
{
    if (pkScene == NULL)
        return;
    for (unsigned int i = 0; i < pkScene->GetArrayCount(); i++)
    {
        NiAVObject* pkObject = pkScene->GetAt(i);
        if (pkObject != NULL && NiIsKindOf(NiCamera, pkObject))   
            AddCamera((NiCamera*)pkObject);
        else if (pkObject != NULL && NiIsKindOf(NiNode, pkObject))
            CollectCameras((NiNode*)pkObject);
    }
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetAnimationMode(bool bIsAnimated)
{
    m_bAnimationMode = bIsAnimated;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::GetAnimationMode()
{
    return m_bAnimationMode;
}
//---------------------------------------------------------------------------
void NiSceneViewer::ResetAnimations()
{
    if (GetAnimationLooping())
    {
        m_fAnimAccumTime = m_fAnimLoopStartTime;
    }
    else
    {
        m_fAnimAccumTime = 0.0f;
    }

    RunUpScene();
}
//---------------------------------------------------------------------------
void NiSceneViewer::RunUpScene()
{
    float fCurrentTime;
    if (m_bAnimateExternally)
    {
        fCurrentTime = m_fAnimCurrentTime;
    }
    else
    {
        fCurrentTime = m_fAnimAccumTime;
    }

    if (m_fMinStartTime < fCurrentTime)
    {
        // Update the scene at 60 FPS until the current time.
        for (float fStepTime = m_fMinStartTime; fStepTime < fCurrentTime;
            fStepTime += 0.0167f)
        {
            m_pkMasterScene->UpdateSelected(fStepTime);
        }
    }
}
//---------------------------------------------------------------------------
unsigned int NiSceneViewer::GetCameraCount()
{
    return m_pkCameras->GetSize();
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetAnimationSpeed(float fSpeed)
{
    if (fSpeed > 0)
        m_fAnimationSpeed = fSpeed;
}
//---------------------------------------------------------------------------
float NiSceneViewer::GetAnimationSpeed()
{
    return m_fAnimationSpeed;
}
//---------------------------------------------------------------------------
NiMatrix3& NiSceneViewer::GetCameraInitialRotation(unsigned int uiWhichCamera)
{
    assert(uiWhichCamera >= 0 && uiWhichCamera < m_pkCameras->GetSize());
    Camera* pkCameraHolder = m_pkCameras->GetAt(uiWhichCamera);
    return pkCameraHolder->m_kInitialRot;
}
//---------------------------------------------------------------------------
NiPoint3& NiSceneViewer::GetCameraInitialLocation(unsigned int uiWhichCamera) 
{
    assert(uiWhichCamera >= 0 && uiWhichCamera < m_pkCameras->GetSize());
    Camera* pkCameraHolder = m_pkCameras->GetAt(uiWhichCamera);
    return pkCameraHolder->m_kInitialPos;
}
//---------------------------------------------------------------------------
void NiSceneViewer::GetCameraList(NiTArray<NiCamera*>& kCameras)
{
    kCameras.RemoveAll();
    kCameras.SetSize(m_pkCameras->GetSize());
    for (unsigned int i = 0; i < m_pkCameras->GetSize(); i++)
    {
        kCameras.SetAt(i, m_pkCameras->GetAt(i)->m_spCamera);
    }
    kCameras.Compact();
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableTextureStats(bool bOn)
{
    m_bTextureStats = bOn;
    if (bOn)
        m_uiTextureStatsIndex = m_spScreenConsole->GrabFreeLineNumber();
    else
        m_spScreenConsole->ReleaseLineNumber(m_uiTextureStatsIndex);
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableGeometryStats(bool bOn)
{
    m_bGeometryStats = bOn;
    if (bOn)
        m_uiGeometryStatsIndex = m_spScreenConsole->GrabFreeLineNumber();
    else
        m_spScreenConsole->ReleaseLineNumber(m_uiGeometryStatsIndex);
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableFrameRateStats(bool bOn)
{
    m_bFrameRateStats = bOn;
    if (bOn)
        m_uiFrameRateStatsIndex = m_spScreenConsole->GrabFreeLineNumber();
    else
        m_spScreenConsole->ReleaseLineNumber(m_uiFrameRateStatsIndex);
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableCameraConsoleInfo(bool bOn)
{
    m_bCameraConsoleInfo = bOn;
    m_bForceConsoleRedraw = true;
/*    if (bOn)
        m_uiCameraConsoleInfoIndex = m_spScreenConsole->GrabFreeLineNumber();
    else
        m_spScreenConsole->ReleaseLineNumber(m_uiCameraConsoleInfoIndex);*/
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsCameraConsoleInfoEnabled()
{
    return m_bCameraConsoleInfo;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsTextureStatsEnabled()
{
    return m_bTextureStats;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsGeometryStatsEnabled()
{
    return m_bGeometryStats;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsFrameRateStatsEnabled()
{
    return m_bFrameRateStats;
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableScreenConsole(bool bOn)
{
    if (bOn && !m_spScreenConsole->IsEnabled())
        m_spScreenConsole->SetCamera(m_spCamera);
    else if (bOn == m_spScreenConsole->IsEnabled())
        return;
    m_bForceConsoleRedraw = true;    
    m_spScreenConsole->Enable(bOn);
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsScreenConsoleEnabled()
{
    return m_spScreenConsole->IsEnabled();
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetConsoleDimensions(int iWidth, int iHeight)
{
    m_bForceConsoleRedraw = true;
    NiPoint2 kPoint((float)iWidth, (float)iHeight);
    m_spScreenConsole->SetDimensions(kPoint);
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetConsoleLocation(int iX, int iY)
{
    m_bForceConsoleRedraw = true;
    NiPoint2 kPoint((float)iX, (float)iY);
    m_spScreenConsole->SetOrigin(kPoint);
}
//---------------------------------------------------------------------------
NiScreenConsole* NiSceneViewer::GetScreenConsole()
{
    return m_spScreenConsole;
}
//---------------------------------------------------------------------------
void NiSceneViewer::EnableAllStats(bool bOn)
{
    if (IsFrameRateStatsEnabled() != bOn)
        EnableFrameRateStats(bOn);
    if (IsGeometryStatsEnabled() != bOn)
        EnableGeometryStats(bOn);
    if (IsTextureStatsEnabled() != bOn)
        EnableTextureStats(bOn);
}
//---------------------------------------------------------------------------
bool NiSceneViewer::IsAllStatsEnabled()
{
    return IsFrameRateStatsEnabled() && IsGeometryStatsEnabled() && 
        IsTextureStatsEnabled();
}
//---------------------------------------------------------------------------
bool NiSceneViewer::SetSceneManager(NiScene* pkScene)
{
    if (!pkScene)
        return false;
    
    m_pkSceneDB = pkScene;
    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::SetMasterScene(NiNode* pkMasterScene)
{
   if (!pkMasterScene)
        return false;
    
    m_pkMasterScene = pkMasterScene;
    m_fMinStartTime = NiParticleSystem::GetMinBeginKeyTime(m_pkMasterScene);
    RunUpScene();
    m_uiInsertionIndex = 0;
    return true;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetBackgroundColor(NiColor kColor)
{
    m_kBackgroundColor = kColor;
    if (m_spRenderer != NULL)
    {
        Lock(RENDERER_LOCK);
        //NiMessageBox("Setting bg color","Color!");
        m_spRenderer->SetBackgroundColor(kColor);
        Unlock(RENDERER_LOCK);
    
    }
}
//---------------------------------------------------------------------------
NiNode* NiSceneViewer::GetMasterScene()
{
    return m_pkMasterScene;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetLoopEndTime(float fEndTime)
{
    SetAnimationLooping(true);
    m_fAnimLoopEndTime = fEndTime;
}
//---------------------------------------------------------------------------
float NiSceneViewer::GetLoopEndTime()
{
    return m_fAnimLoopEndTime;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetLoopStartTime(float fStartTime)
{
    m_fAnimLoopStartTime = fStartTime;
    ResetAnimations();
}
//---------------------------------------------------------------------------
float NiSceneViewer::GetLoopStartTime()
{
    return m_fAnimLoopStartTime;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetAnimationLooping(bool bLoop)
{
    m_bAnimationLooping = bLoop;
}
//---------------------------------------------------------------------------
bool NiSceneViewer::GetAnimationLooping()
{
    return m_bAnimationLooping;
}
//---------------------------------------------------------------------------
unsigned int NiSceneViewer::GetCameraClickCeiling()
{
    return m_uiCameraClickCeiling;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetCameraClickCeiling(unsigned int uiCeiling)
{
    m_uiCameraClickCeiling = uiCeiling;
}
//---------------------------------------------------------------------------
void NiSceneViewer::AttachSceneToMasterRoot(NiNode* pkScene)
{
    m_pkMasterScene->SetAt(m_uiInsertionIndex, NULL);
}
//---------------------------------------------------------------------------
NiViewerCamera* NiSceneViewer::GetCurrentCameraOrientation()
{
    return m_pkCameras->GetAt(GetCurrentCameraID())->m_pkCameraOrientation;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetCurrentCameraOrientation(
    NiViewerCamera* pkCameraOrientation)
{
    assert(pkCameraOrientation != NULL);
    if (pkCameraOrientation != NULL)
    {
        Camera* pkCamera = m_pkCameras->GetAt(GetCurrentCameraID());
        pkCamera->m_pkCameraOrientation = pkCameraOrientation;
    }
}
//---------------------------------------------------------------------------
float NiSceneViewer::GetWorldRadius()
{
    return m_fWorldRadius;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetWorldRadius(float f)
{
    if (f > 0)
        m_fWorldRadius = f;
}
//---------------------------------------------------------------------------
void NiSceneViewer::EmptyCameraList()
{
    Lock(RENDERER_LOCK);
        
    for (unsigned int i = 0; i < m_pkCameras->GetSize(); i++)
    {
        Camera* pkCamera = m_pkCameras->GetAt(i);
        if (pkCamera != NULL)
        {
            if (m_spRenderer)
                m_spRenderer->PurgeAllRendererData(pkCamera->m_spCamera);

            pkCamera->m_spCamera->SetScene(NULL);
            pkCamera->m_spCamera->SetRenderer(NULL);
            delete pkCamera->m_pkCameraOrientation;
            pkCamera->m_spCamera = NULL;
            delete pkCamera;
        }
    }
    
    if (m_spScreenConsole)
        m_spScreenConsole->NullCamera();

    m_pkCameras->RemoveAll();
    Unlock(RENDERER_LOCK);
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetExternalTimeMode(bool bIsAnimatedExternally)
{
    m_bAnimateExternally = bIsAnimatedExternally;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetCurrentTime(float fCurrentTime)
{
    m_fAnimCurrentTime = fCurrentTime;
}
//---------------------------------------------------------------------------
float NiSceneViewer::GetCurrentTime()
{
    if (m_bAnimateExternally)
        return m_fAnimCurrentTime;
    else
        return m_fAnimAccumTime;
}
//---------------------------------------------------------------------------
void NiSceneViewer::SetupCameraExtraData(bool bIsUserCam, NiCamera* pkCamera)
{
    NiBooleanExtraData* pkUserCamED = (NiBooleanExtraData*) 
        pkCamera->GetExtraData(IS_USER_CAM);

    if (!pkUserCamED)
    {
        pkUserCamED = new NiBooleanExtraData(bIsUserCam);
        pkUserCamED->SetName(IS_USER_CAM);
        pkCamera->AddExtraData(pkUserCamED);

        NiFloatExtraData* pkFloatED = NULL;

        NiFrustum kFrustum = pkCamera->GetViewFrustum();
        pkFloatED = new NiFloatExtraData(kFrustum.m_fLeft);
        pkFloatED->SetName(FRUSTUM_LEFT);
        pkCamera->AddExtraData(pkFloatED);

        pkFloatED = new NiFloatExtraData(kFrustum.m_fRight);
        pkFloatED->SetName(FRUSTUM_RIGHT);
        pkCamera->AddExtraData(pkFloatED);

        pkFloatED = new NiFloatExtraData(kFrustum.m_fTop);
        pkFloatED->SetName(FRUSTUM_TOP);
        pkCamera->AddExtraData(pkFloatED);

        pkFloatED = new NiFloatExtraData(kFrustum.m_fBottom);
        pkFloatED->SetName(FRUSTUM_BOTTOM);
        pkCamera->AddExtraData(pkFloatED);

        pkFloatED = new NiFloatExtraData(kFrustum.m_fNear);
        pkFloatED->SetName(FRUSTUM_NEAR);
        pkCamera->AddExtraData(pkFloatED);

        pkFloatED = new NiFloatExtraData(kFrustum.m_fFar);
        pkFloatED->SetName(FRUSTUM_FAR);
        pkCamera->AddExtraData(pkFloatED);
    }
}
//---------------------------------------------------------------------------
