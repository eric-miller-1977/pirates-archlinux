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
#include "SampleViewerPlugin.h"

// RTTI implementation macro.
NiImplementRTTI(SampleViewerPlugin, NiViewerPlugin);

bool SampleViewerPlugin::ms_bDX8Loaded = false;
bool SampleViewerPlugin::ms_bDX8Checked = false;

//---------------------------------------------------------------------------
SampleViewerPlugin::SampleViewerPlugin() : NiViewerPlugin(
    "Sample Viewer Plug-in",                        // name
    "1.0",                                          // version
    "A sample viewer plug-in",                      // short description
    "A sample viewer plug-in that does nothing")    // long description
{
    // If any required internal variables need to be set, set them here
}
//---------------------------------------------------------------------------
NiPluginInfo* SampleViewerPlugin::GetDefaultPluginInfo()
{
    // Create the default parameters for this plug-in.
    // We use the DX8 renderer. To use another type of renderer, change the
    // enumeration.
    NiPluginInfo* pkPluginInfo = new NiViewerPluginInfo(RENDER_DX8);
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("SampleViewerPlugin");
    pkPluginInfo->SetType("VIEWER");

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool SampleViewerPlugin::HasManagementDialog()
{
    // This plug-in has no parameters that can be changed, so there is no
    // need to provide a management dialog. Return false to indicate this.
    return false;
}
//---------------------------------------------------------------------------
bool SampleViewerPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    // This plug-in has no management dialog, so return false.
    return false;
}
//---------------------------------------------------------------------------
bool SampleViewerPlugin::CanView(NiViewerPluginInfo* pkInfo)
{
    /// Verify that the NiPluginInfo object can actually be executed by
    // this plug-in. If we were to support previous versions, this is where
    // we would agree to handle the NiPluginInfo. Conversion would come in the 
    // actual View call.

    // This plugin uses DX8, so we'll check here to make sure they have the
    // DX8 DLL. Since this could take time, I'll cache the results in a
    // static boolean if we succeed.
    if (!ms_bDX8Checked)
    {
        HMODULE hMod = LoadLibrary("D3D8.DLL");
        if (hMod == NULL)
        {
            ms_bDX8Loaded = false;
        }
        else
        {
            ms_bDX8Loaded = true;
        }
        FreeLibrary(hMod);
        ms_bDX8Checked = true;
    }
    
    // If we did not find DX8, we can't view.
    if (!ms_bDX8Loaded)
    {
        return false;
    }

    // Other useful values to check would be:
    // - the name of the plug-in,
    // - the application name if your plugin is application-dependent 
    //   (which you can get from NiFramework)
    // - if any required parameters exist in this NiPluginInfo

    if (pkInfo->GetClassName() == "SampleViewerPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()) && 
        SupportsRenderer(pkInfo->GetRenderer()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr SampleViewerPlugin::View(
    const NiViewerPluginInfo* pkInfo)
{
    // Coming into this method, CanView has already been called.
    // Therefore, we know that we can actually execute pkInfo.

    // We'll likely want to use the scene graph in this import plug-in,
    // so we'll go ahead and get the scene graph shared data.
    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*) 
        GetSharedData(NiGetSharedDataType(NiSceneGraphSharedData));

    // If we do not find scene graph shared data, we cannot complete the
    // processing of the scene graph. Return failure.
    if (!pkSGSharedData)
    {
        // If we want to, we can pop up an NiMessageBox giving a more
        // useful warning.
        NiMessageBox("The Sample Viewer Plug-in could not find the "
            "NiSceneGraphSharedData!","Scene Graph Shared Data Missing");
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // If you need to get other shared data, do it here...

    // Here is where you would put your viewer code.
    // There are a couple of options as to what you could do here
    // 1) Find an executable file on the disk - This would involve writing
    //    out a temporary file to load with that executable. If you want to
    //    construct a default script to run, you can manually execute it
    //    here. This would allow you to leverage any exporters you have
    //    written.
    //
    //    Finding the viewer could be done multiple ways:
    //    - User variable set through a dialog box
    //    - Look up an application path key in the registry
    //    - Look up a default application associated with a file type
    //      This is usually found in the following registry path:
    //      "HKEY_CLASSES_ROOT\\FILE_TYPE.Document\\shell\\open\\command"
    //    - Look up an application path in an environment variable
    //    - Run your game in a special mode to allow viewing
    //
    // 2) Use an in-application viewer. This is more complicated to write,
    //    but it is easier to debug.

    // Presumably, we have correctly executed our actions on the scene
    // graph. We return success in this case.
    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
bool SampleViewerPlugin::SupportsRenderer(
    NiPluginToolkitRenderer eRenderer)
{
    // This viewer plug-in only supports the DX8 renderer.
    if (eRenderer == RENDER_DX8)
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
