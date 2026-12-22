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
#ifndef SCENEVIEWERDLL_H
#define SCENEVIEWERDLL_H

#include "NiScene.h"
#include "NiUIMap.h"
#include "NiWin32SceneViewerWindow.h"
#include "NiTreeCtrl.h"

#define SHOWTREEVIEW "TREEVIEW"
#define UIM_FILE "UIMFile"

class SceneViewerInfo : public NiRefObject
{
public:
    SceneViewerInfo();
    ~SceneViewerInfo();

    HINSTANCE m_hI;
    HWND m_hWnd;
    int m_iWinMode;
    bool m_bWindowActive;
    NiScenePtr m_spScene;
    NiUIMap* m_pkUIMap;
    NiPoint2 m_kDimensions;
    NiPoint2 m_kLocation;
    NiRendererType m_eRenderer;
    NiNodePtr m_spCameraNode;
    bool m_bStencilBuffer;
    bool m_bFullScreen;
    bool m_bSoftware;
    NiColor m_kBackgroundColor;
    char* m_pcUIMapFilename;
    char* m_pcDefaultFilePath;
    bool m_bAppIsDead;
    NiBinaryStream* m_pkSceneStream;
    NiSceneViewerWindow* m_pkSceneViewerWindow;
    char* m_pcWindowTitle;
    unsigned int m_uiFrameRate;
    bool m_bLoopAnimations;
    float m_fAnimationLoopStartTime;
    float m_fAnimationLoopEndTime;
};

NiSmartPointer(SceneViewerInfo);
 
// This class is exported from the SceneViewerDll.dll
class CSceneViewerDll : public NiRefObject //: SceneViewerDll
{
public:
    CSceneViewerDll();
    ~CSceneViewerDll();
    
    void Run(SceneViewerInfo* pkViewerInfo);
    void RunThreaded(SceneViewerInfo* pkViewerInfo);
    bool IsRunning();
    void Shutdown();

    char* RunConfigurableUIMapEditor(char* pcExecPath, char* pcParentPath, 
        char* pcStartFile);

    void RunSceneGraphTreeViewer(NiInstanceRef kInstanceRef,
        NiWindowRef kWindowRef, NiNode* pkScene,
        char* pcTitle = "SceneGraph Tree View", int iXPos = CW_USEDEFAULT, 
        int iYPos = CW_USEDEFAULT, int iWidth = 640, int iHeight = 480);

    bool RunColorSelector(NiWindowRef kWindowRef, NiColor& kColor);

protected:
    HANDLE hThread;
    SceneViewerInfoPtr m_spWindow;
    NiTreeCtrl* m_pkTreeControl;

    // Cg Shader Plugin
    HMODULE m_hNiCgShaderLib;
};

NiSmartPointer(CSceneViewerDll);
#endif
