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
#include "DemoModel.h"

#include <NiAnimation.h>
#include <NiApplication.h>
#include <NiSearchPath.h>

#ifdef NIPROFILE
#include "NiProfile.h"
#endif

#if defined(PS2)
#include <NiPS2Renderer.h>
#endif  //#if defined(PS2)
#if defined(_XBOX)
#include <NiXBoxRenderer.h>
#include <D3D8Perf.h>
#endif  //#if defined(_XBOX)

const char* PerformanceOptimizing::ms_aacDemoModes[DEMO_MAX_DEMOS] = 
{
    "DEMO_MULTI_MESH",
};

PerformanceOptimizing::RecursivePrecacheGeometryFcn 
    PerformanceOptimizing::ms_pfnPrecacheGeom = 0;
NiFrameRate* PerformanceOptimizing::ms_pkFrameRate = 0;

char PerformanceOptimizing::ms_pszPathPrefix[_MAX_PATH] = { 0 };
NiTArray<char*> PerformanceOptimizing::ms_aStaticModels(0,64);
NiTArray<char*> PerformanceOptimizing::ms_aAnimatedModels(0,64);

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
    m_eCurrentMode(DEMO_MULTI_MESH), m_bForceScreenConsoleUpdate(false),
    m_bBatch(true), m_uiLastOnIdleTime(0), m_bBackground(true), 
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
DemoModel* PerformanceOptimizing::GetCurrentModel()
{
    Demo& kDemo = m_akDemo[m_eCurrentMode];
    return &kDemo.m_pkDemoModel[kDemo.m_uiCurrentModel];
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::UpdateScreenConsole()
{
    char acOut[512];
    unsigned int uiLineNo = 0;
    Demo* pkDemo = &m_akDemo[m_eCurrentMode];

    unsigned int uiFrameRate = ms_pkFrameRate->GetFrameRate();;
    unsigned int uiObjectsDrawn, uiTrianglesDrawn, uiVerticesDrawn;

    uiObjectsDrawn = pkDemo->m_uiNumMeshes;

    uiTrianglesDrawn = pkDemo->m_uiNumMeshes * GetCurrentModel()->
        m_uiTriangleCount;
        
    uiVerticesDrawn = pkDemo->m_uiNumMeshes * GetCurrentModel()->
        m_uiVertexCount;

    sprintf(acOut, "FPS..%3d - Objects drawn..%d", uiFrameRate, 
        uiObjectsDrawn);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

    sprintf(acOut, "Triangles drawn...%d (%d per second)", uiTrianglesDrawn, 
        uiTrianglesDrawn * uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);
    
    unsigned int uiStripLengthSum = 
        GetCurrentModel()->m_uiStripLengthSum * pkDemo->m_uiNumMeshes;
    sprintf(acOut, "Vertices drawn....%d (%d per second)", 
        uiStripLengthSum, uiStripLengthSum * uiFrameRate);
    m_spScreenConsole->SetLine(acOut, uiLineNo++);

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
    char szTemp[_MAX_PATH];

    sprintf(szTemp, "%sTextures", ms_pszPathPrefix);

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
    m_spRootNode->AttachChild(m_spLightRoot);
    
    ms_pfnPrecacheGeom(m_spSpotLight);
    ms_pfnPrecacheGeom(m_spPointLight);
    ms_pfnPrecacheGeom(m_spDirLight);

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
    for (unsigned int ui = 0; ui < DEMO_MAX_DEMOS; ui++)
        m_akDemo[ui].Terminate();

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
bool PerformanceOptimizing::LoadStaticModel(const char* pcFilename)
{
    Demo* pkDemo = &m_akDemo[DEMO_MULTI_MESH];

    assert (pkDemo->m_uiCurrentModel < pkDemo->m_uiNumModels);
    if (pkDemo->m_uiCurrentModel >= pkDemo->m_uiNumModels)
        return false;

    // load the earth model
    NiStream kStream;
 
    if (!kStream.Load(NiApplication::ConvertMediaFilename(pcFilename)))
        return false;

    NiNode* pkEarthNode = 
        (NiNode*)((NiNode*)kStream.GetObjectAt(0))->GetAt(0);

    // move keyframe controller from NiNode to NiTriShape
    NiTransformController* pkRotatingControl =
        NiGetController(NiTransformController, pkEarthNode);
    NiTriBasedGeom* pkModel = (NiTriBasedGeom*)pkEarthNode->GetAt(0);
    pkModel->SetSelectiveUpdate(true);
    pkModel->SetSelectiveUpdateTransforms(true);
    pkRotatingControl->SetTarget(pkModel);
    DemoModel& kDemoModel = pkDemo->m_pkDemoModel[pkDemo->m_uiCurrentModel];
    kDemoModel.m_spOriginalModel = pkModel;
    
    // init statistics
    kDemoModel.m_uiTriangleCount = pkModel->GetTriangleCount();
    kDemoModel.m_uiVertexCount = pkModel->GetVertexCount();

    // compute normals if there are none in the nif
    if (!pkModel->GetNormals())
        pkModel->GetModelData()->CalculateNormals();

    kDemoModel.m_bStrips = true;
    kDemoModel.m_uiStripLengthSum = 
        ((NiTriStripsData*)pkModel->GetModelData())->GetStripLengthSum();
    kDemoModel.m_pcName = pcFilename;

    pkDemo->m_uiCurrentModel++;

    return true;
}
//---------------------------------------------------------------------------
bool PerformanceOptimizing::LoadCharacterModel(const char* pcFilename)
{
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
    strncpy(ms_pszPathPrefix, pszPathPrefix, _MAX_PATH);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ClearStaticModelFiles(void)
{
    unsigned int uiCount = ms_aStaticModels.GetSize();
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        char* pszTemp = ms_aStaticModels.GetAt(ui);
        if (pszTemp)
        {
            delete [] pszTemp;
            ms_aStaticModels.SetAt(ui, 0);
        }
    }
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
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddStaticModelFile(char* pszFileName)
{
    if (!pszFileName || (strcmp(pszFileName, "") == 0))
        return;

    char* pszTemp = new char[strlen(pszFileName) + 1];
    assert(pszTemp);
    strcpy(pszTemp, pszFileName);

    ms_aStaticModels.AddFirstEmpty(pszTemp);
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

    Demo* pkDemo;
    unsigned int uiSize;
    unsigned int uiCount;
    unsigned int uiCheck;
    unsigned int ui;

    // *** DEMO_MULTI_MESH:
    {
        pkDemo = &m_akDemo[DEMO_MULTI_MESH];
        pkDemo->m_spModelRoot = new NiNode();
        pkDemo->m_spModelRoot->SetSelectiveUpdate(true);
        m_spRootNode->AttachChild(pkDemo->m_spModelRoot, true);

        uiSize = ms_aStaticModels.GetSize();
        uiCount = ms_aStaticModels.GetEffectiveSize();
        assert(uiCount);

        pkDemo->m_uiNumModels = uiCount;
        pkDemo->m_pkDemoModel = new DemoModel[pkDemo->m_uiNumModels];

        uiCheck = 0;
        for (ui = 0; ui < uiSize; ui++)
        {
            char* pszFileName = ms_aStaticModels.GetAt(ui);
            if (pszFileName && LoadStaticModel(pszFileName))
                uiCheck++;
        }
        assert(uiCheck == uiSize);

        pkDemo->m_uiCurrentModel = 0;
    }

    NiTransformController* pkRotatingControl = 
        NiGetController(NiTransformController, 
        m_akDemo[DEMO_MULTI_MESH].m_pkDemoModel[0].m_spOriginalModel);
    
    // for all demos
    for (unsigned int uiDemo = 0; uiDemo < DEMO_MAX_DEMOS; uiDemo++)
    {
        Demo* pkDemo = &m_akDemo[uiDemo];

        pkDemo->m_spWireframe = new NiWireframeProperty;
        pkDemo->m_spModelRoot->AttachProperty(pkDemo->m_spWireframe);

        // move properties from pkDemo->m_spModel to to pkDemo->m_spModelRoot
        NiAVObject* pkModel = pkDemo->m_pkDemoModel[0].m_spOriginalModel;
        NiTListIterator kPos = pkModel->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = pkModel->GetPropertyList().GetNext(kPos);
            if (pkProperty)
                pkDemo->m_spModelRoot->AttachProperty(pkProperty);
        }

        // init world bound
        pkModel->Update(0.0f, false);

        MadLabUtils::RemoveLights(pkModel);
        pkModel->Update(0.0f, false);
        
        float fDiameter = 2.0f * 
            pkModel->GetWorldBound().GetRadius();

        float fScale = NiMin(NiMin(m_kMeshContainerSize.x, 
            m_kMeshContainerSize.y),  m_kMeshContainerSize.z) / 
            fDiameter;
        for (unsigned int ui = 0; ui < pkDemo->m_uiNumModels; ui++)
        {
            DemoModel& kDemoModel = pkDemo->m_pkDemoModel[ui];
            NiAVObject* pkTempModel = kDemoModel.m_spOriginalModel;
            pkTempModel->DetachAllProperties();
            pkTempModel->SetScale(fScale);

        }

        pkDemo->m_spModelRoot->SetTranslate(m_kGridCenterAdjustment);
        
        // rotate the grid
        pkDemo->m_spRotatingControl = 
            (NiTransformController*)pkRotatingControl->Clone();
        pkDemo->m_spRotatingControl->SetTarget(pkDemo->m_spModelRoot);
        pkDemo->m_spRotatingControl->SetFrequency(0.1f);
        pkDemo->m_spModelRoot->SetSelectiveUpdateTransforms(true);

        // AppCull this scene graph 
        pkDemo->m_spModelRoot->SetAppCulled(true);    
    }

    // AppCull this scene graph for batch rendering 
    m_akDemo[m_eCurrentMode].m_spModelRoot->SetAppCulled(m_bBatch);    

    // add models
    m_eCurrentMode = DEMO_MULTI_MESH;
    OptimizeDemoForLighting();
#if defined(_XBOX)
    AddRemoveModels(294);
#elif defined(WIN32)
    AddRemoveModels(165);
#elif defined(NGC)
    AddRemoveModels(107);
#else
    AddRemoveModels(150);
#endif
    m_eCurrentMode = DEMO_MULTI_MESH;
}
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
    NiNode* pkModelRoot = m_akDemo[m_eCurrentMode].m_spModelRoot;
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
    m_spRootNode->UpdateProperties();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::FindBestFitGridSizing(unsigned int uiTargetCount)
{
    NiNode* pkModelRoot = m_akDemo[m_eCurrentMode].m_spModelRoot;
    NiPoint3* pkMeshContainerCells =
        &m_akDemo[m_eCurrentMode].m_kMeshContainerCells;

    if(uiTargetCount == 0)
    {
        m_akDemo[m_eCurrentMode].m_fModelCurrentScaleFactor = 1.0f;
        pkModelRoot->SetScale(
            m_akDemo[m_eCurrentMode].m_fModelCurrentScaleFactor);
        *pkMeshContainerCells = NiPoint3::ZERO;
        return;
    }

    if(uiTargetCount >= m_akDemo[m_eCurrentMode].m_uiNumMeshes)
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
    m_akDemo[m_eCurrentMode].m_fModelCurrentScaleFactor = fNewScale;
    pkModelRoot->SetScale(
        m_akDemo[m_eCurrentMode].m_fModelCurrentScaleFactor);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::AddModelToGrid(NiAVObject* pkModel)
{
    assert(pkModel != NULL);

    NiPoint3 kTranslate = 
        (1.0f/m_akDemo[m_eCurrentMode].m_fModelCurrentScaleFactor) * 
        (m_kMeshContainerTopLeftCorner - m_kGridCenterAdjustment);
    NiPoint3* pkMeshContainerCells =
        &m_akDemo[m_eCurrentMode].m_kMeshContainerCells;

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
#if defined(_XBOX)
        NiXBoxRenderer* pkRenderer = 
            (NiXBoxRenderer*)NiRenderer::GetRenderer();
        pkRenderer->WaitForGPU();
#endif  //#if defined(_XBOX)

    // iNumberToAdd can be positive or negative, indicating how many models
    // to add or remove
    Demo* pkDemo = &m_akDemo[m_eCurrentMode];
    NiNode* pkModelRoot = pkDemo->m_spModelRoot;
    assert(pkModelRoot != NULL);
    NiPoint3* pkMeshContainerCells = &pkDemo->m_kMeshContainerCells;

    if (iNumberToAdd > 0) //If we are adding models to the grid
    {
        // Calculate the total number of possible models we can
        // currently handle.
        unsigned int uiCurrentMaxCells = 
            (int)(pkMeshContainerCells->x * 
            pkMeshContainerCells->y * pkMeshContainerCells->z);

        // If the number to add will overflow the grid, we need
        // to resize the grid
        if(iNumberToAdd + pkDemo->m_uiNumMeshes > uiCurrentMaxCells)
            FindBestFitGridSizing(iNumberToAdd + pkDemo->m_uiNumMeshes);

        // Add all of the clones we need. 
        // Placement will be taken care of later
        while (iNumberToAdd--)
        {
            DemoModel* pkDemoModel = GetCurrentModel();

            NiAVObjectPtr spModelClone;
            if (pkDemoModel->m_bUseClones)
            {
                spModelClone = (NiAVObject*) pkDemoModel->
                   m_spModel->Clone();
            }
            else
            {
                pkDemoModel->InitializeModel(pkDemo->m_bDynamicLighting);
                spModelClone = pkDemoModel->m_spModel;
            }
            SetAnimationSpeed(spModelClone, NiSymmetricRandom());
            pkModelRoot->AttachChild(spModelClone);
            pkDemo->m_uiNumMeshes++;
        }

    } 
    else 
    {
        if(((int)pkDemo->m_uiNumMeshes) + iNumberToAdd < 0)
            iNumberToAdd = -(int)pkDemo->m_uiNumMeshes;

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
        if(iNumberToAdd + pkDemo->m_uiNumMeshes <= uiPreviousMaxCells)
            FindBestFitGridSizing(iNumberToAdd + pkDemo->m_uiNumMeshes);

        // Remove all the models we need to remove.
        while (iNumberToAdd++)
        {
            unsigned int uiWhichChild = pkModelRoot->GetArrayCount() - 1;
            pkModelRoot->DetachChildAt(uiWhichChild);
            pkDemo->m_uiNumMeshes--;
        }
    }

    RecalculateModelGrid();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::NextDemoMode()
{
    m_akDemo[m_eCurrentMode].m_spModelRoot->SetAppCulled(true);

    m_eCurrentMode = (DemoMode)(((unsigned int)m_eCurrentMode+1) %
        DEMO_MAX_DEMOS);

    m_akDemo[m_eCurrentMode].m_spModelRoot->SetAppCulled(m_bBatch);
    RecalculateModelGrid();
    OptimizeDemoForLighting();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleBatchRender()
{
    m_bBatch = !m_bBatch;
    m_akDemo[m_eCurrentMode].m_spModelRoot->SetAppCulled(m_bBatch);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleRotateGrid()
{
    bool bActive = !m_akDemo[m_eCurrentMode].m_spRotatingControl->
        GetActive();
    m_akDemo[m_eCurrentMode].m_spRotatingControl->SetActive(bActive);
    m_akDemo[m_eCurrentMode].m_spModelRoot->
        SetSelectiveUpdateTransforms(bActive);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleWireframe()
{
    bool bWire = !m_akDemo[m_eCurrentMode].m_spWireframe->GetWireframe();
    m_akDemo[m_eCurrentMode].m_spWireframe->SetWireframe(bWire);
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ProcessInput()
{

    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_4))
        {
            ToggleWireframe();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_2))
        {
            AddRemoveLights(1, &NiSpotLight::m_RTTI);
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_1))
        {
            AddRemoveLights(1, &NiDirectionalLight::m_RTTI);
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_3))
        {
            AddRemoveLights(1, &NiPointLight::m_RTTI);
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_5))
        {
            AddRemoveLights(-1);
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_UP))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT))
            {
                AddRemoveModels(20);
            }
            else
            {
                AddRemoveModels(1);
            }
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_DOWN))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT))
            {
                AddRemoveModels(-20);
            }
            else
            {
                AddRemoveModels(-1);
            }
        }
    }


    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L1))
        {
            ToggleWireframe();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            AddRemoveLights(1, &NiSpotLight::m_RTTI);
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
        {
            AddRemoveLights(1, &NiDirectionalLight::m_RTTI);
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        {
            AddRemoveLights(1, &NiPointLight::m_RTTI);
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
        {
            AddRemoveLights(-1);
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            {
                AddRemoveModels(20);
            }
            else
            {
                AddRemoveModels(1);
            }
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            {
                AddRemoveModels(-20);
            }
            else
            {
                AddRemoveModels(-1);
            }
        }
    }

    m_bForceScreenConsoleUpdate = true;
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
            NiRenderer::GetRenderer()->BatchRenderStrips(
                (NiTriStrips*)pkChild);
        }
    }
    else
    {
        for (unsigned int i = 0; i < uiNumChildren; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            NiRenderer::GetRenderer()->BatchRenderShape(
                (NiTriShape*)pkChild);

        }
    }
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::BatchRender()
{
    // batch render
    if (m_akDemo[m_eCurrentMode].m_uiNumMeshes)
    {
        // NOTE: This works here because we KNOW that the object at 0
        // is a geometry-based object (NiGeometry).
        NiGeometry* pkGeometry = (NiGeometry*)
            m_akDemo[m_eCurrentMode].m_spModelRoot->GetAt(0);

        NiPropertyState* pkPropertyState = pkGeometry->GetPropertyState();
        NiDynamicEffectState* pkEffectState = pkGeometry->GetEffectState();

        NiRenderer::GetRenderer()->BeginBatch(pkPropertyState, pkEffectState);
        BatchMeshCullShow(m_akDemo[m_eCurrentMode].m_spModelRoot);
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

    if (m_bUseUpdateSelected)
    {
        m_akDemo[m_eCurrentMode].m_spModelRoot->UpdateSelected(fTime);
        m_spLightRoot->UpdateSelected(fTime);
    }
    else
    {
        m_akDemo[m_eCurrentMode].m_spModelRoot->Update(fTime);
        m_spLightRoot->Update(fTime);
    }
    m_kTimerUpdate.Stop();

    m_uiUpdateClicks++;
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::Render()
{
    m_kTimerClick.Start();
    if (m_bBatch)
        BatchRender();
    else
        m_spRootNode->CullShow(m_spCamera);
    m_kTimerClick.Stop();
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::NextModel()
{
}
//---------------------------------------------------------------------------
void PerformanceOptimizing::ToggleUseClones()
{
    // remove all models
    unsigned int uiNumMeshes = m_akDemo[m_eCurrentMode].m_uiNumMeshes;
    AddRemoveModels(-(int)uiNumMeshes);

    GetCurrentModel()->m_bUseClones = !GetCurrentModel()->m_bUseClones;

    GetCurrentModel()->InitializeModel(
        m_akDemo[m_eCurrentMode].m_bDynamicLighting, 
        GetCurrentModel()->m_bUseClones);
    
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
    m_spRotatingControl = 0;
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
    // This check is done to prevent a light from being added and removed in
    // the same frame.
    static unsigned int s_uiLastClick = 0xffffffff;
    if (s_uiLastClick == m_uiUpdateClicks)
        return;
    s_uiLastClick = m_uiUpdateClicks;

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
            const float fLightScaleFactor = 20.0f;
            NiMatrix3 kInvParentRot = 
                m_spRootNode->GetWorldRotate().Inverse();
            
            NiPoint3 kLightLocation = m_spCamera->GetWorldTranslate() + 
                (0.25f * (m_akDemo[m_eCurrentMode].m_spModelRoot->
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

            SetLightColor(spLightClone, NiColor(NiUnitRandom(), 
                NiUnitRandom(), NiUnitRandom()), bEmissive);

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

            for (unsigned int uiDemo = 0; uiDemo < DEMO_MAX_DEMOS; uiDemo++)
            {
                pkLight->AttachAffectedNode(m_akDemo[uiDemo].m_spModelRoot);
            }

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

    OptimizeDemoForLighting();

    m_spRootNode->Update(0.0f, false);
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
void PerformanceOptimizing::OptimizeDemoForLighting()
{
    Demo& kDemo = m_akDemo[m_eCurrentMode];

    if (m_uiNumLights && !kDemo.m_bDynamicLighting)
    {
        // there are lights, but demo does not have lighting enabled
        
        // remove all models
        unsigned int uiNumMeshes = kDemo.m_uiNumMeshes;
        AddRemoveModels(-(int)uiNumMeshes);

        // initialize model for lighting
        GetCurrentModel()->InitializeModel(true, 
            GetCurrentModel()->m_bUseClones);

        // model root may have texturing property
        SetApplyMode(kDemo.m_spModelRoot, NiTexturingProperty::APPLY_MODULATE);

        // re-add all models
        AddRemoveModels(uiNumMeshes);
        
        kDemo.m_bDynamicLighting = true;

        
    }
    else if (!m_uiNumLights && kDemo.m_bDynamicLighting)
    {
        // there are no lights, but demo has lighting enabled
        
        // remove all models
        unsigned int uiNumMeshes = kDemo.m_uiNumMeshes;
        AddRemoveModels(-(int)uiNumMeshes);

        // initialize model for no lighting
        GetCurrentModel()->InitializeModel(false, 
            GetCurrentModel()->m_bUseClones);

        // model root may have texturing property 
        SetApplyMode(kDemo.m_spModelRoot, NiTexturingProperty::APPLY_REPLACE);

        // re-add all models
        AddRemoveModels(uiNumMeshes);

        kDemo.m_bDynamicLighting = false;
    }

}
//---------------------------------------------------------------------------
void PerformanceOptimizing::SetApplyMode(NiAVObject* pkObject, 
    NiTexturingProperty::ApplyMode eMode)
{
    NiTexturingProperty* pkTP = (NiTexturingProperty*)
        pkObject->GetProperty(NiProperty::TEXTURING);
    if (pkTP)
        pkTP->SetApplyMode(eMode);
}
//---------------------------------------------------------------------------
