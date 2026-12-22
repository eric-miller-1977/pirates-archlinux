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
#include "NIFViewerPlugin.h"

NiImplementRTTI(NIFViewerPlugin, NiViewerPlugin);

bool NIFViewerPlugin::ms_bDX8Loaded = false;
bool NIFViewerPlugin::ms_bDX8Checked = false;

//---------------------------------------------------------------------------
NIFViewerPlugin::NIFViewerPlugin() :
    NiViewerPlugin("NIF Viewer", "1.1",
    "Views NIF files using the Gamebryo Scene Viewer",
    "Views NIF files using the Gamebryo Scene Viewer application.")
{
    CaptureNIFViewerPath();
}
//---------------------------------------------------------------------------
NiPluginInfo* NIFViewerPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiViewerPluginInfo(RENDER_DX8);
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NIFViewerPlugin");
    pkPluginInfo->SetType("Viewer");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NIFViewerPlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool NIFViewerPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------
bool NIFViewerPlugin::CanView(NiViewerPluginInfo* pkInfo)
{
    if (!ms_bDX8Checked)
    {
        HMODULE hMod = LoadLibrary("D3D8.DLL");
        if (hMod == NULL)
            ms_bDX8Loaded = false;
        else
            ms_bDX8Loaded = true;
        FreeLibrary(hMod);
        ms_bDX8Checked = true;
    }
    
    if (!ms_bDX8Loaded)
    {
        return false;
    }

    if (m_strNIFViewerPath.IsEmpty())
    {
        CaptureNIFViewerPath();
        if (m_strNIFViewerPath.IsEmpty())
        {
            return false;
        }
    }

    if ((pkInfo->GetClassName() == "NiSceneImmerseViewerPlugin" ||
        pkInfo->GetClassName() == "NIFViewerPlugin") &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NIFViewerPlugin::View(const NiViewerPluginInfo* pkInfo)
{
    // Get the NiSceneGraphSharedData, creating it if it does not exist.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);
    NiSceneGraphSharedData* pkSGSharedData = NULL;
    pkSGSharedData =(NiSceneGraphSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);


    HINSTANCE hInst = m_hModule;
    
    NiStream stream;
    stream.InsertObject(pkSGSharedData->GetFullSceneGraph());

    NiString strFilePath = m_strAbsolutePluginPath + "..\\..\\Data\\"
        "NIFVIEWERTEMP.NIF";
    if (strFilePath.Length() == 0)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);

    stream.Save((const char*) strFilePath);

    if (!RunNIFViewer(m_strNIFViewerPath, strFilePath))
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
bool NIFViewerPlugin::SupportsRenderer(NiPluginToolkitRenderer eRenderer)
{
    return eRenderer == RENDER_DX8;
}
//---------------------------------------------------------------------------
bool NIFViewerPlugin::RunNIFViewer(NiString strExecPath, NiString strFile)
{
    if(strExecPath.IsEmpty())
    {
        MessageBox(NULL, "Unable to find the Gamebryo Scene Viewer "
            "executable", "Error!" ,MB_OK | MB_ICONEXCLAMATION);
        return false;
    }

    NiString strArgs = strExecPath;
    strArgs.Replace("%1", strFile);

    UINT uiReturn = WinExec(strArgs, SW_SHOWNORMAL);
    
    if(uiReturn == ERROR_BAD_FORMAT)
    {
        MessageBox(NULL, "Invalid Gamebryo Scene Viewer executable",
                   "Error!" ,MB_OK | MB_ICONEXCLAMATION);
        return false;
    }
    else if(uiReturn == 0)
    {
        MessageBox(NULL, "Not enough resources to run the Gamebryo Scene "
            "Viewer executable", "Error!" ,MB_OK | MB_ICONEXCLAMATION);
        return false;
    }
    else if(uiReturn == ERROR_FILE_NOT_FOUND || 
        uiReturn == ERROR_PATH_NOT_FOUND)
    {
        MessageBox(NULL, "Unable to find the Gamebryo Scene Viewer "
            "executable", "Error!" ,MB_OK | MB_ICONEXCLAMATION);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NIFViewerPlugin::CaptureNIFViewerPath()
{
    NiRegistry* pkRegEntry = NiRegistry::Create("HKEY_CLASSES_ROOT\\NIF."
        "Document\\shell\\open\\command");

    if (pkRegEntry)
    {
         pkRegEntry->QueryString("", m_strNIFViewerPath);
         delete pkRegEntry;
    }
}
//---------------------------------------------------------------------------
