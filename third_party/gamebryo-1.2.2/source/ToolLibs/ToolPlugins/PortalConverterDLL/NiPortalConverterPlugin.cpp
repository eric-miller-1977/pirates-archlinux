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

#include "StdAfx.h"
#include "NiPortalConverterPlugin.h"
#include "PortalConverter.h"

NiImplementRTTI(NiPortalConverterPlugin, NiPlugin);

//---------------------------------------------------------------------------
NiPortalConverterPlugin::NiPortalConverterPlugin() :
    NiPlugin("Portal Converter", "2.0", "Converts tagged geometry to "
    "portals.", "Converts a scene graph with the proper tagged geometry to "
    "one with NiPortal and NiWall objects.")
{
}
//---------------------------------------------------------------------------
bool NiPortalConverterPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NiPortalConverterPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiPortalConverterPlugin::Execute(
    const NiPluginInfo* pkInfo)
{
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);

    NiSceneGraphSharedData* pkSGSharedData = (NiSceneGraphSharedData*)
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    
    NiNodePtr spScene = pkSGSharedData->GetFullSceneGraph();

    PortalConverter kConverter(spScene);
    NiInfoDialog kDlg("Portal Messages");
    kDlg.SetText(kConverter.Messages());
    kDlg.DoModal();

    NiString strMsg;
    if (!kConverter.Successful())
    {
        strMsg.Format("The Portal Converter did not convert the scene graph "
            "rooted at %s.\nSee the Portal Messages dialog for details.\n",
            spScene->GetName());
        ::MessageBox(0, strMsg, "Portal Converter Error",
            MB_OK | MB_ICONERROR);
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
NiPluginInfo* NiPortalConverterPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiPluginInfo();
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NiPortalConverterPlugin");
    pkPluginInfo->SetType("PROCESS");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NiPortalConverterPlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool NiPortalConverterPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------
