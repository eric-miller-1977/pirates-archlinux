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

// Precompiled Header
#include "NiApplicationPCH.h"

#include "NiApplication.h"

#include <commctrl.h>

// Win32 NiApplication used to automatically insert references to 
// NiSystem.lib and NiMain.lib via a #pragma comment directive.
// These libraries are still required by any NiApplication-derived 
// application, but they must now be linked in explicitly by the app.
// Use of the #pragma NiSystem.lib reference is incompatible with 
// NiSystem's global operator new overload, which is enabled
// if NI_USE_MEMORY_MANAGEMENT is defined.

#if defined(_DX8)
    #if defined(_DX9)
        #error NI ERROR:  Only one of _DX8 or _DX9 may be defined
    #endif
    #pragma message("Including NiDX8Renderer in NiApplication")
    #include "NiDX8Select.h"
#elif defined(_DX9)
    #pragma message("Including NiDX9Renderer in NiApplication")
    #include "NiDX9Select.h"
#else
    #error NI ERROR:  Either _DX8 or _DX9 must be defined
#endif

NiApplication* NiApplication::ms_pkApplication = 0;

NiInstanceRef NiApplication::ms_pInstance = 0;
NiAcceleratorRef NiApplication::ms_pAccel = 0;
NiCommand* NiApplication::ms_pkCommand = 0;

char NiApplication::ms_acMediaPath[256] = "./../../Data/";
char NiApplication::ms_acTempMediaFilename[256];

//---------------------------------------------------------------------------
NiApplication::NiApplication(const char* pcWindowCaption, 
    unsigned int uiWidth, unsigned int uiHeight, unsigned int uiMenuID, 
    unsigned int uiNumStatusPanes, unsigned int uiBitDepth)
{
    m_pkAppWindow = new NiAppWindow(pcWindowCaption, uiWidth, uiHeight, 
        uiNumStatusPanes);

    m_uiMenuID = uiMenuID;
    m_uiBitDepth = uiBitDepth;

    // performance measurements (display in status pane 0 if enabled)
    m_fLastTime = -1.0f;
    m_fAccumTime = 0.0f;
    m_fCurrentTime = 0.0f;
    m_fDeltaTime = 0.0f;
    m_iClicks = 0;
    m_iTimer = 1;
    m_iMaxTimer = 30;
    m_fFrameRate = 0.0f;
    m_fLastFrameRateTime = 0.0f;
    m_iLastFrameRateClicks = 0;

    m_fMinFramePeriod = 1.0f / 100.0f;
    m_fLastFrame = 0.0f;

    // Renderer defaults, change these in the NiApplication-derived class
    // constructor from command line information or other.
    if (m_uiBitDepth == 0)
        m_bFullscreen = false;
    else
        m_bFullscreen = true;
    m_bStencil = false;
    m_bRendererDialog = true;
    m_bMultiThread = false;

    m_pkFrameRate = NULL;
    m_bFrameRateEnabled = false;

    // Set the renderer
    OSVERSIONINFO kInfo;
    kInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
    GetVersionEx(&kInfo);

    NiImageConverter::SetImageConverter(new NiDevImageConverter);
    NiTexture::SetMipmapByDefault(true);

    // the unique application instance
    ms_pkApplication = this;

    m_bRefRast = false;
    m_bSWVertex = false;
    m_bExclusiveMouse = false;
    m_bNVPerfHUD = false;
}
//---------------------------------------------------------------------------
NiApplication::~NiApplication()
{
    // Ensure image converter that was used during application is deleted now
    // to free any NiObject derived members contained in NiStreams of image
    // readers.  Otherwise NiApplication will claim object leaks.
    NiImageConverter::SetImageConverter(new NiImageConverter);

    delete ms_pkCommand;

    delete m_pkAppWindow;

    ms_pkApplication = 0;
    ms_pkCommand = 0;
}
//---------------------------------------------------------------------------
void NiApplication::SetCommandLine(char* pcCommandLine)
{
    if (pcCommandLine && strlen(pcCommandLine) > 0)
        ms_pkCommand = new NiCommand(pcCommandLine);
}
//---------------------------------------------------------------------------
void NiApplication::SetCommandLine(int iArgc, char** ppcArgv)
{
    ms_pkCommand = new NiCommand(iArgc, ppcArgv);
}
//---------------------------------------------------------------------------
void NiApplication::CommandSelectRenderer()
{
    // process renderer-specific command line options
    if (ms_pkCommand)
    {
        if (ms_pkCommand->Boolean("full"))
        {
            ms_pkApplication->m_bFullscreen = true;
            ms_pkApplication->m_bRendererDialog = false;
        }
        if (ms_pkCommand->Boolean("refrast"))
            ms_pkApplication->m_bRefRast = true;
        else if (ms_pkCommand->Boolean("swvertex"))
            ms_pkApplication->m_bSWVertex = true;

        if (ms_pkCommand->Boolean("nvperf"))
            ms_pkApplication->m_bNVPerfHUD = true;
    }
}
//---------------------------------------------------------------------------
bool NiApplication::CreateScene()
{
    m_spScene = new NiNode;
    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateCamera()
{
    m_spCamera = new NiCamera;
    assert(m_spCamera);
    NiFrustum kFrustum = NiFrustum(-0.25f, 0.25f, 0.1875f, -0.1875f,
        1.0f, 1000.0f);
    NiRect<float> kPort(0.0f, 1.0f, 1.0f, 0.0f);
    m_spCamera->SetViewFrustum(kFrustum);
    m_spCamera->SetViewPort(kPort);

    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateScreenSpaceCamera()
{
    // Do nothing by default - applications that require an
    // NiScreenSpaceCamera will need to make one themselves.
    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateRenderer()
{
    NiWindowRef pWnd;
    if (m_bFullscreen)
        pWnd = m_pkAppWindow->GetWindowReference();
    else
        pWnd = m_pkAppWindow->GetRenderWindowReference();

    char acErrorStr[512];

#if defined(_DX8)
    m_spRenderer = NiDX8Select::CreateRenderer(
        m_pkAppWindow->GetWindowReference(), 
        m_pkAppWindow->GetRenderWindowReference(), m_bRendererDialog, 
        m_uiBitDepth, m_pkAppWindow->GetWidth(), 
        m_pkAppWindow->GetHeight(), m_bStencil,
        m_bMultiThread, m_bRefRast, m_bSWVertex, m_bFullscreen);    
#else
    m_spRenderer = NiDX9Select::CreateRenderer(
        m_pkAppWindow->GetWindowReference(), 
        m_pkAppWindow->GetRenderWindowReference(), m_bRendererDialog, 
        m_uiBitDepth, m_pkAppWindow->GetWidth(), 
        m_pkAppWindow->GetHeight(), m_bStencil,
        m_bMultiThread, m_bRefRast, m_bSWVertex, m_bNVPerfHUD,
        m_bFullscreen);    
#endif

    if (m_spRenderer == NULL)
    {
#if defined(_DX8)
        strcpy(acErrorStr, "DX8 Renderer Creation Failed");
#else
        strcpy(acErrorStr, "DX9 Renderer Creation Failed");
#endif
        return false;
    }
    else
    {
        m_spRenderer->SetBackgroundColor(NiColor(0.5f, 0.5f, 0.5f));
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateInputSystem()
{
    // Create and initialize parameters for the input system
    NiInputSystem::CreateParams* pkParams = GetInputSystemCreateParams();

    // Create the input system
    m_spInputSystem = NiInputSystem::Create(pkParams);
    delete pkParams;
    if (!m_spInputSystem)
        return false;

    // The creation of the input system automatically starts an enumeration
    // of the devices. After creation, we need to wait for the enumeration
    // to complete. Other initialization could occur during this time, but
    // we are just going to stall here...
    bool bGotDevices = false;
    while (!bGotDevices)
    {
        NiInputErr eErr = m_spInputSystem->CheckEnumerationStatus();
        switch (eErr)
        {
        case NIIERR_ENUM_NOTRUNNING:
            assert(!"EnumerateDevices failed?");
            return false;
        case NIIERR_ENUM_FAILED:
            assert(!"CheckEnumerationStatus> FAILED!");
            return false;
        case NIIERR_ENUM_COMPLETE:
            bGotDevices = true;
            break;
        case NIIERR_ENUM_NOTCOMPLETE:
        default:
            break;
        }
    }

    // Open the mouse, keyboard, and the first game pad
    m_spInputSystem->OpenMouse();
    m_spInputSystem->OpenKeyboard();
    m_spInputSystem->OpenGamePad(0,0);

    return true;
}
//---------------------------------------------------------------------------
// This function is platform-specific...
// It is provided here to allow applications to setup the creation parameters
// for the input system to their liking, but still allow the NiApplication
// framework to create the input system.
//---------------------------------------------------------------------------
NiInputSystem::CreateParams* NiApplication::GetInputSystemCreateParams()
{
    NiDI8InputSystem::DI8CreateParams* pkParams = 
        new NiDI8InputSystem::DI8CreateParams();
    assert(pkParams);

    pkParams->SetRenderer(m_spRenderer);
    pkParams->SetKeyboardUsage(
        NiInputSystem::FOREGROUND | NiInputSystem::NONEXCLUSIVE);

    unsigned int uiMouseFlags = NiInputSystem::FOREGROUND;
    if (m_bExclusiveMouse)
    {
        uiMouseFlags |= NiInputSystem::EXCLUSIVE;
    }
    else
    {
        uiMouseFlags |= NiInputSystem::NONEXCLUSIVE;
    }

    pkParams->SetMouseUsage(uiMouseFlags);
    pkParams->SetGamePadCount(2);
    pkParams->SetAxisRange(-100, +100);
    pkParams->SetOwnerInstance(GetInstanceReference());
    pkParams->SetOwnerWindow(GetWindowReference());

    return pkParams;
}
//---------------------------------------------------------------------------
void NiApplication::ConfigureInputDevices()
{
    m_spInputSystem->ConfigureDevices();
}
//---------------------------------------------------------------------------
bool NiApplication::MeasureTime()
{
    // start performance measurements
    if (m_fLastTime == -1.0f)
    {
        m_fLastTime = NiGetCurrentTimeInSec();
        m_fAccumTime = 0.0f;
        m_iClicks = 0;
    }

    // measure time
    m_fCurrentTime = NiGetCurrentTimeInSec();
    m_fDeltaTime = m_fCurrentTime - m_fLastTime;
    if (m_fDeltaTime < 0.0f)
        m_fDeltaTime = 0.0f;
    m_fLastTime = m_fCurrentTime;
    m_fAccumTime += m_fDeltaTime;

    // frame rate limiter
    if (m_fAccumTime < (m_fLastFrame + m_fMinFramePeriod))
        return false;

    m_fLastFrame = m_fAccumTime;

    return true;
}
//---------------------------------------------------------------------------
void NiApplication::DrawFrameRate()
{
    if (--m_iTimer == 0)
    {
        if (m_fAccumTime > 0.0f)
        {
            if (m_fAccumTime > m_fLastFrameRateTime)
            {
                m_fFrameRate = (m_iClicks - m_iLastFrameRateClicks) / 
                    (m_fAccumTime - m_fLastFrameRateTime);
            }
        }
        else
        {
            m_fFrameRate = 0.0f;
        }

        char acMsg[32];
        sprintf(acMsg, "fps: %.1f", m_fFrameRate);

        unsigned int uiPane = 0;
        m_pkAppWindow->WriteToStatusWindow(uiPane, acMsg);
        
        m_iTimer = m_iMaxTimer;
        m_fLastFrameRateTime = m_fAccumTime;
        m_iLastFrameRateClicks = m_iClicks;
    }
}
//---------------------------------------------------------------------------
bool NiApplication::Initialize()
{
    if (!CreateCamera())
        return false;

    if (!CreateRenderer())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    if (!CreateInputSystem())
        return false;

    if (!CreateScene())
        return false;

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);
    m_spScene->Update(0.0f);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void NiApplication::Terminate()
{
    if (m_pkFrameRate)
    {
        m_pkFrameRate->Shutdown();
        delete m_pkFrameRate;
    }

    if (m_spCamera)
    {
        m_spCamera->SetScene(0);
        m_spCamera->SetRenderer(0);
    }

    if (m_spScreenSpaceCamera)
    {
        m_spScreenSpaceCamera->SetScene(0);
        m_spScreenSpaceCamera->SetRenderer(0);
        m_spScreenSpaceCamera = 0;
    }

    m_spInputSystem = 0;
    m_spScene = 0;
    m_spCamera = 0;
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
void NiApplication::CreateMenuBar()
{
}
//---------------------------------------------------------------------------
void NiApplication::EnableFrameRate(bool bEnable)
{
    assert (m_spScreenSpaceCamera != NULL ||
        !"Make sure NiApplication::CreateScreenSpaceCamera is overridden "
        "to create an NiScreenSpaceCamera!");
    if (m_pkFrameRate)
    {
        if (m_bFrameRateEnabled != bEnable)
        {
            if (bEnable)
                m_pkFrameRate->AddToCamera(m_spScreenSpaceCamera);
            else
                m_pkFrameRate->RemoveFromCamera(m_spScreenSpaceCamera);
        }
    }

    m_bFrameRateEnabled = bEnable;
}
//---------------------------------------------------------------------------
void NiApplication::HidePointer()
{
    ShowCursor(false);
}
//---------------------------------------------------------------------------
void NiApplication::ShowPointer()
{
    ShowCursor(true);
}
//---------------------------------------------------------------------------
void NiApplication::SetMediaPath(const char* pcPath)
{
    strncpy(ms_acMediaPath, pcPath, 256);
}
//---------------------------------------------------------------------------
const char* NiApplication::GetMediaPath()
{
    return ms_acMediaPath;
}
//---------------------------------------------------------------------------
const char* NiApplication::ConvertMediaFilename(const char* pcFilename)
{
    sprintf(ms_acTempMediaFilename, "%s%s", ms_acMediaPath, pcFilename);

    return ms_acTempMediaFilename;
}
//---------------------------------------------------------------------------
void NiApplication::UpdateInput()
{
    if (!m_spInputSystem)
    {
        return;
    }

    // If there are action maps defined the update with action maps
    // if not then just update all of the devices
    if (m_spInputSystem->GetMode() == NiInputSystem::MAPPED)
    {
        if (m_spInputSystem->UpdateActionMap() == NIIERR_DEVICELOST)
            m_spInputSystem->HandleDeviceChanges();
    }
    else
    {
        if (m_spInputSystem->UpdateAllDevices() == NIIERR_DEVICELOST)
            m_spInputSystem->HandleDeviceChanges();
    }
}
//---------------------------------------------------------------------------
void NiApplication::ProcessInput()
{
    // Minimally, we provide a way to quit if the NiApplication derived app 
    // does not override with it's own ProcessInput.
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }
        else if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_TAB))
        {
            // We have overriden Initialize so that we can configure our
            // input devices.
            ConfigureInputDevices();
        }
    }

    // Allow ANY gamepad to exit the app
    NiInputGamePad* pkGamePad;
    for (unsigned int uiPort = 0; uiPort < NiInputSystem::MAX_GAMEPADS; 
        uiPort++)
    {
        pkGamePad = m_spInputSystem->GetGamePad(uiPort);
        if (pkGamePad)
        {
            if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_START) &&
                pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
            {
                QuitApplication();
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiApplication::MainLoop()
{
    while (TRUE)
    {
        if (!Process())
            break;
    }
}
//---------------------------------------------------------------------------
void NiApplication::QuitApplication()
{
    PostMessage(GetAppWindow()->GetWindowReference(), WM_DESTROY, 0, 0);
}
//---------------------------------------------------------------------------
LRESULT CALLBACK NiApplication::WinProc(HWND hWnd, UINT uiMsg, 
    WPARAM wParam, LPARAM lParam)
{
    NiApplication* pkTheApp = NiApplication::ms_pkApplication;

    if (!pkTheApp)
        return DefWindowProc(hWnd, uiMsg, wParam, lParam);

    switch (uiMsg) 
    {
        case WM_DESTROY:
        {
            pkTheApp->OnWindowDestroy(NULL, false);
            PostQuitMessage(0);
            return 0;
        }
        case WM_SIZE:
        {
            int iWidth = int(LOWORD(lParam));
            int iHeight = int(HIWORD(lParam));
            unsigned int uiSizeType = (unsigned int)(wParam);
            if (pkTheApp->OnWindowResize(iWidth, iHeight, uiSizeType, NULL))
                return 0;
            break;
        }
        default:
        {
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            if (pkTheApp->OnDefault(&kEvent))
                return 0;
            break;
        }
    }

    return DefWindowProc(hWnd, uiMsg, wParam, lParam);
}
//---------------------------------------------------------------------------
// OnWindowResize() handles WM_SIZE
//   iWidth = width
//   iHeight = height
//   uiSizeType = fwSizeType
//   pWnd = unused
bool NiApplication::OnWindowResize(int iWidth, int iHeight, 
    unsigned int uiSizeType, NiWindowRef pWnd)
{
    m_pkAppWindow->SetParentWidth(iWidth);
    m_pkAppWindow->SetParentHeight(iHeight);

    // let application know of new client dimensions
    RECT kRect;
    unsigned int uiNumPanes = m_pkAppWindow->GetNumStatusPanes();
    if (uiNumPanes && m_pkAppWindow->GetStatusPanesExist())
    {
        // resize the status window
        HWND hStatusWnd = m_pkAppWindow->GetStatusWindowReference();

        WPARAM wParam = uiSizeType;
        LPARAM lParam = MAKELPARAM(iWidth, iHeight);
        SendMessage(hStatusWnd, WM_SIZE, wParam, lParam);

        // specify number of piPanes and repaint
        GetClientRect(m_pkAppWindow->GetWindowReference(), &kRect);
        int* piPanes = new int[uiNumPanes];
        for (unsigned int i = 0; i < uiNumPanes-1; i++)
            piPanes[i] = (i+1)*kRect.right/uiNumPanes;
        piPanes[uiNumPanes-1] = kRect.right;

        wParam = WPARAM(uiNumPanes);
        lParam = LPARAM(piPanes);
        SendMessage(hStatusWnd, SB_SETPARTS, wParam, lParam);

        wParam = 0;
        lParam = 0;
        SendMessage(hStatusWnd, WM_PAINT, wParam, lParam);

        delete [] piPanes;
    }

    HWND hRendWnd = m_pkAppWindow->GetRenderWindowReference();

    if (hRendWnd)
    {
        // resize the rendering window 
        RECT kMainRect;
        GetClientRect(GetWindowReference(), &kMainRect);
        int iClientWidth = kMainRect.right - kMainRect.left;
        int iClientHeight = kMainRect.bottom - kMainRect.top;

        // adjust the size to correct for a status window, if one exists
        if (m_pkAppWindow->GetStatusPanesExist())
        {
            RECT kStatusRect;
            GetWindowRect(m_pkAppWindow->GetStatusWindowReference(), 
                &kStatusRect);

            iClientHeight -= kStatusRect.bottom - kStatusRect.top;
        }

        MoveWindow(hRendWnd, 0, 0, iClientWidth, iClientHeight, FALSE);

        // redraw the status window
        if (m_pkAppWindow->GetStatusPanesExist())
        {
            SendMessage(m_pkAppWindow->GetStatusWindowReference(), WM_PAINT, 
                0, 0);
        }

        // get the new size of the rendering window
        GetWindowRect(hRendWnd, &kRect);
        m_pkAppWindow->SetWidth(kRect.right - kRect.left);
        m_pkAppWindow->SetHeight(kRect.bottom - kRect.top);
    }

    return true;
}
//---------------------------------------------------------------------------
// OnWindowDestroy() handles WM_DESTROY
//   pWnd = unused
//   bOption = unused
bool NiApplication::OnWindowDestroy(NiWindowRef pWnd, bool bOption)
{
    return false;
}
//---------------------------------------------------------------------------
// Check message loop, which in turn processes input and system calls.
// returns true to continue, false to exit
bool NiApplication::Process()
{
    MSG kMsg;
    if (PeekMessage(&kMsg, NULL, 0, 0, PM_REMOVE))
    {
        if (kMsg.message == WM_QUIT)
            return false;
        
        if (!TranslateAccelerator(NiApplication::ms_pkApplication->
            GetAppWindow()->GetWindowReference(), 
            NiApplication::ms_pkApplication->GetAcceleratorReference(), 
            &kMsg))
        {
            TranslateMessage(&kMsg);
            DispatchMessage(&kMsg);
        }
    }
    else
    {
        NiApplication::ms_pkApplication->OnIdle();
    }

    return true;
}

//---------------------------------------------------------------------------
// default message processing
bool NiApplication::OnDefault(NiEventRef pEventRecord)
{
    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// idle processing
//---------------------------------------------------------------------------
void NiApplication::OnIdle(void)
{
    // MeasureTime returns false if the frame rate is over the pre-set limit
    if (!MeasureTime())
        return;

    // Always update the input system
    UpdateInput();
    // Always handle User Input
    ProcessInput();

    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample();
        m_pkFrameRate->Update();
    }

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    if (m_spScreenSpaceCamera)
        m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();

    if (m_pkAppWindow->GetStatusPanesExist() && 
        m_pkAppWindow->GetNumStatusPanes())
    {
        DrawFrameRate();
    }

    m_iClicks++;
}
//---------------------------------------------------------------------------
