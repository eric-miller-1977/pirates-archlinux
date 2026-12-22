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
#include "SampleProcessPlugin.h"
#include "SampleProcessDialog.h"
#include "SampleProcessPluginDefines.h"

// RTTI implementation macro.
NiImplementRTTI(SampleProcessPlugin, NiPlugin);

//---------------------------------------------------------------------------
SampleProcessPlugin::SampleProcessPlugin() : NiPlugin(
    "Sample Process Plug-in",                       // name
    "1.0",                                          // version
    "A sample process plug-in",                     // short description
    "A sample process plug-in that does nothing")   // long description
{
    // If any required internal variables need to be set, set them here
}
//---------------------------------------------------------------------------
NiPluginInfo* SampleProcessPlugin::GetDefaultPluginInfo()
{
    // Create the default parameters for this plug-in.
    NiPluginInfo* pkPluginInfo = new NiPluginInfo();
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("SampleProcessPlugin");
    pkPluginInfo->SetType("PROCESS");
    
    // The SAMPLE_KEY_XXXX keys are defined in SampleProcessPlugin.h.
    pkPluginInfo->SetFloat(SAMPLE_KEY_FLOAT, 0.0001f);
    pkPluginInfo->SetBool(SAMPLE_KEY_BOOL, true);
    pkPluginInfo->SetInt(SAMPLE_KEY_INT, 15);
    
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool SampleProcessPlugin::HasManagementDialog()
{
    // Since we have parameters that can be changed, we provide a management
    // dialog, otherwise we would return false.
    return true;
}
//---------------------------------------------------------------------------
bool SampleProcessPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    // Handle the user interface for manipulating the execution of this
    // NiPlugin.
    // - If the user clicks 'OK', make the input pkInitialInfo match the new
    //   set of parameters and return true.
    // - If the user clicks 'Cancel', then leave the input pkInitialInfo as
    //   it is and return false.

    SampleProcessDialog kDialog(m_hModule, hWndParent, pkInitialInfo);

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
bool SampleProcessPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    // Verify that the NiPluginInfo object can actually be executed by
    // this plug-in. If we were to support previous versions, this is where
    // we would agree to handle the NiPluginInfo. Conversion would come in the 
    // actual Execute call.

    // Other useful values to check would be:
    // - the name of the plug-in,
    // - the application name if your plug-in is application-dependent 
    //   (which you can get from NiFramework)
    // - if any required parameters exist in this NiPluginInfo

    if (pkInfo->GetClassName() == "SampleProcessPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr SampleProcessPlugin::Execute(
    const NiPluginInfo* pkInfo)
{
    // Coming into this method, CanExecute has already been called.
    // Therefore, we know that we can actually execute pkInfo.

    // We'll likely want to use the scene graph in this process plug-in,
    // so we'll go ahead and get the scene graph shared data.
    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*) 
        GetSharedData(NiGetSharedDataType(NiSceneGraphSharedData));

    // If we do not find scene graph shared data, we cannot complete the
    // processing of the scene graph. Return failure.
    if (!pkSGSharedData)
    {
        // If we want to, we can pop up an NiMessageBox giving a more
        // useful warning.
        NiMessageBox("The Sample Process Plug-in could not find the "
            "NiSceneGraphSharedData!","Scene Graph Shared Data Missing");
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // If you need to get other shared data, do it here...

    // Get the actual parameters for the NiPluginInfo parameter map.
    // These functions will assert in debug mode if the key doesn't exist or
    // if the value is not convertable to the correct primitive type.
    float fSampleFloat = pkInfo->GetFloat(SAMPLE_KEY_FLOAT);
    bool bSampleBool = pkInfo->GetBool(SAMPLE_KEY_BOOL);
    int iSampleInt = pkInfo->GetInt(SAMPLE_KEY_INT);

    // While 3ds max and Maya by default only generate one root, other 
    // plug-ins in the pipeline could potentially add new roots.
    for (unsigned int ui = 0; ui < pkSGSharedData->GetRootCount(); ui++)
    {
        NiNodePtr spRoot = pkSGSharedData->GetRootAt(ui);

        // Do something with spRoot...
    }

    // Presumably, we have correctly executed our actions on the scene
    // graph. We return success in this case.
    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
