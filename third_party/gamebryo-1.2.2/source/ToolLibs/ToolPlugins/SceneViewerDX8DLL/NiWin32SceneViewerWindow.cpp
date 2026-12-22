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
#include "NiWin32SceneViewerWindow.h"

#include "NiSharedDataList.h"
#include "NiFramework.h"
#include "NiSceneGraphSharedData.h"

#include <NiOS.h>
#include "NiSVDX8Select.h"
#include <NiDX8Renderer.h>
#include <NiD3DShaderFactory.h>
#include <NiSystem.h>
#include "NiSceneMouse.h"
#include "NiSceneGamePad.h"
#include "NiSceneKeyboard.h"
#include <NiTList.h>
#define WM_MOUSEWHEEL                   0x020A

NiInstanceRef NiSceneViewerWindow::ms_pkInstance = 0;
NiAcceleratorRef NiSceneViewerWindow::ms_pkAccel = 0;
char* NiWin32SceneViewerWindow::ms_pcWindowClassName = NULL;
bool NiWin32SceneViewerWindow::ms_bDirect3DCreated = false;

//---------------------------------------------------------------------------
NiSceneViewerWindow* NiWin32SceneViewerWindow::Create(unsigned int uiWidth, 
    unsigned int uiHeight)
{
    NiWin32SceneViewerWindow* pkRetWindow =  new NiWin32SceneViewerWindow(
        "SceneViewerDX8", uiWidth , uiHeight, 0, 0);
    return pkRetWindow;
}
//---------------------------------------------------------------------------
NiWin32SceneViewerWindow::NiWin32SceneViewerWindow(
    const char* pcWindowCaption,  // caption of window
    unsigned int uiWidth,         // client window width
    unsigned int uiHeight,        // client window height
    unsigned int uiMenuID,        // menu resource ID
    unsigned int uiNumStatusPanes,// number of panes in status window
    unsigned int uiBitDepth,      // kColor depth of screen
    long ulWindowStyle)           // client window style
{
    // text for window caption
    m_pkSceneViewer = NULL;

    if (ms_pcWindowClassName == NULL)
    {
        ms_pcWindowClassName = new char[256];
        strcpy(ms_pcWindowClassName, "SceneViewerDX8");
    }

    if (pcWindowCaption && pcWindowCaption[0])
    {
        m_pcWindowCaption = new char[strlen(pcWindowCaption)+1];
        strcpy(m_pcWindowCaption, pcWindowCaption);
    }
    else
    {
        m_pcWindowCaption = new char[strlen(ms_pcWindowClassName)+1];
        strcpy(m_pcWindowCaption, ms_pcWindowClassName);
    }

    // window references
    m_pkWnd = 0;
    m_pkRenderWnd = 0;
    
    // client window dimensions
    m_uiWidth = m_uiParentWidth = uiWidth;
    m_uiHeight = m_uiParentHeight = uiHeight;

    // client window style
    m_ulWindowStyle = ulWindowStyle;

    m_uiBitDepth = uiBitDepth;

    // Renderer defaults, change these in the NiWin32SceneViewerWindow-derived
    // class constructor from command line information or other.
    if (m_uiBitDepth == 0)
        m_bFullscreen = false;
    else
        m_bFullscreen = true;
    m_bHardware = true;
    m_bStencil = false;
    m_bMultitexture = true;
    m_bRendererDialog = false;
    m_kBackground = NiColor::BLACK;
    m_spDefaultCamNode = NULL;

    // Set the renderer
    OSVERSIONINFO kInfo;
    kInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
    GetVersionEx(&kInfo);

    m_eRenderer = NI_DX8;

    NiImageConverter::SetImageConverter(new NiDevImageConverter);
    NiTexture::SetMipmapByDefault(true);
    
    // Set up input device(s)
    m_pkKeyboard = NULL;
    m_pkMouse = NULL;
    m_pkGamePad = NULL;
    m_pkKeyboard = new NiSceneKeyboard;
    m_pkMouse = new NiSceneMouse;
    m_pkMouse->SetKeyboard(m_pkKeyboard);
    m_pkMouse->SetFullscreenMode(m_bFullscreen);

    m_pkSceneEventHandler = new NiSceneEventHandler();
    m_pkSceneEventHandler->SetKeyboard(m_pkKeyboard);
    m_pkSceneEventHandler->SetMouse(m_pkMouse);
    m_pkSceneEventHandler->SetGamePad(m_pkGamePad);

    // the unique application instance
    m_uiMenuID = 0;
    m_bIsAlive = false;
}
//---------------------------------------------------------------------------
NiWin32SceneViewerWindow::~NiWin32SceneViewerWindow()
{
    // Ensure image converter that was used during application is deleted now
    // to free any NiObject derived members contained in NiStreams of image
    // readers.  Otherwise NiWin32SceneViewerWindow will claim object leaks.
    NiImageConverter::SetImageConverter(NULL);
    NiOverdrawIndicatorCommand::CleanUp();
    if (m_pkKeyboard)
        delete m_pkKeyboard;
    if (m_pkMouse)
        delete m_pkMouse;
    if (m_pkGamePad)
        delete m_pkGamePad;
    m_pkGamePad = NULL;
    m_pkMouse = NULL;
    m_pkKeyboard = NULL;
    
    if (m_spCamera != NULL)
        m_spCamera->SetScene(NULL);
    delete m_pkSceneViewer;
    m_pkSceneViewer = NULL;
    delete m_pkSceneEventHandler;
    m_pkSceneEventHandler = NULL;

    delete m_pcWindowCaption;
    m_pcWindowCaption = NULL;
    m_spDefaultCamNode = NULL;

    m_spScene = NULL;
    m_spCamera = NULL;

//    NiShaderFactory::ReleaseAllShaders();

    m_spRenderer = NULL;
    m_bIsAlive = false;
    delete ms_pcWindowClassName;
    ms_pcWindowClassName = NULL;
}
//---------------------------------------------------------------------------
NiWindowRef NiWin32SceneViewerWindow::CreateMainWindow(
    int iWinMode, NiWindowRef hWnd)
{
    NiWindowRef pkWnd = NULL;
    // require the renderer window to have the specified client area
    RECT kRect = { 0, 0, GetWidth(), GetHeight() };
    AdjustWindowRect(&kRect, GetWindowStyle(), GetMenuID());

    unsigned int uiFlags = WS_CHILD;

    // Create window
    if (hWnd != NULL)
    {
        pkWnd = hWnd;
        uiFlags |= WS_VISIBLE;
        SetWindowReference(pkWnd);
        SetRenderWindowReference(pkWnd);
        AddSceneViewerWindow(GetWindowReference(), this);
        AddSceneViewerWindow(GetRenderWindowReference(), this);
        ShowWindow(GetWindowReference(), iWinMode);
        UpdateWindow(GetWindowReference());
        return pkWnd;
    }
    else if (GetFullscreen())
    {
        // Create window
        pkWnd = CreateWindow
        (
            GetWindowClassName(), 
            GetWindowCaption(),         
            WS_POPUP,       
            0,                      // initial x position
            0,                      // initial y position
            kRect.right - kRect.left, // initial width
            kRect.bottom - kRect.top, // initial height
            hWnd,                   // parent window handle
            NULL,                   // window menu handle
            GetInstanceReference(), // program instance handle
            NULL                    // creation parameters
       );
    }
    else
    {
        uiFlags |= WS_VISIBLE;

        pkWnd = CreateWindow
        (
            GetWindowClassName(), 
            GetWindowCaption(),         
            GetWindowStyle(),       
            0,                      // initial x position
            0,                      // initial y position
            kRect.right - kRect.left, // initial width
            kRect.bottom - kRect.top, // initial height
            hWnd,                   // parent window handle
            NULL,                   // window menu handle
            GetInstanceReference(), // program instance handle
            NULL                    // creation parameters
       );
    }
    SetWindowReference(pkWnd);

    // Create render window
    NiWindowRef pkRenderWnd = CreateWindow
    (
        GetWindowClassName(), 
        NULL, 
        uiFlags, 
        0,                      // initial x position
        0,                      // initial y position
        GetWidth(),             // initial width
        GetHeight(),            // initial height
        pkWnd,                   // parent window handle
        NULL,                   // window menu handle
        GetInstanceReference(), // program instance handle
        NULL                    // creation parameters
   );

    SetRenderWindowReference(pkRenderWnd);
    AddSceneViewerWindow(GetWindowReference(), this);
    AddSceneViewerWindow(GetRenderWindowReference(), this);
    ShowWindow(GetWindowReference(), iWinMode);
    UpdateWindow(GetWindowReference());

    return pkWnd;
}
//---------------------------------------------------------------------------
LRESULT CALLBACK NiWin32SceneViewerWindow::WinProc(HWND hWnd, UINT uiMsg, 
    WPARAM wParam, LPARAM lParam)
{
    NiWin32SceneViewerWindow* pkTheApp = GetSceneViewerWindow(hWnd);

    if (!pkTheApp)
        return DefWindowProc(hWnd, uiMsg, wParam, lParam);

    switch (uiMsg) 
    {
        case WM_CREATE:
        {
            LPCREATESTRUCT lpCS = LPCREATESTRUCT(lParam);
            if (pkTheApp->OnWindowCreate(lpCS))
                return 0;
            else
                return -1;
        }
        case WM_DESTROY:
        {
            pkTheApp->OnWindowDestroy(NULL, false);
            return 0;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT kPS;
            HDC hDC = BeginPaint(hWnd, &kPS);
            if (pkTheApp->OnWindowDraw(hDC))
            {
                EndPaint(hWnd, &kPS);
                return 0;
            }
            EndPaint(hWnd, &kPS);
            break;
        }
        case WM_ERASEBKGND:
        {
            HDC hDC = HDC(hWnd);
            if (pkTheApp->OnWindowErase(hDC))
                return 0;
            break;
        }
        case WM_MOVE:
        {
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);

            if (pkTheApp->OnWindowMove(lpPosition->x, lpPosition->y, hWnd))
            {
                delete lpPosition;
                return 0;
            }
            delete lpPosition;
            break;
        }
        case WM_SIZE:
        {
            int iWidth = int(LOWORD(lParam));
            int iHeight = int(HIWORD(lParam));
            unsigned int uiSizeType = (unsigned int)(wParam);
            DefWindowProc(hWnd, uiMsg, wParam, lParam);
            if (pkTheApp->OnWindowResize(iWidth, iHeight, uiSizeType, hWnd))
                return 0;
            break;
        }
        case WM_COMMAND:
        {
            WORD wNotifyCode = HIWORD(wParam);
            WORD wID = LOWORD(wParam);
            HWND hWndCtl = HWND(lParam);
            if (pkTheApp->OnCommand(wNotifyCode, wID, hWndCtl))
                return 0;
            break;
        }
        case WM_SYSCHAR:
        {
            NiSceneKeyboard* pkKeyboard = pkTheApp->GetKeyboard();
            unsigned char ucCharCode = unsigned char(wParam);
            if (iscntrl(ucCharCode))
            {
                ucCharCode = (unsigned char)pkKeyboard->
                    NiTranslateKeyCode(ucCharCode);
            }
            long m_lModifiers = pkKeyboard->GetModifiers();
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            break;
        }
        case WM_SYSKEYDOWN:
        {
            NiSceneKeyboard* pkKeyboard = pkTheApp->GetKeyboard();
            NiSceneKeyboard::KeyCode eNiCharCode = 
                pkKeyboard->NiTranslateKeyCode(unsigned char(wParam));
            pkKeyboard->RecordKeyPress(eNiCharCode);
           break;
        }
        case WM_SYSKEYUP:
        {
            NiSceneKeyboard* pkKeyboard = pkTheApp->GetKeyboard();
            NiSceneKeyboard::KeyCode eNiCharCode = 
                pkKeyboard->NiTranslateKeyCode(unsigned char(wParam));
            pkKeyboard->RecordKeyRelease(eNiCharCode);
            break;
        }
        case WM_CHAR:
        {
            break;
        }
        case WM_KEYDOWN:
        {
            NiSceneKeyboard* pkKeyboard = pkTheApp->GetKeyboard();
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            NiSceneKeyboard::KeyCode eNiCharCode = 
                pkKeyboard->NiTranslateKeyCode(unsigned char(wParam));
            pkKeyboard->RecordKeyPress(eNiCharCode);
            break;
        }
        case WM_KEYUP:
        {
            if (wParam == VK_ESCAPE)
                SendMessage(hWnd,WM_CLOSE, 0, 0);
            NiSceneKeyboard* pkKeyboard = pkTheApp->GetKeyboard();
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            
            NiSceneKeyboard::KeyCode eNiCharCode = 
                pkKeyboard->NiTranslateKeyCode(unsigned char(wParam));
            
            pkKeyboard->RecordKeyRelease(eNiCharCode);
            break;
        }
        case WM_LBUTTONDOWN:
        {
            SetCapture(hWnd);
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            pkMouse->RecordButtonPress(NiSceneMouse::SCENEMOUSE_LBUTTON);
            /*long m_lModifiers = pkMouse->GetModifiers((unsigned int)wParam);
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            m_lModifiers |= ((long)(pkTheApp->GetMouseModifiers(&kEvent)));

            if (pkTheApp->OnMousePress(lpPosition->x, lpPosition->y, 
                NiSceneMouse::MOUSE_LBUTTON, m_lModifiers))
            {
                delete lpPosition;
                return 0;
            }
            else 
                delete lpPosition;
            */
            delete lpPosition;
            break;
        }
        case WM_LBUTTONUP:
        {
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            
//            long m_lModifiers = pkMouse->GetModifiers((unsigned int)wParam);
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
//            m_lModifiers |= ((long)(pkTheApp->GetMouseModifiers(&kEvent)));
            ReleaseCapture();
            pkMouse->RecordButtonRelease(NiSceneMouse::SCENEMOUSE_LBUTTON);
/*            if (pkTheApp->OnMouseRelease(lpPosition->x, lpPosition->y,
                NiSceneMouse::MOUSE_LBUTTON, m_lModifiers))
            {
                delete lpPosition;
                return 0;
            }
            else 
                delete lpPosition;
            */
            delete lpPosition;
            break;
        }
        case WM_RBUTTONDOWN:
        {
            SetCapture(hWnd);
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            pkMouse->RecordButtonPress(NiSceneMouse::SCENEMOUSE_RBUTTON);

            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            delete lpPosition;
            break;
        }
        case WM_RBUTTONUP:
        {
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            ReleaseCapture();
            pkMouse->RecordButtonRelease(NiSceneMouse::SCENEMOUSE_RBUTTON);
            delete lpPosition;
            break;
        }
        case WM_MBUTTONDOWN:
        {
            SetCapture(hWnd);
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            pkMouse->RecordButtonPress(NiSceneMouse::SCENEMOUSE_MBUTTON);
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            delete lpPosition;
            break;
        }
        case WM_MBUTTONUP:
        {
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            ClientToScreen(hWnd, lpPosition);
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            ReleaseCapture();
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
            pkMouse->RecordButtonRelease(NiSceneMouse::SCENEMOUSE_MBUTTON);
            delete lpPosition;
            break;
        }
        case WM_MOUSEMOVE:
        {
            LPPOINT lpPosition = new POINT;
            lpPosition->x = SHORT(lParam);
            lpPosition->y = LONG(lParam) >> 16;
            int iX = lpPosition->x;
            int iY = lpPosition->y;
            ClientToScreen(hWnd, lpPosition);
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};

            /*char* pcLine = new char[256];
            sprintf(pcLine, "(%d, %d)\n", lpPosition->x, lpPosition->y);
            NiOutputDebugString(pcLine);
            delete pcLine;
            */
            pkTheApp->GetMouse()->RecordMouseMove(lpPosition->x, lpPosition->y);
            //Determine if any buttons are currently down
            //If not, we need to reset the last positions of the mouse when
            //we come close to crossing the window borders
            if (GetCapture() != hWnd)
            {
                if (pkTheApp->IsCloseToWindowBorder(iX, iY))
                {
                    pkTheApp->GetMouse()->ResetPreviousMouseLocation();
                }
            }
            
            delete lpPosition;
            break;
        }
        case WM_MOUSEWHEEL:
        {
            short zDelta = (short) HIWORD(wParam);    // wheel rotation
            NiSceneMouse* pkMouse = pkTheApp->GetMouse();
            pkMouse->RecordWheelMoved(zDelta);
            NiEventRecord kEvent = {hWnd, uiMsg, wParam, lParam};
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

//---------------------------------------------------------------------------
// window painting
//---------------------------------------------------------------------------
// OnWindowDraw()
// Handles WM_PAINT events
//    pDrawContext = HDC
bool NiWin32SceneViewerWindow::OnWindowDraw(NiContextRef hDC)
{
    return false;
}
//---------------------------------------------------------------------------

// OnWindowErase()
// Handles WM_ERASEBKGND events
//    pDrawContext = HDC
bool NiWin32SceneViewerWindow::OnWindowErase(NiContextRef hDC)
{
    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// window maintenance
//---------------------------------------------------------------------------
// OnWindowCreate()
// Handles WM_CREATE events
//   pCreateStruceRef = LPCREATESTRUCT lpCS
bool NiWin32SceneViewerWindow::OnWindowCreate(
    NiCreateStructRef pCreateStructRef)
{
    return true;
}
//---------------------------------------------------------------------------

// OnWindowResize()
// Handles WM_SIZE
//   iWidth = width
//   iHeight = height
//   uiSizeType = fwSizeType
//   pkWnd = unused
bool NiWin32SceneViewerWindow::OnWindowResize(int iWidth, int iHeight, 
    unsigned int uiSizeType, NiWindowRef pkWnd)
{
    SetParentWidth(iWidth);
    SetParentHeight(iHeight);

    // let application know of new client dimensions
    HWND hRendWnd = GetRenderWindowReference();

    if (hRendWnd)
    {
        SetWidth(iWidth);
        SetHeight(iHeight);

        switch (m_eRenderer)
        {
            case NI_DX8:
            {
                if (m_pkSceneViewer)
                    m_pkSceneViewer->Lock(NiSceneViewer::RENDERER_LOCK);
                NiOutputDebugString("BEGIN Recreating Renderer\n");

                NiSVDX8Select::ReCreateRenderer(m_spRenderer,
                    GetWindowReference(), GetRenderWindowReference(), 
                    m_uiBitDepth, GetWidth(), GetHeight(), m_bStencil, 
                    m_bMultitexture, m_bHardware, m_bFullscreen);
                if (m_pkSceneViewer)
                {
                    unsigned int uiCam = m_pkSceneViewer->GetCurrentCameraID();

                    for (unsigned int ui = 0; 
                        ui < m_pkSceneViewer->GetCameraCount(); ui++)
                    {
                        NiCamera* pkCamera = m_pkSceneViewer->GetCamera(ui);
                        CalcCameraFrustum(pkCamera);
                    }
                    m_pkSceneViewer->SelectCamera(uiCam);
                }
                NiOutputDebugString("END Rencreating renderer\n");

                if (m_pkSceneViewer)
                    m_pkSceneViewer->Unlock(NiSceneViewer::RENDERER_LOCK);
            }
            break;
        }
    }

    return true;
}
//---------------------------------------------------------------------------

// OnWindowDestroy()
// Handles WM_DESTROY
//   pkWnd = unused
//   bOption = unused
bool NiWin32SceneViewerWindow::OnWindowDestroy(NiWindowRef pkWnd, bool bOption)
{
    // In order to clean up after itself properly, the OpenGL renderer must
    // be destroyed before its window is destroyed.
    m_bIsAlive = false;
    return true;
}
//---------------------------------------------------------------------------

// OnWindowMove()
// Handles WM_MOVE
//   iXPos = X dist
//   iYPos = Y dist
//   pkWnd = unused
bool NiWin32SceneViewerWindow::OnWindowMove(int iXPos, int iYPos, 
    NiWindowRef pkWnd)
{
    /*LPRECT lpRect = new RECT;
    GetWindowRect(pkWnd, lpRect);
    iXPos = (lpRect->left + lpRect->right)/2;
    iYPos = (lpRect->top + lpRect->bottom)/2;*/
    iXPos = GetParentWidth()/2 + iXPos;
    iYPos = GetParentHeight()/2 + iYPos;
    if (m_pkSceneEventHandler && m_pkSceneEventHandler->GetUI())
        m_pkSceneEventHandler->GetUI()->SetViewportCenter(iXPos,iYPos);
    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// system and input processing
//---------------------------------------------------------------------------
//  Process()
//  Checks message loop, which in turn processes input and system calls
//  Returns true to continue, false to exit
bool NiWin32SceneViewerWindow::Process(long* plRetVal)
{
    MSG kMsg;
    kMsg.wParam = 0;
    if (!m_bIsAlive)
        return false;
    if (PeekMessage(&kMsg, NULL, 0, 0, PM_REMOVE))
    {
        if (kMsg.message == WM_QUIT || kMsg.message == WM_DESTROY)
            return false;
        
        if (!TranslateAccelerator(GetWindowReference(), 
            GetAcceleratorReference(), &kMsg))
        {
            TranslateMessage(&kMsg);
            DispatchMessage(&kMsg);
        }
    }
    else
    {
        OnIdle();
    }
    *plRetVal = kMsg.wParam;
    return true;
}

//---------------------------------------------------------------------------
// default processing
//---------------------------------------------------------------------------
// OnDefault()
// Handles all other events
//   pEventRecord = event record
bool NiWin32SceneViewerWindow::OnDefault(NiEventRef pEventRecord)
{
    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// idle processing
//---------------------------------------------------------------------------
// OnIdle()
// Handles idle time
void NiWin32SceneViewerWindow::OnIdle(void)
{
    m_pkSceneViewer->MainLoop();
}
//---------------------------------------------------------------------------
long NiWin32SceneViewerWindow::MainLoopTick()
{
    long lResult = NiSceneViewerWindow::MainLoopTick();
    return lResult;
}
//---------------------------------------------------------------------------
bool NiWin32SceneViewerWindow::CreateRenderer()
{
    // The application calls SetRenderer to get appropriate renderer.  The
    // default value is NI_DX8.

    char acErrorStr[512];

    m_spRenderer = NULL;

    if (m_eRenderer == NI_DX8)
    {
        ms_bDirect3DCreated = true;

        m_spRenderer = NiSVDX8Select::CreateRenderer(
            GetWindowReference(), 
            GetRenderWindowReference(), m_bRendererDialog, 
            m_uiBitDepth, GetWidth(), 
            GetHeight(), m_bStencil, m_bMultitexture, 
            m_bHardware, m_bFullscreen);

        if (m_spRenderer)
        {
            if (m_spRenderer->GetFlags() & NiRenderer::CAPS_HARDWARE)
                m_bHardware = true;
            else
                m_bHardware = false;
        }
    }
    else
    {
        sprintf(acErrorStr, "Invalid renderer m_eType: %#x", m_eRenderer);
        m_spRenderer = 0;
    }

    if (!m_spRenderer)
    {
        NiMessageBox("The Renderer was not created!\n"
            "Your hardware may be incompatible with this mode.", 
            "Renderer Creation Failure");
        DestroyWindow(GetWindowReference());
        return false;
    }

    m_spRenderer->SetBackgroundColor(m_kBackground);
    m_spRenderer->SetSorter(new NiAlphaAccumulator());
    NiD3DShaderFactory* pkFactory = (NiD3DShaderFactory*)
        NiD3DShaderFactory::GetInstance();
    assert(pkFactory);
    pkFactory->SetRenderer(NiSmartPointerCast(NiD3DRenderer, m_spRenderer));

    return true;
}
//---------------------------------------------------------------------------
void NiWin32SceneViewerWindow::InitializeGamePad()
{
    m_pkGamePad = new NiSceneGamePad(GetInstanceReference(),
        GetWindowReference(),0,0,true);

    unsigned int uiButtonCount = 10, uiJoyStickCount = 2, uiAxisCount = 4;
    if (m_pkGamePad->Open(GetInstanceReference(), GetWindowReference(),
        NiSceneGamePad::ANALOG_VALUE_LOW, NiSceneGamePad::ANALOG_VALUE_HIGH,
        45,  // Set in InitializeGamePadMappings().
        uiButtonCount, uiJoyStickCount, uiAxisCount))
    {
        m_pkSceneEventHandler->SetGamePad(m_pkGamePad);
    }
}
//---------------------------------------------------------------------------
bool NiWin32SceneViewerWindow::IsCloseToWindowBorder(int iX, int iY)
{
    bool bReturn = false;
    if (iX < 20 || iX > (int)(m_uiWidth) - 20 ||
        iY < 20 || iY > (int)(m_uiHeight) - 20)
    {
        bReturn = true;
    }

    int b = (int) bReturn;
    char* pcLine = new char[256];
    sprintf(pcLine,"(%d,%d) = %d\n", iX, iY, b);
//    NiOutputDebugString(pcLine);
    delete pcLine;
    return bReturn;
}
//---------------------------------------------------------------------------
void AddSceneViewerWindow(NiWindowRef hWnd, NiWin32SceneViewerWindow* pkWindow)
{
    SetWindowLong(hWnd, GWL_USERDATA, (long) pkWindow);
}
//---------------------------------------------------------------------------
bool NiWin32SceneViewerWindow::Terminate()
{
    if (m_pkGamePad != NULL)
        m_pkGamePad->Close();

    return true;
}
//---------------------------------------------------------------------------
