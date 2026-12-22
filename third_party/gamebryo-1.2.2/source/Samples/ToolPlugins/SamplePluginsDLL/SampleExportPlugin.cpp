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
#include "SampleExportPlugin.h"
#include "SampleExportDialog.h"
#include "SampleExportPluginDefines.h"

// RTTI implementation macro.
NiImplementRTTI(SampleExportPlugin, NiExportPlugin);

//---------------------------------------------------------------------------
SampleExportPlugin::SampleExportPlugin() : NiExportPlugin(
    "Sample Export Plug-in",                        // name
    "1.0",                                          // version
    "A sample export plug-in",                      // short description
    "A sample export plug-in that does nothing")    // long description
{
    // If any required internal variables need to be set, set them here.
}
//---------------------------------------------------------------------------
NiPluginInfo* SampleExportPlugin::GetDefaultPluginInfo()
{
    // Create the default parameters for this plug-in.
    NiPluginInfo* pkPluginInfo = new NiExportPluginInfo();
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("SampleExportPlugin");
    pkPluginInfo->SetType("EXPORT");

    // The SAMPLE_KEY_XXXX keys are defined in SampleExportPlugin.h.
    pkPluginInfo->SetFloat(SAMPLE_KEY_FLOAT, 1234.567f);
    pkPluginInfo->SetBool(SAMPLE_KEY_BOOL, false);
    pkPluginInfo->SetValue(SAMPLE_KEY_STRING, "Testing... 1, 2, 3");

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool SampleExportPlugin::HasManagementDialog()
{
    // Since we have parameters that can be changed, we provide a management
    // dialog, otherwise we would return false.
    return true;
}
//---------------------------------------------------------------------------
bool SampleExportPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    // Handle the user interface for manipulating the execution of this
    // NiPlugin.
    // - If the user clicks 'OK', make the input pkInitialInfo match the new
    //   set of parameters and return true.
    // - If the user clicks 'Cancel', then leave the input pkInitialInfo as
    //   it is and return false.

    SampleExportDialog kDialog(m_hModule, hWndParent, pkInitialInfo);

    switch (kDialog.DoModal())
    {
        case IDOK:
            // Copy over the results.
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
bool SampleExportPlugin::CanExport(NiExportPluginInfo* pkInfo)
{
    // Verify that the NiPluginInfo object can actually be executed by
    // this plug-in. If we were to support previous versions, this is where
    // we would agree to handle the NiPluginInfo. Conversion would come in the 
    // actual Export call.

    // Other useful values to check would be:
    // - the name of the plug-in,
    // - the application name if your plug-in is application-dependent 
    //   (which you can get from NiFramework)
    // - if any required parameters exist in this NiPluginInfo

    if (pkInfo->GetClassName() == "SampleExportPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr SampleExportPlugin::Export(
    const NiExportPluginInfo* pkInfo)
{
    // Coming into this method, CanExport has already been called.
    // Therefore, we know that we can actually execute pkInfo.

    // We'll likely want to use the scene graph in this export plug-in,
    // so we'll go ahead and get the scene graph shared data.
    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*) 
        GetSharedData(NiGetSharedDataType(NiSceneGraphSharedData));
 
    // If we do not find scene graph shared data, we cannot complete the
    // processing of the scene graph. Return failure.
    if (!pkSGSharedData)
    {
        // If we want to, we can pop up an NiMessageBox giving a more
        // useful warning.
        NiMessageBox("The Sample Export Plug-in could not find the "
            "NiSceneGraphSharedData!","Scene Graph Shared Data Missing");
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // If you need to get other shared data, do it here...

    // Get the actual parameters for the NiPluginInfo parameter map.
    // These functions will assert in debug mode if the key doesn't exist or
    // if the value is not convertable to the correct primitive type.
    float fSampleFloat = pkInfo->GetFloat(SAMPLE_KEY_FLOAT);
    bool bSampleBool = pkInfo->GetBool(SAMPLE_KEY_BOOL);
    NiString strSampleString = pkInfo->GetValue(SAMPLE_KEY_STRING);

    // You will also likely want to use the file and path specified by
    // the user.
    NiString strFilePath = pkInfo->GetDirectory();
    NiString strFileName = pkInfo->GetFile();

    // While 3ds max and Maya by default only generate one root, other 
    // plug-ins in the pipeline could potentially add new roots.
    for (unsigned int ui = 0; ui < pkSGSharedData->GetRootCount(); ui++)
    {
        NiNodePtr spRoot = pkSGSharedData->GetRootAt(ui);

        // Do something with spRoot, saving out a file using strFilePath and
        // strFileName...
    }

    // Presumably, we have correctly executed our actions on the scene
    // graph. We return success in this case.
    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
const char* SampleExportPlugin::GetFileDescriptorString()
{
    // Return the name of this file type. This is used by file selection
    // dialogs.
    return "My Files (*.myfile)";
}
//---------------------------------------------------------------------------
const char* SampleExportPlugin::GetFileTypeString()
{
    // Return the extension used by this export plug-in.
    return "*.myfile";
}
//---------------------------------------------------------------------------
