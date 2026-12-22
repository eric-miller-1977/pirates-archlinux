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
#include "KFMViewerPlugin.h"

NiImplementRTTI(KFMViewerPlugin, NiViewerPlugin);

//---------------------------------------------------------------------------
KFMViewerPlugin::KFMViewerPlugin() :
    NiViewerPlugin("KFM Viewer", "1.0",
        "View KFM files using default viewer.",
        "View KFM files using default viewer.")
{
    CaptureKFMViewerPath();
}
//---------------------------------------------------------------------------
NiPluginInfo* KFMViewerPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiViewerPluginInfo(RENDER_DX8);
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("KFMViewerPlugin");
    pkPluginInfo->SetType("Viewer");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool KFMViewerPlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool KFMViewerPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------
bool KFMViewerPlugin::CanView(NiViewerPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() != "KFMViewerPlugin" ||
        !VerifyVersionString(pkInfo->GetVersion()))
    {
        return false;
    }

    if (m_strKFMViewerPath.IsEmpty())
    {
        CaptureKFMViewerPath();
        if (m_strKFMViewerPath.IsEmpty())
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr KFMViewerPlugin::View(const NiViewerPluginInfo* pkInfo)
{
    // Create the KFM export script.
    NiString strDirectory = m_strAbsolutePluginPath + "..\\..\\Data\\";
    NiString strFile = "KFMVIEWERTEMP";
    NiString strExtension = ".NIF";
    remove(strDirectory + strFile + ".KFM");
    NiScriptInfo* pkKFMScriptInfo = new NiScriptInfo;
    NiExportPluginInfo* pkPluginInfo = new NiExportPluginInfo(strDirectory,
        strFile, strExtension);
    pkPluginInfo->SetName("Controller Extractor");
    pkPluginInfo->SetVersion("1.1");
    pkPluginInfo->SetClassName("NiControllerExtractorPlugin");
    pkPluginInfo->SetType("EXPORT");
    pkPluginInfo->AddParameter("SingleKF", "TRUE");
    pkPluginInfo->AddParameter("ExportedFileName", "TRUE");
    pkPluginInfo->AddParameter("CharacterName", "TRUE");
    pkPluginInfo->AddParameter("UpperCase", "TRUE");
    pkPluginInfo->AddParameter("Separator", "_");
    pkPluginInfo->AddParameter("CreateKFM", "TRUE");
    pkPluginInfo->AddParameter("TransDuration", "0.100000");
    pkPluginInfo->SetBool("CharacterNameInKFMFile", false);
    pkKFMScriptInfo->AddPluginInfo(pkPluginInfo);
    pkPluginInfo = new NiExportPluginInfo(strDirectory, strFile,
        strExtension);
    pkPluginInfo->SetName("NIF Exporter");
    pkPluginInfo->SetVersion("1.0");
    pkPluginInfo->SetClassName("NifExportPlugin");
    pkPluginInfo->SetType("EXPORT");
    pkKFMScriptInfo->AddPluginInfo(pkPluginInfo);
    
    // Run the KFM export script.
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    assert(pkManager);
    NiBatchExecutionResultPtr spBatchExecutionResult = pkManager
        ->ExecuteScript(pkKFMScriptInfo, false);
    if (!spBatchExecutionResult->WasSuccessful())
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Run the registered KFM application.
    NiString strKFMPath = strDirectory + strFile + ".KFM";
    if (!RunKFMViewer(strKFMPath))
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
bool KFMViewerPlugin::SupportsRenderer(NiPluginToolkitRenderer eRenderer)
{
    if (eRenderer == RENDER_DX8)
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void KFMViewerPlugin::CaptureKFMViewerPath()
{
    NiRegistry* pkRegEntry = NiRegistry::Create("HKEY_CLASSES_ROOT\\KFM."
        "Document\\shell\\open\\command");

    if (pkRegEntry)
    {
         pkRegEntry->QueryString("", m_strKFMViewerPath);
         delete pkRegEntry;
    }
}
//---------------------------------------------------------------------------
bool KFMViewerPlugin::RunKFMViewer(NiString strKFMPath)
{
    if (m_strKFMViewerPath.IsEmpty() || strKFMPath.IsEmpty())
    {
        return false;
    }

    // Remove other temporary files.
    NiString strTempFilePath = strKFMPath;
    unsigned int uiIdx = strTempFilePath.FindReverse('.');
    strTempFilePath.SetAt(uiIdx, '\0');
    remove(strTempFilePath + ".set");
    remove(strTempFilePath + ".map");
    remove(strTempFilePath + "_Anim.h");

    // Execute the KFM viewer application.
    NiString strArgs = m_strKFMViewerPath;
    strArgs.Replace("%1", strKFMPath);
    UINT uiRC = WinExec(strArgs, SW_SHOWNORMAL);

    // Handle execution errors.
    if (uiRC == ERROR_BAD_FORMAT)
    {
        MessageBox(NULL, "Invalid KFM viewer executable.", "KFM Viewer Error",
            MB_OK | MB_ICONERROR);
        return false;
    }
    else if (uiRC == 0)
    {
        MessageBox(NULL, "Not enough system resources available\nto run KFM "
            "viewer executable.", "KFM Viewer Error", MB_OK | MB_ICONERROR);
        return false;
    }
    else if (uiRC == ERROR_FILE_NOT_FOUND || uiRC == ERROR_PATH_NOT_FOUND)
    {
        MessageBox(NULL, "Unable to find KFM viewer executable.", "KFM "
            "Viewer Error", MB_OK | MB_ICONERROR);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
