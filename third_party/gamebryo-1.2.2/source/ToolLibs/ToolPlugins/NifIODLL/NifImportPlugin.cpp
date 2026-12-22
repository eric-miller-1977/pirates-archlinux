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
#include "NifImportPlugin.h"

NiImplementRTTI(NifImportPlugin, NiImportPlugin);

//---------------------------------------------------------------------------
NifImportPlugin::NifImportPlugin() :
    NiImportPlugin("NIF Importer", "1.0", "Imports NIF files.", "Imports "
    "NIF files and stores the result in an NiSceneGraphSharedData object.")
{
}
//---------------------------------------------------------------------------
NiPluginInfo* NifImportPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiImportPluginInfo;
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NifImportPlugin");
    pkPluginInfo->SetType("IMPORT");
    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NifImportPlugin::HasManagementDialog()
{
    return false;
}
//---------------------------------------------------------------------------
bool NifImportPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    return false;
}
//---------------------------------------------------------------------------
bool NifImportPlugin::CanImport(NiImportPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NifImportPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NifImportPlugin::Import(const NiImportPluginInfo* pkInfo)
{
    // Get file path.
    NiString strFilePath = pkInfo->GetFullFilePath();
    if (strFilePath.IsEmpty())
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Get the NiSceneGraphSharedData, creating it if it does not exist.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);
    NiSceneGraphSharedData* pkSGSharedData = NULL;
    pkSGSharedData =(NiSceneGraphSharedData*) 
        pkDataList->Get(NiGetSharedDataType(NiSceneGraphSharedData));

    if (!pkSGSharedData)
    {
        pkSGSharedData = new NiSceneGraphSharedData;
        pkDataList->Insert(pkSGSharedData);
    }
 
    // Load the NIF file.
    NiStream kStream;
    if (!kStream.Load(strFilePath))
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // If NIF file include PS2 geometry, store a pointer to the object
    // that holds the PS2 geometry so it can be accessed by PS2 viewer.
    unsigned int uiObjects = kStream.GetObjectCount();
    for (unsigned int i = 0; i < uiObjects; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);

        if (NiIsKindOf(NiPS2GeometryStreamer, pkObject))
        {
            NiPS2GeometryStreamer* pkPS2Geom =
                (NiPS2GeometryStreamer*) pkObject;

            NiPS2ReadBackSharedData* pkReadBackSharedData =
                (NiPS2ReadBackSharedData*) 
                pkDataList->Get(NiGetSharedDataType(NiPS2ReadBackSharedData));
            
            if (pkReadBackSharedData == NULL)
            {
                pkReadBackSharedData = new NiPS2ReadBackSharedData(NULL, 0);
                pkDataList->Insert(pkReadBackSharedData);
            }
            
            pkReadBackSharedData->SetPS2Geometry(pkPS2Geom);

            break;
        }
    }

    NiNode* pkNode = NiDynamicCast(NiNode, kStream.GetObjectAt(0));
    if (!pkNode)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    if (pkInfo->GetImportType() == NiImportPluginInfo::ADD)
    {
        pkSGSharedData->AddRoot(pkNode, strFilePath, true, RENDER_DX8);
    }
    else if (pkInfo->GetImportType() == NiImportPluginInfo::REPLACE)
    {
        pkSGSharedData->RemoveAllRoots();
        pkSGSharedData->AddRoot(pkNode, strFilePath, true, RENDER_DX8);
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
const char* NifImportPlugin::GetFileDescriptorString()
{
    return "Gamebryo NIF Files (*.nif)";
}
//---------------------------------------------------------------------------
const char* NifImportPlugin::GetFileTypeString()
{
    return "*.nif";
}
//---------------------------------------------------------------------------
