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

#include "MaxImmerse.h"
#ifdef ALLOW_VIEWPORT_RENDERER
#define TIMEVALUE_TO_SECONDS 1.0f/4800.0f
#define SECONDS_TO_TIMEVALUE 4800.0f

#include <process.h>
#include "MiViewWindow.h"
#include <MiViewerPlugin.h>
#include "MiViewportConfigurableUIMap.h"
#include "MiViewportPlugin.h"
#include "NiMAXConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXTextureConverter.h"
#include "NiMAXCameraConverter.h"
#include "NiConfigurableUIMapLoader.h"
#include "MiUtils.h"


#ifdef NI_IK
#include "NiIK.h"
#endif 


extern HINSTANCE hInstance;
#define WM_SCENE_GRAPH_CHANGED_NOTIFY WM_USER+0x126
#define WM_OVERDRAW_TOGGLE_NOTIFY WM_USER+0x128
#define WM_WIREFRAME_TOGGLE_NOTIFY WM_USER+0x129
#define WM_CAMERA_CHANGE_NOTIFY WM_USER+0x12A
#define WM_SELECTION_CHANGED_NOTIFY WM_USER+0x12B

bool MiViewWindow::m_bHasDX8 = false;
bool MiViewWindow::m_bCheckedForDX8 = false;
BOOL MiViewWindow::m_bStripifyForViewer = TRUE;

HMENU MiViewWindow::m_hViewportMenu = NULL;
const char MiViewWindow::m_className[] = "MiViewWindow"; 
//---------------------------------------------------------------------------

MiViewWindow::MiViewWindow()
{
   m_iCSAsKeyframe = FALSE;
   m_pkUtility = NULL;
   m_bInit = false;
   m_kViewerInfo.bWindowActive = false;
   m_kViewerInfo.kDimensions.x = 400;
   m_kViewerInfo.kDimensions.y = 400;
   m_kViewerInfo.bSoftware = false;
   m_kViewerInfo.eRenderer = NI_DX8;
   m_kViewerInfo.bAppIsDead = true;
   m_kViewerInfo.hI = hInstance;
   
   m_iNumCameras = 0;
   char* pcPathString = new char[512];
    
   sprintf(pcPathString, "%s%s", GetCOREInterface()->GetDir(APP_MAXROOT_DIR),
        "plugins\\MaxImmerse\\");
    
   m_kViewerInfo.pcDefaultFilePath = pcPathString;
   
   char* pcUIFileString = new char[256];
   sprintf(pcUIFileString , "%s%s",pcPathString, "InputMap.uim");
   m_kViewerInfo.pcUIMapFilename = pcUIFileString;
   strcpy(m_acUIMapFilename, m_kViewerInfo.pcUIMapFilename);

   char* pcTitleString = new char[256];
   strcpy(pcTitleString,"MaxImmerse Viewer");
   m_kViewerInfo.pcWindowTitle = pcTitleString;

   m_kViewerInfo.spScene = NULL;
   m_hThread = NULL;
   m_bNeedsUpdate = false;
   m_spNDLLogo = NULL;
//   m_spUpdateSimple = NULL;
   m_spUpdateHighlighted = NULL;

   m_bShowingHighlightedUpdatePoly = false;
   m_bChangeUpdatePoly = false;
   m_bUseMaxMouseCommands = true;
   m_fCurrentTime  = 0.0f;
   m_bUseMaxAnimTiming = true;
   m_kRefTargets.SetSize(25);
   m_kRefTargets.SetGrowBy(25);
   m_bMessageBrowserActivated = false;

}

//---------------------------------------------------------------------------

MiViewWindow::~MiViewWindow()
{
}

//---------------------------------------------------------------------------

HWND MiViewWindow::CreateViewWindow(HWND hParent, int x, int y, int w, int h)
{

   CHECK_MEMORY();
   MiViewerPlugin::DisableView();

   ReadConfig();
   char szAppName[] = "Gamebryo Previewer";
   
   WNDCLASS wndClass;
   
   wndClass.style = CS_HREDRAW | CS_VREDRAW;
   wndClass.lpfnWndProc = MiWndProc;
   wndClass.cbClsExtra = 0;
   wndClass.cbWndExtra = 4;
   wndClass.hInstance = hInstance;
   wndClass.hIcon = LoadIcon( NULL, IDI_APPLICATION);
   wndClass.hCursor = LoadCursor(NULL,IDC_ARROW);
   wndClass.hbrBackground = (HBRUSH__*)GetStockObject(BLACK_BRUSH);
   wndClass.lpszMenuName = NULL;
   wndClass.lpszClassName = m_className;
   
   RegisterClass(&wndClass);
   
   RECT kRect;
   GetWindowRect(hParent, &kRect);
   if (w == 0 || h == 0)
   {
       w = kRect.right - kRect.left;
       h = kRect.bottom - kRect.top;
   }
   m_kViewerInfo.kDimensions.x = w;
   m_kViewerInfo.kDimensions.y = h;
   m_kViewerInfo.kLocation.x = x;
   m_kViewerInfo.kLocation.y = y;
   m_kViewerInfo.pcWindowTitle = (char*)m_className;
   
   m_kViewerInfo.hWnd = CreateWindow( m_className, szAppName, WS_CHILD|WS_VISIBLE, x, y, w, h,
      hParent, NULL, hInstance, NULL);
   
   if (!m_kViewerInfo.hWnd)
      return NULL;

   //m_pkUtility->Max()->RegisterDlgWnd(m_kViewerInfo.hWnd); 
   
   SetWindowLong(m_kViewerInfo.hWnd,0,(long)this);
   
   BuildSceneGraph();  
   NiOverdrawIndicatorCommand::RegisterListener(m_kViewerInfo.hWnd,
       WM_OVERDRAW_TOGGLE_NOTIFY);
   NiWireframeCommand::RegisterListener(m_kViewerInfo.hWnd,
       WM_WIREFRAME_TOGGLE_NOTIFY);
   NiCameraCutToCommand::RegisterListener(m_kViewerInfo.hWnd, 
       WM_CAMERA_CHANGE_NOTIFY);
   NiCameraSwitchCommand::RegisterListener(m_kViewerInfo.hWnd, 
       WM_CAMERA_CHANGE_NOTIFY);
   
   ShowWindow(m_kViewerInfo.hWnd, SW_SHOW);
   
   CHECK_MEMORY();
   return m_kViewerInfo.hWnd;
}

//---------------------------------------------------------------------------
void MiViewWindow::DestroyViewWindow(HWND hWnd)
{
    CHECK_MEMORY();
    WriteConfig();
   
    m_kViewerInfo.pkSceneViewerWindow->PostMainLoop();
    //NiMessageBox("Destroying Window", "MiViewWindow");
    m_kViewerInfo.bWindowActive = false;
    m_kViewerInfo.bAppIsDead = true;
    if(m_hThread != NULL)
        WaitForSingleObject(m_hThread, INFINITE);

    CloseHandle(m_hThread);

    m_spNDLLogo = NULL;
    m_spUpdateHighlighted = NULL;

    DestroyWindow(m_kViewerInfo.pkSceneViewerWindow->GetRenderWindowReference());
    //DestroyWindow( hWnd);
    MiViewportConfigurableUIMap* pkMAXMap = 
        (MiViewportConfigurableUIMap*) m_kViewerInfo.pkUIMap;
    m_pkUtility->Max()->UnRegisterCommandModeChangedCallback(pkMAXMap);
    m_kViewerInfo.spCameraNode = NULL;
    m_kViewerInfo.spScene = NULL;

    delete m_kViewerInfo.pkSceneViewerWindow;
    delete m_kViewerInfo.pkUIMap;
    m_kViewerInfo.pkUIMap = NULL;
    m_kViewerInfo.pkSceneViewerWindow = NULL;
    m_bInit=false;
    m_kViewerInfo.hWnd=NULL;
    m_pkUtility->Max()->UnRegisterRedrawViewsCallback(this);
    
    MiViewerPlugin::EnableView();
    CHECK_MEMORY();

}

//---------------------------------------------------------------------------

void MiViewWindow::InitMenu( HMENU hMenu)
{
    CHECK_MEMORY();
   if (m_iCSAsKeyframe)
   {
      CheckMenuItem( hMenu, IDM_USE_CS_KEYFRAMES, MF_BYCOMMAND|MF_CHECKED);
   }
   else
   {
      CheckMenuItem( hMenu, IDM_USE_CS_KEYFRAMES, MF_BYCOMMAND|MF_UNCHECKED);
   }

   if (this->m_bUseMaxMouseCommands)
   {
      CheckMenuItem( hMenu, IDM_USE_MAX_MOUSE_EMULATION, 
          MF_BYCOMMAND|MF_CHECKED);
   }
   else
   {
      CheckMenuItem( hMenu, IDM_USE_MAX_MOUSE_EMULATION,
          MF_BYCOMMAND|MF_UNCHECKED);
   }

   if(m_bUseMaxAnimTiming)
   {
     CheckMenuItem( hMenu, IDM_USE_MAX_ANIM, 
         MF_BYCOMMAND|MF_CHECKED);
   }
   else
   {
     CheckMenuItem( hMenu, IDM_USE_MAX_ANIM,
         MF_BYCOMMAND|MF_UNCHECKED);
   }
}

//---------------------------------------------------------------------------

LRESULT CALLBACK MiViewWindow::MiWndProc(HWND hWnd,UINT message,
                                         WPARAM wParam,LPARAM lParam)
{
   MiViewWindow *me;
   static HMENU hMenu;
   static bool hMenuOpen;
   //get the pointer to the class instance
   me=(MiViewWindow *)GetWindowLong(hWnd,0);
   
   //class is not yet attached to the window
   //do nothing
   if ((!me)&&(message!=WM_CREATE))
      return DefWindowProc(hWnd,message,wParam,lParam);
   
   switch (message)
   { 
        case WM_CREATE:
            CHECK_MEMORY();
            DisableAccelerators();
            hMenu = LoadMenu( hInstance, MAKEINTRESOURCE(IDR_VIEWPORT_MENU));
            hMenu = GetSubMenu( hMenu, 0);
            m_hViewportMenu = hMenu;
            hMenuOpen = false;
            if (me->m_bStripifyForViewer)
            {
                CheckMenuItem( hMenu, IDM_STRIPIFYCHECK, 
                  MF_BYCOMMAND|MF_CHECKED);
            }
            else
            {
                CheckMenuItem( hMenu, IDM_STRIPIFYCHECK, 
                  MF_BYCOMMAND|MF_UNCHECKED);
            }
            break;
        case WM_DESTROY:
          break;
        case WM_SCENE_GRAPH_CHANGED_NOTIFY:
            me->m_bChangeUpdatePoly = true;
            break;
        case WM_SCENE_TIME_CHANGED_NOTIFY:
            me->m_fLastTimeWeHadTimeChangeMessage = NiGetCurrentTimeInSec();
            me->m_fCurrentTime = ((float) wParam)*TIMEVALUE_TO_SECONDS;
            break;
        case WM_CAMERA_CHANGE_NOTIFY:
            {
                int iOldCamOffset = lParam;
                int iNewCamOffset = wParam;
                CheckMenuItem( hMenu, ID_CAMERA + iOldCamOffset, 
                    MF_BYCOMMAND|MF_UNCHECKED);
                CheckMenuItem( hMenu, ID_CAMERA + iNewCamOffset, 
                    MF_BYCOMMAND|MF_CHECKED);
                /*NiSceneViewer* pkViewer = 
                    me->m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();

                NiCamera* pkCam = pkViewer->GetCamera(iOldCamOffset);
                pkCam->DetachScreenPoly(me->m_spNDLLogo);
                pkCam = pkViewer->GetCamera(iNewCamOffset);
                pkCam->AttachScreenPoly(me->m_spNDLLogo);*/

            }
            break;
        case WM_OVERDRAW_TOGGLE_NOTIFY :
            if (wParam != 0)
                CheckMenuItem( hMenu, IDM_OVERDRAW, MF_BYCOMMAND|MF_CHECKED);
            else
                CheckMenuItem( hMenu, IDM_OVERDRAW, MF_BYCOMMAND|MF_UNCHECKED);
            break;
        case WM_WIREFRAME_TOGGLE_NOTIFY :
            if (wParam != 0)
                CheckMenuItem( hMenu, IDM_WIREFRAME, MF_BYCOMMAND|MF_CHECKED);
            else
                CheckMenuItem( hMenu, IDM_WIREFRAME, MF_BYCOMMAND|MF_UNCHECKED);
            break;
        case WM_SELECTION_CHANGED_NOTIFY:
            
            break;
        case WM_PAINT:
            break;
        case WM_SIZE:
        {
            CHECK_MEMORY();
            me->InitMenu(hMenu);
            me->m_kViewerInfo.kDimensions.x = LOWORD(lParam);
            me->m_kViewerInfo.kDimensions.y = HIWORD(lParam);
            RECT kMainRect;
            GetClientRect(hWnd, &kMainRect);
            char acString[256];
            sprintf(acString, "right = %d bottom = %d\n", kMainRect.right, kMainRect.bottom);
            NiOutputDebugString(acString);
            sprintf(acString, "width = %d height = %d\n", (int)LOWORD(lParam), (int)HIWORD(lParam));
            NiOutputDebugString(acString);

            me->m_kViewerInfo.kLocation.x = kMainRect.left;
            me->m_kViewerInfo.kLocation.y = kMainRect.top;
            
            if(me->m_bInit)
            {
                int iX = me->m_kViewerInfo.kDimensions.x*0.01f;
                int iY = me->m_kViewerInfo.kDimensions.y*0.11f;
                NiSceneViewer* pkSceneViewer = 
                    me->m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();
                pkSceneViewer->SetConsoleLocation(iX, iY );
            }

            me->m_pkUtility->Max()->MakeExtendedViewportActive(me->m_kViewerInfo.hWnd);
            if(!me->m_bInit )
            {
                //NiMessageBox("Getting resize call", "MiViewWindow Proc");
                LRESULT lResult = DefWindowProc(hWnd,message,wParam,lParam);
                me->InitializeSceneViewerWindow();
                me->m_bInit = true;
                me->m_kViewerInfo.bWindowActive = true;
                return lResult;
            }
            me->m_pkUtility->Max()->MakeExtendedViewportActive(me->m_kViewerInfo.hWnd);
            DisableAccelerators();
            SetFocus(me->m_kViewerInfo.hWnd);
            break;
       /* case WM_INITMENUPOPUP:
        case WM_INITMENU:
            {
                char acMenuHandle[256];
                sprintf(acMenuHandle, "Opening Menu: %d", wParam);
                MessageBox(hWnd, acMenuHandle,"Menu",MB_OK);
            }
            break;*/
        }
        case WM_COMMAND:
        {
            switch (LOWORD(wParam))
            {
                case IDM_UPDATE_VIEWPORT:
                    me->m_bNeedsUpdate = true;
                    break;
                case IDM_USE_CS_KEYFRAMES:
                    if (me->m_iCSAsKeyframe)
                    {
                        CheckMenuItem( hMenu, IDM_USE_CS_KEYFRAMES,
                            MF_BYCOMMAND|MF_UNCHECKED);
                        me->m_iCSAsKeyframe = FALSE;
                    }
                    else
                    {
                        CheckMenuItem( hMenu, IDM_USE_CS_KEYFRAMES, 
                            MF_BYCOMMAND|MF_CHECKED);
                        me->m_iCSAsKeyframe = TRUE;
                    }
                    break;
                case IDM_USE_MAX_MOUSE_EMULATION:
                   if (me->m_bUseMaxMouseCommands)
                   {
                      CheckMenuItem( hMenu, IDM_USE_MAX_MOUSE_EMULATION, 
                          MF_BYCOMMAND|MF_UNCHECKED);
                      me->m_bUseMaxMouseCommands = false;
                   }
                   else
                   {
                      CheckMenuItem( hMenu, IDM_USE_MAX_MOUSE_EMULATION,
                          MF_BYCOMMAND|MF_CHECKED);
                      me->m_bUseMaxMouseCommands = true;
                   }
                   break;
                case IDM_USE_MAX_ANIM:
                    if(me->m_bUseMaxAnimTiming)
                    {
                      CheckMenuItem( hMenu, IDM_USE_MAX_ANIM, 
                          MF_BYCOMMAND|MF_UNCHECKED);
                      me->m_bUseMaxAnimTiming = false;
                    }
                    else
                    {
                      CheckMenuItem( hMenu, IDM_USE_MAX_ANIM,
                          MF_BYCOMMAND|MF_CHECKED);
                      me->m_bUseMaxAnimTiming = true;
                    }
                    break;
                case IDM_STRIPIFYCHECK:
                    me->m_bStripifyForViewer = !m_bStripifyForViewer;
                    if (me->m_bStripifyForViewer)
                    {
                        CheckMenuItem( hMenu, IDM_STRIPIFYCHECK, 
                          MF_BYCOMMAND|MF_CHECKED);
                    }
                    else
                    {
                        CheckMenuItem( hMenu, IDM_STRIPIFYCHECK, 
                          MF_BYCOMMAND|MF_UNCHECKED);
                    }
                    break;
                case IDM_OPTIONS_EDIT_UIMAP:
                    me->RunEditUIMap();
                    break;
                case IDM_OPTIONS_SCENEGRAPHVIEW:
                    me->RunTreeView();
                    break;
                case IDM_OPTIONS_BACKGROUNDCOLOR:
                    me->RunColorDialog();
                    break;
                case IDM_WIREFRAME:
                    me->m_kViewerInfo.pkUIMap->SendCommand(
                        new NiWireframeCommand());
                    break;
                case IDM_OVERDRAW:
                    me->m_kViewerInfo.pkUIMap->SendCommand(
                        new NiOverdrawIndicatorCommand());
                    break;
                case IDM_VIEW_MAXVIEW:
                    {
                        POINT pt;
                        NiSceneViewerWindow * pkWindow = 
                            me->m_kViewerInfo.pkSceneViewerWindow;
                        NiSceneMouse* pkMouse = pkWindow->GetMouse();
                        int x,y;
                        pkMouse->GetCurrentMouseLocation(x, y);
                        pt.x = x + 60;
                        pt.y = y + 40;
                        ScreenToClient(hWnd, &pt);
                        ((me->m_pkUtility)->Max())->PutUpViewMenu(hWnd,  pt);
                    }
                    break;
                case IDM_RESET_CAMERA:
                    me->m_kViewerInfo.pkUIMap->SendCommand(
                        new NiCameraResetCommand());
                    break;
                default:
                    if (LOWORD(wParam) >= ID_CAMERA)
                    {
                        // NiMessageBox("Changing Camera", "CamChange");
                        unsigned int uiCamera = LOWORD(wParam) - ID_CAMERA;
                        me->m_kViewerInfo.pkUIMap->SendCommand(
                                                new NiCameraCutToCommand(uiCamera));
                    }
                    break;
            }
            hMenuOpen = false;
        }
           break;
        case WM_MOUSEMOVE:
            if(hMenuOpen)
            {
                int iViewIndex = GetMenuItemCount(hMenu) -1;
                LPRECT pkRect = new RECT;
                GetMenuItemRect(hWnd, hMenu, iViewIndex, pkRect);
                POINT pt;
                pt.x = SHORT(lParam);
                pt.y = LONG(lParam) >> 16;
                if(pkRect->left < pt.x && pkRect->right > pt.x 
                   && pkRect->bottom > pt.y && pkRect->top < pt.y)
                {
                    ((me->m_pkUtility)->Max())->PutUpViewMenu(hWnd,  pt);
                }
            }
            break;
        case WM_MBUTTONDOWN:
        case WM_LBUTTONDOWN:
           /*me->m_pkUtility->Max()->MakeExtendedViewportActive(me->m_kViewerInfo.hWnd);
           hMenuOpen = false;
           break;*/
        case WM_RBUTTONDOWN:
           me->m_pkUtility->Max()->MakeExtendedViewportActive(me->m_kViewerInfo.hWnd);
           DisableAccelerators();
           SetFocus(me->m_kViewerInfo.hWnd);
           if(!hMenuOpen)
           {
               POINT pt;
               pt.x = LOWORD(lParam);
               pt.y = HIWORD(lParam);
               
               if(pt.x < me->m_kViewerInfo.kDimensions.x*0.21f && 
                  pt.y < me->m_kViewerInfo.kDimensions.y*0.11f )
               {
                    ClientToScreen( hWnd, &pt);
                    TrackPopupMenu( hMenu, TPM_RIGHTALIGN|TPM_TOPALIGN, 
                                     pt.x, pt.y, 0, hWnd, NULL);
                    hMenuOpen = true;
                    return 0;
               }
               else if( pt.x > me->m_kViewerInfo.kDimensions.x*0.79f && 
                        pt.y < me->m_kViewerInfo.kDimensions.y*0.11f )
               {
                   me->m_bNeedsUpdate = true;
               }
           }
           else
               hMenuOpen = false;
           break;
        case WM_CHAR:
            if(wParam == 'z')
            {
                if(me->m_bMessageBrowserActivated) 
                    me->m_bMessageBrowserActivated = false;
                else 
                    me->m_bMessageBrowserActivated = true;
            }
            break;
        
  };
  return NiWin32SceneViewerWindow::WinProc(hWnd, message, wParam, lParam);
}

//---------------------------------------------------------------------------

bool MiViewWindow::IsActive()
{
   return m_kViewerInfo.bWindowActive;
}

//---------------------------------------------------------------------------

bool IsWindowsNT()
{
    OSVERSIONINFO info;

    info.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

    GetVersionEx(&info);

    // NT version 5 is Windows 2000
    return(info.dwPlatformId == VER_PLATFORM_WIN32_NT &&
           info.dwMajorVersion < 5);
};
//---------------------------------------------------------------------------

BOOL MiViewWindow::CanCreate()
{
    if(!m_bCheckedForDX8)
    {
        HINSTANCE hD3D8DLL = LoadLibrary( "D3D8.DLL" );
    
        if(hD3D8DLL == NULL)
            m_bHasDX8 = false;
        else
            m_bHasDX8 = true;

        m_bCheckedForDX8 = true;
        FreeLibrary( hD3D8DLL );
    }

    return !IsActive() /*&& !MiViewerPlugin::ms_pkSceneViewerDll->IsRunning()*/ 
        && !IsWindowsNT() && m_bHasDX8;
}

//---------------------------------------------------------------------------

void MiViewWindow::SetUtility( MiViewport* util)
{
   m_pkUtility = util;
}

//---------------------------------------------------------------------------
void MiViewWindow::BuildSceneGraph()
{
    CHECK_MEMORY();
    m_kRefTargets.RemoveAll();
    DeleteAllRefs();

    Interface * pkMaxInterface;
    INode *  pkMaxRoot;

    if (!m_pkUtility)
        return;

    
    bool bOldCamExists = false;
    NiMatrix3 kOldCamMatrix;
    NiPoint3 kOldTranslation;
    if(m_kViewerInfo.spScene != NULL)
    {
        NiNode* pkTemp = NULL;
        m_kViewerInfo.spScene->CheckOutSceneGraph(pkTemp, false);
        NiAVObject* pkOldCam = pkTemp->GetObjectByName(
            "Converted MAX Viewport Camera");
        if (pkOldCam)
        {
            bOldCamExists = true;
            kOldCamMatrix = pkOldCam->GetWorldRotate();
            kOldTranslation = pkOldCam->GetWorldTranslate();
        }
        m_kViewerInfo.spScene->DeleteScene(); 
    }

    pkMaxInterface = m_pkUtility->Max();
    pkMaxRoot = pkMaxInterface->GetRootNode();

    int iRefCount = 0;
    AttachReferences(pkMaxRoot, iRefCount);
    
    NiNode* pkScene = NULL;
    // we want the conversion to occur in its own scope
    // so the NiMAXConverter destructor gets called
#ifndef _DEBUG 
    try 
#endif
    {

        NiMAXConverter::Init();
 
        NiMAXConverter converter;

        bool bCSAsKeyframe = m_iCSAsKeyframe ? true : false;
        NiMAXAnimationConverter::SetConvertCSAsKeyframes(bCSAsKeyframe);
        NiMAXTextureConverter::SetPlatform(NiDevImageConverter::ANY);
        NiMAXConverter::SetViewerRun(true);

        int iStatus = converter.Convert(pkMaxInterface);
        if (iStatus)
        {
            HandleError(iStatus);
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            return;
        }

        pkScene = new NiNode;
        pkScene->SetSelectiveUpdate(true);
        pkScene->SetSelectiveUpdateRigid(false);

        NiNode* pSceneChild = new NiNode;
        pSceneChild->SetSelectiveUpdate(true);
        pSceneChild->SetSelectiveUpdateRigid(false);
        pkScene->SetAt(0, pSceneChild);
        NiNode* pRoot = converter.GetRoot();
        pSceneChild->SetAt(0, pRoot);
        pkScene->Update(0.0f);

        
        // Add MAX camera if there aren't any other cameras in the scene
        //if (NiMAXCameraConverter::GetCamList().ItemsInList() == 0)
        //{
            NiMAXCameraConverter::CameraInfo *pTemp;
            NiPoint3 offset = NiPoint3::ZERO;
    
            float fAnimStart = pkMaxInterface->GetAnimRange().Start() * SECONDSPERTICK;
            pTemp = new NiMAXCameraConverter::CameraInfo;
            NiMAXCameraConverter::ConvertDefaultCamera(pkMaxInterface, 
                                                   pkScene, 
                                                   pTemp,
                                                   fAnimStart,
                                                   offset);
            // Attach the newly created camera to the scene
            // We have to pack the rotations and translations into the camera
            // from the parent created by CameraConverter to make it possible to
            // tumble the camera correctly
            m_kViewerInfo.spCameraNode = new NiNode;
            if (bOldCamExists)
            {
                pTemp->spCam->SetTranslate(kOldTranslation);
                pTemp->spCam->SetRotate(kOldCamMatrix);
            }
            else
            {
                pTemp->spCam->SetTranslate(pTemp->spCamNode->GetTranslate());
                pTemp->spCam->SetRotate(pTemp->spCamNode->GetRotate()*
                                        pTemp->spCam->GetRotate());
            }

            m_kViewerInfo.spCameraNode->AttachChild(pTemp->spCam);
            pTemp->spCam->SetName("Converted MAX Viewport Camera");
            BuildAllCameras( m_kViewerInfo.spCameraNode, pkScene );

            delete pTemp;
        //}


        INode* pkNode = GetCOREInterface()->GetRootNode();


        NiMAXConverter::Shutdown();
        int iMAXFrameRate = GetFrameRate();
        int iMAXTicksPerFrame = GetTicksPerFrame();
        float fTimeConversionFactor = (float)(iMAXFrameRate*iMAXTicksPerFrame);
        float fStartTime = (float) converter.GetAnimStart();
        float fEndTime = (float)(converter.GetAnimEnd());
        m_kViewerInfo.fAnimationLoopStartTime = fStartTime / fTimeConversionFactor;
        m_kViewerInfo.fAnimationLoopEndTime = fEndTime / fTimeConversionFactor;
        m_kViewerInfo.kBackgroundColor = converter.GetBackGround();
    }
#ifndef _DEBUG     
    catch (...)
    {
        NiMessageBox("An exception has occured during export and your "
            "Max file did not properly export. Press OK to continue", 
            "Export Exception");
        NiNode* pkNode = new NiNode();
        pkNode->IncRefCount();
        m_kViewerInfo.spScene = new NiScene();
        m_kViewerInfo.spScene->CheckInSceneGraph(pkNode);
        return;
    }
#endif
    pkScene->IncRefCount();

    NiAVObject* pkObj = pkScene->GetObjectByName("PhysicsSim");

    if (pkObj)
    {
        pkObj->SetName("PhysicsDisabled");

        NiMessageBox("Havok physics content is disabled if an embedded Gamebryo view exists,"
                " since the embedded Gamebryo view allows for time to be moved backward and forward.",
                "Warning - Disabling Havok Physics Content");
    }

    bool bSelectiveUpdate, bRigid;
    pkScene->SetSelectiveUpdateFlags(bSelectiveUpdate, false, bRigid);

    pkScene->Update(0.0f);
    if(m_kViewerInfo.spScene != NULL)
        m_kViewerInfo.spScene->CheckInSceneGraph(pkScene);
    else
    {
        m_kViewerInfo.spScene = new NiScene();
        m_kViewerInfo.spScene->CheckInSceneGraph(pkScene);
    }
    CHECK_MEMORY();
    
}
//---------------------------------------------------------------------------
unsigned long _stdcall RenderIdleThreadFunc( void *data)
{
    CHECK_MEMORY();
   MiViewWindow* me;

   me = (MiViewWindow*)data;

   while (me->IsActive())
   {
       me->DoIdle();
   }
   NiSceneViewerWindow* pkWindow =  (me->GetViewerInfo())->pkSceneViewerWindow;
   NiSceneViewer* pkViewer = pkWindow->GetSceneViewer();
   if(pkViewer)
       pkViewer->End();
    CHECK_MEMORY();
   return 0;
}
//---------------------------------------------------------------------------
SceneViewerInfo* MiViewWindow::GetViewerInfo()
{
    return &m_kViewerInfo;
}
//---------------------------------------------------------------------------
void MiViewWindow::InitializeSceneViewerWindow()
{
    CHECK_MEMORY();
    
    // create the application

    
    m_kViewerInfo.pkSceneViewerWindow = 
        new NiWin32SceneViewerWindow(m_kViewerInfo.pcWindowTitle,
                                   (int)m_kViewerInfo.kDimensions.x,
                                   (int)m_kViewerInfo.kDimensions.y);

    if (!m_kViewerInfo.pkSceneViewerWindow)
    {
        NiMessageBox("Unable to create application","Test");
        m_kViewerInfo.bAppIsDead = true;
        m_kViewerInfo.bWindowActive = false;
    }

    ((NiWin32SceneViewerWindow*)m_kViewerInfo.pkSceneViewerWindow)->SetWindowClassName(
                                                            m_kViewerInfo.pcWindowTitle);

    // Set reference
    NiWin32SceneViewerWindow::SetInstanceReference(m_kViewerInfo.hI);

        // create the application window
    NiWindowRef pWnd =
        ((NiWin32SceneViewerWindow*)m_kViewerInfo.pkSceneViewerWindow)->CreateMainWindow(
                                                            m_kViewerInfo.iWinMode, 
                                                            m_kViewerInfo.hWnd);

    HWND hRenderWindow = 
        ((NiWin32SceneViewerWindow*)m_kViewerInfo.pkSceneViewerWindow)->GetRenderWindowReference();

    SetWindowLong(hRenderWindow,0,(long)this);
   // If a UIMap isn't specified directly, use the one defined by the filename
    if(m_kViewerInfo.pkUIMap == NULL && m_kViewerInfo.pcUIMapFilename != NULL)
    {
        
        NiConfigurableUIMapLoader::ShowDebugOutputStrings(false);
        NiConfigurableUIMap* pkNewMap =  
            NiConfigurableUIMapLoader::LoadConfigurableUIMapFromFile(
                m_kViewerInfo.pcUIMapFilename, 
                m_kViewerInfo.pkSceneViewerWindow->GetKeyboard(), 
                m_kViewerInfo.pkSceneViewerWindow->GetMouse(),
                m_kViewerInfo.pkSceneViewerWindow->GetGamePad());
        if(pkNewMap != NULL)
        {
            MiViewportConfigurableUIMap* pkMAXMap = 
                new MiViewportConfigurableUIMap(pkNewMap, 
                (NiWin32SceneViewerWindow*)m_kViewerInfo.pkSceneViewerWindow);
            m_kViewerInfo.pkUIMap = pkMAXMap;
            pkMAXMap->SetUseMaxMouseCommands(m_bUseMaxMouseCommands);
            pkMAXMap->SetGamePad(m_kViewerInfo.pkSceneViewerWindow->GetGamePad());
            pkMAXMap->SetKeyboard(m_kViewerInfo.pkSceneViewerWindow->GetKeyboard()); 
            pkMAXMap->SetMouse(m_kViewerInfo.pkSceneViewerWindow->GetMouse());
            pkMAXMap->SetCommandFactory(new NiSceneCommandFactory(pkMAXMap));
            pkMAXMap->SetDeadzone(pkNewMap->GetDeadzone());
        }
        else
            m_kViewerInfo.pkUIMap = NULL;

        delete pkNewMap;
    }

    if(m_kViewerInfo.pkUIMap == NULL)
    {
        m_kViewerInfo.bAppIsDead = true;
        m_kViewerInfo.bWindowActive = false;
    }
    else
        m_kViewerInfo.pkUIMap = m_kViewerInfo.pkUIMap;
    
    NiScreenConsole::SetDefaultFontPath(m_kViewerInfo.pcDefaultFilePath);
    m_kViewerInfo.pkUIMap->Initialize();
    m_kViewerInfo.pkSceneViewerWindow->SetUI(m_kViewerInfo.pkUIMap);
    m_kViewerInfo.pkSceneViewerWindow->SetHardware(!m_kViewerInfo.bSoftware);
    m_kViewerInfo.pkSceneViewerWindow->SetFullscreen(m_kViewerInfo.bFullScreen);
    m_kViewerInfo.pkSceneViewerWindow->SetRendererType(m_kViewerInfo.eRenderer);
    m_kViewerInfo.pkSceneViewerWindow->SetBackgroundColor(m_kViewerInfo.kBackgroundColor);

    if(m_kViewerInfo.spCameraNode != NULL)
    {
        m_kViewerInfo.pkSceneViewerWindow->SetDefaultCamera(
            m_kViewerInfo.spCameraNode);
    }

 
    if (m_kViewerInfo.pkSceneViewerWindow->Initialize(m_kViewerInfo.spScene,
                                                      NULL))
    {
        m_kViewerInfo.bWindowActive = true;
        m_kViewerInfo.bAppIsDead = false;
        m_kViewerInfo.pkSceneViewerWindow->SetFrameRateLimit(
            m_kViewerInfo.uiFrameRate);
        m_kViewerInfo.pkSceneViewerWindow->SetAnimationLooping(
            m_kViewerInfo.bLoopAnimations);
        m_kViewerInfo.pkSceneViewerWindow->SetAnimationLoopEndTime(
            m_kViewerInfo.fAnimationLoopEndTime);
        m_kViewerInfo.pkSceneViewerWindow->PreMainLoop();
    }
    
    m_spNDLLogo = CreateLogoPolygon();
    m_spUpdateHighlighted = CreateHighlightedUpdatePolygon();
//    m_spUpdateSimple = CreateNormalUpdatePolygon();
    NiSceneViewer* pkSceneViewer = 
        m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();

    pkSceneViewer->SetAnimationMode(false);
    if(m_bUseMaxAnimTiming)
    {
        pkSceneViewer->SetExternalTimeMode(true);
        pkSceneViewer->SetCurrentTime(0.0f);
    }

    for(unsigned int ui = 0; ui < pkSceneViewer->GetCameraCount(); ui++)
    {
        NiCamera* pkCamera = pkSceneViewer->GetCamera(ui);
        pkCamera->AttachScreenPoly(m_spNDLLogo);
        m_kViewerInfo.pkSceneViewerWindow->CalcCameraFrustum(pkCamera);
//        pkCamera->AttachScreenPoly(m_spUpdateSimple);
    }

    int iX = m_kViewerInfo.kDimensions.x*0.01f;
    int iY = m_kViewerInfo.kDimensions.y*0.11f;
    
    pkSceneViewer->SetConsoleLocation(iX, iY );
    m_bNeedsUpdate = false;
    m_bShowingHighlightedUpdatePoly = false;
    m_bChangeUpdatePoly = false;
    m_kTimeListener.SetWindowHandle(m_kViewerInfo.hWnd);

    m_pkUtility->Max()->RegisterCommandModeChangedCallback(
        (MiViewportConfigurableUIMap*)m_kViewerInfo.pkUIMap);
    m_pkUtility->Max()->RegisterRedrawViewsCallback(this);
    m_pkUtility->Max()->RegisterTimeChangeCallback(&m_kTimeListener);
    AddCamerasToMenu();
    // Make the converted MAX Viewport camera the starting camera
    unsigned int uiCamera = pkSceneViewer->GetCameraCount() - 8;
    m_kViewerInfo.pkUIMap->SendCommand(new NiCameraCutToCommand(uiCamera));
    CreateRenderThread();
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------

void MiViewWindow::DoIdle()
{
    if(this == NULL)
        return;
    CHECK_MEMORY();
    long lResult = -1;

    if(m_bNeedsUpdate)
    {
        CHECK_MEMORY();
        WriteConfig();
        BuildSceneGraph();
        m_kViewerInfo.pkSceneViewerWindow->
            SetDefaultCamera(m_kViewerInfo.spCameraNode);
        m_kViewerInfo.pkSceneViewerWindow->ReinitializeCameras();
        NiSceneViewer* pkSceneViewer = 
            m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();
        pkSceneViewer->End();
        pkSceneViewer->Begin();
        AddCamerasToMenu();

        for(unsigned int ui = 0; ui < pkSceneViewer->GetCameraCount(); ui++)
        {
            NiCamera* pkCamera = pkSceneViewer->GetCamera(ui);
            pkCamera->AttachScreenPoly(m_spNDLLogo);
            pkCamera->DetachScreenPoly(m_spUpdateHighlighted);
            m_kViewerInfo.pkSceneViewerWindow->CalcCameraFrustum(pkCamera);
            //pkCamera->AttachScreenPoly(m_spUpdateSimple);
        }
        m_bNeedsUpdate = false;
        m_bShowingHighlightedUpdatePoly = false;
        m_bChangeUpdatePoly = false;
        CHECK_MEMORY();
    }

    
    if(m_bChangeUpdatePoly && !m_bShowingHighlightedUpdatePoly)
    {
        NiSceneViewer* pkSceneViewer = 
            m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();

        for(unsigned int ui = 0; ui < pkSceneViewer->GetCameraCount(); ui++)
        {
            NiCamera* pkCamera = pkSceneViewer->GetCamera(ui);
            //pkCamera->DetachScreenPoly(m_spUpdateSimple);
            pkCamera->AttachScreenPoly(m_spUpdateHighlighted);
        }
        m_bShowingHighlightedUpdatePoly = true;
        m_bChangeUpdatePoly = false;
    }

    if(m_kViewerInfo.bWindowActive && m_bInit)
    {
        NiSceneViewer* pkViewer = 
            m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();
        
        if(m_kViewerInfo.pkUIMap != m_kViewerInfo.pkSceneViewerWindow->GetUI())
        {
            NiUIMap* pkMap = m_kViewerInfo.pkSceneViewerWindow->GetUI();
            m_kViewerInfo.pkUIMap->Initialize();
            m_kViewerInfo.pkSceneViewerWindow->SetUI(m_kViewerInfo.pkUIMap);
            delete pkMap;
        }

        ((MiViewportConfigurableUIMap*)m_kViewerInfo.pkUIMap)->SetUseMaxMouseCommands(
            m_bUseMaxMouseCommands);
        if(m_bUseMaxAnimTiming)
        {
            pkViewer->SetExternalTimeMode(true);
            float fTime = m_pkUtility->Max()->GetTime()*TIMEVALUE_TO_SECONDS;
            pkViewer->SetCurrentTime(fTime);
        }
        else
        {
            pkViewer->SetExternalTimeMode(false);
            if(m_pkUtility->Max()->IsAnimPlaying())
                pkViewer->SetAnimationMode(true);
            else
                pkViewer->SetAnimationMode(false);

        }

        lResult = m_kViewerInfo.pkSceneViewerWindow->MainLoopTick();
        if(lResult != 1)
            m_kViewerInfo.bWindowActive = false;
        
        if(!m_bUseMaxAnimTiming && m_pkUtility->Max()->IsAnimPlaying())
        {
            /*int iCurrentTimeValue = pkViewer->GetCurrentTime() * SECONDS_TO_TIMEVALUE;
            int iEndTimeValue = m_kViewerInfo.fAnimationLoopEndTime * SECONDS_TO_TIMEVALUE;
            iCurrentTimeValue = iCurrentTimeValue % iEndTimeValue;
            m_pkUtility->Max()->SetTime(iCurrentTimeValue);*/
        }

    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void MiViewWindow::proc(Interface *ip)
{
//    SendMessage(m_kViewerInfo.hWnd, WM_SCENE_GRAPH_CHANGED_NOTIFY, 0,0);
}
//---------------------------------------------------------------------------

void MiViewWindow::CreateRenderThread()
{
    DWORD dwThreadId; 

    m_hThread = CreateThread( 
        NULL,                     // no security attributes 
        0,                        // use default stack size  
        &RenderIdleThreadFunc,    // thread function 
        (void*)this,              // argument to thread function 
        0,                        // use default creation flags 
        &dwThreadId);     
}

//---------------------------------------------------------------------------
NiScreenPolygon* MiViewWindow::CreateLogoPolygon ()
{
    CHECK_MEMORY();
    // geometry
    NiPoint3 pPts[4] =
    {
        NiPoint3(0.01f, 0.89f, 0.01f),
        NiPoint3(0.21f, 0.89f, 0.01f),
        NiPoint3(0.21f, 0.99f, 0.01f),
        NiPoint3(0.01f, 0.99f, 0.01f)
    };

    // texture coordinates
    NiPoint2 pTUVs[4] =
    {
        NiPoint2(0.0f, 1.0f),
        NiPoint2(1.0f, 1.0f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f)
    };

    NiScreenPolygon* pPoly = new NiScreenPolygon(4,pPts,pTUVs,NULL);

    char acString[256];
    sprintf(acString, "%s%s%s", GetCOREInterface()->GetDir(APP_MAXROOT_DIR),
        "plugins\\MaxImmerse\\", "ndl.tga");

    // texture for screen space polygon
    NiTexturingProperty* pkTexProp = new NiTexturingProperty(acString);
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pPoly->AttachProperty(pkTexProp);

    // use vertex colors
    NiVertexColorProperty* pVertex = new NiVertexColorProperty;
    pVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pPoly->AttachProperty(pVertex);

    // use alpha blending
    NiAlphaProperty* pAlpha = new NiAlphaProperty;
    pAlpha->SetAlphaBlending(true);
    pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    pPoly->AttachProperty(pAlpha);
    CHECK_MEMORY();

    return pPoly;
}

//---------------------------------------------------------------------------

NiScreenPolygon* MiViewWindow::CreateHighlightedUpdatePolygon ()
{
    CHECK_MEMORY();
    // geometry
    NiPoint3 pPts[4] =
    {
        NiPoint3(0.79f, 0.89f, 0.01f),
        NiPoint3(0.99f, 0.89f, 0.01f),    
        NiPoint3(0.99f, 0.99f, 0.01f),
        NiPoint3(0.79f, 0.99f, 0.01f)
    };

    // texture coordinates
    NiPoint2 pTUVs[4] =
    {
        NiPoint2(0.0f, 1.0f),
        NiPoint2(1.0f, 1.0f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f)
    };

    NiScreenPolygon* pPoly = new NiScreenPolygon(4,pPts,pTUVs,NULL);

    char acString[256];
    sprintf(acString, "%s%s%s", GetCOREInterface()->GetDir(APP_MAXROOT_DIR),
        "plugins\\MaxImmerse\\", "update00.tga");

    // texture for screen space polygon
    NiTexturingProperty* pkTexProp = new NiTexturingProperty(acString);
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pPoly->AttachProperty(pkTexProp);

    // use vertex colors
    NiVertexColorProperty* pVertex = new NiVertexColorProperty;
    pVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pPoly->AttachProperty(pVertex);

    // use alpha blending
    NiAlphaProperty* pAlpha = new NiAlphaProperty;
    pAlpha->SetAlphaBlending(true);
    pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    pPoly->AttachProperty(pAlpha);

    return pPoly;
}
//---------------------------------------------------------------------------
void MiViewWindow::RunTreeView()
{
    CHECK_MEMORY();
    NiNode* pkScene = NULL;
    m_kViewerInfo.spScene->CheckOutSceneGraph( pkScene, false);

    m_kSceneViewerWrapper.RunSceneGraphTreeViewer(m_kViewerInfo.hI, 
                                                  m_kViewerInfo.hWnd,
                                                  pkScene);
    m_kViewerInfo.spScene->CheckInSceneGraph( pkScene);
}
//---------------------------------------------------------------------------
void MiViewWindow::RunColorDialog()
{
    CHECK_MEMORY();
    NiColor kColor = m_kViewerInfo.pkSceneViewerWindow->GetBackgroundColor();
    if(m_kSceneViewerWrapper.RunColorSelector(m_kViewerInfo.hWnd, kColor))
        m_kViewerInfo.pkSceneViewerWindow->SetBackgroundColor(kColor);

}
//---------------------------------------------------------------------------
void MiViewWindow::RunEditUIMap()
{
    CHECK_MEMORY();
    char acString[256];
    sprintf(acString, "%s%s", GetCOREInterface()->GetDir(APP_MAXROOT_DIR),
        "plugins\\MaxImmerse\\");

    char acExecPath[256];
    sprintf(acExecPath, "%s%s", acString, "ConfigurableUIMapEditor.exe");
    char* pcParentPath = acString;
    char* pcStartFile = m_kViewerInfo.pcUIMapFilename;
    char* pcSelectedUIMap = 
        m_kSceneViewerWrapper.RunConfigurableUIMapEditor(acExecPath, 
                                                         pcParentPath, 
                                                         pcStartFile);
    if(pcSelectedUIMap != NULL)
    {
        m_kViewerInfo.pcUIMapFilename = pcSelectedUIMap;
                NiConfigurableUIMap* pkNewMap =  
        NiConfigurableUIMapLoader::LoadConfigurableUIMapFromFile(
                m_kViewerInfo.pcUIMapFilename, 
                m_kViewerInfo.pkSceneViewerWindow->GetKeyboard(), 
                m_kViewerInfo.pkSceneViewerWindow->GetMouse(),
                m_kViewerInfo.pkSceneViewerWindow->GetGamePad());
        if(pkNewMap != NULL)
        {
            strcpy(m_acUIMapFilename, m_kViewerInfo.pcUIMapFilename);
            MiViewportConfigurableUIMap* pkMAXMap = 
                new MiViewportConfigurableUIMap(pkNewMap, 
                (NiWin32SceneViewerWindow*)m_kViewerInfo.pkSceneViewerWindow);
            m_kViewerInfo.pkUIMap = pkMAXMap;
            pkMAXMap->SetUseMaxMouseCommands(m_bUseMaxMouseCommands);
            pkMAXMap->SetGamePad(m_kViewerInfo.pkSceneViewerWindow->GetGamePad());
            pkMAXMap->SetKeyboard(m_kViewerInfo.pkSceneViewerWindow->GetKeyboard()); 
            pkMAXMap->SetMouse(m_kViewerInfo.pkSceneViewerWindow->GetMouse());
            pkMAXMap->SetCommandFactory(new NiSceneCommandFactory(pkMAXMap));
            pkMAXMap->SetDeadzone(pkNewMap->GetDeadzone());
        }
        delete pcStartFile;
        delete pkNewMap;
    }
}
//---------------------------------------------------------------------------

void MiViewWindow::BuildAllCameras(NiNode* pkCamRootNode, NiNode* pkScene)
{
    CHECK_MEMORY();
      BuildRightCam(pkCamRootNode, pkScene);
      BuildLeftCam(pkCamRootNode, pkScene);
      BuildBottomCam(pkCamRootNode, pkScene);
      BuildTopCam(pkCamRootNode, pkScene);
      BuildBackCam(pkCamRootNode, pkScene);
      BuildFrontCam(pkCamRootNode, pkScene);
      BuildPerspectiveCam(pkCamRootNode, pkScene);
      
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void MiViewWindow::CalculateViewFrustum(NiCamera* pkCamera, NiNode* pkScene)
{
    CHECK_MEMORY();
    if(pkCamera == NULL)
        return;

    float fSceneRadius = pkScene->GetWorldBound().GetRadius();
    float fRight, fTop;

    fRight = fTop = 1.0f / NiSqrt(3.0f);

    int iWidth = m_kViewerInfo.kDimensions.x;
    int iHeight = m_kViewerInfo.kDimensions.y;

    if (iWidth == 0)
        iWidth = 640;
    if (iHeight == 0)
        iHeight = 480;

    if (iWidth > iHeight)
    {
        fRight *= (float) iWidth / (float) iHeight;
    }
    else
    {
        fTop *= (float) iHeight /(float) iWidth;
    }

    NiCamera::Frustum kFrustum = 
    {
        -fRight, fRight, fTop, -fTop, 0.05f  * fSceneRadius, 
            40.0f * fSceneRadius
    };

    pkCamera->SetViewFrustum(kFrustum);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildRightCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Right View Camera"
    pkCamera->SetName("Right");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x + 2.0f * fSceneRadius, 
        kSceneCenter.y, 
        kSceneCenter.z
    );

    NiMatrix3 kRot(
        NiPoint3(-1.0f, 0.0f, 0.0f),
        NiPoint3( 0.0f, 0.0f, 1.0f),
        NiPoint3( 0.0f, 1.0f, 0.0f));

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildLeftCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Left View Camera"
    pkCamera->SetName("Left");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x - 2.0f * fSceneRadius, 
        kSceneCenter.y, 
        kSceneCenter.z
    );

    NiMatrix3 kRot(
        NiPoint3(1.0f,  0.0f, 0.0f),
        NiPoint3(0.0f,  0.0f, 1.0f),
        NiPoint3(0.0f, -1.0f, 0.0f));

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildTopCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Top View Camera"
    pkCamera->SetName("Top");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x , 
        kSceneCenter.y , 
        kSceneCenter.z + 2.0f * fSceneRadius
    );

    NiMatrix3 kRot;
    kRot.MakeIdentity();

    kRot.MakeYRotation(-NI_PI/2.0f);

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildBottomCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Bottom View Camera"
    pkCamera->SetName("Bottom");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    // Rotate and position the camera so that we are looking down the world
    // y-axis and z is up.

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x, 
        kSceneCenter.y , 
        kSceneCenter.z - 2.0f * fSceneRadius
    );

    NiMatrix3 kRot;
    kRot.MakeIdentity();

    kRot.MakeYRotation(NI_PI/2.0f);

    NiMatrix3 kOffsetRot;
    kOffsetRot.MakeIdentity();
    kOffsetRot.MakeZRotation(NI_PI);

    kRot = kOffsetRot*kRot;
    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildFrontCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Front View Camera"
    pkCamera->SetName("Front");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x, 
        kSceneCenter.y - 2.0f * fSceneRadius, 
        kSceneCenter.z 
    );

    NiMatrix3 kRot(
        NiPoint3( 0.0f,  1.0f, 0.0f),
        NiPoint3( 0.0f,  0.0f, 1.0f),
        NiPoint3( 1.0f,  0.0f, 0.0f));

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildBackCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Back View Camera"
    pkCamera->SetName("Back");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x, 
        kSceneCenter.y + 2.0f * fSceneRadius, 
        kSceneCenter.z 
    );

    NiMatrix3 kRot(
        NiPoint3( 0.0f, -1.0f, 0.0f),
        NiPoint3( 0.0f,  0.0f, 1.0f),
        NiPoint3(-1.0f,  0.0f, 0.0f));

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::BuildPerspectiveCam(NiNode* pkCamRootNode, NiNode* pkScene)
{
    NiCamera* pkCamera = new NiCamera();
    CalculateViewFrustum(pkCamera, pkScene);

    // Create the "Back View Camera"
    pkCamera->SetName("Perspective");
    NiBound kSceneBound;
    NiPoint3 kSceneCenter, kInitialCameraPos;
    float fSceneRadius;

    kSceneBound = pkScene->GetWorldBound();
    kSceneCenter = kSceneBound.GetCenter();
    fSceneRadius = kSceneBound.GetRadius();

    kInitialCameraPos = NiPoint3(
        kSceneCenter.x, 
        kSceneCenter.y, 
        kSceneCenter.z
    );

    NiMatrix3 kRot(
        NiPoint3( 0.0f,  1.0f, 0.0f),
        NiPoint3( 0.0f,  0.0f, 1.0f),
        NiPoint3( 1.0f,  0.0f, 0.0f));

    NiMatrix3 kOffsetRot;
    kOffsetRot.MakeZRotation(NI_PI/6.0f);

    kRot = kRot*kOffsetRot;

    NiPoint3 kPoint;
    kRot.GetCol(0,kPoint);

    kInitialCameraPos =  kInitialCameraPos + (kPoint* -2.0f * fSceneRadius);

    pkCamera->SetRotate(kRot);
    pkCamera->SetTranslate(kInitialCameraPos);
    pkCamRootNode->AttachChild(pkCamera);
}
//---------------------------------------------------------------------------
void MiViewWindow::AddCamerasToMenu()
{
    NiMenuRef hMenu;
    int i;

    hMenu = GetCameraMenu();

    while( GetMenuItemCount(hMenu) - 2 > 0)
    {
        RemoveMenu(hMenu, 0, MF_BYPOSITION);
    }

    if(m_kViewerInfo.pkSceneViewerWindow == NULL)
        return;

    NiSceneViewer* pkViewer = 
        m_kViewerInfo.pkSceneViewerWindow->GetSceneViewer();

    if(pkViewer == NULL)
        return;
    
    // Due to the way in which we search the scene graph to accumulate
    // cameras, we must jump through a few hoops to get the cameras
    // to display exactly as they would in the MAX menu.
    // We are inserting items backwards because they appear in proper order 
    // in the scene graph, we have to add them to the menu in reverse order
    // to make them lay out according to MAX's camera menus.

    // First, add all of our MAX Viewport cameras and the converted
    // viewport camera, adding a seperator between the converted camera and
    // every other camera in the scene
    for (i = pkViewer->GetCameraCount() - 1; 
         i > (int) pkViewer->GetCameraCount() - 9 && 
         i < pkViewer->GetCameraCount(); i--)
    {
        const char *pcName = pkViewer->GetCamera(i)->GetName();

        // Converted viewport seperator end
        if(pkViewer->GetCameraCount() - 8 == i)
        {
            InsertMenu(hMenu, 0, MF_SEPARATOR | MF_BYPOSITION, 0, 0);
        }

        char* pcString;
        if (pcName == NULL)
        {
            pcString = new char[12];
            strcpy(pcString, "<noname>");
        }
        else
        {
            pcString = new char[strlen(pcName) + 2];
            strcpy(pcString, pcName);
        }
        
        InsertMenu(hMenu, 0, MF_STRING, ID_CAMERA + i, pcString);
        delete[] pcString;

        // Converted viewport seperator begin
        if(pkViewer->GetCameraCount() - 8 == i)
        {
            InsertMenu(hMenu, 0, MF_SEPARATOR | MF_BYPOSITION, 0, 0);
        }
    }

    int iLastCount = i;

    // Now, in order to add the cameras to the menu as they appear in MAX,
    // we must travel the list from the opposite direction

    for (i = 0; i >= 0 && i <= iLastCount; i++)
    {
        const char *pcName = pkViewer->GetCamera(i)->GetName();
        
        char* pcString;
        if (pcName == NULL)
        {
            pcString = new char[12];
            strcpy(pcString, "<noname>");
        }
        else
        {
            pcString = new char[strlen(pcName) + 2];
            strcpy(pcString, pcName);
        }
        InsertMenu(hMenu, 0, MF_STRING, ID_CAMERA + i, pcString);
        delete[] pcString;
    }

    int id = pkViewer->GetCurrentCameraID();
    CheckMenuItem( hMenu, ID_CAMERA + id, MF_BYCOMMAND|MF_CHECKED);
    NiOverdrawIndicatorCommand::RegisterListener(m_kViewerInfo.hWnd,
       WM_OVERDRAW_TOGGLE_NOTIFY);
    NiWireframeCommand::RegisterListener(m_kViewerInfo.hWnd,
       WM_WIREFRAME_TOGGLE_NOTIFY);
    NiCameraCutToCommand::RegisterListener(m_kViewerInfo.hWnd, 
       WM_CAMERA_CHANGE_NOTIFY);
    NiCameraSwitchCommand::RegisterListener(m_kViewerInfo.hWnd, 
       WM_CAMERA_CHANGE_NOTIFY);

}
//---------------------------------------------------------------------------

NiMenuRef MiViewWindow::GetCameraMenu()
{
    int iViewMenuIndex = GetMenuItemCount(m_hViewportMenu) - 2;
    return GetSubMenu(m_hViewportMenu, iViewMenuIndex);
}
//---------------------------------------------------------------------------
RefResult MiViewWindow::NotifyRefChanged(Interval changeInt, RefTargetHandle hTarget,
  PartID& partID,RefMessage message)
{

    if(message == REFMSG_REF_DELETED || 
       message == REFMSG_REF_ADDED ||
       message == REFMSG_FLAGDEPENDENTS ||
       message == REFMSG_OBJECT_CACHE_DUMPED 
#if MAX_RELEASE > 4000
        || message == REFMSG_NODE_WSCACHE_UPDATED
#endif
      )
        return REF_SUCCEED;

    if (message == REFMSG_TARGET_SELECTIONCHANGE)
    {
        SendMessage(m_kViewerInfo.hWnd, WM_SELECTION_CHANGED_NOTIFY, 0,0);
        return REF_SUCCEED;
    }

    if( message == REFMSG_NODE_LINK) // New Node Added
    {
    }

    if( m_bMessageBrowserActivated)
    {
        char acRefString[256];
        sprintf(acRefString,"Message: %X\n PartID: %d\n", message, partID);
        NiMessageBox(acRefString, "Notify Ref Changed");
    }

    SendMessage(m_kViewerInfo.hWnd, WM_SCENE_GRAPH_CHANGED_NOTIFY, 0,0);
    return REF_SUCCEED;
}
//---------------------------------------------------------------------------
int MiViewWindow::NumRefs()
{
    return m_kRefTargets.GetSize();
}
//---------------------------------------------------------------------------
RefTargetHandle MiViewWindow::GetReference(int i)
{
    if(i < NumRefs())
        return m_kRefTargets.GetAt(i);
    else
        return NULL;
}
//---------------------------------------------------------------------------
void MiViewWindow::SetReference(int i, RefTargetHandle rtarg)
{
    if(i < NumRefs())
        m_kRefTargets.SetAt(i, rtarg);
    else
        m_kRefTargets.Add(rtarg);
}
//---------------------------------------------------------------------------
void MiViewWindow::AttachReferences(INode * pkMaxRoot, int& iIndex)
{
    if(pkMaxRoot == NULL)
        return;

    MakeRefByID(FOREVER ,iIndex++, pkMaxRoot);

    for(int i = 0; i < pkMaxRoot->NumberOfChildren(); i++)
    {
        AttachReferences(pkMaxRoot->GetChildNode(i), iIndex);
    }
}
//---------------------------------------------------------------------------
#define NI_VIEWPORT_MAX_INPUT_MODE _T("MiViewportMaxInputMode")
#define NI_VIEWPORT_MAX_ANIM_TIMING _T("MiViewportMaxAnimTiming")
#define NI_VIEWPORT_MAX_UIMAP _T("MiViewportUIMap")
#define NI_SECTION_NAME _T("Mimmerse")
void MiViewWindow::ReadConfig()
{
    CHECK_MEMORY();
    TCHAR acFilename[MAX_PATH];
    GetCfgFilename(GetCOREInterface(), acFilename);

    int iRet = GetPrivateProfileInt(NI_SECTION_NAME,  NI_VIEWPORT_MAX_ANIM_TIMING,
                              1, acFilename);
    m_bUseMaxAnimTiming = ToBool(iRet);

    iRet = GetPrivateProfileInt(NI_SECTION_NAME,  NI_VIEWPORT_STRIPIFY,
                              1, acFilename);
    m_bStripifyForViewer = ToBool(iRet);
    
    iRet = GetPrivateProfileInt(NI_SECTION_NAME, NI_VIEWPORT_MAX_INPUT_MODE,
                              1, acFilename);
    m_bUseMaxMouseCommands = ToBool(iRet);

    char* pcBuffer = new char[256];
    DWORD dwRet = GetPrivateProfileString(
        NI_SECTION_NAME, 
        NI_VIEWPORT_MAX_UIMAP, 
        m_kViewerInfo.pcUIMapFilename, 
        pcBuffer, 
        255,
        acFilename);

    if(dwRet > 0)
    {
        strcpy(m_kViewerInfo.pcUIMapFilename, pcBuffer);
        strcpy(m_acUIMapFilename, m_kViewerInfo.pcUIMapFilename);
    }
    delete pcBuffer;
}
//---------------------------------------------------------------------------
void MiViewWindow::WriteConfig()
{
    CHECK_MEMORY();
    TCHAR acFilename[MAX_PATH];
    TCHAR acOutput[256];

    GetCfgFilename(GetCOREInterface(), acFilename);

    _stprintf(acOutput, "%d", m_bUseMaxAnimTiming);
    WritePrivateProfileString(NI_SECTION_NAME,  NI_VIEWPORT_MAX_ANIM_TIMING,
                              acOutput, acFilename);
    _stprintf(acOutput, "%d", m_bStripifyForViewer);
    WritePrivateProfileString(NI_SECTION_NAME,  NI_VIEWPORT_STRIPIFY,
                              acOutput, acFilename);
    _stprintf(acOutput, "%d", m_bUseMaxMouseCommands);
    WritePrivateProfileString(NI_SECTION_NAME, NI_VIEWPORT_MAX_INPUT_MODE,
                              acOutput, acFilename);
    _stprintf(acOutput, "%s", m_acUIMapFilename);
    WritePrivateProfileString(NI_SECTION_NAME, NI_VIEWPORT_MAX_UIMAP,
                              acOutput, acFilename);
}
//---------------------------------------------------------------------------

#endif