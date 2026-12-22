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

#include "NiSceneViewerDX9Plugin.h"
#include <NiPluginDLLInterface.h>
#include <NiSceneGraphSharedData.h>
#include <NiRendererSharedData.h>
#include <NiTimerSharedData.h>
#include <NiViewerPluginInfo.h>
#include <NiSharedDataList.h>
#include "SceneViewerDll.h"
#include "NiSceneViewerConfigDialog.h"

bool NiSceneViewerDX9Plugin::ms_bDX9Loaded = false;
bool NiSceneViewerDX9Plugin::ms_bDX9Checked = false;

NiImplementRTTI(NiSceneViewerDX9Plugin, NiViewerPlugin);

void PrintOutSceneGraph(NiNode* pkScene)
{
    NiNode* pkTraverserNode = pkScene;
    if (pkTraverserNode != NULL)
    {
        const char* pcName = pkTraverserNode->GetName();
        if (pcName != NULL)
            NiOutputDebugString(pcName);
        else
            NiOutputDebugString("This node has no name.");
        
        if (pkTraverserNode->GetSelectiveUpdate())
            NiOutputDebugString(" SelectedUpdate ");

        if (pkTraverserNode->GetSelectiveUpdateTransforms())
            NiOutputDebugString(" SelectedUpdateTransforms ");

        if (pkTraverserNode->GetSelectiveUpdatePropertyControllers())
            NiOutputDebugString(" SelectedUpdatePC ");

        if (pkTraverserNode->GetSelectiveUpdateRigid())
            NiOutputDebugString(" SelectedUpdateRigid ");

        NiOutputDebugString("\n");

        for (unsigned int ui = 0; ui < pkTraverserNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkTraverserNode->GetAt(ui);
            if (NiIsKindOf(NiNode, pkChild))
                PrintOutSceneGraph((NiNode*)pkChild);
        }
    }
}

//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY void GetPlugins(NiTPtrSet<NiPluginPtr>& kPluginArray)
{
    kPluginArray.Add(new NiSceneViewerDX9Plugin);
}
//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
//---------------------------------------------------------------------------
NiSceneViewerDX9Plugin::NiSceneViewerDX9Plugin() :
    NiViewerPlugin("NiSceneViewerDX9", "1.0", 
    "View NIF files using DX9 viewer plugin", 
    "Views NIF files using the Gamebryo DX9 viewer plugin.")
{
}
//---------------------------------------------------------------------------
NiPluginInfo* NiSceneViewerDX9Plugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiViewerPluginInfo(RENDER_DX9);
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiSceneViewerDX9Plugin");
    pkPluginInfo->SetType("Viewer");
    pkPluginInfo->SetValue(SHOWTREEVIEW, NiString::FromBool(false));
    pkPluginInfo->SetValue(UIM_FILE, m_strAbsolutePluginPath + 
        "..\\..\\Data\\InputMap.uim");

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiSceneViewerDX9Plugin::HasManagementDialog()
{
    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewerDX9Plugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    NiSceneViewerConfigDialog kDialog(m_hModule, hWndParent, pkInitialInfo,
        m_strAbsolutePluginPath + "..\\..\\Data\\", &m_kSceneViewerDll);

    switch(kDialog.DoModal())
    {
    case IDOK:
        // Copy over the results
        pkInitialInfo->RemoveAllParameters();
        kDialog.GetResults()->Clone(pkInitialInfo);
        break;
    case IDCANCEL:
        return false;
        break;
    default:
        assert(false);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiSceneViewerDX9Plugin::CanView(NiViewerPluginInfo* pkInfo)
{
    if (!ms_bDX9Checked)
    {
        HMODULE hMod = LoadLibrary("D3D9.DLL");
        if (hMod == NULL)
            ms_bDX9Loaded = false;
        else
            ms_bDX9Loaded = true;
        FreeLibrary(hMod);
        ms_bDX9Checked = true;
    }
    
    if (!ms_bDX9Loaded)
        return false;

    if (pkInfo->GetClassName() == "NiSceneViewerDX9Plugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    // Have NiSceneViewerDX9Plugin load when the original
    // NiSceneViewerPlugin is requested
    if (pkInfo->GetClassName() == "NiSceneViewerPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiSceneViewerDX9Plugin::View(
    const NiViewerPluginInfo* pkInfo)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    // Get the NiSceneGraphSharedData, creating it if it does not exist.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);
    NiSceneGraphSharedData* pkSGSharedData = NULL;
    pkSGSharedData =(NiSceneGraphSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    NiString strUIMFile = pkInfo->GetValue(UIM_FILE);

    // Replace any .\\ with the absolute path
    if (strUIMFile.Find(".\\") == 0)
    {
        strUIMFile.Replace(".\\", m_strAbsolutePluginPath + "..\\..\\Data\\");
    }

    if (!pkSGSharedData)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);

    NiRendererSharedData* pkRendererSharedData = NULL;
    pkRendererSharedData =(NiRendererSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiRendererSharedData));

    if (!pkRendererSharedData)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    
    NiTimerSharedData* pkTimerSharedData = NULL;
    pkTimerSharedData =(NiTimerSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiTimerSharedData));

    SceneViewerInfo* pkViewerInfo = new SceneViewerInfo();
    pkViewerInfo->m_bFullScreen = pkRendererSharedData->GetFullscreen();
    pkViewerInfo->m_bStencilBuffer = true;  
    pkViewerInfo->m_eRenderer = NI_DX9;
    
    pkViewerInfo->m_kDimensions = pkRendererSharedData->GetWindowSize();
    pkViewerInfo->m_kLocation.x = 0.0f;
    pkViewerInfo->m_kLocation.y = 0.0f;


    pkViewerInfo->m_kBackgroundColor = 
        pkRendererSharedData->GetBackgroundColor();
    pkViewerInfo->m_fAnimationLoopStartTime = pkTimerSharedData->GetStartTime();
    pkViewerInfo->m_fAnimationLoopEndTime = pkTimerSharedData->GetEndTime();

    NiNode* pkScene = pkSGSharedData->GetFullSceneGraph();
    NiNode* pkTreeRoot = pkScene;

    PrintOutSceneGraph(pkScene);
    if (pkViewerInfo->m_spScene != NULL)
        pkViewerInfo->m_spScene->CheckInSceneGraph(pkScene);
    else
    {
        pkViewerInfo->m_spScene = new NiScene();
        pkViewerInfo->m_spScene->CheckInSceneGraph(pkScene);
    }

    pkViewerInfo->m_hI = m_hModule;
    pkViewerInfo->m_iWinMode = SW_SHOWNORMAL;
    char* pcPathString = new char[512];

    NiString strPath = m_strAbsolutePluginPath + "..\\..\\Data\\";
    strcpy(pcPathString, strPath);
    pkViewerInfo->m_pcDefaultFilePath = pcPathString; 

    pkViewerInfo->m_pcUIMapFilename = new char[512];
    strcpy(pkViewerInfo->m_pcUIMapFilename, strUIMFile);

    char* pcTitleString = new char[256];
    NiString strTitle = kFramework.GetAppName() + " Viewer";
    strcpy(pcTitleString, (const char*) strTitle);
    pkViewerInfo->m_pcWindowTitle = pcTitleString;

    pkViewerInfo->m_bLoopAnimations = true;

    pkViewerInfo->m_uiFrameRate = 60;

    if (!pkViewerInfo->m_bFullScreen)
        m_kSceneViewerDll.RunThreaded(pkViewerInfo);
    else
        m_kSceneViewerDll.Run(pkViewerInfo);

    if (pkInfo->GetBool(SHOWTREEVIEW))
    {
        m_kSceneViewerDll.RunSceneGraphTreeViewer(m_hModule, 0,
            pkTreeRoot,"Tree View", 0,0,640,480);
    }
    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
bool NiSceneViewerDX9Plugin::SupportsRenderer(
    NiPluginToolkitRenderer eRenderer)
{
    return (eRenderer == RENDER_DX9);
}
//---------------------------------------------------------------------------
