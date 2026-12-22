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
#include "SampleImportPlugin.h"

// RTTI implementation macro.
NiImplementRTTI(SampleImportPlugin, NiImportPlugin);

//---------------------------------------------------------------------------
SampleImportPlugin::SampleImportPlugin() : NiImportPlugin(
    "Sample Import Plug-in",                        // name
    "1.0",                                          // version
    "A sample import plug-in",                      // short description
    "A sample import plug-in that does nothing")    // long description
{
   // If any required internal variables need to be set, set them here
}
//---------------------------------------------------------------------------
NiPluginInfo* SampleImportPlugin::GetDefaultPluginInfo()
{
    // Create the default parameters for this plug-in.
    NiPluginInfo* pkPluginInfo = new NiImportPluginInfo;
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("SampleImportPlugin");
    pkPluginInfo->SetType("IMPORT");

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool SampleImportPlugin::HasManagementDialog()
{
    // This plug-in has no parameters that can be changed, so there is no
    // need to provide a management dialog. Return false to indicate this.
    return false;
}
//---------------------------------------------------------------------------
bool SampleImportPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    // This plug-in has no management dialog, so return false.
    return false;
}
//---------------------------------------------------------------------------
bool SampleImportPlugin::CanImport(NiImportPluginInfo* pkInfo)
{
    // Verify that the NiPluginInfo object can actually be executed by
    // this plug-in. If we were to support previous versions, this is where
    // we would agree to handle the NiPluginInfo. Conversion would come in the 
    // actual Import call.

    // Other useful values to check would be:
    // - the name of the plug-in,
    // - the application name if your plug-in is application-dependent 
    //   (which you can get from NiFramework)
    // - if any required parameters exist in this NiPluginInfo

    if (pkInfo->GetClassName() == "SampleImportPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr SampleImportPlugin::Import(
    const NiImportPluginInfo* pkInfo)
{
    // Coming into this method, CanImport has already been called.
    // Therefore, we know that we can actually execute pkInfo.

    // Get the file path specified by the user.
    NiString strFilePath = pkInfo->GetFullFilePath();
    if (strFilePath.IsEmpty())
    {
        // If the file path is empty, we cannot import.
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Grab an instance of the shared data list.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);

    // We'll likely want to use the scene graph in this import plug-in,
    // so we'll go ahead and get the scene graph shared data, creating it
    // if it does not already exist.
    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*) 
        GetSharedData(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
    {
        // Create a new scene graph shared data here.
        pkSGSharedData = new NiSceneGraphSharedData;
        pkDataList->Insert(pkSGSharedData);
    }

    // If you need to get or create further shared data, do it here...

    // Check the import type.
    if (pkInfo->GetImportType() == NiImportPluginInfo::ADD)
    {
        // Perform an 'ADD' operation.
    }
    else if (pkInfo->GetImportType() == NiImportPluginInfo::REPLACE)
    {
        // Perform a 'REPLACE' operation.
    }

    // Presumably, we have correctly executed our actions on the scene
    // graph. We return success in this case.
    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
const char* SampleImportPlugin::GetFileDescriptorString()
{
    // Return the name of this file type. This is used by file selection
    // dialogs.
    return "My Files (*.myfile)";
}
//---------------------------------------------------------------------------
const char* SampleImportPlugin::GetFileTypeString()
{
    // Return the extension used by this import plug-in.
    return "*.myfile";
}
//---------------------------------------------------------------------------
