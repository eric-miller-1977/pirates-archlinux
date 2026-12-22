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

#include "MaxImmerse.h"
#include "NiMAXExporter.h"
#include "NiMAXOptions.h"
#include <NiSharedDataList.h>
#include <NiSceneGraphSharedData.h>
#include <NiRendererSharedData.h>
#include <NiExporterOptionsSharedData.h>
#include <NiPS2ReadBackSharedData.h>
#include <NiTimerSharedData.h>
#include "NiMAXConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXCameraConverter.h"
#include "NiMAXHierConverter.h"
#include "NiMAXLODConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiMAXMorphConverter.h"
#include "NiMAXLightConverter.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXTextureConverter.h"
#include <NiScriptInfoDialogs.h>
#include "MiUtils.h"
#include "MiResource.h"
#include <NiDefaultScriptWriter.h>
#include <direct.h> // for _mkdir
#include <NiPSX2CBData.h>
#include <NiOptGeometry.h>
#include <NiErrorPromptDialog.h>
#include "NiMAXPlatformMaterial.h"

//---------------------------------------------------------------------------
bool NiMAXExporter::ExportScene(Interface* pkIntf, ExportTarget eTarget,
    NiPluginToolkitRenderer ePlatform, NiScriptInfo* pkTargetScriptInfo)
{
    CHECK_MEMORY();
    bool bViewerRun = eTarget != TO_FILE;
    bool bSuccessful = false;
    NiFramework& kFramework = NiFramework::GetFramework();

    NiScriptTemplateManager* pkScriptManager
        = NiScriptTemplateManager::GetInstance();

    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();

    kSharedData.Lock();
    kSharedData.DeleteAll();
    CHECK_MEMORY();

    // for determining if there are object leaks
    unsigned int uiInitialCount = NiObject::GetTotalObjectCount();

    // Use the settings saved in the INode root to setup the export settings
    // Otherwise, use the old config system.
    INode* pkRootNode = pkIntf->GetRootNode();
    SetCursor(LoadCursor(NULL, IDC_WAIT));

#ifndef _DEBUG 
    try
#endif
    {
        float fSkinWeight = (float)NiMAXOptions::GetInt(NI_SKINNING_THRESHOLD);
        fSkinWeight = fSkinWeight/100.0f;

        NiOptGeometry::SetMinSkinVertexWeight(fSkinWeight);
        NiMAXConverter::Init();
        NiMAXConverter::SetViewerRun(bViewerRun);
        NiMAXConverter converter;
        CHECK_MEMORY();

        NiScriptInfoPtr spScript = NiMAXOptions::GetProcessScript();

        // Setup the necessary variables to run correctly
        if (bViewerRun)
        {
            SetupViewerRunStatics(ePlatform);
            NiScriptInfoDialogs::CompileImportExportInfo(kFramework.GetAppPath() + "temp.nif",  
                spScript, false, true);
            NiScriptInfoDialogs::CompileImportExportInfo(kFramework.GetAppPath() + "temp.nif",  
                pkTargetScriptInfo, false, true);
        }
        else
        {
            SetupExportStatics(ePlatform);
            NiScriptInfoDialogs::CompileImportExportInfo(NiMAXOptions::GetValue(NI_FILENAME),  
                spScript, false, true);
            NiScriptInfoDialogs::CompileImportExportInfo(NiMAXOptions::GetValue(NI_FILENAME),  
                pkTargetScriptInfo, false, true);
        }

        CHECK_MEMORY();
        int iStatus = converter.Convert(pkIntf);
        CHECK_MEMORY();

        if (NiMAXConverter::AreAnyErrors())
        {
            int iReturn = NiErrorPromptDialog().DoModal();
            if (iReturn == IDYES)
                NiMAXConverter::ShowLog();
        }
        
        if (iStatus)
        {
            kSharedData.Unlock();
            NiMAXConverter::Shutdown();
            HandleError(iStatus);
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            return false;
        }

        NiNode* pkRoot = converter.GetRoot();
        NiMAXOptions::RemoveOptionsExtraData(pkRoot);
        CHECK_MEMORY();
      
        // Guarantee a fully updated scene graph
        pkRoot->Update(0.0f);

        if (!PreProcess(pkRoot, converter, pkIntf, spScript, bViewerRun, 
            ePlatform))
        {
            kSharedData.Unlock();
            NiMAXConverter::Shutdown();
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            return false;
        }
        CHECK_MEMORY();

        // Run the script
        NiBatchExecutionResultPtr spResult = kFramework.ExecuteScript(spScript);
        NiOutputDebugString("Executed process script...\n");
        bSuccessful = HandleScriptResults(spResult, spScript);

        if (bSuccessful)
        {
            bool bSelectiveUpdate, bRigid;
            pkRoot->SetSelectiveUpdateFlags(bSelectiveUpdate, false, bRigid);

            spResult = kFramework.ExecuteScript(pkTargetScriptInfo);
            NiOutputDebugString("Executed target script...\n");
            bSuccessful = HandleScriptResults(spResult, pkTargetScriptInfo);
            CHECK_MEMORY();

        }

        if (bSuccessful)
        {
            bSuccessful = PostProcess(pkRoot, converter, pkIntf,
                spScript, bViewerRun, ePlatform);
            NiOutputDebugString("Post Processing Done\n");
        }
        CHECK_MEMORY();

        // Shut everything down
        NiMAXConverter::Shutdown();
        CHECK_MEMORY();

    }
#ifndef _DEBUG 
    catch (...)
    {
        NiMAXConverter::Shutdown();
        kSharedData.Unlock();
        NiOutputDebugString("An exception has occured during export and your "
            "Max file did not properly export.\n\n");
        NiLogger::FlushAllLogs();
        NiMessageBox("An exception has occured during export and your "
            "Max file did not properly export. Press OK to continue", 
            "Export Exception");
        return false;
    }
#endif

    // for determining if there are object leaks
    unsigned int uiTotObjCnt = NiObject::GetTotalObjectCount();
    //assert(uiTotObjCnt == uiInitialCount);

    SetCursor(LoadCursor(NULL, IDC_ARROW));
    kSharedData.DeleteAll();
    kSharedData.Unlock();
    
    return bSuccessful;

}

//---------------------------------------------------------------------------
// Alter a single Gamebryo Shader's L & K values
void NiMAXExporter::AlterMat(Interface* pIntf, Mtl* pMat,
    NiPSX2ReadBackData* pData, int iNumEntries)
{
    if (pMat->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pMat->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
    {
        Shader *pShader = ((NiStdMat *) pMat)->GetShader();
        
        if (pShader->ClassID() == NISHADER_CLASSID)
        {
            NiMAXShader *pNIShader = (NiMAXShader *) pShader;

            char *pName = pMat->GetName();

            for (int i = 0; i < iNumEntries; i++)
            {
                if (!strcmp(pName, pData[i].m_szMtrlName))
                {
                    short sTmp;

                    sTmp = pData[i].GetBaseL();
                    if (sTmp != -1)
                    {
                        pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_BASE);
                        pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_BASE);
                    }

                    sTmp = pData[i].GetBaseK();
                    if (sTmp != -1)
                    {
                        pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_BASE);
                        pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_BASE);
                    }

                    sTmp = pData[i].GetDarkL();
                    if (sTmp != -1)
                    {
                        pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DARK);
                        pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DARK);
                    }

                    sTmp = pData[i].GetDarkK();
                    if (sTmp != -1)
                    {
                        pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DARK);
                        pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DARK);
                    }

                    sTmp = pData[i].GetDetailL();
                    if (sTmp != -1)
                    {
                        pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DETAIL);
                        pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DETAIL);
                    }

                    sTmp = pData[i].GetDetailK();
                    if (sTmp != -1)
                    {
                        pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DETAIL);
                        pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_DETAIL);
                    }

                    sTmp = pData[i].GetGlowL();
                    if (sTmp != -1)
                    {
                        pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOW);
                        pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOW);
                    }

                    sTmp = pData[i].GetGlowK();
                    if (sTmp != -1)
                    {
                        pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOW);
                        pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOW);
                    }

                    for (int j = 0; j < pData[i].GetDecalCount(); j++)
                    {
                        sTmp = pData[i].GetDecalL(j);
                        if (sTmp != -1)
                        {
                            pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), 
                                NiMAXShader::LKSlot(NiMAXShader::LK_DECAL1+j));
                            pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(),
                                NiMAXShader::LKSlot(NiMAXShader::LK_DECAL1+j));
                        }

                        sTmp = pData[i].GetDecalK(j);
                        if (sTmp != -1)
                        {
                            pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), 
                                NiMAXShader::LKSlot(NiMAXShader::LK_DECAL1+j));
                            pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(),
                                NiMAXShader::LKSlot(NiMAXShader::LK_DECAL1+j));
                        }
                    }

                    sTmp = pData[i].GetGlossL();
                    if (sTmp != -1)
                    {
                        pNIShader->SetLOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOSS);
                        pNIShader->SetL(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOSS);
                    }

                    sTmp = pData[i].GetGlossK();
                    if (sTmp != -1)
                    {
                        pNIShader->SetKOn(1, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOSS);
                        pNIShader->SetK(sTmp, pIntf->GetAnimRange().Start(), NiMAXShader::LK_GLOSS);
                    }
                }
            }

        }
    }
    else if (pMat->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        MultiMtl *pMM = (MultiMtl *) pMat;

        for (int i = 0; i < pMM->NumSubMtls(); i++)
            AlterMat(pIntf, pMM->GetSubMtl(i), pData, iNumEntries);
    }
    else if (pMat->ClassID() == Class_ID(SHELLMTL_CLASS_ID, 0))
    {
        Mtl* pSub = pMat->GetSubMtl(1);
        pMat = pSub;

        if (!pSub)
        {
            return;
        }
        else
        {
            AlterMat(pIntf, pSub, pData, iNumEntries);
        }    
    }
    else if (pMat->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pMat;

        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiDevImageConverter::PLAYSTATION2);
            
        if (!pSub)
            return;
        else
            AlterMat(pIntf, pSub, pData, iNumEntries);
    }
    
}

//---------------------------------------------------------------------------
// Traverse MAX's scene graph altering each material
void NiMAXExporter::AlterMats(Interface* pIntf, INode* pNode,
    NiPSX2ReadBackData* pData, int iNumEntries)
{
    Mtl* pMat = pNode->GetMtl();
    
    if (pMat)
        AlterMat(pIntf, pMat, pData, iNumEntries);

    for (int i = 0; i < pNode->NumberOfChildren(); i++)
    {
        INode* pChild;
        
        pChild = pNode->GetChildNode(i);

        AlterMats(pIntf, pChild, pData, iNumEntries);
    }
}
//---------------------------------------------------------------------------
void NiMAXExporter::SetupViewerRunStatics(NiPluginToolkitRenderer ePlatform)
{
    // export options
    NiMAXCameraConverter::SetConvertCameras(true);
    NiMAXLightConverter::SetConvertLights(true);        
    NiMAXMeshConverter::SetExportVertWeights(true);

    // animation options
    NiMAXConverter::SetUseAppTime(true);
    NiMAXAnimationConverter::SetConvertCSAsKeyframes(
        NiMAXOptions::GetBool(NI_CONVERT_CSASKEYFRAMES));

    // textures
    NiMAXTextureConverter::SetSaveTexturesSeparately(false);
    NiMAXTextureConverter::SetUseOrigExt(false);
    NiMAXTextureConverter::SetPerTextureOverride(
        NiMAXOptions::GetBool(NI_PER_TEXTURE_OVERRIDE));

    // image format
    NiDevImageConverter::Platform eImagePlatform = 
        NiMAXOptions::ConvertNiPluginToolkitRendererToDevImage(ePlatform);

    NiMAXTextureConverter::SetPlatform(eImagePlatform);

    NiImageConverter::SetPlatformSpecificSubdirectory(NULL);


    if (!NiMAXTextureConverter::GetUseOrigExt())
    {
        NiTexture::FormatPrefs::PixelLayout eLayout = (NiTexture::FormatPrefs::PixelLayout)
            NiMAXOptions::GetInt(NI_PIXEL_LAYOUT);
        if (eLayout == NiTexture::FormatPrefs::PixelLayout::TRUE_COLOR_32)
            eLayout = NiTexture::FormatPrefs::PixelLayout::PIX_DEFAULT;
        NiMAXTextureConverter::SetPixelLayout(eLayout);
    }
    else
    {
        NiMAXTextureConverter::SetPixelLayout(NiTexture::FormatPrefs::PixelLayout::PIX_DEFAULT);
    }
}
//---------------------------------------------------------------------------
void NiMAXExporter::SetupExportStatics(NiPluginToolkitRenderer ePlatform)
{
    // export options
    NiMAXCameraConverter::SetConvertCameras(
        NiMAXOptions::GetBool(NI_CONVERT_CAMERAS));
    NiMAXLightConverter::SetConvertLights(
        NiMAXOptions::GetBool(NI_CONVERT_LIGHTS));        
//    NiMAXMeshConverter::SetExportVertWeights(
//      NiMAXOptions::GetBool(NI_CONVERT_VERTEX_WEIGHTS));

    // animation options
    NiMAXConverter::SetUseAppTime(NiMAXOptions::GetBool(NI_USE_APPTIME));
    NiMAXAnimationConverter::SetConvertCSAsKeyframes(
        NiMAXOptions::GetBool(NI_CONVERT_CSASKEYFRAMES));

    // textures

    NiString strValue = NiMAXOptions::GetValue(NI_TEXTURES);
    bool bSeperateTextures = false;
    bool bOriginalExtension = false;
    bool bOriginalExtensionVRAM = false;
    if (strValue.EqualsNoCase(NI_SEPERATE_NIFS))
    {
        bSeperateTextures = true;
    }
    else if(strValue.EqualsNoCase(NI_ORIGINAL_IMAGES))
    {
        bSeperateTextures = true;
        bOriginalExtension = true;
    }
    else if(strValue.EqualsNoCase(NI_ORIGINAL_IMAGES_VRAM))
    {
        bSeperateTextures = true;
        bOriginalExtensionVRAM = true;
    }

    NiMAXTextureConverter::SetSaveTexturesSeparately(bSeperateTextures);
    NiMAXTextureConverter::SetUseOrigExt(bOriginalExtension);
    NiMAXTextureConverter::SetUseOrigExtVRAM(bOriginalExtensionVRAM);
    NiMAXTextureConverter::SetPerTextureOverride(
        NiMAXOptions::GetBool(NI_PER_TEXTURE_OVERRIDE));

    // image format
    NiDevImageConverter::Platform eImagePlatform = 
        NiMAXOptions::ConvertNiPluginToolkitRendererToDevImage(ePlatform);

    NiMAXTextureConverter::SetPlatform(eImagePlatform);


    if (!NiMAXTextureConverter::GetUseOrigExt())
    {
        NiTexture::FormatPrefs::PixelLayout eLayout = (NiTexture::FormatPrefs::PixelLayout)
            NiMAXOptions::GetInt(NI_PIXEL_LAYOUT);
        if (eLayout == NiTexture::FormatPrefs::PixelLayout::TRUE_COLOR_32)
            eLayout = NiTexture::FormatPrefs::PixelLayout::PIX_DEFAULT;
        NiMAXTextureConverter::SetPixelLayout(eLayout);
    }
    else
    {
        NiMAXTextureConverter::SetPixelLayout(NiTexture::FormatPrefs::PixelLayout::PIX_DEFAULT);
    }

    
    
    NiImageConverter::SetPlatformSpecificSubdirectory(
        NiMAXOptions::GetValue(NI_IMAGE_FILE_DIR));
    
    if (NiMAXTextureConverter::GetSaveTexturesSeparately() && 
        !NiMAXTextureConverter::GetUseOrigExt())
        _mkdir(NiImageConverter::GetPlatformSpecificSubdirectory());
}
//---------------------------------------------------------------------------
bool NiMAXExporter::HandleScriptResults(NiBatchExecutionResult* pkResults,
                                        NiScriptInfo* pkScript)
{
    bool bSuccessful = true;
    NiString strResults = "The converter encountered the following errors: \n";

    if (!pkResults)
    {
        bSuccessful = false;
        strResults += "Invalid Batch Execution Result.\n";
    }
    else if (pkResults && !pkResults->WasSuccessful())
    {
        bSuccessful = false;
        unsigned int ui = 0;

        for (ui = 0; ui < pkResults->m_pkPluginResults.GetSize(); 
            ui++)
        {
            NiExecutionResult* pkExecResult = 
                pkResults->m_pkPluginResults.GetAt(ui);
            if (pkExecResult && pkExecResult->m_eReturnCode != 
                NiExecutionResult::EXECUTE_SUCCESS)
            {
                NiPluginInfo* pkInfo = pkScript->GetPluginInfoAt(ui);
                if (pkInfo)
                {
                    strResults += pkInfo->GetName() + " was not successful.\n";
                }
                else
                {
                    strResults += "Plugin #";
                    strResults += ui;
                    strResults += " is not a valid Plugin\n";
                }
            }
        }
    }

    if (!bSuccessful)
    {
        NiMessageBox((const char*) strResults, "Export Failure");
    }
    
    return bSuccessful;
}

//---------------------------------------------------------------------------
bool NiMAXExporter::AddCameras(NiNode* pkRoot,
            NiMAXConverter& kConverter, bool bViewerRun)
{
    // Copy over the current viewer camera
    // Add MAX camera if there aren't any other cameras in the scene
    if (bViewerRun && NiMAXCameraConverter::GetCamList().IsEmpty())
    {
        NiMAXCameraConverter::CameraInfo *pTemp;
        NiPoint3 offset = NiPoint3::ZERO;
    
        float fAnimStart = GetCOREInterface()->GetAnimRange().Start() 
            * SECONDSPERTICK;
        pTemp = new NiMAXCameraConverter::CameraInfo;
        NiMAXCameraConverter::ConvertDefaultCamera(GetCOREInterface(), 
                                               pkRoot, 
                                               pTemp,
                                               fAnimStart,
                                               offset);
        // Attach the newly created camera to the scene
        // We have to pack the rotations and translations into the camera
        // from the parent created by CameraConverter to make it possible to
        // tumble the camera correctly
        pkRoot->AttachChild(pTemp->spCam);
        pTemp->spCam->SetTranslate(pTemp->spCamNode->GetTranslate());
        pTemp->spCam->SetRotate(pTemp->spCamNode->GetRotate()*
                                pTemp->spCam->GetRotate());

        pTemp->spCam->SetName("<Default MAX Viewport Camera>");
        delete pTemp;
    }
    return true;
}
//---------------------------------------------------------------------------
bool NiMAXExporter::AddSceneGraphSharedData(NiNode* pkRoot,
            NiMAXConverter& kConverter, bool bViewerRun, 
            NiPluginToolkitRenderer ePlatform)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();
    pkRoot->SetSelectiveUpdate(true);
    pkRoot->SetSelectiveUpdateTransforms(true);
    pkRoot->SetSelectiveUpdatePropertyControllers(true);
    pkRoot->SetSelectiveUpdateRigid(false);

    NiSceneGraphSharedDataPtr spSGSharedData = new NiSceneGraphSharedData();
    spSGSharedData->AddRoot(pkRoot, NiMAXOptions::GetValue(NI_FILENAME), 
        true, ePlatform);
    NiSharedDataList::ErrorCode eCode = kSharedData.Insert(spSGSharedData);
    assert(eCode != SUCCESS);
    return true;

}
//---------------------------------------------------------------------------
bool NiMAXExporter::AddAnimationSharedData(NiNode* pkRoot,
            NiMAXConverter& kConverter, bool bViewerRun)
{
    int iMAXFrameRate = GetFrameRate();
    int iMAXTicksPerFrame = GetTicksPerFrame();
    float fTimeConversionFactor = (float)(iMAXFrameRate*iMAXTicksPerFrame);
    float fStartTime = (float) GetCOREInterface()->GetAnimRange().Start();
    float fEndTime = (float)GetCOREInterface()->GetAnimRange().End();
    float fAnimationLoopStartTime = fStartTime / fTimeConversionFactor;
    float fAnimationLoopEndTime = fEndTime / fTimeConversionFactor;

    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();
    NiTimerSharedDataPtr spTimer = new NiTimerSharedData();

    spTimer->SetStartTime(fAnimationLoopStartTime);
    spTimer->SetEndTime(fAnimationLoopEndTime);
    spTimer->SetTimeMode(NiTimerSharedData::LOOP);

    NiSharedDataList::ErrorCode eCode = kSharedData.Insert(spTimer);
    assert(eCode != SUCCESS);
    return true;
}
//---------------------------------------------------------------------------
bool NiMAXExporter::AddRendererSharedData(NiNode* pkRoot,
            NiMAXConverter& kConverter, bool bViewerRun)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();
    NiRendererSharedDataPtr spRendererSharedData = new NiRendererSharedData();

    NiColor kBackgroundColor = kConverter.GetBackGround();
    spRendererSharedData->SetBackgroundColor(kBackgroundColor);
    spRendererSharedData->SetFullscreen(!NiMAXOptions::GetBool(NI_WINDOWED));
    NiPoint2 kSize;
    kSize.x = (float) NiMAXOptions::GetInt(NI_RESX);
    kSize.y = (float) NiMAXOptions::GetInt(NI_RESY);
    spRendererSharedData->SetWindowSize(kSize);
    NiSharedDataList::ErrorCode eCode = 
        kSharedData.Insert(spRendererSharedData);
    assert(eCode != SUCCESS);
    return true;
}

//---------------------------------------------------------------------------
bool NiMAXExporter::PostProcess(NiNode* pkRoot, NiMAXConverter& kConverter, 
            Interface* pkIntf, NiScriptInfo* pkScript, bool bViewerRun,
            NiPluginToolkitRenderer ePlatform)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();
    NiSharedData* pkRBSD = 
        kSharedData.Get(NiGetSharedDataType(NiPS2ReadBackSharedData));

    if (pkRBSD)
    {
        NiPS2ReadBackSharedData* pkPS2ReadBackSD = (NiPS2ReadBackSharedData*)
            pkRBSD;

        NiPSX2ReadBackData* pData = pkPS2ReadBackSD->GetReadBackData();
        int iNumEntries = pkPS2ReadBackSD->GetNumEntries();
        
        if (iNumEntries > 0)
        {
            INode *pRoot = pkIntf->GetRootNode();
            AlterMats(pkIntf, pRoot, pData, iNumEntries);
        }
    }
    return true;
}

//---------------------------------------------------------------------------
bool NiMAXExporter::PreProcess(NiNode* pkRoot, NiMAXConverter& kConverter, 
            Interface* pkIntf, NiScriptInfo* pkScript, bool bViewerRun,
            NiPluginToolkitRenderer ePlatform)
{
    NiFramework& kFramework = NiFramework::GetFramework();
    NiSharedDataList& kSharedData = kFramework.GetSharedDataList();

    if (!AddCameras(pkRoot, kConverter, bViewerRun) || 
        !AddSceneGraphSharedData(pkRoot, kConverter, bViewerRun, ePlatform) ||
        !AddAnimationSharedData(pkRoot, kConverter, bViewerRun)  ||
        !AddRendererSharedData(pkRoot, kConverter, bViewerRun)
        )
    {
        return false;
    }

    NiExporterOptionsSharedDataPtr spSharedData = new NiExporterOptionsSharedData();
    spSharedData->SetCurrentScript(pkScript);
    spSharedData->SetTargetPlatform(ePlatform);
    spSharedData->SetViewerRun(bViewerRun);
    spSharedData->SetStripifyForViewer(NiMAXOptions::GetBool(NI_VIEWER_STRIPIFY));
    NiSharedDataList::ErrorCode eCode = kSharedData.Insert(spSharedData);
    assert(eCode != SUCCESS);
    return true;
}
//---------------------------------------------------------------------------
