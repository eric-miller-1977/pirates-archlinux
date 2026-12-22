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

// NifRenderView.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NifRenderView.h"
#include "NifDoc.h"
#include "NifRenderViewUICommand.h"
#include "NifRenderViewCommands.h"
#include "NifUserPreferences.h"
#include "NifRenderViewSelectionState.h"
#include "NifRenderViewCameraTranslationState.h"
#include "NifRenderViewCameraTumbleState.h"
#include "NifRenderViewCameraRotateState.h"
#include "NifRenderViewCameraZoomState.h"
#include "NifRenderViewKFMState.h"
#include "NiScreenConsole.h"
#include "NifCameraList.h"
#include "NifRenderViewUIManager.h"
#include "NiShaderHelpers.h"
#include "NifRenderViewCollisionLabTranslationState.h"
#include <NiShaderToolkit.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CNifRenderView
//---------------------------------------------------------------------------
IMPLEMENT_DYNCREATE(CNifRenderView, CView)
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CNifRenderView, CView)
    //{{AFX_MSG_MAP(CNifRenderView)
    ON_WM_RBUTTONDBLCLK()
    ON_WM_RBUTTONDOWN()
    ON_WM_RBUTTONUP()
    ON_WM_MOUSEWHEEL()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_KEYUP()
    ON_WM_KEYDOWN()
    ON_WM_SIZE()
    ON_WM_SYSKEYUP()
    ON_WM_SYSKEYDOWN()
    ON_WM_DESTROY()
    ON_COMMAND_RANGE(ID_CAMERA_BEGIN, ID_CAMERA_END, OnCameraMenuSelection)
    ON_COMMAND(ID_CAMERA_NEXT, OnCameraNext)
    ON_COMMAND(ID_CAMERA_PREVIOUS, OnCameraPrevious)
    ON_COMMAND(ID_CAMERA_ROTATE, OnCameraRotate)
    ON_COMMAND(ID_CAMERA_TRANSLATE, OnCameraTranslate)
    ON_COMMAND(ID_CAMERA_TUMBLE, OnCameraTumble)
    ON_COMMAND(ID_COLLISION_LAB_TRANSLATE, OnCollisionLabTranslate)
    ON_COMMAND(ID_ZOOM_EXTENTS_ALL, OnZoomExtentsAll)
    ON_COMMAND(ID_CAMERA_RESET, OnCameraReset)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_ROTATE, OnUpdateCameraRotate)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_TRANSLATE, OnUpdateCameraTranslate)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_TUMBLE, OnUpdateCameraTumble)
    ON_UPDATE_COMMAND_UI(ID_COLLISION_LAB_TRANSLATE, OnUpdateCollisionLabTranslate)
    ON_COMMAND(ID_KFM_INTERACT, OnKFMInteract)
    ON_UPDATE_COMMAND_UI(ID_KFM_INTERACT, OnUpdateKFMInteract)
    ON_COMMAND(ID_OVERDRAW, OnOverdraw)
    ON_UPDATE_COMMAND_UI(ID_OVERDRAW, OnUpdateOverdraw)
    ON_COMMAND(ID_WIREFRAME, OnWireframe)
    ON_UPDATE_COMMAND_UI(ID_WIREFRAME, OnUpdateWireframe)
    ON_WM_KILLFOCUS()
    ON_COMMAND(ID_KFM_ORBIT_CAM, OnKFMOrbitCam)
    ON_UPDATE_COMMAND_UI(ID_KFM_ORBIT_CAM, OnUpdateKFMOrbitCam)
    ON_COMMAND(ID_KFM_FREE_CAM, OnKFMFreeCam)
    ON_UPDATE_COMMAND_UI(ID_KFM_FREE_CAM, OnUpdateKFMFreeCam)
    ON_COMMAND(ID_KFM_KEYSTROKES, OnKFMKeystrokes)
    ON_UPDATE_COMMAND_UI(ID_KFM_KEYSTROKES, OnUpdateKFMKeystrokes)
    ON_WM_SETFOCUS()
    ON_COMMAND(ID_CAMERA_ZOOM, OnCameraZoom)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_ZOOM, OnUpdateCameraZoom)
    ON_COMMAND(ID_XAXIS_CONSTRAINT, OnXaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_XAXIS_CONSTRAINT, OnUpdateXaxisConstraint)
    ON_COMMAND(ID_XZAXIS_CONSTRAINT, OnXzaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_XZAXIS_CONSTRAINT, OnUpdateXzaxisConstraint)
    ON_COMMAND(ID_YAXIS_CONSTRAINT, OnYaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_YAXIS_CONSTRAINT, OnUpdateYaxisConstraint)
    ON_COMMAND(ID_ZAXIS_CONSTRAINT, OnZaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_ZAXIS_CONSTRAINT, OnUpdateZaxisConstraint)
    ON_COMMAND(ID_XYAXIS_CONSTRAINT, OnXyaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_XYAXIS_CONSTRAINT, OnUpdateXyaxisConstraint)
    ON_COMMAND(ID_YZAXIS_CONSTRAINT, OnYzaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_YZAXIS_CONSTRAINT, OnUpdateYzaxisConstraint)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_NEXT, OnUpdateCameraNext)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_PREVIOUS, OnUpdateCameraPrevious)
    ON_UPDATE_COMMAND_UI(ID_CAMERA_RESET, OnUpdateCameraReset)
    ON_UPDATE_COMMAND_UI(ID_ZOOM_EXTENTS_ALL, OnUpdateZoomExtentsAll)
    ON_COMMAND(ID_OBJECT_SELECTION, OnObjectSelection)
    ON_UPDATE_COMMAND_UI(ID_OBJECT_SELECTION, OnUpdateObjectSelection)
    ON_COMMAND(ID_LODDOWN_BUTTON, OnLoddownButton)
    ON_UPDATE_COMMAND_UI(ID_LODOVERRIDE_BUTTON, OnUpdateLodoverrideButton)
    ON_COMMAND(ID_LODOVERRIDE_BUTTON, OnLodoverrideButton)
    ON_COMMAND(ID_LODUP_BUTTON, OnLodupButton)
    ON_UPDATE_COMMAND_UI(ID_LODDOWN_BUTTON, OnUpdateLoddownButton)
    ON_UPDATE_COMMAND_UI(ID_LODUP_BUTTON, OnUpdateLodupButton)
    //}}AFX_MSG_MAP
    ON_COMMAND(ID_RELOAD_SHADERS, OnReloadShaders)
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CNifRenderView construction/destruction
//---------------------------------------------------------------------------
CNifRenderView::CNifRenderView()
{
    // TODO: add construction code here
    NiImageConverter::SetImageConverter(new NiDevImageConverter);
    m_hThread = NULL;
    m_bSceneChanged = true;
    m_bBackgroundColorChanged = true;
    m_spCamera = NULL;
    m_spRenderer = NULL;
    m_bRendererCreationFailed = false;
    m_bNeedRecreateRenderer = false;
    m_bWasFullscreen = false;
    m_bIsFullscreen = false;
    m_hTopLevelHwnd = NULL;
    m_pkUIManager = new CNifRenderViewUIManager(this);
    m_kCameraIndex.uiCameraIndex = 0;
    m_kCameraIndex.uiRootIndex = 0;
    m_bNewDocument = false;
    m_eCurrentUIMode = CAMERA_TRANSLATE;
    m_bOverdraw = false;
    m_bWireframe = false;
    m_bOrbitCamera = true;
    m_spScreenConsole = NULL;
    m_pkCameraMenu = NULL;
    m_hMenu = NULL;
    m_uiSleepTime = 0;
    m_fLastTime = -1.0f;
}
//---------------------------------------------------------------------------
CNifRenderView::~CNifRenderView()
{
    m_spCamera = NULL;
    delete m_pkUIManager;
    m_kCameraIndex.uiCameraIndex = 0;
    m_kCameraIndex.uiRootIndex = 0;
    m_spScreenConsole = NULL;
    
}
//---------------------------------------------------------------------------
BOOL CNifRenderView::PreCreateWindow(CREATESTRUCT& cs)
{
    // TODO: Modify the Window class or styles here by modifying
    //  the CREATESTRUCT cs
    

    return CView::PreCreateWindow(cs);
}
//---------------------------------------------------------------------------
// CNifRenderView drawing
//---------------------------------------------------------------------------
void CNifRenderView::OnDraw(CDC* pDC)
{
}
//---------------------------------------------------------------------------
// CNifRenderView diagnostics
//---------------------------------------------------------------------------
#ifdef _DEBUG
void CNifRenderView::AssertValid() const
{
    CView::AssertValid();
}
//---------------------------------------------------------------------------
void CNifRenderView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}
//---------------------------------------------------------------------------
CNifDoc* CNifRenderView::GetDocument() // non-debug version is inline
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CNifDoc)));
    return (CNifDoc*)m_pDocument;
}
#endif //_DEBUG
//---------------------------------------------------------------------------
CNifRenderViewUIManager* CNifRenderView::GetUIManager()
{
    return m_pkUIManager;
}
//---------------------------------------------------------------------------
// CNifRenderView message handlers
//---------------------------------------------------------------------------
void CNifRenderView::OnRButtonDblClk(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnRButtonDblClk(nFlags,point);
    
    CView::OnRButtonDblClk(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnRButtonDown(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnRButtonDown(nFlags, point);
    CView::OnRButtonDown(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnRButtonUp(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnRButtonUp( nFlags, point);
    CView::OnRButtonUp(nFlags, point);
}
//---------------------------------------------------------------------------
BOOL CNifRenderView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
{
    if(m_pkUIManager)
        m_pkUIManager->OnMouseWheel(nFlags, zDelta, pt);
    return CView::OnMouseWheel(nFlags, zDelta, pt);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnMouseMove(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnMouseMove(nFlags, point);

    CView::OnMouseMove(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLButtonUp(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnLButtonUp(nFlags, point);

    CView::OnLButtonUp(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLButtonDown(UINT nFlags, CPoint point) 
{
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnLButtonDown(nFlags,point);

    CView::OnLButtonDown(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLButtonDblClk(UINT nFlags, CPoint point) 
{        
    ClientToScreen(&point);
    if(m_pkUIManager)
        m_pkUIManager->OnLButtonDblClk(nFlags, point);

    CView::OnLButtonDblClk(nFlags, point);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
    if(m_pkUIManager)
        m_pkUIManager->OnKeyUp(nChar, nRepCnt, nFlags);

    CView::OnKeyUp(nChar, nRepCnt, nFlags);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
    if(m_pkUIManager)
        m_pkUIManager->OnKeyDown(nChar, nRepCnt, nFlags);


    CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnSysKeyUp( UINT nChar, UINT nRepCnt, UINT nFlags )
{
    if(m_pkUIManager)
        m_pkUIManager->OnKeyUp(nChar, nRepCnt, nFlags);
    
    CView::OnSysKeyUp(nChar, nRepCnt, nFlags);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnSysKeyDown( UINT nChar, UINT nRepCnt, UINT nFlags )
{
    if(m_pkUIManager)
        m_pkUIManager->OnKeyDown(nChar, nRepCnt, nFlags);
    CView::OnSysKeyDown(nChar, nRepCnt, nFlags);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnSetFocus(CWnd* pOldWnd)
{
    CView::OnSetFocus(pOldWnd);

    m_uiSleepTime = 0;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKillFocus(CWnd* pNewWnd) 
{
    if (m_pkUIManager)
        m_pkUIManager->OnKillFocus(pNewWnd);

    CView::OnKillFocus(pNewWnd);

    m_uiSleepTime = 1;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnSize(UINT nType, int cx, int cy) 
{
    CView::OnSize(nType, cx, cy);
    
    // Get screen metrics for scaling.
    CClientDC dc(this);
    m_kScreenBounds.x = (float) dc.GetDeviceCaps(HORZRES);
    m_kScreenBounds.y = (float ) dc.GetDeviceCaps(VERTRES);

    m_bNeedRecreateRenderer = true;

    // Reset the current camera frustum to fit the screen size
    CNifRenderViewUICommand* pkCommand = new 
        CNifRenderViewResetFrustumCommand();

    if(m_pkUIManager)
        m_pkUIManager->QueueCommand(pkCommand);
}
//---------------------------------------------------------------------------
bool CNifRenderView::GetFullScreen() 
{
    return m_bIsFullscreen;
}
//---------------------------------------------------------------------------
bool CNifRenderView::ReInitializeScene()
{
    CNifDoc* pkDoc = GetDocument();
    m_kRendererCS.Lock();
    if(pkDoc && m_spRenderer)
    {
        m_bSceneChanged = false;
        SetCurrentCameraIndices(m_kCameraIndex);
        if(pkDoc->GetNumberOfRoots() == 2 && m_bNewDocument)
        {
            if(m_pkUIManager)
            {
                OnZoomExtentsAll();
                m_bNewDocument = false;
            }
        }
        else
        {
            if (m_pkUIManager)
            {
                CNifRenderViewUICommand* pkCommand = new 
                    CNifRenderViewResetFrustumCommand();
                m_pkUIManager->QueueCommand(pkCommand);
            }
        }
        
        if(m_pkUIManager)
        {
            CNifRenderViewUIState* pkState = 
                m_pkUIManager->GetCurrentViewState();
            if(pkState)
                pkState->Initialize();
        }
    }
    m_kRendererCS.Unlock();
    return true;
}
//---------------------------------------------------------------------------
NiPoint2 CNifRenderView::GetScreenBounds()
{
    return m_kScreenBounds;
}
//---------------------------------------------------------------------------
void CNifRenderView::ReCreateRenderer()
{
    // Do not recreate renderer if the main mouse button is down. This is
    // usually the case when the window border is being dragged. This is to
    // prevent recreation of the renderer multiple times during one window
    // drag operation.
    int iMouseButton = VK_LBUTTON;
    if (GetSystemMetrics(SM_SWAPBUTTON))
    {
        iMouseButton = VK_RBUTTON;
    }
    if (GetAsyncKeyState(iMouseButton) & 0x8000)
    {
        return;
    }

    m_kRendererCS.Lock();
    CRect rect;
    GetClientRect(rect);

    if (rect.right > 0 && rect.bottom > 0)
    {
        if(m_bIsFullscreen)
        {
#if defined(_DX8)
            NiDX8Renderer* pkDX8Renderer = NiSmartPointerCast(NiDX8Renderer,
                m_spRenderer);
            assert(pkDX8Renderer);
            pkDX8Renderer->Recreate(640, 480, (NiDX8Renderer::FlagType)
                (NiDX8Renderer::USE_FULLSCREEN | NiDX8Renderer::USE_STENCIL),
                m_hTopLevelHwnd);
#elif defined(_DX9)
            NiDX9Renderer* pkDX9Renderer = NiSmartPointerCast(NiDX9Renderer,
                m_spRenderer);
            assert(pkDX9Renderer);
            pkDX9Renderer->Recreate(640, 480, (NiDX9Renderer::FlagType)
                (NiDX9Renderer::USE_FULLSCREEN | NiDX9Renderer::USE_STENCIL),
                m_hTopLevelHwnd);
#else
            // The renderer type must be either DX8 or DX9.
            assert(false);
#endif
        }
        else
        {

            if(m_bWasFullscreen)
            {
                GetTopLevelParent()->ShowWindow(SW_MINIMIZE);
                GetTopLevelParent()->ShowWindow(SW_RESTORE);
                m_bWasFullscreen = false;
            }
#if defined(_DX8)
            NiDX8Renderer* pkDX8Renderer = NiSmartPointerCast(NiDX8Renderer,
                m_spRenderer);
            assert(pkDX8Renderer);
            pkDX8Renderer->Recreate(0, 0, (NiDX8Renderer::FlagType)
                (NiDX8Renderer::USE_FULLSCREEN | NiDX8Renderer::USE_STENCIL),
                m_hWnd);
#elif defined(_DX9)
            NiDX9Renderer* pkDX9Renderer = NiSmartPointerCast(NiDX9Renderer,
                m_spRenderer);
            assert(pkDX9Renderer);
            pkDX9Renderer->Recreate(0, 0, (NiDX9Renderer::FlagType)
                (NiDX9Renderer::USE_FULLSCREEN | NiDX9Renderer::USE_STENCIL),
                m_hWnd);
#else
            // The renderer type must be either DX8 or DX9.
            assert(false);
#endif
    
        }
    }

    m_bNeedRecreateRenderer = false;
    m_kRendererCS.Unlock();
}
//---------------------------------------------------------------------------
void CNifRenderView::CreateRenderer() 
{
    m_kRendererCS.Lock();
    // Create a Direct3D renderer.
#if defined(_DX8)
    m_spRenderer = NiDX8Renderer::Create(0, 0, (NiDX8Renderer::FlagType)
        (NiDX8Renderer::USE_MULTITHREADED | NiDX8Renderer::USE_STENCIL), 
        m_hWnd, m_hTopLevelHwnd);
#elif defined(_DX9)
    m_spRenderer = NiDX9Renderer::Create(0, 0, (NiDX9Renderer::FlagType)
        (NiDX9Renderer::USE_MULTITHREADED | NiDX9Renderer::USE_STENCIL), 
        m_hWnd, m_hTopLevelHwnd);
#else
    // The renderer type must be either DX8 or DX9.
    assert(false);
#endif

    if (!m_spRenderer)
    {
            m_kRendererCS.Unlock();
            m_bRendererCreationFailed = true;
            return;
    }

    CNifDoc* pDoc = GetDocument();

    pDoc->Lock();
    
    // Load Cg Shader Library, if it exists
    // Only attempt to load the Cg Shader Library if Cg is installed
    m_hNiCgShaderLib = NULL;

    HMODULE hCgCheck = LoadLibrary("Cg.dll");
    if (hCgCheck)
    {
        FreeLibrary(hCgCheck);

        const char* const pcCgShaderLibName = "NiCgShaderLib"
#if defined(_DX8)
            "DX8"
#elif defined(_DX9)
            "DX9"
#endif //DX

            "12"

#if _MSC_VER == 1200 // VC6
            "VC60"
#elif _MSC_VER == 1300 // VC7
            "VC70"
#elif _MSC_VER == 1310 // VC71
            "VC71"
#endif //_MSC_VER

#if defined(_DEBUG)
            "D"
#endif //#if defined(_DEBUG)
            ".dll";
    
        m_hNiCgShaderLib = LoadLibrary(pcCgShaderLibName);
        if (m_hNiCgShaderLib)
        {
            unsigned int (*pfnGetCompilerVersionFunc)(void) =
                (unsigned int (*)(void))GetProcAddress(m_hNiCgShaderLib, 
                "GetCompilerVersion");
            if (pfnGetCompilerVersionFunc)
            {
                unsigned int uiPluginVersion = pfnGetCompilerVersionFunc();
                if (uiPluginVersion != (_MSC_VER))
                {
                    FreeLibrary(m_hNiCgShaderLib);
                }
            }
        }
    }

    NiShaderHelpers::RegisterShaders(pDoc->GetSceneGraph(), m_spRenderer);

    CreateScreenConsole();
    // Add an alpha accumulator to the the renderer.
    NiAlphaAccumulator* pkAlpha = new NiAlphaAccumulator;
    m_spRenderer->SetSorter(pkAlpha);

    // Background color for renderer
    CNifUserPreferences::Lock();
    NiColor kColor = 
        CNifUserPreferences::AccessUserPreferences()->GetBackgroundColor();
    m_spRenderer->SetBackgroundColor(kColor);
    CNifUserPreferences::UnLock();

    ReInitializeScene();

    pDoc->UnLock();
    m_kRendererCS.Unlock();
}
//---------------------------------------------------------------------------
void CNifRenderView::DestroyRenderer () 
{
    m_kRendererCS.Lock();
    m_spScreenConsole = NULL;
    if(m_spCamera)
    {
        m_spCamera->SetScene(NULL);
        m_spCamera->SetRenderer(NULL);
        m_spCamera = NULL;
    }

    if (m_hNiCgShaderLib)
        FreeLibrary(m_hNiCgShaderLib);

    m_spRenderer = NULL;
    m_kRendererCS.Unlock();    
}
//---------------------------------------------------------------------------
void CNifRenderView::ClearClickSwap (NiCamera* pkCamera) 
{
    m_kRendererCS.Lock();
    if(m_spRenderer)
    {
        CNifDoc* pDoc = GetDocument();

        if(m_bBackgroundColorChanged && pDoc)
        {        
            CNifUserPreferences::Lock();
            NiColor kColor = CNifUserPreferences::AccessUserPreferences()
                ->GetBackgroundColor();
            m_spRenderer->SetBackgroundColor(kColor);
            CNifUserPreferences::UnLock();
            m_bBackgroundColorChanged = false;
        }

        if ( pkCamera )
        {
            CNifStatisticsManager::Lock();
            CNifStatisticsManager* pkStats = 
                CNifStatisticsManager::AccessStatisticsManager();

            pkStats->StartClearTimer();
            pkCamera->Clear(
                NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER |
                NiRenderer::CLEAR_STENCIL);

            pkStats->StopClearTimer();

            pkStats->StartClickTimer();
            pkCamera->Click();
            pkStats->StopClickTimer();

            pkStats->StartSwapTimer();
            pkCamera->SwapBuffers();
            pkStats->StopSwapTimer();

            CNifStatisticsManager::UnLock();
        }
    }
    m_kRendererCS.Unlock();
}
//---------------------------------------------------------------------------
void CNifRenderView::OnIdle() 
{
    CNifDoc* pDoc = GetDocument();
    if(pDoc == NULL)
        return;

    // Limit frame rate to g_uiMaxFrameRate.
    float fCurrentTime = NiGetCurrentTimeInSec();
    if (m_fLastTime == -1.0f)
    {
        m_fLastTime = fCurrentTime;
    }
    if (fCurrentTime - m_fLastTime < g_fMinFrameTime)
    {
        return;
    }
    m_fLastTime = fCurrentTime;

    pDoc->Lock();
    bool bForceUpdate = false;

    if (pDoc->m_kCollisionLabInfo.GetUpdate())
    {
        bForceUpdate = true;
        pDoc->m_kCollisionLabInfo.SetUpdate(false);
    }

    if(!m_spRenderer)
        CreateRenderer();

    if(m_spRenderer && m_bNeedRecreateRenderer)
        ReCreateRenderer();

    if(m_bSceneChanged)
    {
        bool bResult = ReInitializeScene();
        ASSERT(bResult);
        bForceUpdate = true;
    }

    if(m_spCamera == NULL || m_spRenderer == NULL)
    {
        NiOutputDebugString("**CNifRenderView**\n"
            "   No camera or no renderer!\n");

        pDoc->UnLock();

        if (m_bRendererCreationFailed)
        {
            MessageBox("Renderer creation failed. Please restart "
                "application.", "Renderer Creation Failed", MB_OK |
                MB_ICONERROR);
            m_bContinue = false;
        }
        return;
    }

    if(m_pkUIManager)
        m_pkUIManager->Update();

    CNifStatisticsManager::Lock();
    CNifStatisticsManager* pkStats = 
        CNifStatisticsManager::AccessStatisticsManager();

    pkStats->StartUpdateTimer();
    float fTime = pDoc->UpdateScene(bForceUpdate);
    
    if(GetCurrentCameraIndices().uiRootIndex == 0)
    {
        NiNode* pkRoot = pDoc->GetSceneGraph();
        if (pkRoot != NULL)
        {
            NiBound kBound = pkRoot->GetWorldBound();
            m_spCamera->FitNearAndFarToBound(kBound);
        }
    }

    m_spCamera->Update(fTime);
    pkStats->StopUpdateTimer();

    ClearClickSwap(m_spCamera);

    pkStats->SampleFrameRate();
    CNifStatisticsManager::UnLock();

    pDoc->UnLock();
}
//---------------------------------------------------------------------------
void CNifRenderView::SetFullScreen(bool bIsFullscreen) 
{
    bool bRecreate = (bIsFullscreen != m_bIsFullscreen);

    m_bWasFullscreen = m_bIsFullscreen;
    m_bIsFullscreen = bIsFullscreen; 
    
    if(bRecreate)
        m_bNeedRecreateRenderer = true;;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnInitialUpdate() 
{
    CView::OnInitialUpdate();
    m_bNewDocument = true;

    m_hTopLevelHwnd = GetTopLevelParent()->GetSafeHwnd();

    if(m_hThread == NULL)
    {
        m_bContinue = true;
        CWinThread* pThread = AfxBeginThread(ThreadFunc, LPVOID (this), 
            THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED);
        ::DuplicateHandle(GetCurrentProcess(), pThread->m_hThread, 
            GetCurrentProcess(), &m_hThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
        pThread->ResumeThread();
        SetCurrentUIMode(m_eCurrentUIMode); 
    }
}
//---------------------------------------------------------------------------
BOOL CNifRenderView::DestroyWindow() 
{
    return CView::DestroyWindow();
}
//---------------------------------------------------------------------------
NiRenderer* CNifRenderView::GetRenderer()
{
    return m_spRenderer;
}
//---------------------------------------------------------------------------
UINT CNifRenderView::ThreadFunc (LPVOID pParam)
{
    NiOutputDebugString("**THREAD**\n"
        "   Starting CNifRenderView::ThreadFunc\n");

    CNifRenderView* pThis = (CNifRenderView*) pParam;

    if(pThis == NULL)
    {
        NiOutputDebugString("**THREAD**\n"
        "   Ending CNifRenderView::ThreadFunc\n"
        "   Status: BAD (INVALID pTHIS)\n");
        return (UINT) -1;
    }

    while(!pThis->IsWindowVisible())
        Sleep(10);

    while(pThis->m_bContinue)
    {
       pThis->OnIdle();
       Sleep(pThis->m_uiSleepTime);
    }

    pThis->DestroyRenderer();

    NiOutputDebugString("**THREAD**\n"
        "   Ending CNifRenderView::ThreadFunc\n"
        "   Status: OKAY\n");

    return 0;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnDestroy() 
{
    m_bContinue = false;
    if (m_hThread != NULL)
    {
        ::WaitForSingleObject(m_hThread, INFINITE);
        ::CloseHandle(m_hThread);
        m_hThread = NULL;
    }

    CView::OnDestroy(); 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
    WORD wLoWord = LOWORD(lHint);
    
    if(m_pkUIManager)
        m_pkUIManager->OnUpdate(wLoWord);

    switch (wLoWord)
    {
        case NIF_DESTROYSCENE:
//            NiOutputDebugString("CNifRenderView acknowledges "
//                "scene destruction\n");
            CNifRenderViewOverdrawIndicatorCommand::CleanUp();
            if (m_spScreenConsole)
            {
                m_spScreenConsole->SetCamera(NULL);
            }
            m_pkCameraMenu = NULL;
            m_bNewDocument = true;
            break;
        case NIF_CREATESCENE:
            m_bNewDocument = true;
            m_kCameraIndex.uiCameraIndex  = 0;
            m_kCameraIndex.uiRootIndex = 0;
            if(m_bOverdraw)
            {
                OnOverdraw();
                m_bOverdraw = true;
            }
            if(m_bWireframe)
            {
                OnWireframe();
                m_bWireframe = true;
            }
            BuildCameraMenu();
            m_bSceneChanged = true;
            break;
        case NIF_UPDATECAMERASMENU:
            BuildCameraMenu();
            break;
        case NIF_ADDNIF:
            BuildCameraMenu();
            m_bSceneChanged = true;
            break;
        case NIF_REMOVENIF: 
            {
                CNifDoc* pkDoc = GetDocument();
                if(pkDoc)
                {
                    pkDoc->Lock();
                    if(pkDoc->GetCameraInfo(m_kCameraIndex) == NULL)
                    {
                        m_kCameraIndex.uiCameraIndex  = 0;
                        m_kCameraIndex.uiRootIndex = 0;
                    }
                    pkDoc->UnLock();
                }
                    
                BuildCameraMenu();
                m_bSceneChanged = true;
            }
            break;
        case NIF_SCENECHANGED:
            m_bSceneChanged = true;
            break;
        case NIF_USERPREFERENCESCHANGED:
            m_bBackgroundColorChanged = true;
            break;
        default:
            break;
    }
}
//---------------------------------------------------------------------------
BOOL CNifRenderView::OnCmdMsg(UINT nID, int nCode, void* pExtra,
    AFX_CMDHANDLERINFO* pHandlerInfo) 
{
    return CView::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);   
}
//---------------------------------------------------------------------------
BOOL CNifRenderView::OnCommand(WPARAM wParam, LPARAM lParam) 
{
    return CView::OnCommand(wParam, lParam);
}
//---------------------------------------------------------------------------
NiCameraInfoIndex CNifRenderView::GetCurrentCameraIndices()
{
    return m_kCameraIndex;
}
//---------------------------------------------------------------------------
void CNifRenderView::SetCurrentCameraIndices(NiCameraInfoIndex kIndex)
{
    CNifDoc* pkDoc = GetDocument();
    if(pkDoc)
    {
        pkDoc->Lock();
        NiCamera* pkCamera = pkDoc->GetCamera(kIndex);
        
        if(pkCamera)
        {
            int iOldIndex =  GetMenuIndexForCamera(m_kCameraIndex);
            m_kCameraIndex = kIndex; 
            int iNewIndex =  GetMenuIndexForCamera(kIndex);
            if(iOldIndex != -1 && iNewIndex != -1 && m_pkCameraMenu)
            {
                ::CheckMenuItem(m_hMenu, iOldIndex, MF_BYPOSITION |
                                MF_UNCHECKED);
                ::CheckMenuItem(m_hMenu, iNewIndex, MF_BYPOSITION |
                                MF_CHECKED);
            }

            if(m_spCamera)
            {
                m_spCamera->SetRenderer(NULL);
                m_spCamera->SetScene(NULL);
            }
            m_spCamera = pkCamera;
 
            m_spCamera->SetRenderer(m_spRenderer);
            m_spCamera->SetScene(pkDoc->GetSceneGraph());

            UpdateScreenConsole();

            if(m_pkUIManager)
                m_pkUIManager->OnUpdate(NIF_CURRENTCAMERACHANGED);
        }
                   
        pkDoc->UnLock();
    }

}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraNext() 
{
    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewCameraNextCommand();

        m_pkUIManager->QueueCommand(pkCommand);

        pkCommand = new 
            CNifRenderViewResetFrustumCommand();

        m_pkUIManager->QueueCommand(pkCommand);
    }   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraPrevious() 
{
    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewCameraPreviousCommand();

        m_pkUIManager->QueueCommand(pkCommand);

        pkCommand = new 
            CNifRenderViewResetFrustumCommand();

        m_pkUIManager->QueueCommand(pkCommand);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::SetCurrentUIMode(PersistentUIMode eMode)
{
    CNifDoc* pkDoc = GetDocument();
    pkDoc->Lock();

    if(eMode >= 0 && eMode < NUM_UIMODES && m_pkUIManager)
    {
        if(eMode == m_eCurrentUIMode && m_pkUIManager->GetCurrentViewState())
        {
            pkDoc->UnLock();
            return;
        }

        switch(eMode)
        {
            case COLLISION_LAB_TRANSLATE:
            {
                CNifRenderViewCollisionLabTranslationState* pkState = 
                    new CNifRenderViewCollisionLabTranslationState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;

                break;
            }
            case CAMERA_TRANSLATE:
            {
                CNifRenderViewCameraTranslationState* pkState = 
                    new CNifRenderViewCameraTranslationState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;
                break;
            }
            case CAMERA_ROTATE:
            {
                CNifRenderViewCameraRotateState* pkState = 
                    new CNifRenderViewCameraRotateState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;
                break;
            }
            case CAMERA_ZOOM:
            {
                CNifRenderViewCameraZoomState* pkState = 
                    new CNifRenderViewCameraZoomState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;
                break;
            }
            case CAMERA_TUMBLE:
            {
                CNifRenderViewCameraTumbleState* pkState = 
                    new CNifRenderViewCameraTumbleState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;
                break;
            }
            case KFM_INTERACT:
            {
                NiNode* pkRoot =
                    CNifRenderViewKFMState::GetKFMRoot(GetDocument());
                CNifRenderViewKFMState* pkState =
                    new CNifRenderViewKFMState(this, pkRoot, m_bOrbitCamera);
                if (pkState->GetInitialized())
                {
                    m_pkUIManager->SetCurrentViewState(pkState);
                    m_eCurrentUIMode = eMode;
                }
                break;
            }
            case OBJECT_SELECTION:
            {
                CNifRenderViewSelectionState* pkState =
                    new CNifRenderViewSelectionState(this);
                m_pkUIManager->SetCurrentViewState(pkState);
                m_eCurrentUIMode = eMode;
                break;
            }
            default:
                break;
        }
    }
    pkDoc->UnLock();
}
//---------------------------------------------------------------------------
CNifRenderView::PersistentUIMode CNifRenderView::GetCurrentUIMode() const
{
    return m_eCurrentUIMode;
}
//---------------------------------------------------------------------------
void CNifRenderView::SetCurrentAxisMode(CNifRenderViewUIState::
    UIAxisConstraint eMode)
{
    if(m_pkUIManager)
    {
        m_pkUIManager->SetCurrentAxisMode(eMode);
    }
}
//---------------------------------------------------------------------------
CNifRenderViewUIState::UIAxisConstraint CNifRenderView::GetCurrentAxisMode()
{
    if(m_pkUIManager)
        return m_pkUIManager->GetCurrentAxisMode();
    else
        return CNifRenderViewUIState::CONSTRAINT_COUNT;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraRotate() 
{
    SetCurrentUIMode(CAMERA_ROTATE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCollisionLabTranslate() 
{
    SetCurrentUIMode(COLLISION_LAB_TRANSLATE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraTranslate() 
{
    SetCurrentUIMode(CAMERA_TRANSLATE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraTumble() 
{
    SetCurrentUIMode(CAMERA_TUMBLE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKFMInteract() 
{
    SetCurrentUIMode(KFM_INTERACT);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraZoom() 
{
    SetCurrentUIMode(CAMERA_ZOOM);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnObjectSelection() 
{
    SetCurrentUIMode(OBJECT_SELECTION);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateObjectSelection(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == OBJECT_SELECTION);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraZoom(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == CAMERA_ZOOM);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraRotate(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == CAMERA_ROTATE);                
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraTranslate(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == CAMERA_TRANSLATE);                
    
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraTumble(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == CAMERA_TUMBLE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCollisionLabTranslate(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_eCurrentUIMode == COLLISION_LAB_TRANSLATE);                   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateKFMInteract(CCmdUI* pCmdUI) 
{
    bool bFoundKFM = false;
    GetDocument()->Lock();
    for (unsigned int ui = 0; ui < GetDocument()->GetNumberOfRoots(); ui++)
    {
        NiNode* pkRoot = GetDocument()->GetRoot(ui);
        if (GetDocument()->GetKFMInfo(pkRoot))
        {
            bFoundKFM = true;
            break;
        }
    }
    GetDocument()->UnLock();
    if (bFoundKFM)
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_eCurrentUIMode == KFM_INTERACT);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnZoomExtentsAll() 
{
    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewResetFrustumCommand();

        m_pkUIManager->QueueCommand(pkCommand);
        pkCommand = new 
            CNifRenderViewZoomExtentsCommand(
                CNifRenderViewZoomExtentsCommand::EXTENTS_ALL);

        m_pkUIManager->QueueCommand(pkCommand);


    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraReset() 
{

    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewCameraResetCommand();

        m_pkUIManager->QueueCommand(pkCommand);

        pkCommand = new 
            CNifRenderViewResetFrustumCommand();

        m_pkUIManager->QueueCommand(pkCommand);

    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnOverdraw() 
{
    if(m_pkUIManager)
    {
        m_bOverdraw = !m_bOverdraw;
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewOverdrawIndicatorCommand();

        m_pkUIManager->QueueCommand(pkCommand);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateOverdraw(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_bOverdraw);  
}
//---------------------------------------------------------------------------
void CNifRenderView::OnWireframe() 
{
    if(m_pkUIManager)
    {
        m_bWireframe = !m_bWireframe;
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewWireframeCommand();

        m_pkUIManager->QueueCommand(pkCommand);
    }   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateWireframe(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(m_bWireframe); 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKFMOrbitCam() 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        m_bOrbitCamera = true;
        ((CNifRenderViewKFMState*) m_pkUIManager->GetCurrentViewState())
            ->SetOrbitCamera(m_bOrbitCamera);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateKFMOrbitCam(CCmdUI* pCmdUI) 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_bOrbitCamera);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }

}
//---------------------------------------------------------------------------
void CNifRenderView::OnKFMFreeCam() 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        m_bOrbitCamera = false;
        ((CNifRenderViewKFMState*) m_pkUIManager->GetCurrentViewState())
            ->SetOrbitCamera(m_bOrbitCamera);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateKFMFreeCam(CCmdUI* pCmdUI) 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(!m_bOrbitCamera);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnKFMKeystrokes() 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        ((CNifRenderViewKFMState*) m_pkUIManager->GetCurrentViewState())
            ->DisplayKeystrokesDialog();
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateKFMKeystrokes(CCmdUI* pCmdUI) 
{
    if (m_eCurrentUIMode == KFM_INTERACT)
    {
        pCmdUI->Enable(TRUE);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::CreateScreenConsole()
{
    if(!m_spScreenConsole)
    {
        m_spScreenConsole = new NiScreenConsole();
        m_spScreenConsole->SetCamera(m_spCamera);
        CSceneViewerApp* pkTheApp = (CSceneViewerApp*) AfxGetApp();
        CString kAppDir = pkTheApp->GetApplicationDirectory();
        CString kFontDir = kAppDir + "\\..\\";
        NiScreenConsole::SetDefaultFontPath((LPCTSTR)kFontDir);
        m_spScreenConsole->SetDimensions(NiPoint2(800.0f, 600.0f));
        m_spScreenConsole->SetOrigin(NiPoint2(9.0f, 0.0f));
        m_spScreenConsole->SetFont(m_spScreenConsole->CreateConsoleFont());
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::UpdateScreenConsole()
{
    if(m_spScreenConsole && m_spCamera)
    {
        char acString[256];
        m_spScreenConsole->SetCamera(m_spCamera);
        sprintf(acString, "%s", m_spCamera->GetName());
        m_spScreenConsole->SetLine(acString, 0);
        m_spScreenConsole->RecreateText();
    }
    else
        m_spScreenConsole->SetCamera(NULL);
}
//---------------------------------------------------------------------------
void CNifRenderView::BuildCameraMenu()
{

    CNifDoc * pkDoc = GetDocument();
    if(!pkDoc)
        return;

    pkDoc->Lock();

    CNifCameraList* pkCamList = pkDoc->GetCameraList();
    if(!pkCamList)
    {
        pkDoc->UnLock();
        return;
    }

    AttachCameraMenu();
    EmptyCameraMenu();
    unsigned int uiNumCameras = pkCamList->NumCameras();
    m_uiMaxCameras = uiNumCameras;

    unsigned int uiInsertIndex = 0;    
    NiCameraInfoIndex kIndex;
    kIndex.uiCameraIndex = 0;
    kIndex.uiRootIndex = 0;
    int iUnnamedCameras = 0;

    NiCameraInfo* pkInfo = NULL;
    char acString[256];
    

    if(KFM_INTERACT == GetCurrentUIMode())
    {
        pkDoc->UnLock();
        return;
    }

    for(;uiInsertIndex < uiNumCameras; uiInsertIndex++)
    {
        pkInfo = pkCamList->GetCameraInfo(kIndex);
        
        if(pkInfo && pkInfo->m_spCam)
        {
            if(pkInfo->m_spCam->GetName())
                sprintf(acString, "%s", pkInfo->m_spCam->GetName());
            else
                sprintf(acString, "Unnamed Camera %d", iUnnamedCameras++);

            m_pkCameraMenu->InsertMenu(uiInsertIndex, MF_STRING ,
                ID_CAMERA_BEGIN + uiInsertIndex, acString);
            char acString[256];
            sprintf(acString, "********\nInserting menu item at idx: "
                "%d\n********\n", uiInsertIndex);
            NiOutputDebugString(acString);

            if(kIndex.uiCameraIndex == this->m_kCameraIndex.uiCameraIndex &&
               kIndex.uiRootIndex == this->m_kCameraIndex.uiRootIndex)
            {
                m_pkCameraMenu->CheckMenuItem(uiInsertIndex, MF_BYPOSITION |
                    MF_CHECKED);
            }
        }

        kIndex = pkCamList->GetNextCameraInfoIndex(kIndex);
    }

    pkDoc->UnLock();
}
//---------------------------------------------------------------------------
void CNifRenderView::AttachCameraMenu()
{
    CWnd* pkMainWnd = AfxGetApp()->GetMainWnd();
    if(pkMainWnd)
    {
        m_pkCameraMenu = NULL;
        CMenu* pkMenu = pkMainWnd->GetMenu();
        if(!pkMenu)
            return;
        
        CString kString;
        for(unsigned int ui = 0; ui < pkMenu->GetMenuItemCount(); ui++)
        {
            pkMenu->GetMenuString(ui, kString, MF_BYPOSITION);
            if(kString.CompareNoCase("&Cameras") == 0)
            {
                m_pkCameraMenu = pkMenu->GetSubMenu(ui);
                m_hMenu = m_pkCameraMenu->GetSafeHmenu();
                return;
            }
        }
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::EmptyCameraMenu()
{
    unsigned int uiMenuCount = m_pkCameraMenu->GetMenuItemCount();
    char acString[256];
    sprintf(acString, "********\nRemoving %d Menu items\n********\n",
        uiMenuCount);
    NiOutputDebugString(acString);
    m_pkCameraMenu->RemoveMenu(ID_CAMERAS_PLACEHOLDERCAMERA, MF_BYCOMMAND);
    for(unsigned int ui= 0; ui < uiMenuCount; ui++)
    {
        UINT uiRet = m_pkCameraMenu->RemoveMenu(ID_CAMERA_BEGIN + ui,
            MF_BYCOMMAND);
    }
}
//---------------------------------------------------------------------------
int CNifRenderView::GetMenuIndexForCamera(NiCameraInfoIndex kIndex)
{
    CNifDoc * pkDoc = GetDocument();
    if(!pkDoc)
        return -1;

    pkDoc->Lock();

    CNifCameraList* pkCamList = pkDoc->GetCameraList();
    if(!pkCamList)
    {
        pkDoc->UnLock();
        return -1;
    }

    unsigned int uiMaxCameras = pkCamList->NumCameras();
    NiCameraInfoIndex kTempIndex;
    kTempIndex.uiCameraIndex = 0;
    kTempIndex.uiRootIndex = 0;

    NiCameraInfo* pkInfo = NULL;
    
    for(unsigned int ui = 0;ui < uiMaxCameras; ui++)
    {
        if(kTempIndex.uiCameraIndex == kIndex.uiCameraIndex &&
           kTempIndex.uiRootIndex == kIndex.uiRootIndex)
        {
            pkDoc->UnLock();   
            return ui;
        }
        kTempIndex = pkCamList->GetNextCameraInfoIndex(kTempIndex);
    }

    pkDoc->UnLock();   
    return -1;
}
//---------------------------------------------------------------------------
void CNifRenderView::OnCameraMenuSelection(UINT nID)
{
    unsigned int uiWhichIndex = nID - ID_CAMERA_BEGIN;
    CNifDoc * pkDoc = GetDocument();

    if(!pkDoc)
        return;

    pkDoc->Lock();

    CNifCameraList* pkCamList = pkDoc->GetCameraList();
    if(!pkCamList)
    {
        pkDoc->UnLock();
        return;
    }

    unsigned int uiMaxCameras = pkCamList->NumCameras();
    NiCameraInfoIndex kTempIndex;
    kTempIndex.uiCameraIndex = 0;
    kTempIndex.uiRootIndex = 0;

    NiCameraInfo* pkInfo = NULL;
    
    for(unsigned int ui = 0;ui < uiMaxCameras; ui++)
    {
        if(uiWhichIndex == ui)
        {
            SetCurrentCameraIndices(kTempIndex);
            pkDoc->UnLock(); 
            return;
        }
        kTempIndex = pkCamList->GetNextCameraInfoIndex(kTempIndex);
    }

    pkDoc->UnLock();   

}
//---------------------------------------------------------------------------
void CNifRenderView::OnXaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::RIGHT_AXIS);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateXaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(CNifRenderViewUIState::RIGHT_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::RIGHT_AXIS);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    } 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnYaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::UP_AXIS);     
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateYaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(CNifRenderViewUIState::UP_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::UP_AXIS);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    } 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnZaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::FORWARD_AXIS);        
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateZaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(CNifRenderViewUIState::FORWARD_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::FORWARD_AXIS);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    } 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnXyaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::RIGHT_UP_AXIS);   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateXyaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(CNifRenderViewUIState::
            RIGHT_UP_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::RIGHT_UP_AXIS);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    } 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnXzaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::FORWARD_RIGHT_AXIS);  
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateXzaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(CNifRenderViewUIState::
            FORWARD_RIGHT_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::FORWARD_RIGHT_AXIS);  
    }
    else
    {
        pCmdUI->Enable(FALSE);
    }
}
//---------------------------------------------------------------------------
void CNifRenderView::OnYzaxisConstraint() 
{
    SetCurrentAxisMode(CNifRenderViewUIState::FORWARD_UP_AXIS); 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateYzaxisConstraint(CCmdUI* pCmdUI) 
{
    if (m_pkUIManager && 
        m_pkUIManager->IsAxisModeAllowed(
            CNifRenderViewUIState::FORWARD_UP_AXIS))
    {
        pCmdUI->Enable(TRUE);
        pCmdUI->SetCheck(m_pkUIManager->GetCurrentAxisMode()
            == CNifRenderViewUIState::FORWARD_UP_AXIS);
    }
    else
    {
        pCmdUI->Enable(FALSE);
    } 
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraNext(CCmdUI* pCmdUI) 
{
    if(m_pkUIManager && m_pkUIManager->GetCurrentViewState())
    {
        if(m_pkUIManager->GetCurrentViewState()->
           CanExecuteCommand("CameraNext"))
        {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraPrevious(CCmdUI* pCmdUI) 
{   
    if(m_pkUIManager && m_pkUIManager->GetCurrentViewState())
    {
        if(m_pkUIManager->GetCurrentViewState()->
           CanExecuteCommand("CameraPrevious"))
        {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateCameraReset(CCmdUI* pCmdUI) 
{
    if(m_pkUIManager && m_pkUIManager->GetCurrentViewState())
    {
        if(m_pkUIManager->GetCurrentViewState()->
           CanExecuteCommand("CameraReset"))
        {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateZoomExtentsAll(CCmdUI* pCmdUI) 
{
    if(m_pkUIManager && m_pkUIManager->GetCurrentViewState())
    {
        if(m_pkUIManager->GetCurrentViewState()->
            CanExecuteCommand("CameraZoomExtents"))
        {
            pCmdUI->Enable(TRUE);
            return;
        }
    }
    pCmdUI->Enable(FALSE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnReloadShaders()
{
    ((CFrameWnd*) AfxGetMainWnd())->SetMessageText("Reloading shaders...");
    HCURSOR hOldCursor = SetCursor(AfxGetApp()->LoadStandardCursor(IDC_WAIT));

    CNifDoc* pkDoc = GetDocument();
    pkDoc->Lock();

    NiNode* pkScene = m_spCamera->GetScene();
    NiShaderHelpers::UnRegisterShaders(pkScene, m_spRenderer, true);
    NiShaderToolkit::UnloadShaders();

    // Because the scene may need to be repacked, the renderer data must
    // be purged.  This means that SceneViewer cannot throw any geometry
    // data away during precache!
    if (pkScene)
        m_spRenderer->PurgeAllRendererData(pkScene);

    NiShaderToolkit::ReloadShaders();
    NiShaderHelpers::RegisterShaders(pkScene, m_spRenderer);

    pkDoc->UnLock();

    SetCursor(hOldCursor);
    ((CFrameWnd*) AfxGetMainWnd())->SetMessageText(AFX_IDS_IDLEMESSAGE);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateLodoverrideButton(CCmdUI* pCmdUI) 
{
    pCmdUI->SetCheck(CNifRenderViewLODAdjustCommand::IsAdjustEnabled());
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLodoverrideButton() 
{
    bool bValue = !CNifRenderViewLODAdjustCommand::IsAdjustEnabled();
    CNifRenderViewLODAdjustCommand::ToggleAdjust(bValue);
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLodupButton() 
{
    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new             
            CNifRenderViewLODAdjustCommand(1);

        m_pkUIManager->QueueCommand(pkCommand);
    }   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnLoddownButton() 
{
    if(m_pkUIManager)
    {
        CNifRenderViewUICommand* pkCommand = new 
            CNifRenderViewLODAdjustCommand(-1);

        m_pkUIManager->QueueCommand(pkCommand);

    }   
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateLoddownButton(CCmdUI* pCmdUI) 
{
    pCmdUI->Enable(CNifRenderViewLODAdjustCommand::IsDecrementEnabled());
}
//---------------------------------------------------------------------------
void CNifRenderView::OnUpdateLodupButton(CCmdUI* pCmdUI) 
{
    pCmdUI->Enable(CNifRenderViewLODAdjustCommand::IsIncrementEnabled());
}
//---------------------------------------------------------------------------
