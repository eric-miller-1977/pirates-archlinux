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

#ifndef NIMAXEXPORTER_H
#define NIMAXEXPORTER_H

#include "MaxImmerse.h"
#include "NiMAXOptions.h"
#include "NiMAXConverter.h"

class NiPSX2ReadBackData;
class NiKeyFrameExtractorSharedData;

class NiMAXExporter
{
    public:
        enum ExportTarget
        {
            TO_FILE = 0,
            TO_VIEWER,
            TO_VIEWPORT
        };

        MI_ENTRY static bool ExportScene(Interface* pkIntf, ExportTarget eTarget,
            NiPluginToolkitRenderer ePlatform, NiScriptInfo* pkTargetScriptInfo);

    protected:
        static void AlterMat(Interface *pIntf, 
                  Mtl *pMat,
                  NiPSX2ReadBackData *pData,
                  int iNumEntries);
        static void AlterMats(Interface *pIntf, 
                   INode *pNode,
                   NiPSX2ReadBackData *pData,
                   int iNumEntries);

        static bool HandleScriptResults(NiBatchExecutionResult* pkResults, 
            NiScriptInfo* pkScript);

        static void SetupViewerRunStatics(NiPluginToolkitRenderer ePlatform);
        static void SetupExportStatics(NiPluginToolkitRenderer ePlatform);

        static bool AddCameras(NiNode* pkRoot, NiMAXConverter& kConverter, 
            bool bViewerRun);
        static bool AddSceneGraphSharedData(NiNode* pkRoot, NiMAXConverter& kConverter, 
            bool bViewerRun, NiPluginToolkitRenderer ePlatform);
        static bool AddAnimationSharedData(NiNode* pkRoot, NiMAXConverter& kConverter, 
            bool bViewerRun);
        static bool AddRendererSharedData(NiNode* pkRoot, NiMAXConverter& kConverter, 
            bool bViewerRun);

        static bool PostProcess(NiNode* pkRoot, NiMAXConverter& kConverter,
            Interface* pkIntf, NiScriptInfo* pkScript, 
            bool bViewerRun, NiPluginToolkitRenderer ePlatform);
        static bool PreProcess(NiNode* pkRoot, NiMAXConverter& kConverter,
            Interface* pkIntf, NiScriptInfo* pkScript, 
            bool bViewerRun, NiPluginToolkitRenderer ePlatform);

};

#endif