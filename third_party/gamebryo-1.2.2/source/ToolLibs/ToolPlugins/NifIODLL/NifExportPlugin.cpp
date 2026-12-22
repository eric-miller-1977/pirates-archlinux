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
#include "NifExportPlugin.h"
#include "NifExportDialog.h"
#include <NiPS2GeometryStreamer.h>
#include <errno.h>

NiImplementRTTI(NifExportPlugin, NiExportPlugin);

//---------------------------------------------------------------------------
NifExportPlugin::NifExportPlugin() :
    NiExportPlugin("NIF Exporter", "1.1", "Exports NIF files.", "Exports "
    "NIF files from an NiSceneGraphSharedData object.")
{
}
//---------------------------------------------------------------------------
NiPluginInfo* NifExportPlugin::GetDefaultPluginInfo()
{
    NiPluginInfo* pkPluginInfo = new NiExportPluginInfo;
    pkPluginInfo->SetName(m_strName);
    pkPluginInfo->SetVersion(m_strVersion);
    pkPluginInfo->SetClassName("NifExportPlugin");
    pkPluginInfo->SetType("EXPORT");

    pkPluginInfo->SetBool("PlatformGeometry", false);
    pkPluginInfo->SetBool("CompressUV", false);
    pkPluginInfo->SetBool("CompressNorm", false);
    pkPluginInfo->SetBool("CompressColor", false);
    pkPluginInfo->SetBool("CompressWeight", false);

    return pkPluginInfo;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::HasManagementDialog()
{
    return true;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::DoManagementDialog(NiPluginInfo* pkInitialInfo,
    NiWindowRef hWndParent)
{
    unsigned int uiVersion = NiPluginHelpers::GetVersionFromString(
        pkInitialInfo->GetVersion());

    bool bConvertScript = CompareVersions(uiVersion, "1.1");

    if (bConvertScript)
    {
        pkInitialInfo->SetBool("PlatformGeometry", false);
        pkInitialInfo->SetBool("CompressUV", false);
        pkInitialInfo->SetBool("CompressNorm", false);
        pkInitialInfo->SetBool("CompressColor", false);
        pkInitialInfo->SetBool("CompressWeight", false);

        pkInitialInfo->SetVersion(m_strVersion);
    }

    NifExportDialog kDialog(m_hModule, hWndParent, pkInitialInfo);

    int iModal = kDialog.DoModal();

    switch (iModal)
    {
    case IDOK:
        pkInitialInfo->RemoveAllParameters();
        kDialog.GetResults()->Clone(pkInitialInfo);
        break;
    default:
        assert(iModal == IDCANCEL);
        return bConvertScript;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::CanExport(NiExportPluginInfo* pkInfo)
{
    if (pkInfo->GetClassName() == "NifExportPlugin" &&
        VerifyVersionString(pkInfo->GetVersion()))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NifExportPlugin::Export(const NiExportPluginInfo* pkInfo)
{
    // Get file path.
    NiString strFilePath = pkInfo->GetFullFilePath();
    if (strFilePath.IsEmpty())
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Check for existing read-only file.
    if (_access(strFilePath, 2) != 0 &&
        errno == EACCES)
    {
        NiString strMessage;
        strMessage.Format("%s is read-only. The file will not be "
            "overwritten.", strFilePath);
        MessageBox(NULL, strMessage, "Read-Only File", MB_ICONERROR | MB_OK);
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Get the NiSceneGraphSharedData, throwing an error if it does not exist.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    assert(pkDataList);
    NiSceneGraphSharedData* pkSGSharedData = NULL;
    pkSGSharedData = (NiSceneGraphSharedData*)pkDataList->Get(
        NiGetSharedDataType(NiSceneGraphSharedData));
    
    if (!pkSGSharedData)
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    // Save the NIF file.
    NiStream kStream;
    bool bPS2 = true;
        
    // Get the scene graph.
    unsigned int ui = 0;
    for (; ui < pkSGSharedData->GetRootCount(); ui++)
    {
        NiNode* pkRoot = pkSGSharedData->GetRootAt(ui);

        NiPluginToolkitRenderer eRenderer = pkSGSharedData->GetRootPlatform(
            pkRoot);

        if (eRenderer != RENDER_PS2)
        {
            bPS2 = false;
        }

        if (pkSGSharedData->IsRootStreamable(pkRoot))
        {
            kStream.InsertObject(pkRoot);
        }
    }

    // Get the scene graph.
    for (ui = 0; ui < pkSGSharedData->GetRootCount(); ui++)
    {
        NiNode* pkRoot = pkSGSharedData->GetRootAt(ui);
        if (pkSGSharedData->IsRootStreamable(pkRoot))
        {
            InsertCameras(pkRoot, &kStream);
        }
    }

    if (bPS2)
    {
        bool bPlatformGeometry;
        unsigned int uiCompressFlags;

        GetExportOptions(pkInfo, bPlatformGeometry, uiCompressFlags);

        if (bPlatformGeometry)
        {
            ConvertGeometryToPS2(kStream, uiCompressFlags);
        }
    }

    if (!kStream.Save(strFilePath))
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }

    return new NiExecutionResult(NiExecutionResult::EXECUTE_SUCCESS);
}
//---------------------------------------------------------------------------
const char* NifExportPlugin::GetFileDescriptorString()
{
    return "Gamebryo NIF Files (*.nif)";
}
//---------------------------------------------------------------------------
const char* NifExportPlugin::GetFileTypeString()
{
    return "*.nif";
}
//---------------------------------------------------------------------------
void NifExportPlugin::InsertCameras(NiAVObject* pkObj, NiStream* pkStream)
{
    if (pkObj == NULL)
        return;

    if (pkStream == NULL)
        return;

    if (NiIsKindOf(NiCamera, pkObj))
    {
        pkStream->InsertObject(pkObj);
    }
    else if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*) pkObj;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            InsertCameras(pkNode->GetAt(ui), pkStream);
    }
}
//---------------------------------------------------------------------------
void NifExportPlugin::GetExportOptions(const NiExportPluginInfo* pkInfo,
    bool& bPlatformGeometry, unsigned int& uiCompressFlags)
{
    unsigned int uiVersion = NiPluginHelpers::GetVersionFromString(
        pkInfo->GetVersion());

    uiCompressFlags = 0;

    if (CompareVersions(uiVersion, "1.1"))
    {
        bPlatformGeometry = false;
    }
    else
    {
        bPlatformGeometry = pkInfo->GetBool("PlatformGeometry");

        if (pkInfo->GetBool("CompressUV"))
            uiCompressFlags |= NiGeometryData::COMPRESS_UV;
        
        if (pkInfo->GetBool("CompressNorm"))
            uiCompressFlags |= NiGeometryData::COMPRESS_NORM;
        
        if (pkInfo->GetBool("CompressColor"))
            uiCompressFlags |= NiGeometryData::COMPRESS_COLOR;
        
        if (pkInfo->GetBool("CompressWeight"))
            uiCompressFlags |= NiGeometryData::COMPRESS_WEIGHT;
    }
}
//---------------------------------------------------------------------------
void NifExportPlugin::ConvertGeometryToPS2(NiStream& kStream,
    unsigned int uiCompressFlags)
{
    unsigned int uiObjects = kStream.GetObjectCount();
    NiPS2GeometryStreamer* pkStreamer = new NiPS2GeometryStreamer;

    for (unsigned int i = 0; i < uiObjects; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);

        if (NiIsKindOf(NiAVObject, pkObject))
        {
            NiAVObject* pkAVObject = (NiAVObject*) pkObject;
            OrCompressFlags(pkAVObject, uiCompressFlags);
            pkStreamer->ConvertObject(pkAVObject);
        }
    }

    kStream.InsertObject(pkStreamer);
}
//---------------------------------------------------------------------------
void NifExportPlugin::OrCompressFlags(NiAVObject* pkObject,
    unsigned int uiCompressFlags)
{
    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                OrCompressFlags(pkChild, uiCompressFlags);
            }
        }
    }
    else if (NiIsKindOf(NiGeometry, pkObject))
    {
        NiGeometry* pkGeometry = (NiGeometry*) pkObject;
        NiGeometryData* pkModelData = pkGeometry->GetModelData();

        unsigned int uiNewCompressFlags = pkModelData->GetCompressFlags() |
            uiCompressFlags;
        pkModelData->SetCompressFlags(uiNewCompressFlags);
    }
}