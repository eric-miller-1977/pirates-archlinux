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
#ifndef PERFORMANCEOPTIMIZING_H
#define PERFORMANCEOPTIMIZING_H

#include "DemoModel.h"
#include "MadLabUtils.h"

#include "..\..\Utilities\NiScreenConsole.h"
#include <NiStopWatch.h>
#include <NiSmartPointer.h>
#include <NiMain.h>
#include <NiAnimation.h>

class NiFrameRate;

class PerformanceOptimizing
{
public:
    typedef void (*RecursivePrecacheGeometryFcn)(NiAVObject* pkAVObject);

protected:
    PerformanceOptimizing();

public:
    ~PerformanceOptimizing(void);

    // Static creation function
    static PerformanceOptimizing* Create(NiCamera* pkCamera, 
        NiScreenSpaceCamera* pkSSCamera, NiNode* pkNode, 
        NiTriShape* pkMeshContainer);

    bool Initialize(NiCamera* pkCamera, NiScreenSpaceCamera* pkSSCamera, 
        NiNode* pkNode, NiTriShape* pkMeshContainer);
    bool Shutdown(void);

    static void SetRecursivePrecacheGeometryFunction(
        RecursivePrecacheGeometryFcn pfnPrecache);

    static void SetFrameRate(NiFrameRate* pkFrameRate);
    static void SetPathPrefix(char * pszPathPrefix);
    static void ClearStaticModelFiles(void);
    static void ClearAnimatedModelFiles(void);
    static void AddStaticModelFile(char* pszFileName);
    static void AddAnimatedModelFile(char* pszFileName);

    void InitDemos();
    void AddRemoveModels(int iNumberToAdd);

    // Input-handling overrides
    void ProcessInput();

    void RecalculateModelGrid();
    void FindBestFitGridSizing(unsigned int uiTargetCount);
    void AddModelToGrid(NiAVObject* pkModel);
    void ComputeMeshContainer(NiTriShape* pkBox);
    void ToggleRotateGrid();
    void ToggleWireframe();

    void InitScreenConsole();
    void UpdateScreenConsole();
    bool ScreenConsoleNeedsUpdate();
    void EnableScreenConsole(bool bEnable);
    const char* BoolToString(bool bVar);
    void BatchMeshCullShow(NiNode* pkNode);
    void ToggleBatchRender();
    void BatchRender();
    void Update(float fTime);
    void Render();
    void NextDemoMode();
    void NextModel();
    void SetAnimationSpeed(NiAVObject* pkObject, float fSpeed);
    void ToggleUseClones();
    DemoModel* GetCurrentModel();
    bool LoadStaticModel(const char* pcFilename);
    bool LoadCharacterModel(const char* pcFilename);
    void ToggleBackground();
    void AddRemoveLights(int iNumberToAdd, const NiRTTI* pkRTTI = 0);
    void OptimizeDemoForLighting();
    void RemoveNormalAndSetApplyReplace(NiAVObject* pkObject);
    void SetLightColor(NiAVObject* pkObject, const NiColor& kColor, 
        bool bEmissive);

    static void SetApplyMode(NiAVObject* pkObject, 
        NiTexturingProperty::ApplyMode eMode);

    enum DemoMode 
    {
        DEMO_MULTI_MESH = 0,
        DEMO_MAX_DEMOS
    };

    static RecursivePrecacheGeometryFcn ms_pfnPrecacheGeom;
    static NiFrameRate* ms_pkFrameRate;

    // Camera, Attachment node
    NiCameraPtr m_spCamera;
    NiScreenSpaceCameraPtr m_spSSCamera;
    NiNodePtr m_spAttachmentNode;

    // Root node (where the attach)
    NiNodePtr m_spRootNode;
    // 
    NiTriShapePtr m_spMeshContainer;

    // StopWatches for timing
    NiStopWatch m_kTimerOnIdle;
    NiStopWatch m_kTimerUpdate;
    NiStopWatch m_kTimerClear;
    NiStopWatch m_kTimerClick;
    NiStopWatch m_kTimerSwap;
    // UpdateScreenConsole reports on idle time during OnIdle, so save it:
    unsigned int m_uiLastOnIdleTime; 

    // DEMO_MULTI_MESH: multiple meshes with same materials
    NiPoint3 m_kMeshContainerSize;
    NiPoint3 m_kMeshContainerTopLeftCorner;
    NiPoint3 m_kGridCellIncrement;
    NiPoint3 m_kLastFilledCellIndex;
    NiPoint3 m_kGridCenterAdjustment;
    
    static const char* ms_aacDemoModes[DEMO_MAX_DEMOS];
    DemoMode m_eCurrentMode;
    bool m_bUseUpdateSelected;
    bool m_bForceScreenConsoleUpdate;
    bool m_bBatch;

    // Background
    bool m_bBackground;

    // Lights
    unsigned int m_uiNumLights;
    NiAVObjectPtr m_spDirLight;
    NiAVObjectPtr m_spSpotLight;
    NiAVObjectPtr m_spPointLight;
    NiNodePtr m_spLightRoot;

    // Demo sub-class
    class Demo
    {
    public:
        Demo();
        void Terminate();

        NiNodePtr m_spModelRoot;
        NiTransformControllerPtr m_spRotatingControl;
        NiWireframePropertyPtr m_spWireframe;
        float m_fModelCurrentScaleFactor;
        unsigned int m_uiNumMeshes;
        NiPoint3 m_kMeshContainerCells;
        bool m_bDynamicLighting;

        unsigned int m_uiNumModels;
        unsigned int m_uiCurrentModel;
        DemoModel* m_pkDemoModel;
    };

    Demo m_akDemo[DEMO_MAX_DEMOS];
    // Screen Console for displaying the stats...
    NiScreenConsolePtr m_spScreenConsole;

    unsigned int m_uiUpdateClicks;

    static char ms_pszPathPrefix[_MAX_PATH];
    static NiTArray<char*> ms_aStaticModels;
    static NiTArray<char*> ms_aAnimatedModels;
};

#include "PerformanceOptimizing.inl"

#endif  //PERFORMANCEOPTIMIZING_H
