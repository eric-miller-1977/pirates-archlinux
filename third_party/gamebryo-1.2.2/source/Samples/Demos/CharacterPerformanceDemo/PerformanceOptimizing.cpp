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

#include "PerformanceOptimizing.h"
#include "CharacterPerformanceDemo.h"
#include "DemoModel.h"

#include <NiAnimation.h>
#include <NiApplication.h>
#include <NiSearchPath.h>
#include <NiCollision.h>

#ifdef NIPROFILE
#include "NiProfile.h"
#endif

#if defined(PS2)
#include <NiPS2Renderer.h>
#endif  //#if defined(PS2)
#if defined(_XBOX)
    #include <D3D8Perf.h>
#endif  //#if defined(_XBOX)

#ifdef WIN32
#include <NiD3DGeometryGroupManager.h>
#include <NiGeometryGroup.h>
#endif

PerformanceOptimizing::RecursivePrecacheGeometryFcn 
    PerformanceOptimizing::ms_pfnPrecacheGeom = 0;
NiFrameRate* PerformanceOptimizing::ms_pkFrameRate = 0;

char PerformanceOptimizing::ms_pszPathPrefix[NI_MAX_PATH] = { 0 };
NiTArray<char*> PerformanceOptimizing::ms_aAnimatedModels(0,64);
bool PerformanceOptimizing::ms_bShaderError = false;
//---------------------------------------------------------------------------
const char* PerformanceOptimizing::BoolToString(bool bVar)
{
    if (bVar)
        return "On";
    else
        return "Off";
}
//---------------------------------------------------------------------------
PerformanceOptimizing::PerformanceOptimizing() : 
    m_kGridCellIncrement(1.0f, 1.0f, 1.0f), 
    m_kLastFilledCellIndex(0.0f, 0.0f, -1.0f),
    m_bUseUpdateSelected(true), m_spScreenConsole(new NiScreenConsole),
    m_bForceScreenConsoleUpdate(false),
    m_bBatch(false), m_uiLastOnIdleTime(0), m_bBackground(true), 
    m_uiNumLights(0), m_uiUpdateClicks(0)
{
}
//---------------------------------------------------------------------------
PerformanceOptimizing::~PerformanceOptimizing()
{
    Shutdown();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::InitScreenConsole()
{
    m_spScreenConsole->SetCamera(m_spSSCamera);
    NiScreenConsole::SetDefaultFontPath(
        NiApplication::ConvertMediaFilename(""));
#if defined(_XBOX) || defined(NGC)
    m_spScreenConsole->SetDimensions(NiPoint2(640.0f, 480.0f));
    m_spScreenConsole->SetOrigin(NiPoint2(32.0f, 24.0f));
#else   //#if defined(_XBOX)
    m_spScreenConsole->SetDimensions(NiPoint2(800.0f, 600.0f));
    m_spScreenConsole->SetOrigin(NiPoint2(9.0f, 0.0f));
#endif  //#if defined(_XBOX)
    m_spScreenConsole->SetFont(m_spScreenConsole->CreateConsoleFont());
    UpdateScreenConsole();
    m_spScreenConsole->Enable(true);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::UpdateScreenConsole()
{
    char acOut[512];
    unsigned int uiLineNo = 0;

    sprintf(acOut, "Model: %s", GetCurrentModel()->m_pcName);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    
    sprintf(acOut, "Bones: %d - Partitions: %d", 
        GetCurrentModel()->m_uiBoneCount,
        GetCurrentModel()->m_uiPartitionCount);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    if (GetCurrentModel()->m_pkAM->GetBoneLODController())
    {
        sprintf(acOut, "Bone LOD level: %d", 
            GetCurrentModel()->m_pkAM->GetBoneLODController()->GetBoneLOD());
        m_spScreenConsole->SetLine(acOut, uiLineNo++);
    }
    else
    {
        m_spScreenConsole->SetLine("", uiLineNo++);
    }
    
    unsigned int uiFrameRate = ms_pkFrameRate->GetFrameRate();;
    unsigned int uiObjectsDrawn, uiTrianglesDrawn, uiVerticesDrawn;

    uiObjectsDrawn = m_kDemo.m_uiNumMeshes;

    uiTrianglesDrawn = m_kDemo.m_uiNumMeshes * GetCurrentModel()->
        m_uiTriangleCount;
        
    uiVerticesDrawn = m_kDemo.m_uiNumMeshes * GetCurrentModel()->
        m_uiVertexCount;

    sprintf(acOut, "FPS: %3d", uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    sprintf(acOut, "Triangles drawn: %d (%d / sec)", uiTrianglesDrawn, 
        uiTrianglesDrawn * uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    
    unsigned int uiStripLengthSum = 
        GetCurrentModel()->m_uiStripLengthSum * m_kDemo.m_uiNumMeshes;

    sprintf(acOut, "Vertices drawn:  %d (%d / sec)", 
#ifdef PS2
        uiStripLengthSum, uiStripLengthSum * uiFrameRate);
#else
        uiVerticesDrawn, uiVerticesDrawn * uiFrameRate);
#endif

    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    
#ifndef _DEBUG
    m_spScreenConsole->SetLine("Performance counter times", uiLineNo++);
    sprintf(acOut, " Update         : %9u", m_kTimerUpdate.GetTime());
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    sprintf(acOut, " Clear          : %9u", m_kTimerClear.GetTime());
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    sprintf(acOut, " Click          : %9u", m_kTimerClick.GetTime());
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    sprintf(acOut, " Swap           : %9u", m_kTimerSwap.GetTime());
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    sprintf(acOut, " Total OnIdle   : %9u", m_uiLastOnIdleTime);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
#endif

    m_spScreenConsole->SetLine("", uiLineNo++);
    m_spScreenConsole->SetLine("Press Start or Esc for Menu", uiLineNo++);

    m_spScreenConsole->RecreateText();
    m_bForceScreenConsoleUpdate = false;
}
//---------------------------------------------------------------------------
PerformanceOptimizing* PerformanceOptimizing::Create(NiCamera* pkCamera, 
    NiScreenSpaceCamera* pkSSCamera, NiNode* pkNode, 
    NiTriShape* pkMeshContainer)
{
    PerformanceOptimizing* pkPerfOpt = new PerformanceOptimizing();
    if (pkPerfOpt)
    {
        if (!pkPerfOpt->Initialize(pkCamera, pkSSCamera, pkNode, 
            pkMeshContainer))
        {
            delete pkPerfOpt;
            pkPerfOpt = 0;
        }
    }

    return pkPerfOpt;
}
//---------------------------------------------------------------------------
bool PerformanceOptimizing::Initialize(NiCamera* pkCamera, 
    NiScreenSpaceCamera* pkSSCamera, NiNode* pkNode, 
    NiTriShape* pkMeshContainer)
{
    m_spCamera = pkCamera;
    m_spSSCamera = pkSSCamera;

    m_spRootNode = pkNode;

    m_spMeshContainer = pkMeshContainer;

    // Set texture subfolder
    char szTemp[NI_MAX_PATH];

    NiStream kStream;

    // load the lights
    sprintf(szTemp, "%sDIR_LT.NIF", ms_pszPathPrefix);
    if (!kStream.Load(NiApplication::ConvertMediaFilename(
        szTemp)))
    {
        return false;
    }
    m_spDirLight = (NiAVObject*)kStream.GetObjectAt(0);

    sprintf(szTemp, "%sPOINT_LT.NIF", ms_pszPathPrefix);
    if (!kStream.Load(NiApplication::ConvertMediaFilename(
        szTemp)))
    {
        return false;
    }
    m_spPointLight = (NiAVObject*)kStream.GetObjectAt(0);
    
    sprintf(szTemp, "%sSPOT_LT.NIF", ms_pszPathPrefix);
    if (!kStream.Load(NiApplication::ConvertMediaFilename(
        szTemp)))
    {
        return false;
    }
    m_spSpotLight = (NiAVObject*)kStream.GetObjectAt(0);

    if (!(m_spSpotLight && m_spDirLight && m_spPointLight))
        return false;
    
    m_spSpotLight->Update(0.0f, false);
    m_spDirLight->Update(0.0f, false);
    m_spPointLight->Update(0.0f, false);
    m_spLightRoot = new NiNode;
    m_spLightRoot->SetName("LightRoot");
    m_spRootNode->AttachChild(m_spLightRoot);
    
    ms_pfnPrecacheGeom(m_spSpotLight, false);
    ms_pfnPrecacheGeom(m_spPointLight, false);
    ms_pfnPrecacheGeom(m_spDirLight, false);

    // set clone name behavior for debugging
    NiObjectNET::SetDefaultCopyType(NiObjectNET::COPY_EXACT);

    // the following line allows CreateDeepCopy to work with
    // the external textures
    sprintf(szTemp, "%s", ms_pszPathPrefix);
    NiSearchPath::SetDefaultPath(
        NiApplication::ConvertMediaFilename(szTemp));

    InitDemos();

    InitScreenConsole();

    // using UpdateSelected in OnIdle, must do complete Update at least once
    m_spRootNode->Update(0.0f, false);
    // using UpdateSelected requires initializing local NiNode bounds
    m_spRootNode->UpdateNodeBound();

    m_uiUpdateClicks = 0;

    return true;
}
//---------------------------------------------------------------------------
bool PerformanceOptimizing::Shutdown()
{
    AddRemoveModels(-(int)m_kDemo.m_uiNumMeshes);
    m_kDemo.Terminate();

    m_spScreenConsole = 0;
    m_spPointLight = 0;
    m_spDirLight = 0;
    m_spSpotLight = 0;
    m_spLightRoot = 0;

    m_spCamera = 0;
    m_spSSCamera = 0;
    m_spAttachmentNode = 0;
    m_spRootNode = 0;
    m_spMeshContainer = 0;

    return true;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::RecursiveStatTally(NiAVObject* pkObject,
    unsigned int& uiTriangleCount, unsigned int& uiVertexCount, 
    unsigned int& uiTriStripsSum, unsigned int& uiBoneCount,
    unsigned int& uiPartitionCount)
{
    NiTriBasedGeom* pkTBG = NiDynamicCast(NiTriBasedGeom, pkObject);
    if (pkTBG)
    {
        bool bUsePartitionsForStats = false;
        if (pkTBG->GetSkinInstance())
        {
            NiSkinData* pkSkinData = pkTBG->GetSkinInstance()->GetSkinData();
            if (pkSkinData)
            {
                uiBoneCount += pkSkinData->GetBoneCount();
            }

            NiSkinPartition* pkPartition = pkTBG->GetSkinInstance()->
                GetSkinPartition();
            if (pkPartition)
            {
                bUsePartitionsForStats = true;
                unsigned int uiThisPartitionCount = 
                    pkPartition->GetPartitionCount();

                const NiSkinPartition::Partition* pkPartitions = 
                    pkPartition->GetPartitions();
                for (unsigned int uiPartition = 0; 
                    uiPartition < uiThisPartitionCount; 
                    uiPartition++)
                {
                    const NiSkinPartition::Partition* pkSP = 
                            &pkPartitions[uiPartition];
                    uiTriangleCount += pkSP->m_usTriangles;
                    uiVertexCount += pkSP->m_usVertices;
#ifdef PS2
                    if (pkSP->m_usStrips > 0)
                    {
                        uiTriStripsSum += pkSP->m_usTriangles +
                            2 * pkSP->m_usStrips;
                    }
                    else
                    {
                        // On PS2, the strip length sum is 
                        // displayed instead of the vertex count, 
                        // so compute it even if the model is not stripified
                        uiTriStripsSum += 3 * pkSP->m_usTriangles;
                    }
#else
                    uiTriStripsSum += pkSP->m_usTriangles +
                        2 * pkSP->m_usStrips;
#endif
                }
                uiPartitionCount += uiThisPartitionCount;
            }
        }

        if (!bUsePartitionsForStats)
        {
            uiTriangleCount += pkTBG->GetTriangleCount();
            uiVertexCount += pkTBG->GetVertexCount();
#ifdef PS2
            NiTriStrips* pkStrips = NiDynamicCast(NiTriStrips, pkObject);
            if (pkStrips)
            {
                uiTriStripsSum += 
                    ((NiTriStripsData*)pkStrips->GetModelData())->
                    GetStripLengthSum();
            }
            else 
            {
                // On PS2, the strip length sum is 
                // displayed instead of the vertex count, so compute it
                // even if the model is not stripified
                uiTriStripsSum += pkTBG->GetTriangleCount() * 3;

            }
#else
            NiTriStrips* pkStrips = NiDynamicCast(NiTriStrips, pkObject);
            if (pkStrips)
            {
                uiTriStripsSum += 
                    ((NiTriStripsData*)pkStrips->GetModelData())->
                    GetStripLengthSum();
            }
#endif
        }

    }

    // recurse
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                RecursiveStatTally(pkChild, uiTriangleCount, uiVertexCount, 
                    uiTriStripsSum, uiBoneCount, uiPartitionCount);
            }
        }
    }

}
//---------------------------------------------------------------------------
bool PerformanceOptimizing::LoadCharacterModel(const char* pcFilename)
{
    assert (m_kDemo.m_uiCurrentModel < m_kDemo.m_uiNumModels);
    if (m_kDemo.m_uiCurrentModel >= m_kDemo.m_uiNumModels)
        return false;

    // load the character model
    ms_bShaderError = false; // reset shader error flag
    NiActorManager* pkActorManager = NiActorManager::Create(
        NiApplication::ConvertMediaFilename(pcFilename));

    if (!pkActorManager)
    {
        NILOG(NIMESSAGE_GENERAL_0, "Failed to load %s\n", pcFilename);
        return false;
    }
    if (ms_bShaderError)
    {
        NILOG(NIMESSAGE_GENERAL_0, 
            "Failed to load a required shader in %s\n", pcFilename);
        delete pkActorManager;
        return false;
    }

    DemoModel& kDemoModel = m_kDemo.m_pkDemoModel[m_kDemo.m_uiCurrentModel];

    NiKFMTool* pkKFMTool = pkActorManager->GetKFMTool();
    assert (pkKFMTool);
    unsigned int* puiEventCodes = 0;
    unsigned int uiNumCodes = 0;
    pkKFMTool->GetSequenceIDs(puiEventCodes, uiNumCodes);
    NILOG(NIMESSAGE_GENERAL_0, "Found %d animations for %s\n",
        uiNumCodes, pcFilename);
    if (uiNumCodes > 0)
    {
        kDemoModel.m_pkECArray = puiEventCodes;
        kDemoModel.m_uiNumCodes = uiNumCodes;
    }
    else
    {
        // no event codes
        // create dummy event code array
        kDemoModel.m_pkECArray = new NiActorManager::EventCode[1];
        kDemoModel.m_pkECArray[0] = 0;
        kDemoModel.m_uiNumCodes = 1;
    }
    
    kDemoModel.m_pcName = pcFilename;

    kDemoModel.m_pkAM = pkActorManager;

    // set a target animation so that all controllers are
    // attached.  we do this so that when we precache, we can correctly
    // set the static vs. dynamic flags.  we'll also use this to set
    // up dynamic geometry groups
    pkActorManager->SetTargetAnimation(kDemoModel.m_pkECArray[0]);
    pkActorManager->Update(0.0f);

    // init statistics

    RecursiveStatTally(kDemoModel.GetModel(), kDemoModel.m_uiTriangleCount,
        kDemoModel.m_uiVertexCount, kDemoModel.m_uiStripLengthSum,
        kDemoModel.m_uiBoneCount, kDemoModel.m_uiPartitionCount);

    if (strstr(pcFilename, "strips"))
    {
        kDemoModel.m_bStrips = true;
    }

    m_kDemo.m_uiCurrentModel++;
    return true;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetRecursivePrecacheGeometryFunction(
    RecursivePrecacheGeometryFcn pfnPrecache)
{
    ms_pfnPrecacheGeom = pfnPrecache;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetFrameRate(NiFrameRate* pkFrameRate)
{
    ms_pkFrameRate = pkFrameRate;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetPathPrefix(char * pszPathPrefix)
{
    strncpy(ms_pszPathPrefix, pszPathPrefix, NI_MAX_PATH);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ClearAnimatedModelFiles(void)
{
    unsigned int uiCount = ms_aAnimatedModels.GetSize();
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        char* pszTemp = ms_aAnimatedModels.GetAt(ui);
        if (pszTemp)
        {
            delete [] pszTemp;
            ms_aAnimatedModels.SetAt(ui, 0);
        }
    }
    ms_aAnimatedModels.SetSize(0);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddAnimatedModelFile(char* pszFileName)
{
    if (!pszFileName || (strcmp(pszFileName, "") == 0))
        return;

    char* pszTemp = new char[strlen(pszFileName) + 1];
    assert(pszTemp);
    strcpy(pszTemp, pszFileName);

    ms_aAnimatedModels.AddFirstEmpty(pszTemp);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::InitDemos()
{
    // init world bound
    m_spRootNode->Update(0.0f, false);

    m_spRootNode->SetSelectiveUpdate(true);

    assert(m_spMeshContainer);
    ComputeMeshContainer(m_spMeshContainer);

    unsigned int uiSize;
    unsigned int uiCount;
    unsigned int uiCheck;
    unsigned int ui;
    
    {
        m_kDemo.m_spModelRoot = new NiNode();
        m_kDemo.m_spModelRoot->SetName("ModelRoot");

        m_kDemo.m_spModelRoot->SetSelectiveUpdate(true);
        m_spRootNode->AttachChild(m_kDemo.m_spModelRoot, true);

        uiSize = ms_aAnimatedModels.GetSize();
        uiCount = ms_aAnimatedModels.GetEffectiveSize();
        assert(uiCount);

        m_kDemo.m_uiNumModels = uiCount;
        m_kDemo.m_pkDemoModel = new DemoModel[m_kDemo.m_uiNumModels];

        uiCheck = 0;
        for (ui = 0; ui < uiSize; ui++)
        {
            char* pszFileName = ms_aAnimatedModels.GetAt(ui);
            if (pszFileName && LoadCharacterModel(pszFileName))
                uiCheck++;
            else
                m_kDemo.m_uiNumModels--;

        }
        // This assert will be triggered if not all models were loaded
        // but it can be safely ignored.
        assert(uiCheck == uiSize);

        m_kDemo.m_uiCurrentModel = 0;
    }


    {
        m_kDemo.m_spWireframe = new NiWireframeProperty;
        m_kDemo.m_spModelRoot->AttachProperty(m_kDemo.m_spWireframe);

        // move properties from m_kDemo.m_spModel to to m_kDemo.m_spModelRoot
        NiAVObject* pkModel = m_kDemo.m_pkDemoModel[0].GetModel();
        NiTListIterator kPos = pkModel->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = pkModel->GetPropertyList().GetNext(kPos);
            if (pkProperty)
                m_kDemo.m_spModelRoot->AttachProperty(pkProperty);
        }

#ifdef WIN32
        NiGeometryGroup* pkStaticGroup = 
            NiGeometryGroupManager::GetManager()->CreateGroup(
            NiGeometryGroupManager::STATIC);
        NiGeometryGroup* pkDynamicGroup = 
            NiGeometryGroupManager::GetManager()->CreateGroup(
            NiGeometryGroupManager::DYNAMIC);
#endif

        for (unsigned int ui = 0; ui < m_kDemo.m_uiNumModels; ui++)
        {
            DemoModel& kDemoModel = m_kDemo.m_pkDemoModel[ui];
            NiAVObject* pkTempModel = kDemoModel.GetModel();

            CharacterPerformanceDemo::RemoveLights(pkTempModel);

#ifdef WIN32
            AddObjectsToGroup(pkTempModel, pkDynamicGroup, pkStaticGroup);
#endif

            ms_pfnPrecacheGeom(pkTempModel, true);
            ms_pfnPrecacheGeom(pkTempModel, false);

            // init world bound
            pkTempModel->Update(0.0f, false);
        
            float fDiameter = 2.0f * 
                pkTempModel->GetWorldBound().GetRadius();

            float fScale = NiMin(NiMin(m_kMeshContainerSize.x, 
                m_kMeshContainerSize.y),  m_kMeshContainerSize.z) / 
                fDiameter;
 
            pkTempModel->DetachAllProperties();
            pkTempModel->SetScale(fScale);

        }

        m_kDemo.m_spModelRoot->SetTranslate(m_kGridCenterAdjustment);
        
        // AppCull this scene graph 
        m_kDemo.m_spModelRoot->SetAppCulled(true);    
    }

    // AppCull this scene graph for batch rendering 
    m_kDemo.m_spModelRoot->SetAppCulled(m_bBatch);    

    // add models
    AddRemoveModels(12);
}
//---------------------------------------------------------------------------
#ifdef WIN32
void PerformanceOptimizing::AddObjectsToGroup(NiAVObject* pkObject,
    NiGeometryGroup* pkDynamicGroup, NiGeometryGroup* pkStaticGroup)
{ 
    NiD3DGeometryGroupManager* pkManager = (NiD3DGeometryGroupManager*)
        NiGeometryGroupManager::GetManager();

    // Handle extra skin instances held by BoneLOD controllers
    NiBoneLODController* pkBLOD = NiGetController(NiBoneLODController, 
        pkObject);
    if (pkBLOD)
    {
        NiTSet<NiTriBasedGeom*> kGeoms;
        NiTSet<NiSkinInstance*> kInstances;

        pkBLOD->GetSkinData(kGeoms, kInstances);

        assert (kGeoms.GetSize() == kInstances.GetSize());

        for (unsigned int ui = 0; ui < kGeoms.GetSize(); ui++)
        {
            NiSkinInstance* pkSkin = kInstances.GetAt(ui);
            
            // Check for software skinning
            if (pkSkin->GetSkinPartition() &&
                (NiRenderer::GetRenderer()->GetFlags() & 
                NiRenderer::CAPS_HARDWARESKINNING))
            {
                pkManager->AddObjectToGroup(pkStaticGroup, 
                    kGeoms.GetAt(ui)->GetModelData(), 
                    kGeoms.GetAt(ui)->GetSkinInstance());
            }
            else
            {
                pkManager->AddObjectToGroup(pkDynamicGroup, 
                    kGeoms.GetAt(ui)->GetModelData(), 
                    kGeoms.GetAt(ui)->GetSkinInstance());
            }        
        }
    }

    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, pkObject);
    if (pkGeom)
    {
        bool bDynamic = false;
        
        // Check for vertex controllers
        NiTimeController* pkCtrl;
        for (pkCtrl = pkGeom->GetControllers(); pkCtrl != NULL;
             pkCtrl = pkCtrl->GetNext())
        {
            if (pkCtrl->IsVertexController())
            {
                bDynamic = true;
                break;
            }
        }

        // Check for software skinning
        if (!bDynamic && pkGeom->GetSkinInstance() && 
            !(pkGeom->GetSkinInstance()->GetSkinPartition() &&
            (NiRenderer::GetRenderer()->GetFlags() & 
            NiRenderer::CAPS_HARDWARESKINNING)))
        {
            bDynamic = true;
        }

        if (bDynamic)
        {
            pkManager->AddObjectToGroup(pkDynamicGroup, 
                pkGeom->GetModelData(), pkGeom->GetSkinInstance());
        }
        else
        {
            pkManager->AddObjectToGroup(pkStaticGroup, 
                pkGeom->GetModelData(), pkGeom->GetSkinInstance());
        }
    }
    else
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);

        if (pkNode)
        {
            for (unsigned int i=0; i < pkNode->GetArrayCount(); i++)
            {
                NiAVObject* pkChild = pkNode->GetAt(i);
                if (pkChild)
                {
                    AddObjectsToGroup(pkChild, pkDynamicGroup, 
                        pkStaticGroup);
                }
            }
        }
    }
}
#endif
//---------------------------------------------------------------------------
void PerformanceOptimizing::ComputeMeshContainer(NiTriShape* pkBox)
{
    // given NiTriShape box pkBox, compute m_kMeshContainerSize and
    // m_kMeshContainerTopLeftCorner
    const NiPoint3* pkBoxVertex = pkBox->GetVertices();

    NiPoint3 kMeshMin, kMeshMax;
    kMeshMin = kMeshMax = pkBoxVertex[0];

    for (unsigned int ui = 1; ui < pkBox->GetVertexCount(); ui++)
    {
        if (pkBoxVertex[ui].x < kMeshMin.x)
            kMeshMin.x = pkBoxVertex[ui].x;
        if (pkBoxVertex[ui].y < kMeshMin.y)
            kMeshMin.y = pkBoxVertex[ui].y;
        if (pkBoxVertex[ui].z < kMeshMin.z)
            kMeshMin.z = pkBoxVertex[ui].z;

        if (pkBoxVertex[ui].x > kMeshMax.x)
            kMeshMax.x = pkBoxVertex[ui].x;
        if (pkBoxVertex[ui].y > kMeshMax.y)
            kMeshMax.y = pkBoxVertex[ui].y;
        if (pkBoxVertex[ui].z > kMeshMax.z)
            kMeshMax.z = pkBoxVertex[ui].z;
    }
    m_kMeshContainerSize = kMeshMax - kMeshMin;

    NiPoint3 kMeshLocation = pkBox->GetWorldBound().GetCenter();

    m_kMeshContainerTopLeftCorner = NiPoint3(-0.5f*m_kMeshContainerSize.x,
        0.5f*m_kMeshContainerSize.y,0.5f*m_kMeshContainerSize.z);

    m_kMeshContainerTopLeftCorner += kMeshLocation;
    
    m_kGridCenterAdjustment = NiPoint3(kMeshLocation.x, kMeshLocation.y,
        0.0f);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::RecalculateModelGrid()
{
    NiNode* pkModelRoot = m_kDemo.m_spModelRoot;
    assert(pkModelRoot != NULL);
    // Make sure that we reset the starting cell index. Since we are going
    // front to back, we need to set the last filled cell index to -1 in the
    // z axis.
    m_kLastFilledCellIndex = NiPoint3(0.0f, 0.0f, -1.0f);
    for(unsigned int ui = 0; ui < pkModelRoot->GetArrayCount(); ui++)
    {
        NiAVObject* pkCurrentModel = pkModelRoot->GetAt(ui);
        if(pkCurrentModel)
            AddModelToGrid(pkCurrentModel);
    }
    
    m_spRootNode->Update(0.0f, false);
    m_spRootNode->UpdateNodeBound();
    m_spRootNode->UpdateProperties();
    m_spRootNode->UpdateEffects();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::FindBestFitGridSizing(unsigned int uiTargetCount)
{
    NiNode* pkModelRoot = m_kDemo.m_spModelRoot;
    NiPoint3* pkMeshContainerCells =
        &m_kDemo.m_kMeshContainerCells;

    if(uiTargetCount == 0)
    {
        m_kDemo.m_fModelCurrentScaleFactor = 1.0f;
        pkModelRoot->SetScale(
            m_kDemo.m_fModelCurrentScaleFactor);
        *pkMeshContainerCells = NiPoint3::ZERO;
        return;
    }

    if(uiTargetCount >= m_kDemo.m_uiNumMeshes)
    {
        // Scale up the grid
        // Calculate the total number of possible models we can
        // currently handle.
        unsigned int uiCurrentMaxCells =
            (int)(pkMeshContainerCells->x * 
            pkMeshContainerCells->y * pkMeshContainerCells->z);
        
        // If the number to add will overflow the grid, we need
        // to resize the grid again
        while(uiTargetCount > uiCurrentMaxCells)
        {
            *pkMeshContainerCells += m_kGridCellIncrement;
            uiCurrentMaxCells = (int)(pkMeshContainerCells->x * 
                pkMeshContainerCells->y * pkMeshContainerCells->z);
        }
    }
    else // Scale down the grid
    {
        // Calculate the total number of possible models we can
        // currently handle.
        unsigned int uiCurrentMaxCells = 
            (int)(pkMeshContainerCells->x * 
            pkMeshContainerCells->y * pkMeshContainerCells->z);

        bool bResized = false;

        // If the target count will still fit in the grid, we need
        // to resize the grid again
        while(uiTargetCount <= uiCurrentMaxCells)
        {
            bResized = true;
            *pkMeshContainerCells -= m_kGridCellIncrement;
            uiCurrentMaxCells = (int)(pkMeshContainerCells->x * 
                pkMeshContainerCells->y * pkMeshContainerCells->z);
        }

        // We have now reached the largest size grid that will not hold the
        // target number of cells. Therefore, incrementing the grid size 
        // should give us the smallest grid size that CAN hold the target 
        // number of cells
        if(bResized)
            *pkMeshContainerCells += m_kGridCellIncrement;
    }

    // Since we don't want to do non-uniform scaling, we will use the largest
    // cell size from the XYZ axes to use as our scale factor
    float fNewScale = pkMeshContainerCells->x;
    if(pkMeshContainerCells->y > fNewScale)
        fNewScale = pkMeshContainerCells->y;
    if(pkMeshContainerCells->z > fNewScale)
        fNewScale = pkMeshContainerCells->z;

    // Since we are always scaling down from the base size, we invert the
    // scale factor.
    fNewScale = 1.0f/fNewScale;

    // Scale the node  
    m_kDemo.m_fModelCurrentScaleFactor = fNewScale;
    pkModelRoot->SetScale(
        m_kDemo.m_fModelCurrentScaleFactor);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddModelToGrid(NiAVObject* pkModel)
{
    assert(pkModel != NULL);

    NiPoint3 kTranslate = 
        (1.0f/m_kDemo.m_fModelCurrentScaleFactor) * 
        (m_kMeshContainerTopLeftCorner - m_kGridCenterAdjustment);
    NiPoint3* pkMeshContainerCells =
        &m_kDemo.m_kMeshContainerCells;

    // Fill Algorithm:
    // Fill up front to back first
    // Then fill up top to bottom
    // Finally fill up left to right

    // front to back
    if(m_kLastFilledCellIndex.z < pkMeshContainerCells->z - 1.0f ) 
        m_kLastFilledCellIndex.z += 1.0f;
    else
    {
         m_kLastFilledCellIndex.z = 0.0f;
         //top to bottom
         if(m_kLastFilledCellIndex.y < pkMeshContainerCells->y - 1.0f ) 
            m_kLastFilledCellIndex.y += 1.0f;
         else
         {
            m_kLastFilledCellIndex.y =  0.0f;
            //left to right
            assert(m_kLastFilledCellIndex.x <= 
                pkMeshContainerCells->x - 1.0f );
            m_kLastFilledCellIndex.x += 1.0f;
         }
    }

    NiPoint3 kIndexOffsetTranslation = NiPoint3::ZERO;

    // Offset the translation point to be the CENTER of the cell
    kIndexOffsetTranslation = 0.5f * m_kMeshContainerSize;
    kIndexOffsetTranslation.y *= -1.0f;
    kIndexOffsetTranslation.z *= -1.0f;

    // Offset in the X axis of the grid
    kIndexOffsetTranslation.x += m_kLastFilledCellIndex.x * 
        m_kMeshContainerSize.x;

    // Offset in the Y axis of the grid
    kIndexOffsetTranslation.y -= m_kLastFilledCellIndex.y * 
        m_kMeshContainerSize.y;

    // Offset in the Z axis of the grid
    kIndexOffsetTranslation.z -= m_kLastFilledCellIndex.z * 
        m_kMeshContainerSize.z;

    kTranslate += kIndexOffsetTranslation;
    pkModel->SetTranslate(kTranslate);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetAnimationSpeed(NiAVObject* pkObject,
    float fSpeed)
{
    NiTimeController* pkController = pkObject->GetControllers();
    while (pkController)
    {
        pkController->SetFrequency(fSpeed);
        pkController = pkController->GetNext();
    }

    // recurse
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
                SetAnimationSpeed(pkChild, fSpeed);
        }
    }

}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddRemoveModels(int iNumberToAdd)
{
    // iNumberToAdd can be positive or negative, indicating how many models
    // to add or remove
    NiNode* pkModelRoot = m_kDemo.m_spModelRoot;
    assert(pkModelRoot != NULL);
    NiPoint3* pkMeshContainerCells = &m_kDemo.m_kMeshContainerCells;

    if (iNumberToAdd > 0) //If we are adding models to the grid
    {
        // Calculate the total number of possible models we can
        // currently handle.
        unsigned int uiCurrentMaxCells = 
            (int)(pkMeshContainerCells->x * 
            pkMeshContainerCells->y * pkMeshContainerCells->z);

        // If the number to add will overflow the grid, we need
        // to resize the grid
        if(iNumberToAdd + m_kDemo.m_uiNumMeshes > uiCurrentMaxCells)
            FindBestFitGridSizing(iNumberToAdd + m_kDemo.m_uiNumMeshes);

        // Add all of the clones we need. 
        // Placement will be taken care of later
        while (iNumberToAdd--)
        {
            DemoModel* pkDemoModel = GetCurrentModel();

            NiActorManager* pkAMClone = pkDemoModel->m_pkAM->Clone();

            pkAMClone->SetTargetAnimation(pkDemoModel->m_pkECArray[0]);
            pkAMClone->Update(0.0f);

            m_kDemo.m_kAMList.AddTail(pkAMClone);

            pkModelRoot->AttachChild(pkAMClone->GetNIFRoot());
            m_kDemo.m_uiNumMeshes++;
        }

    } 
    else 
    {
        if(((int)m_kDemo.m_uiNumMeshes) + iNumberToAdd < 0)
            iNumberToAdd = -(int)m_kDemo.m_uiNumMeshes;

        // Determine our previous grid layout
        NiPoint3 kEarthGridCellDec = (*pkMeshContainerCells) - 
            m_kGridCellIncrement;

        // Calculate the total number of models we can handle with the
        // previous grid layout
        unsigned int uiPreviousMaxCells = (int)  
            (kEarthGridCellDec.x * kEarthGridCellDec.y * 
             kEarthGridCellDec.z);

        // If the number of nodes after removal will still fit within the
        // previous grid size, we will need to re-scale the grid
        if(iNumberToAdd + m_kDemo.m_uiNumMeshes <= uiPreviousMaxCells)
            FindBestFitGridSizing(iNumberToAdd + m_kDemo.m_uiNumMeshes);

        // Remove all the models we need to remove.
        while (iNumberToAdd++)
        {
            unsigned int uiWhichChild = pkModelRoot->GetArrayCount() - 1;
            pkModelRoot->DetachChildAt(uiWhichChild);
            NiActorManager* pkAM = m_kDemo.m_kAMList.RemoveTail();
            delete pkAM;
            m_kDemo.m_uiNumMeshes--;
        }
    }

    RecalculateModelGrid();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleBatchRender()
{
    // batch rendering currently disabled 
#if 0
    m_bBatch = !m_bBatch;
    m_kDemo.m_spModelRoot->SetAppCulled(m_bBatch);

#endif
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleWireframe()
{
    bool bWire = !m_kDemo.m_spWireframe->GetWireframe();
    m_kDemo.m_spWireframe->SetWireframe(bWire);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleBoneLOD()
{
    NiBoneLODController* pkBLOD = 
        GetCurrentModel()->m_pkAM->GetBoneLODController();
    if (pkBLOD && pkBLOD->GetNumberOfBoneLODs() > 1)
    {
        int iLOD = (pkBLOD->GetBoneLOD()+1) % pkBLOD->GetNumberOfBoneLODs();

        pkBLOD->SetBoneLOD(iLOD);
    
        NiTListIterator kPos = m_kDemo.m_kAMList.GetHeadPos();
        while (kPos)
        {
            NiActorManager* pkAM = m_kDemo.m_kAMList.GetNext(kPos);

            pkAM->GetBoneLODController()->SetBoneLOD(iLOD);
        }

        GetCurrentModel()->m_uiTriangleCount = 0;
        GetCurrentModel()->m_uiVertexCount = 0;
        GetCurrentModel()->m_uiStripLengthSum = 0;
        GetCurrentModel()->m_uiBoneCount = 0;
        GetCurrentModel()->m_uiPartitionCount = 0;

        RecursiveStatTally(GetCurrentModel()->m_pkAM->GetNIFRoot(), 
            GetCurrentModel()->m_uiTriangleCount,
            GetCurrentModel()->m_uiVertexCount, 
            GetCurrentModel()->m_uiStripLengthSum,
            GetCurrentModel()->m_uiBoneCount, 
            GetCurrentModel()->m_uiPartitionCount);
    
    }
}
//---------------------------------------------------------------------------
bool PerformanceOptimizing::ScreenConsoleNeedsUpdate()
{
    if (m_bForceScreenConsoleUpdate)
    {
        return true;
    }
    else 
    {
        // Update every 2 seconds, unless sampled framerate is zero,
        // in which case update every 100 frames.
        unsigned int uiMod = 2 * ms_pkFrameRate->GetFrameRate();
        if (uiMod == 0)
            uiMod = 100;
        return (m_uiUpdateClicks % uiMod == 0);
    }
    return false;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::EnableScreenConsole(bool bEnable)
{
    m_spScreenConsole->Enable(bEnable);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::BatchMeshCullShow(NiNode* pkNode)
{
    // This function does not do any frustum culling since this
    // demo guarantees the objects will be on screen.

    unsigned int uiNumChildren = pkNode->GetArrayCount();
    if (GetCurrentModel()->m_bStrips)
    {
        for (unsigned int i = 0; i < uiNumChildren; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            assert(NiIsKindOf(NiTriStrips, pkChild));
            NiRenderer::GetRenderer()->BatchRenderStrips(
                (NiTriStrips*) pkChild);
        }
    }
    else
    {
        for (unsigned int i = 0; i < uiNumChildren; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            assert(NiIsKindOf(NiTriShape, pkChild));
            NiRenderer::GetRenderer()->BatchRenderShape(
                (NiTriShape*) pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::BatchRender()
{
    // batch render
    if (m_kDemo.m_uiNumMeshes)
    {
        // NOTE: This works here because we KNOW that the object at 0
        // is a geometry-based object (NiGeometry).
        NiGeometry* pkGeometry = (NiGeometry*)
            m_kDemo.m_spModelRoot->GetAt(0);

        NiPropertyState* pkPropertyState = pkGeometry->GetPropertyState();
        NiDynamicEffectState* pkEffectState = pkGeometry->GetEffectState();

        NiRenderer::GetRenderer()->BeginBatch(pkPropertyState, pkEffectState);
        BatchMeshCullShow(m_kDemo.m_spModelRoot);
        NiRenderer::GetRenderer()->EndBatch();

    }

    // render non-batched scene after the batch rendering to give the 
    // batch a chance to catch up before swapping
    m_spRootNode->CullShow(m_spCamera);

}
//---------------------------------------------------------------------------
void PerformanceOptimizing::Update(float fTime)
{
    if (ScreenConsoleNeedsUpdate())
        UpdateScreenConsole();

    m_kTimerUpdate.Start();

    NiTListIterator kPos = m_kDemo.m_kAMList.GetHeadPos();
    while (kPos)
    {
        NiActorManager* pkAM = m_kDemo.m_kAMList.GetNext(kPos);

        float fEndTime = pkAM->GetNextEventTime(NiActorManager::TEXT_KEY_EVENT,
            pkAM->GetTargetAnimation(), "end");
        if (fEndTime < fTime)
        {
            unsigned int uiNumCodes = GetCurrentModel()->m_uiNumCodes;
            float fRandomEC = NiUnitRandom() * uiNumCodes;
                
                
            // Cast to int is to avoid software conversion on PS2
            unsigned int uiRandomEC = (int) fRandomEC;
            if (uiRandomEC == uiNumCodes)
                --uiRandomEC;

            pkAM->SetTargetAnimation(
                GetCurrentModel()->m_pkECArray[uiRandomEC]);
        }

        pkAM->Update(fTime);

    }


    if (m_bUseUpdateSelected)
    {
        m_kDemo.m_spModelRoot->UpdateSelected(fTime);
        m_spLightRoot->UpdateSelected(fTime);
    }
    else
    {
        m_kDemo.m_spModelRoot->Update(fTime);
        m_spLightRoot->Update(fTime);
    }
    m_kTimerUpdate.Stop();

    m_uiUpdateClicks++;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::Render()
{
    if (m_bBatch)
        BatchRender();
    else
        m_spRootNode->CullShow(m_spCamera);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::NextModel()
{
    // remove all models
    unsigned int uiNumMeshes = m_kDemo.m_uiNumMeshes;
    AddRemoveModels(-(int)uiNumMeshes);

    m_kDemo.m_uiCurrentModel = (m_kDemo.m_uiCurrentModel+1) % 
        m_kDemo.m_uiNumModels;

    // re-add all models
    AddRemoveModels(uiNumMeshes);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleBackground()
{
    m_bBackground = !m_bBackground;
    m_spRootNode->GetAt(0)->SetAppCulled(!m_bBackground);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::Demo::Terminate()
{
    m_spModelRoot = 0;
    m_spWireframe = 0;
    for (unsigned int ui = 0; ui < m_uiNumModels; ui++)
    {
        m_pkDemoModel[ui].Terminate();
    }

    delete[] m_pkDemoModel;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddRemoveLights(int iNumberToAdd, 
    const NiRTTI* pkLightType)
{
    // lights persist across demos (attached to m_spLightRoot, 
    // affecting all m_spModelRoot nodes.

    if (iNumberToAdd > 0)
    {
        NiAVObject* pkLightWithMarker;
        if (pkLightType == &NiPointLight::m_RTTI)
            pkLightWithMarker = m_spPointLight;
        else if (pkLightType == &NiSpotLight::m_RTTI)
            pkLightWithMarker = m_spSpotLight;
        else
            pkLightWithMarker = m_spDirLight;

        while (iNumberToAdd--)
        {
            NiAVObjectPtr spLightClone = (NiAVObject*)
                pkLightWithMarker->Clone();

            // position light
            const float fLightScaleFactor = 10.0f;
            NiMatrix3 kInvParentRot = 
                m_spRootNode->GetWorldRotate().Inverse();
            
            NiPoint3 kLightLocation = m_spCamera->GetWorldTranslate() + 
                (0.25f * (m_kDemo.m_spModelRoot->
                    GetWorldBound().GetCenter() - 
                    m_spCamera->GetWorldTranslate()));
            kLightLocation = kLightLocation - 
                m_spLightRoot->GetWorldTranslate();
            kLightLocation =  kInvParentRot * kLightLocation;
            float fLightBound = m_spSpotLight->GetWorldBound().GetRadius() * 
                fLightScaleFactor;
            float fOffset;
            if (m_uiNumLights % 2)
                fOffset = -(int)((m_uiNumLights+1)/2) * fLightBound;
            else
                fOffset = ((m_uiNumLights+1)/2) * fLightBound;
            spLightClone->SetTranslate(kLightLocation + 
                (fOffset*m_spCamera->GetWorldRightVector()));
            spLightClone->SetScale(fLightScaleFactor);

            // aim light
            spLightClone->SetRotate(kInvParentRot * 
                m_spCamera->GetWorldRotate());

            // set light color
            bool bEmissive = (pkLightType == &NiPointLight::m_RTTI);

            NiColor kLightColor(NiUnitRandom(), 
                NiUnitRandom(), NiUnitRandom());
            
            // "normalize" the light color so it's not too dark
            float fMax = 0.0f;
            if (kLightColor.r > fMax)
                fMax = kLightColor.r;
            if (kLightColor.g > fMax)
                fMax = kLightColor.g;
            if (kLightColor.b > fMax)
                fMax = kLightColor.b;
            if (fMax > 0.0f)
                kLightColor *= 1.0f / fMax;
            else
                kLightColor = NiColor::WHITE;

            SetLightColor(spLightClone, kLightColor, bEmissive);

            // attach light
            m_spLightRoot->AttachChild(spLightClone);
            NiLight* pkLight = 
                (NiLight*)spLightClone->GetObjectByName("Light");
            pkLight->DetachAllAffectedNodes();

            // light must light itself
            pkLight->AttachAffectedNode(NiSmartPointerCast(NiNode, spLightClone));

            // adjust light animation
            float fFrequency = NiSymmetricRandom();
            if (NiAbs(fFrequency) < 0.5f)
                fFrequency = 1.0f + fFrequency;
            SetAnimationSpeed(spLightClone, fFrequency);

            pkLight->AttachAffectedNode(m_kDemo.m_spModelRoot);

            m_uiNumLights++;
        }
    }
    else 
    {
        // removing specific types of lights is not supported
        assert (pkLightType == 0);

        if(((int)m_uiNumLights) + iNumberToAdd < 0)
            iNumberToAdd = -(int)m_uiNumLights;
        while (iNumberToAdd++)
        {
            NiAVObject* pkLightNode = m_spLightRoot->GetAt(m_spLightRoot->
                GetArrayCount()-1);
            NiLight* pkLight = (NiLight*)pkLightNode->GetObjectByName(
                "Light");
            pkLight->DetachAllAffectedNodes();
            m_spLightRoot->DetachChild(pkLightNode);

            m_uiNumLights--;                
        }    
    }


    m_spRootNode->Update(0.0f, false);
    m_spRootNode->UpdateNodeBound();
    m_spRootNode->UpdateEffects();
    m_spRootNode->UpdateProperties();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetLightColor(NiAVObject* pkObject, 
    const NiColor& kColor, bool bEmissive)
{
    // finds any material properties and lights in the scene graph and
    // sets their color to kColor
    NiMaterialProperty* pkMP = (NiMaterialProperty*)pkObject->
        GetProperty(NiProperty::MATERIAL);
    if (pkMP)
    {
        if (bEmissive)
        {
            pkMP->SetEmittance(kColor);
            pkMP->SetAmbientColor(NiColor::BLACK);
            pkMP->SetDiffuseColor(NiColor::BLACK);
        }
        else
        {
            pkMP->SetEmittance(0.2f * kColor);
            pkMP->SetAmbientColor(kColor);
            pkMP->SetDiffuseColor(kColor);
        }
    }

    NiLight* pkLight = NiDynamicCast(NiLight, pkObject);
    if (pkLight)
    {
        pkLight->SetDiffuseColor(kColor);
    }
    else
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
        if (pkNode)
        {
            for(unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if(pkChild)
                    SetLightColor(pkChild, kColor, bEmissive);
            }
        }
    }

}
//---------------------------------------------------------------------------
