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
#include "NiTextureSwizzlePlugin.h"
#include <NiTextureSwizzle.h>

NiImplementRTTI(NiTextureSwizzlePlugin, NiPlugin);

//---------------------------------------------------------------------------
NiTextureSwizzlePlugin::NiTextureSwizzlePlugin() :
    NiPlugin("Texture Swizzle", "1.0",
    "Swizzle textures",
    "Swizzle textures from platform-independent format into format optimized"
    " for target export platform")
{
}
//---------------------------------------------------------------------------
bool NiTextureSwizzlePlugin::CanExecute(NiPluginInfo* pkInfo)
{
    return pkInfo->GetClassName() == "NiTextureSwizzlePlugin" &&
        VerifyVersionString(pkInfo->GetVersion());
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiTextureSwizzlePlugin::Execute(
    const NiPluginInfo* pkInfo)
{
    // Get the Scene graph from the shared data
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);

    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));
    if (!pkSGSharedData)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    assert(pkInfo->GetType() == "PROCESS");

    for (unsigned int i = 0; i < pkSGSharedData->GetRootCount(); i++)
    {
        NiNode* pkScene = pkSGSharedData->GetRootAt(i);

        NiPluginToolkitRenderer eRenderer = 
            pkSGSharedData->GetRootPlatform(pkScene);

        if (eRenderer == RENDER_PS2)
        {
            NiTextureSwizzle::SwizzlePS2(pkScene);
        }
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
NiPluginInfo* NiTextureSwizzlePlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiPluginInfo;
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiTextureSwizzlePlugin");
    pkPluginInfo->SetType("PROCESS");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiTextureSwizzlePlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool NiTextureSwizzlePlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------
