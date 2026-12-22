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

#include "NiPS2ViewerPlugin.h"
#include "NiPSX2Viewer_Interface.h"
#include "NiPSX2DbgStViewer.h"
#include <NiPluginDLLInterface.h>
#include <NiSceneGraphSharedData.h>
#include <NiRendererSharedData.h>
#include <NiViewerPluginInfo.h>
#include <NiSharedDataList.h>
#include "NiPS2ConfigDialog.h"
#include "NiPS2ReadBackSharedData.h"

NiImplementRTTI(NiPS2ViewerPlugin, NiViewerPlugin);

//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY void GetPlugins(NiTPtrSet<NiPluginPtr>& kPluginArray)
{
    kPluginArray.Add(new NiPS2ViewerPlugin);
}
//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
//---------------------------------------------------------------------------
NiPS2ViewerPlugin::NiPS2ViewerPlugin() :
    NiViewerPlugin("PS2 Viewer", "2.0", "View NIF files on the PS2", 
    "Views NIF files on the target PS2 dev station.")
{
}
//---------------------------------------------------------------------------
NiPluginInfo* NiPS2ViewerPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiViewerPluginInfo(RENDER_PS2);
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiPS2ViewerPlugin");
    pkPluginInfo->SetType("Viewer");
    pkPluginInfo->SetValue(IPADDRESS_PARAM, "0.0.0.0");
    pkPluginInfo->SetValue(TARGET_PARAM, "");
    pkPluginInfo->SetValue(VIEWER_TYPE, TARGET_MANAGER);
    pkPluginInfo->SetValue(FIELD_MODE, NiString::FromBool(true));
    pkPluginInfo->SetValue(VIDEO_MODE, NTSC_VIDEO);
    pkPluginInfo->SetValue(ZBUFFER_MODE, ZBUFFER24);
    pkPluginInfo->SetValue(COMPRESS_MODE, NiString::FromBool(false));

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiPS2ViewerPlugin::HasManagementDialog()
{
    return true;
}
//---------------------------------------------------------------------------
bool NiPS2ViewerPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    NiPS2ConfigDialog kDialog(m_hModule, hWndParent, pkInitialInfo);

    switch(kDialog.DoModal())
    {
    case IDOK:
        // Copy over the results
        pkInitialInfo->RemoveAllParameters();
        kDialog.GetResults()->Clone(pkInitialInfo);
        break;
    case IDCANCEL:
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiPS2ViewerPlugin::CanView(NiViewerPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NiPS2ViewerPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiPS2ViewerPlugin::View(const NiViewerPluginInfo* pkInfo)
{
    // Get the NiSceneGraphSharedData, creating it if it does not exist.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);
    NiSceneGraphSharedData* pkSGSharedData = NULL;
    pkSGSharedData =(NiSceneGraphSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);

    NiRendererSharedData* pkRendererSharedData = NULL;
    pkRendererSharedData =(NiRendererSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiRendererSharedData));

    if (!pkRendererSharedData)
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);

    NiStream kStream;
    kStream.InsertObject(pkSGSharedData->GetFullSceneGraph());

    // Check to see if PS2 geometry object has been created. If so, insert
    // it into NiStream.
    NiPS2ReadBackSharedData* pkReadBackSharedData;
    pkReadBackSharedData = (NiPS2ReadBackSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiPS2ReadBackSharedData));
    
    if (pkReadBackSharedData != NULL)
    {
        NiPS2GeometryStreamer* pkPS2Geom =
            pkReadBackSharedData->GetPS2Geometry();
        if (pkPS2Geom != NULL)
        {
            kStream.InsertObject(pkPS2Geom);
        }
    }

    char acLocalDir[NI_MAX_PATH];
    strcpy(acLocalDir, m_strAbsolutePluginPath);
    strcat(acLocalDir, "..\\..\\Data\\PS2\\");

    NiString strViewerType = pkInfo->GetValue(VIEWER_TYPE);
    NiString strZBufferType = pkInfo->GetValue(ZBUFFER_MODE);
    NiString strVideoType = pkInfo->GetValue(VIDEO_MODE);
    bool bFieldMode;
    pkInfo->GetValue(FIELD_MODE).ToBool(bFieldMode);

    bool bTM = strViewerType.EqualsNoCase(TARGET_MANAGER);

    char acSaveDir[_MAX_PATH];
    GetCurrentDirectory(_MAX_PATH, acSaveDir);
    if (!SetCurrentDirectory(acLocalDir))
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }
    
    const char* pcNifName = "SCENE.NIF";
    bool bSave = kStream.Save(pcNifName);
    assert(bSave);

    enum
    {
        // NB: Code called by this code could up to 3 additional args, so
        // MAX_ARGS needs to be big enough to allow that.

        MAX_ARGS = 13
    };

    const char* ppArgv[MAX_ARGS];
    int iArgs = 0;

    ppArgv[iArgs++] = "NifViewer.elf";

    // Disable logging by the NifViewer.
    ppArgv[iArgs++] = "-nolog";

    char acBackground[128];

    NiColor kBackground = pkRendererSharedData->GetBackgroundColor();
    sprintf(acBackground, "%f,%f,%f", kBackground.r, kBackground.g,
        kBackground.b);
    ppArgv[iArgs++] = "-bg";
    ppArgv[iArgs++] = acBackground;
    ppArgv[iArgs++] = "-MaxImmerse";
    if (!bFieldMode)
    {
        ppArgv[iArgs++] = "-frame";
    }

    if (strVideoType.EqualsNoCase(PAL_VIDEO))
    {
        ppArgv[iArgs++] = "-pal";
    }

    if (strZBufferType.EqualsNoCase(ZBUFFER16))
    {
        ppArgv[iArgs++] = "-z16";
    }

    bool bCompress;
    pkInfo->GetValue(COMPRESS_MODE).ToBool(bCompress);

    if (bCompress)
    {
        ppArgv[iArgs++] = "-compress";
    }

    ppArgv[iArgs++] = pcNifName;

    assert(iArgs + 3 <= MAX_ARGS);

    NiPSX2DbgStViewer* pkPSX2DbgStViewer = NULL;

    if (bTM)
    {
        NiString kTarget = pkInfo->GetValue(TARGET_PARAM);
        NiPS2TMViewer_Run(kTarget, acLocalDir, iArgs, ppArgv);
    }
    else
    {
        NiString kDebugIP = pkInfo->GetValue(IPADDRESS_PARAM);
        pkPSX2DbgStViewer = new NiPSX2DbgStViewer(m_hModule, kDebugIP, iArgs,
            ppArgv);
    }

    const char* pcLKFileName = "DATA.LK";

    // read L & K values
    FILE* pkLKFile = fopen(pcLKFileName, "rb");

    if (pkLKFile != NULL)
    {
        NiPSX2ReadBackData* pkLKData;
        int iLKEntries;

        // read number of entries
        fread(&iLKEntries, 1, sizeof(int), pkLKFile);

        assert(iLKEntries > 0);

        // read each entry
        pkLKData = new NiPSX2ReadBackData[iLKEntries];
        fread(pkLKData, 1, iLKEntries * sizeof(pkLKData[0]), pkLKFile);

        fclose(pkLKFile);

        // delete temporary lk file
        _unlink(pcLKFileName);

        if (pkReadBackSharedData == NULL)
        {
            pkDataList->Insert(new NiPS2ReadBackSharedData(pkLKData,
                iLKEntries));
        }
        else
        {
            pkReadBackSharedData->SetReadBackData(pkLKData, iLKEntries);
        }
    }
  
    if (bTM)
    {
        NiPS2TMViewer_Shutdown();
    }

    delete pkPSX2DbgStViewer;

    SetCurrentDirectory(acSaveDir);

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
bool NiPS2ViewerPlugin::SupportsRenderer(NiPluginToolkitRenderer eRenderer)
{
    return eRenderer == RENDER_PS2;
}
//---------------------------------------------------------------------------
