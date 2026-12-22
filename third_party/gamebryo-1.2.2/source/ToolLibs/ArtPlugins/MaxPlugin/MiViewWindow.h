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
#ifdef ALLOW_VIEWPORT_RENDERER
#ifndef MI_VIEW_WINDOW
#define MI_VIEW_WINDOW

#include <SceneViewerDll.h>
#include "MiViewportTimeListener.h"
//#include "Max.h"

#define ID_CAMERA  50000      // first id for camera selection menu commands
class MiViewport;

#define NI_VIEWPORT_MAX_INPUT_MODE _T("MiViewportMaxInputMode")
#define NI_VIEWPORT_MAX_ANIM_TIMING _T("MiViewportMaxAnimTiming")
#define NI_VIEWPORT_STRIPIFY _T("MiViewportStripify")
#define NI_VIEWPORT_MAX_UIMAP _T("MiViewportUIMap")


class MiViewWindow : public ViewWindow, public RedrawViewsCallback, public ReferenceMaker
{
   public:
   
      static LRESULT CALLBACK MiWndProc(HWND hWnd,UINT message,WPARAM wParam,LPARAM lParam);
   
      MiViewWindow();
      ~MiViewWindow();
   
      TCHAR* GetName()
      { return _T("Gamebryo Viewer"); }
      HWND CreateViewWindow(HWND hParent, int x, int y, int w, int h);
      void DestroyViewWindow(HWND hWnd);
      BOOL CanCreate();
      bool IsActive();
      void SetUtility( MiViewport* util);
      void InitMenu( HMENU hMenu);
      void BuildSceneGraph();
      void InitializeSceneViewerWindow();
      void DoIdle();
      void CreateRenderThread();

      //for RedrawViewsCallback
      void proc(Interface *ip);

      //for Reference Maker
      RefResult NotifyRefChanged(Interval changeInt, RefTargetHandle hTarget,
          PartID& partID,RefMessage message);
      int NumRefs();
      RefTargetHandle GetReference(int i);
      void SetReference(int i, RefTargetHandle rtarg);

      SceneViewerInfo* GetViewerInfo();

   protected:
      char m_acUIMapFilename[256];

      void ReadConfig();
      void WriteConfig();
      NiScreenPolygon* CreateLogoPolygon();
      //NiScreenPolygon* CreateNormalUpdatePolygon();
      NiScreenPolygon* CreateHighlightedUpdatePolygon();
      void RunTreeView();
      void RunColorDialog();
      void RunEditUIMap();
      
      void AttachReferences(INode * pkMaxRoot, int& iIndex);

      NiMenuRef GetCameraMenu();
      void AddCamerasToMenu();
      void BuildAllCameras(NiNode* pkCamRootNode, NiNode* pkScene);
      void CalculateViewFrustum(NiCamera* pkCamera, NiNode* pkScene);
      void BuildRightCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildLeftCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildTopCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildBottomCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildFrontCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildBackCam(NiNode* pkCamRootNode, NiNode* pkScene);
      void BuildPerspectiveCam(NiNode* pkCamRootNode, NiNode* pkScene);

      MiViewportTimeListener m_kTimeListener;
      bool m_bNeedsUpdate;
      bool m_bChangeUpdatePoly;
      bool m_bShowingHighlightedUpdatePoly;
      bool m_bUseMaxMouseCommands;
      bool m_bUseMaxAnimTiming;
      static BOOL m_bStripifyForViewer;
      static const char m_className[];
      bool m_bInit;
      HANDLE m_hThread;
      float m_fCurrentTime ;
      float m_fLastTimeWeHadTimeChangeMessage;
      // Utility Access
      MiViewport * m_pkUtility;
      SceneViewerInfo m_kViewerInfo;
      int m_iCSAsKeyframe;
      bool m_bMessageBrowserActivated;

      static bool m_bHasDX8;
      static bool m_bCheckedForDX8;
      static HMENU m_hViewportMenu;
      int m_iNumCameras;
      NiScreenPolygonPtr m_spNDLLogo;
      //NiScreenPolygonPtr m_spUpdateSimple;
      NiScreenPolygonPtr m_spUpdateHighlighted;

      CSceneViewerDll m_kSceneViewerWrapper;
      NiTArray<RefTargetHandle> m_kRefTargets;
   
};


#endif
#endif