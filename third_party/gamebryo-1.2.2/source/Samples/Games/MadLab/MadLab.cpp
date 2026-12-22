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
#include "MadLab.h"
#include "MadLabUtils.h"

#include "RoomHeaders.h"
#include "Room_SingleDoor.h"

#include <NiCameraController.h>
#include <NiCameraControllerUI.h>

#include "Menus_System/Menu_System.h"
#include "Menus_RoomSelect/Menu_RoomSelect.h"
#include "NiMenuDefs.h"
#include "Utilities/LogoSplashScreen.h"

#include "Rooms/RoomManager.h"
#include "MadLab_StateMachine.h"

#include <NiCollision.h>
#include <NiAnimation.h>
#include <NiVersion.h>

#if defined(WIN32) && !defined(_XBOX)
    #if defined(_DX8)
        #include <NiDX8Renderer.h>
        #include <NiDX8SystemDesc.h>
    #elif defined(_DX9)
        #include <NiDX9Renderer.h>
        #include <NiDX9SystemDesc.h>
        #if defined(_DEBUG)
            // In February 2005 SDK update, D3DX9dt.lib no longer exists
            #if D3DX_SDK_VERSION >= 24
                #pragma comment(lib, "D3DX9d.lib")
            #else //#if D3DX_SDK_VERSION >= 24
                #pragma comment(lib, "D3DX9dt.lib")
            #endif //#if D3DX_SDK_VERSION >= 24
        #else //#if defined(_DEBUG)
            #pragma comment(lib, "D3DX9.lib")
        #endif //#if defined(_DEBUG)
    #else
        #error _DX8 or _DX9 must be defined
    #endif
    #include "NiRegistry.h"
#elif defined(_XBOX)
    #include <NiXBoxRenderer.h>
#endif  //#if defined(WIN32) && !defined(_XBOX)

#if !defined(NO_SOUND)
    #include <NiAudio.h>
    #include <SoundSystemSpecificInitialization.h>
#endif //#if !defined(NO_SOUND)

//#define _FRAME_GOVENOR_OFF_

#if defined(PS2)
    #include <libcdvd.h>
    //#define RUNFROMDVD
    //#define RUNFROMCD
#endif //#if defined(PS2)

//---------------------------------------------------------------------------
MadLab* MadLab::ms_pkMadLab = 0;
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
#if defined(WIN32)
    strcat(NiApplication::ms_acMediaPath, "WIN32/");
#elif defined(PS2)
 #if defined(RUNFROMDVD) || defined(RUNFROMCD)
    NiFile::SetFileLoadingPrefix("\\");
    NiFile::SetFileLoadingSuffix(";1");
    NiApplication::SetModulePath("cdrom0:\\MODULES\\");
    NiApplication::SetMediaPath("DATA\\PS2\\");
  #if defined(RUNFROMDVD)
    NiApplication::SetMedia(SCECdDVD);
  #endif
 #else
    strcat(NiApplication::ms_acMediaPath, "PS2/");
 #endif
#elif defined(NGC)
    if (!strstr(NiApplication::ms_acMediaPath, "MADLAB"))
        strcat(NiApplication::ms_acMediaPath, "MADLAB/");
#endif

    return new MadLab;
}
//---------------------------------------------------------------------------
MadLab::MadLab() : NiApplication("MadLab",640,480)
{
#if defined(PS2) && (defined(RUNFROMDVD) || defined(RUNFROMCD))
    NiFile::CacheTOC();
#endif

    m_iClicks = 0;

    m_spAccum = 0;

#if defined(_FRAME_GOVENOR_OFF_)
    m_fMinFramePeriod = 0.0f;
#else   //#if defined(_FRAME_GOVENOR_OFF_)
#if defined(WIN32) && !defined(_XBOX)
    SetMaxFrameRate(60.0f);
#endif  //##if defined(WIN32) && !defined(_XBOX)
#endif  //#if defined(_FRAME_GOVENOR_OFF_)

#if defined(WIN32) && !defined(_XBOX)

#if defined(_DEBUG)
    bool bDebug = true;
    if (GetCommand() && (GetCommand()->Boolean("nodebug")))
    {
        bDebug = false;
    }
#else //#if defined(_DEBUG)
    bool bDebug = false;
    if (GetCommand() && (GetCommand()->Boolean("debug")))
    {
        bDebug = true;
    }
#endif //#if defined(_DEBUG)

    if (!bDebug)
    {
        m_bFullscreen = true;
        m_bRendererDialog = false;
        m_pkAppWindow->SetWidth(1024);
        m_pkAppWindow->SetHeight(768);
        m_uiBitDepth = 32;
    }

#endif //#if defined(WIN32) && !defined(_XBOX)

    m_pkMenu_System = 0;
    m_pkMenu_RoomSelect = 0;

    m_bProcessCameraController = true;

    m_fLastInterationTime = 0.0f;

    m_spLogoSplash = 0;

    m_spRoomManager = 0;
    m_spStateMachine = 0;

}
//---------------------------------------------------------------------------
bool MadLab::Initialize()
{
    ms_pkMadLab = this;

    m_pkCameraController = 0;
    m_pkCameraControllerUI = 0;
    m_spWire = 0;

    if (!CreateCamera())
        return false;

    if (!CreateRenderer())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    InitializeFrameRateDisplay();

    if (!CreateInputSystem())
        return false;

    // Hide the cursor, on platforms that have it
    HidePointer();

    if (!CreateScene())
        return false;

    if (!CreateCameraController())
        return false;

    CreateSoundSystem();

    m_spRoomManager = RoomManager::Create(m_spRenderer);
    if (!m_spRoomManager)
        return false;

    m_spStateMachine = MadLab_StateMachine::Create(m_spRoomManager);
    if (!m_spStateMachine)
        return false;

    m_spRoomManager->SetCameraController(m_pkCameraController);
    m_spRoomManager->SetStateMachine(m_spStateMachine);

    Room::SetRoomManager(m_spRoomManager);
    Room::SetStateMachine(m_spStateMachine);

    m_spRoomManager->SetCurrentRoom(Room::ROOM_TYPE_HUB);

    // Update the scene.
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    // Setup the view frustum for our system
    NiCamera::Frustum fr = m_spCamera->GetViewFrustum();
    fr.m_fNear = 1.0f;
    fr.m_fFar =  75000.0f;

    float fRight;
    float fTop;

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

    fr.m_fLeft = -fRight;
    fr.m_fRight = fRight;
    fr.m_fTop = fTop;
    fr.m_fBottom = -fTop;

    m_spCamera->SetViewFrustum(fr);

    m_spWire = new NiWireframeProperty;
    m_spScene->AttachProperty(m_spWire);

    // Use an alpha sorter that sorts only on the center of the
    // bounding volumes, ignoring the radius. This is needed to avoid
    // sorting artifacts caused by overlapping bounding volumes.
    m_spAccum = new NiAlphaAccumulator();
    m_spAccum->SetSortByClosestPoint(true);
    m_spRenderer->SetSorter(m_spAccum);

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->Update(0.0f);

    if (!CreateMenus())
        return false;

    CreateLogoSplash();

    return true;
}
//---------------------------------------------------------------------------
void MadLab::OnIdle()
{
    // Allow for frame-rate limitation
    if (!MeasureTime())
        return;

    // Update and process the input system
    UpdateInput();
    ProcessInput();

    //
    UpdateFrameRateDisplay();

    // Process the state machine
    m_spStateMachine->ProcessCurrentState();
    // Update the scene
    Scene_Update();
    // Render the scene
    Scene_Render();

#if !defined(NO_SOUND)
    // Click the sound system.  'True' parameter indicates
    // that all sources should be updated.
    NiAudioSystem::GetAudioSystem()->Click(m_fAccumTime, true);
#endif  //#if !defined(NO_SOUND)

    m_iClicks++;
}
//---------------------------------------------------------------------------
void MadLab::Terminate()
{
    Room_Hub::SetScene(0);

    DestroyLogoSplash();
    // Shut down the rooms, etc.
    DestroyMenus();

    if (m_spRoomManager)
    {
        m_spRoomManager->SetCameraController(0);
        m_spRoomManager->SetStateMachine(0);
    }

    m_spStateMachine = 0;
    m_spRoomManager = 0;

    Room::SetStateMachine(0);
    Room::SetRoomManager(0);

    // Release the wireframe property
    m_spWire = 0;

    // Release the camera controller
    DestroyCameraController();

    if (m_spRenderer != NULL)
        m_spRenderer->SetSorter(0);
    m_spAccum = 0;

#if !defined(NO_SOUND)
    // Shutdown the Sound System
    NiAudioSystem::GetAudioSystem()->Shutdown();
#endif  //#if !defined(NO_SOUND)

    ShowPointer();

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void MadLab::ProcessInput()
{
    // Process the menus
    if (ProcessMenus(m_fAccumTime))
        return;

    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            NiOutputDebugString("Exiting MadLab Sample!\n");
            QuitApplication();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_START))
        {
            if (!m_pkMenu_RoomSelect || !m_pkMenu_RoomSelect->IsOpen())
            {
                if (m_pkMenu_System)
                {
                    if (m_pkMenu_System->IsOpen())
                        m_pkMenu_System->CloseMenu();
                    else
                        m_pkMenu_System->OpenMenu();
                }
            }
        }
    }


    NiInputKeyboard* pkKeyboard = m_spInputSystem->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q))
        {
            NiOutputDebugString("Exiting MadLab Sample!\n");
            QuitApplication();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            if (!m_pkMenu_RoomSelect || !m_pkMenu_RoomSelect->IsOpen())
            {
                if (m_pkMenu_System)
                {
                    if (m_pkMenu_System->IsOpen())
                        m_pkMenu_System->CloseMenu();
                    else
                        m_pkMenu_System->OpenMenu();
                }
            }
        }
    }
        // Update the Camera Controller
    if (m_bProcessCameraController)
    {
        if (m_pkCameraController && m_pkCameraControllerUI)
            m_pkCameraControllerUI->Update(m_fAccumTime);
    }

    m_spRoomManager->ProcessInput();
}
//---------------------------------------------------------------------------
bool MadLab::CreateCamera()
{
    bool bResult = NiApplication::CreateCamera();

    if (bResult)
    {
        NiMatrix3 rotX, rot;
        rotX.MakeXRotation(MadLabUtils::DegToRad(-90.0f));

        rot = rotX;
        m_spCamera->SetRotate(rot);

        NiPoint3 kWorldPt(0.0f, 0.0f, 0.0f);
        NiPoint3 kWorldUp(0.0f, 1.0f, 0.0f);

        m_spCamera->LookAtWorldPoint(kWorldPt, kWorldUp);
    }

    return bResult;
}
//---------------------------------------------------------------------------
bool MadLab::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool MadLab::CreateSoundSystem()
{
#if !defined(NO_SOUND)
    // Start the sound system
    SoundSystemSpecificInitialization();


    NiAudioSystem* pSS = NiAudioSystem::GetAudioSystem();

    // set units to Meters
    if (! pSS->SetUnitsPerMeter(39.97f))
    {
        char str[256];
        sprintf(str, "Error setting units in sound system.\n");
        if (m_bFullscreen)
        {
            NiOutputDebugString(str);
        }
        else
        {
            NiMessageBox(str, "Error");
        }
        return false;
    }

    pSS->SetBestSpeakerTypeAvailable();

    // Set the Listener to appear from the camera
    NiNode* pCameraParent = m_spCamera->GetParent();
    assert(pCameraParent != NULL);
    NiAudioListener* pListener = NiAudioSystem::GetAudioSystem()->GetListener();

    // Match the Listeners position and rotation to the camera
    pListener->SetTranslate(m_spCamera->GetTranslate());
    pListener->SetRotate(m_spCamera->GetRotate());
    pCameraParent->AttachChild(pListener);
    pCameraParent->Update(0.0);
    pListener->Update();
#endif  //#if !defined(NO_SOUND)

    return true;
}
//---------------------------------------------------------------------------
bool MadLab::InitializeFrameRateDisplay()
{
    // Set up the frame rate display
    m_bFrameRateEnabled = false;
    // allow frame rate limiting, if desired
    int iRate;
    if (GetCommand()->Integer("rate", iRate))
        SetMaxFrameRate((float)iRate);

    m_fLastTime = -1.0f;
    m_fFPSLastUpdate = 0.0f;

    float fFPSUpdate;
    if (GetCommand()->Float("fpsupdate", fFPSUpdate))
        m_fFPSUpdateTime = fFPSUpdate;
    else
        m_fFPSUpdateTime = 1.0f;

    assert(m_pkFrameRate == NULL);
    m_pkFrameRate = new NiFrameRate;
    m_pkFrameRate->Init(true);

    return true;
}
//---------------------------------------------------------------------------
void MadLab::EnableFrameRateDisplay(bool bEnable)
{
    if (m_bFrameRateEnabled)
    {
        if (!bEnable)
        {
            m_pkFrameRate->RemoveFromCamera(m_spScreenSpaceCamera);
            m_spScreenSpaceCamera->GetScene()->Update(0.0f);
            m_pkFrameRate->Update();
            m_bFrameRateEnabled = false;
        }
    }
    else
    {
        if (bEnable)
        {
            m_pkFrameRate->AddToCamera(m_spScreenSpaceCamera);
            m_spScreenSpaceCamera->GetScene()->Update(0.0f);
            m_pkFrameRate->Update();
            m_bFrameRateEnabled = true;
        }
    }
}
//---------------------------------------------------------------------------
void MadLab::UpdateFrameRateDisplay()
{
    m_pkFrameRate->TakeSample();

    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        //  Only update the frame rate every X seconds...
        if ((m_fAccumTime - m_fFPSLastUpdate) > m_fFPSUpdateTime)
        {
            m_pkFrameRate->Update();
            m_fFPSLastUpdate = m_fAccumTime;
        }
    }
}
//---------------------------------------------------------------------------
bool MadLab::CreateCameraController()
{
    // Create the Camera Controller
    NiCameraController::InitStruct kInitStruct;

    kInitStruct.m_bUseCollision = true;
    kInitStruct.m_pkCamera = m_spCamera;
    kInitStruct.m_pkAttachPoint = m_spScene;
    kInitStruct.m_kTranslate = NiPoint3(-150.0f, 0.0f, 120.0f);
    kInitStruct.m_bBoundTranslate = true;
    kInitStruct.m_kMinTranslate = NiPoint3(-5000.0f, -5000.0f, 150.0f);
    kInitStruct.m_kMaxTranslate = NiPoint3(5000.0f, 5000.0f, 150.0f);
    kInitStruct.m_bBoundPitch = true;
    kInitStruct.m_fMinPitch = MadLabUtils::DegToRad(-85.0f);
    kInitStruct.m_fMaxPitch = MadLabUtils::DegToRad( 85.0f);
    kInitStruct.m_bBoundYaw = false;
    kInitStruct.m_fMinYaw = MadLabUtils::DegToRad(-45.0f);
    kInitStruct.m_fMaxYaw = MadLabUtils::DegToRad( 45.0f);
    kInitStruct.m_bUseLookAt = false;
    kInitStruct.m_kLookAtTranslate = NiPoint3(0.0f, 0.0f, 100.0f);
    kInitStruct.m_pkLookAt = m_spScene;
    m_pkCameraController = new NiCameraController(kInitStruct);
    if (!m_pkCameraController)
        return false;

    // Create the base attributes for the camera UI
    NiCameraControllerUI::InitStruct kBaseInitStruct;    
    kBaseInitStruct.m_pkCameraController = m_pkCameraController;
    kBaseInitStruct.m_kTranslateSpeed = NiPoint3(300.0f, 300.0f, 300.0f);
    kBaseInitStruct.m_fPitchSpeed = 1.0f;
    kBaseInitStruct.m_fPitchSpeed = 1.0f;
    kBaseInitStruct.m_fYawSpeed = 1.0f;
    kBaseInitStruct.m_iGamePadPort = 0;
    kBaseInitStruct.m_iGamePadSlot = 0;
    kBaseInitStruct.m_fRotateDeadZone = 0.2f;
    kBaseInitStruct.m_fTranslateDeadZone = 0.2f;
    kBaseInitStruct.m_eUpButton = NiInputGamePad::NIGP_NONE;
    kBaseInitStruct.m_eDownButton = NiInputGamePad::NIGP_NONE;
    kBaseInitStruct.m_eResetButton = NiInputGamePad::NIGP_NONE;
    kBaseInitStruct.m_eRunButton = NiInputGamePad::NIGP_R1;
    kBaseInitStruct.m_fRunScale = 5.0f;
    kBaseInitStruct.m_eResetKey = NiInputKeyboard::KEY_R;
    kBaseInitStruct.m_eForwardKey = NiInputKeyboard::KEY_W;
    kBaseInitStruct.m_eBackKey = NiInputKeyboard::KEY_S;
    kBaseInitStruct.m_eShuffleLeftKey = NiInputKeyboard::KEY_A;
    kBaseInitStruct.m_eShuffleRightKey = NiInputKeyboard::KEY_D;
    kBaseInitStruct.m_eUpKey = NiInputKeyboard::KEY_NOKEY;
    kBaseInitStruct.m_eDownKey = NiInputKeyboard::KEY_NOKEY;
    kBaseInitStruct.m_ePitchUpKey = NiInputKeyboard::KEY_I;
    kBaseInitStruct.m_ePitchDownKey = NiInputKeyboard::KEY_K;
    kBaseInitStruct.m_eYawLeftKey = NiInputKeyboard::KEY_J;
    kBaseInitStruct.m_eYawRightKey = NiInputKeyboard::KEY_L;
    kBaseInitStruct.m_eRunKey = NiInputKeyboard::KEY_LSHIFT;

    m_pkCameraControllerUI = new NiCameraControllerUI(kBaseInitStruct);
    if (!m_pkCameraControllerUI)
        return false;

    // Move to a point where the mobile is visible, and we're not inside
    // the middle of the pole (that would cause trouble with the collision
    // system).
    m_pkCameraController->MoveTo(NiPoint3(-600.0f, 0.0f, 120.0f));

    return true;
}
//---------------------------------------------------------------------------
bool MadLab::DestroyCameraController()
{
    delete m_pkCameraControllerUI;
    m_pkCameraControllerUI = 0;

    delete m_pkCameraController;
    m_pkCameraController = 0;

    return true;
}
//---------------------------------------------------------------------------
MadLab* MadLab::GetMadLab()
{
    return ms_pkMadLab;
}
//---------------------------------------------------------------------------
NiRenderer* MadLab::GetRenderer()
{
    return m_spRenderer;
}
//---------------------------------------------------------------------------
NiCamera* MadLab::GetCamera()
{
    return m_spCamera;
}
//---------------------------------------------------------------------------
NiScreenSpaceCamera* MadLab::GetScreenSpaceCamera()
{
    return m_spScreenSpaceCamera;
}
//---------------------------------------------------------------------------
NiCameraController* MadLab::GetCameraController()
{
    return m_pkCameraController;
}
//---------------------------------------------------------------------------
NiCameraControllerUI* MadLab::GetCameraControllerUI()
{
    return m_pkCameraControllerUI;
}
//---------------------------------------------------------------------------
RoomManager* MadLab::GetRoomManager()
{
    return m_spRoomManager;
}
//---------------------------------------------------------------------------
bool MadLab::ProcessingCameraController()
{
    return m_bProcessCameraController;
}
//---------------------------------------------------------------------------
void MadLab::SetProcessCameraController(bool bProcess)
{
    m_bProcessCameraController = bProcess;
}
//---------------------------------------------------------------------------
NiFrameRate* MadLab::GetFrameRateInstance()
{
    return m_pkFrameRate;
}
//---------------------------------------------------------------------------
unsigned int MadLab::GetFrameRate()
{
    if (!m_pkFrameRate)
        return 0;

    return m_pkFrameRate->GetFrameRate();
}
//---------------------------------------------------------------------------
unsigned int MadLab::GetClicks()
{
    return m_iClicks;
}
//---------------------------------------------------------------------------
void MadLab::ToggleFrameRateDisplay()
{
    EnableFrameRateDisplay(!m_bFrameRateEnabled);
}
//---------------------------------------------------------------------------
float MadLab::GetTimeSinceLastInput()
{
    return m_fAccumTime - m_fLastInterationTime;
}
//---------------------------------------------------------------------------
void MadLab::AdjustAccumTime(float fDiff)
{
    m_fAccumTime += fDiff;
}
//---------------------------------------------------------------------------
void MadLab::RotateModelXToVector(const NiPoint3& vec, 
    NiMatrix3& rot)
{
    NiPoint3 xvec = vec;
    xvec.Unitize();

    NiPoint3 yvec = xvec.Perpendicular();
    NiPoint3 zvec = xvec.UnitCross(yvec);

    rot.SetCol( 0, xvec );
    rot.SetCol( 1, yvec );
    rot.SetCol( 2, zvec );
}
//---------------------------------------------------------------------------
// Scene updating and rendering
//---------------------------------------------------------------------------
void MadLab::Scene_Update(void)
{
    // PreUpdate the current room
    m_spRoomManager->PreUpdate(m_fAccumTime);

    // Update the scene graph
    m_spScene->Update(m_fAccumTime);

    // Update the current room
    m_spRoomManager->Update(m_fAccumTime);
}
//---------------------------------------------------------------------------
void MadLab::Scene_Render(bool bSwap)
{
    // Clear the back buffer
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);

    // Signal the start of the scene
    m_spRenderer->BeginPaint();
    
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());

    // PreRender the current room
    m_spRoomManager->PreRender(m_fAccumTime);

    m_spRenderer->SetSorter(m_spAccum);
    m_spAccum->StartAccumulating(m_spCamera);

    // Render the current room
    m_spRoomManager->Render(m_fAccumTime);

    // If there was an active sorter during the rendering pass, close it
    m_spAccum->FinishAccumulating();

    m_spCamera->DrawScreenPolys();
    m_spCamera->DrawScreenTextures();

    // Render the current splash screen
    m_spRoomManager->RenderSplashScreen(m_fAccumTime);

    // Render the logo
    if (m_spLogoSplash)
        m_spLogoSplash->Draw();

    // Signal the end of the scene
    m_spRenderer->EndPaint();

    m_spScreenSpaceCamera->Click();

    // Show it
    if (bSwap)
        m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
// Menu Functions
//---------------------------------------------------------------------------
bool MadLab::CreateMenus(void)
{
    bool bResult = true;
    
    if (!CreateSystemMenu())
        bResult = false;

    if (!CreateRoomSelectMenu())
        bResult = false;

    return bResult;
}
//---------------------------------------------------------------------------
bool MadLab::DestroyMenus(void)
{
    bool bResult = true;

    if (!DestroySystemMenu())
        bResult = false;

    if (!DestroyRoomSelectMenu())
        bResult = false;

    return bResult;
}
//---------------------------------------------------------------------------
bool MadLab::ProcessMenus(float fTime)
{
    bool bOpenedRoomMenu = false;

    // The system menu gets priority...
    if (m_pkMenu_System)
    {
        if (m_pkMenu_System->IsOpen())
        {
            int iMenuRet = m_pkMenu_System->Update(m_fAccumTime);
            switch (iMenuRet)
            {
            case MENUCMD_EXITAPP:
                {
                    NiOutputDebugString("Exiting MadLab Sample!\n");
                    QuitApplication();
                }
                break;
            case MENUCMD_CLOSE:
                {
                    if (m_pkMenu_System)
                    {
                        if (m_pkMenu_System->IsOpen())
                            m_pkMenu_System->CloseMenu();
                    }
                    if (m_pkMenu_RoomSelect)
                    {
                        if (m_pkMenu_RoomSelect->IsOpen())
                            m_pkMenu_RoomSelect->CloseMenu();
                    }
                }
                break;
            case MENUCMD_TOGGLEFPS:
                {
                    ToggleFrameRateDisplay();

                    if (m_pkMenu_System)
                    {
                        if (m_pkMenu_System->IsOpen())
                            m_pkMenu_System->CloseMenu();
                    }
                }
                break;
            case MENUCMD_OPENROOMMENU:
                {
                    if (m_pkMenu_System)
                    {
                        if (m_pkMenu_System->IsOpen())
                            m_pkMenu_System->CloseMenu();
                    }
                    if (m_pkMenu_RoomSelect)
                    {
                        m_pkMenu_RoomSelect->OpenMenu();
                        bOpenedRoomMenu = true;
                    }
                }
                break;
            }

            return true;
        }
    }

    if (m_pkMenu_RoomSelect)
    {
        if (m_pkMenu_RoomSelect->IsOpen() && !bOpenedRoomMenu)
        {
            int iMenuRet = m_pkMenu_RoomSelect->Update(m_fAccumTime);
            if (iMenuRet == MENUCMD_ROOMJUMP)
            {
                Room::RoomType eJump = (Room::RoomType)
                    m_pkMenu_RoomSelect->GetJumpRoom();

                if (m_pkMenu_RoomSelect->IsOpen())
                    m_pkMenu_RoomSelect->CloseMenu();

                m_spStateMachine->JumpToRoom(eJump);
            }
            else
            if (iMenuRet == MENUCMD_CLOSE)
            {
                m_pkMenu_RoomSelect->CloseMenu();
            }

            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool MadLab::CreateSystemMenu(void)
{
    m_pkMenu_System = (Menu_System*)Menu_System::Create(m_spRenderer, 
        m_spScreenSpaceCamera);
    if (!m_pkMenu_System)
        return false;

    m_pkMenu_System->SetMadLab(this);

    // Close the menu initially
    m_pkMenu_System->CloseMenu();

    return true;
}
//---------------------------------------------------------------------------
bool MadLab::DestroySystemMenu(void)
{
    delete m_pkMenu_System;
    m_pkMenu_System = 0;
    return true;
}
//---------------------------------------------------------------------------
bool MadLab::CreateRoomSelectMenu(void)
{
    bool bGamePadFound = (m_spInputSystem->GetGamePad(0,0) != NULL);

    m_pkMenu_RoomSelect = (Menu_RoomSelect*)Menu_RoomSelect::Create(
        m_spRenderer, m_spScreenSpaceCamera, bGamePadFound);
    if (!m_pkMenu_RoomSelect)
        return false;

    m_pkMenu_RoomSelect->SetMadLab(this);

    // Close the menu initially
    m_pkMenu_RoomSelect->CloseMenu();

    return true;
}
//---------------------------------------------------------------------------
bool MadLab::DestroyRoomSelectMenu(void)
{
    delete m_pkMenu_RoomSelect;
    m_pkMenu_RoomSelect = 0;
    
    return true;
}
//---------------------------------------------------------------------------
// Logo Splash Screen Functions
//---------------------------------------------------------------------------
bool MadLab::CreateLogoSplash(void)
{
    if (m_spLogoSplash == 0)
    {
        // Create it
        m_spLogoSplash = LogoSplashScreen::Create(m_spRenderer);
    }
    else
    {
        if (m_spLogoSplash->IsInitialized() == false)
        {
            if (!m_spLogoSplash->Initialize(m_spRenderer))
            {
                m_spLogoSplash = 0;
                assert(0);

                return false;
            }
        }
    }

    if (m_spLogoSplash)
        return true;

    return false;
}
//---------------------------------------------------------------------------
void MadLab::DestroyLogoSplash(void)
{
    m_spLogoSplash = 0;
}
//---------------------------------------------------------------------------
