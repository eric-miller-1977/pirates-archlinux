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

#include "WorldManager.h"
#include "CameraController.h"
#include "CollisionManager.h"
#include "NiFastAlphaAccumulator.h"
#include "Soldier.h"
#include "TerrainManager.h"

#include <NiAnimation.h>
#include <NiApplication.h>
#include <NiCollision.h>
#include <NiParticle.h>

#include <NiDX9Renderer.h>
#include <NiD3DShaderFactory.h>

WorldManager* WorldManager::ms_pkWorldManager = 0;

//---------------------------------------------------------------------------
WorldManager::WorldManager() :
    m_pkCameraController(0),
    m_pkCollisionManager(0),
    m_pkSoldier(0), 
    m_pkTerrainManager(0),
    m_uiResetCount(0)
{
    m_kBackgroundColor = NiColor(0.3f, 0.3f, 0.3f);

    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    pkRenderer->SetBackgroundColor(m_kBackgroundColor);
}
//---------------------------------------------------------------------------
bool WorldManager::Create()
{
    WorldManager* pkWM = new WorldManager;

    if (!pkWM)
    {
        Log("WorldManager::Create -- WorldManager Creation Failed\n");
        return false;
    }

    pkWM->m_spFastAlphaSorter = new NiFastAlphaAccumulator;

    // The NiPropertyState for rendering world objects when they block
    // view of the soldier -- uses the following property versions -- it
    // is used in DrawBuildings, which checks a flag on each building
    // to see if it needs to use m_spBlockedPropertyState this frame.
    pkWM->m_spBlockedPropertyState = new NiPropertyState;
    NiTexturingProperty* pkTex = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("DesertTown/grid.bmp"));
    NiStencilProperty* pkSten = new NiStencilProperty;
    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    NiZBufferProperty* pkZ = new NiZBufferProperty;

    if (!pkWM->m_spFastAlphaSorter || !pkWM->m_spBlockedPropertyState || 
        !pkTex || !pkSten || !pkAlpha || !pkZ)
    {
        Log("WorldManager::Create -- WorldManager Property Creation Failed\n");
        return false;
    }

    pkTex->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    pkWM->m_spBlockedPropertyState->SetProperty(pkTex);

    pkSten->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    pkWM->m_spBlockedPropertyState->SetProperty(pkSten);

    pkAlpha->SetAlphaBlending(true);
    pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkWM->m_spBlockedPropertyState->SetProperty(pkAlpha);

    pkZ->SetZBufferTest(true);
    pkZ->SetZBufferWrite(false);
    pkWM->m_spBlockedPropertyState->SetProperty(pkZ);

    pkWM->m_pkCameraController = new CameraController();
    pkWM->m_pkTerrainManager = new TerrainManager();
    pkWM->m_pkCollisionManager = new CollisionManager;
    pkWM->m_pkSoldier = new Soldier();

    if (!pkWM->m_pkCameraController || !pkWM->m_pkTerrainManager ||
        !pkWM->m_pkCollisionManager || !pkWM->m_pkSoldier)
    {
        Log("WorldManager::Create -- Manager Allocation Failed\n");
        return 0;
    }

    ms_pkWorldManager = pkWM;
    return true;    
}
//---------------------------------------------------------------------------
void WorldManager::Destroy()
{
    delete ms_pkWorldManager;
    ms_pkWorldManager = 0;
}
//---------------------------------------------------------------------------
WorldManager::~WorldManager()
{
    delete m_pkCameraController;
    delete m_pkCollisionManager;
    delete m_pkTerrainManager;
    delete m_pkSoldier;
}
//---------------------------------------------------------------------------
void WorldManager::Reset()
{
    m_pkCameraController->Reset();
    m_pkCollisionManager->Reset();
    m_pkSoldier->Reset();
    m_pkTerrainManager->Reset();
}
//---------------------------------------------------------------------------
static void DisableZBuffer(NiAVObject* pkObject)
{
    NiProperty* pkProp = pkObject->GetProperty(NiZBufferProperty::GetType());
    if (pkProp)
    {
        ((NiZBufferProperty*)pkProp)->SetZBufferTest(false);
        ((NiZBufferProperty*)pkProp)->SetZBufferWrite(false);
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                DisableZBuffer(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
bool WorldManager::LoadWorld()
{
    if (m_spScene)
        return true;

    m_spScene = new NiNode;
    if (!m_spScene)
        return false;

    m_spScene->SetName("SceneRoot");

    // For scene wireframe -- note that because so much of the application
    // is rendered with explicit rendering, objects like the soldier or
    // buildings in x-ray mode will not appear in wireframe.
    m_spWireframeProperty = new NiWireframeProperty;
    if (!m_spWireframeProperty)
        return false;
    m_spScene->AttachProperty(m_spWireframeProperty);
    m_spWireframeProperty->SetWireframe(false);

    char* pcLevelFilename = "DesertTown/DT.NIF";
    char* pcSkyDomeFilename = "DesertTown/Skydome.nif";

    // No prepack is done on the main scene file because model data is 
    // maintained in world for picking for occluded soldier rendering.
    NiNodePtr spNode = OpenNif(pcLevelFilename);
    if (!spNode)
    {
        Log("WorldManager::LoadWorld -- Level Creation Failed\n");
        return false;
    }

    // Confirm that the shader attached to the geometry will work with the
    // current hardware capabilities.
    ConfirmShader(spNode);

    m_spScene->AttachChild(spNode);

    // Find the node that contains the buildings in the main scene graph
    // by name.  Process buildings does work unique to rendering the 
    // buildings when they occlude the view of the character model.
    // See ProcessBuildings for more details.
    m_spBuildings = (NiAVObject*)spNode->GetObjectByName("buildings");
    if (!m_spBuildings || !ProcessBuildings(m_spBuildings))
    {
        Log("WorldManager::LoadWorld -- Building Process Failed\n");
        return false;
    }
    // AppCull buildings since they are traversed and drawn explicitly 
    // by DrawBuildings for both opaque and transparent (blocking) buildings
    m_spBuildings->SetAppCulled(true);

    // The start location is simply a transform node used to place
    // the soldier in his first location
    m_spStart = (NiAVObject*)spNode->GetObjectByName("start");
    if (!m_spStart)
    {
        Log("WorldManager::LoadWorld -- Start Location Find Failed\n");
        return false;
    }

    // The light root is an NiNode labelled in the art export -- all children
    // of the node are assumed to be NiLight derived objects and are used
    // to light objects loaded external to the main scene file (Soldier)
    m_spLightRoot = NiDynamicCast(NiNode, spNode->GetObjectByName("lights"));
    if (!m_spLightRoot)
    {
        Log("WorldManager::LoadWorld -- Light Location Find Failed\n");
        return false;
    }

    // The light transform object is used solely to feed light location
    // and direction to the shadow system and lens flare.
    m_spLightTxfm = m_spLightRoot->GetObjectByName("light_direction");
    assert(m_spLightTxfm);

    // Prepare scene for UpdateSelected
    bool bUpdate;
    bool bRigid;
    m_spScene->SetSelectiveUpdateFlags(bUpdate, true, bRigid);

    m_spScene->Update(0.0f);
    m_spScene->UpdateNodeBound();
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    // Load the skydome and prepare for UpdateSelected
    m_spSkyDome = OpenNifAndPrepack(pcSkyDomeFilename);
    if (!m_spSkyDome)
    {
        Log("WorldManager::LoadWorld -- SkyDome Load Failed\n");
        return false;
    }

    DisableZBuffer(m_spSkyDome);
    m_spSkyDome->Update(0.0f);
    m_spSkyDome->UpdateProperties();
    m_spSkyDome->UpdateEffects();
    m_spSkyDome->UpdateNodeBound();

    // Initialize the auxilliary managers from level data
    if (!InitializeManagers())
    {
        Log("WorldManager::LoadWorld -- Manager Initialization Failed\n");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void WorldManager::LightObject(NiNode* pkToBeLit)
{
    assert(ms_pkWorldManager->m_spLightRoot);

    ms_pkWorldManager->
        LightObjectRecurse(ms_pkWorldManager->m_spLightRoot, pkToBeLit);
}
//---------------------------------------------------------------------------
void WorldManager::LightObjectRecurse(
    NiAVObject* pkLightTree, NiNode* pkToBeLit)
{
    if (NiIsKindOf(NiLight, pkLightTree))
    {
        ((NiLight*)pkLightTree)->AttachAffectedNode(pkToBeLit);            
    }
    else if (NiIsKindOf(NiNode, pkLightTree))
    {
        NiNode* pkNode = (NiNode*)pkLightTree;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            
            if (pkChild) 
            {
                LightObjectRecurse(pkChild, pkToBeLit);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool WorldManager::InitializeManagers()
{    
    // TerrainManager is initialized first because it is used by Soldier
    char* pcDiceGroundMeshFilename = "DesertTown/DT_Ground.NIF";
    if (!m_pkTerrainManager->Initialize(pcDiceGroundMeshFilename))
    {
        Log("WorldManager::LoadWorld -- TerrainManager Initialize Failed\n");
        return false;
    }

    // The Soldier is initialized next because it is used by camera
    // and collision systems
    NiTransform kSoldierX;
    kSoldierX.m_Translate = m_spStart->GetTranslate();
    kSoldierX.m_Rotate = m_spStart->GetRotate();
    kSoldierX.m_fScale = 1.0f;
    if (!m_pkSoldier->Initialize(kSoldierX))
    {
        Log("WorldManager::LoadWorld -- CameraController Initialize Failed\n");
        return false;
    }

    // The CameraController requires the soldier because it attaches itself
    // to the character root node to follow the character.
    if (!m_pkCameraController->Initialize(m_pkSoldier->GetCharacterRoot()))
    {
        Log("WorldManager::LoadWorld -- CameraController Initialize Failed\n");
        return false;
    }

    // CollisionManager needs a pointer to several scene objects and the
    // already-initialized Soldier
    NiNode* pkABVRoot = 
		NiDynamicCast(NiNode, m_spScene->GetObjectByName("collision"));
    if (!pkABVRoot || !m_pkCollisionManager->Initialize
		(pkABVRoot, NiDynamicCast(NiNode, m_spBuildings), 
        m_pkSoldier->GetABVRoot()))
    {
        Log("WorldManager::LoadWorld -- CollisionManager Initialize Failed\n");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void WorldManager::Update(float fTime)
{
    m_pkCameraController->UpdateAllCameras(fTime);

    // re-center Skydome
    m_spSkyDome->SetTranslate(
        m_pkCameraController->GetCamera()->GetWorldTranslate());

    m_spScene->UpdateSelected(fTime);
    m_spSkyDome->UpdateSelected(fTime);

    m_pkSoldier->Update(fTime);
}
//---------------------------------------------------------------------------
void WorldManager::SetAsSoldierBlocker(NiAVObject* pkBlocker, 
    bool bFirstHit /* = true */)
{
    // SetAsSoldierBlocker relies on groupings of all building pieces
    // being underneath a single parent node.  This allows the code when
    // called from the Soldier to go to the parent and then traverse to 
    // all children to make sure all building parts are marked as blockers.
    if (NiIsKindOf(NiGeometry, pkBlocker))
    {
        if (bFirstHit)
        {
            NiNode* pkParent = pkBlocker->GetParent();
            assert(pkParent);
            SetAsSoldierBlocker(pkParent, false);
        }
        else
        {
            NiBooleanExtraData* pkED = NiDynamicCast(NiBooleanExtraData, 
                pkBlocker->GetExtraData("blocker?"));
            assert(pkED);
            pkED->SetValue(true);
        }

        return;
    }

    if (NiIsKindOf(NiNode, pkBlocker))
    {
        NiNode* pkNode = (NiNode*)pkBlocker;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);

            if (pkChild)
                SetAsSoldierBlocker(pkChild, false);
        }
    }
}
//---------------------------------------------------------------------------
void WorldManager::Draw()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    // Shadow work
    
#if !defined(NOALTTAB)
    // Must render all shadows when returning from alt-tab.
    NiDX9Renderer* pkDXRenderer = (NiDX9Renderer*)pkRenderer;

    unsigned int uiResetCount = pkDXRenderer->GetResetCounter();
    if (uiResetCount != m_uiResetCount)
    {
        Log("WorldManager::Draw -- Resetting shadows...\n");
        m_pkSoldier->ForceRenderShadow();
        m_uiResetCount = uiResetCount;
    }
#endif 

    // Render the shadow textures:
    // the NiCamera here is used by RenderShadow(s) to potentially 
    // cull the shadow against culling planes and early-out the 
    // rendering.  This is unlikely in a character centered application
    // like MOUT but can be useful in other applications that use
    // ShadowGeometry.
    m_pkSoldier->RenderShadow(m_pkCameraController->GetCamera());

    // Rendering the shadows sets the background color, so restore it:
    // Set the background
    pkRenderer->SetBackgroundColor(m_kBackgroundColor);

    // Let the camera controller decide which cameras to draw to -- using
    // the WorldManager's DrawWorld to draw scene objects, etc.  This
    // "dispatching" of the drawing function (DrawWorld) to be called from 
    // the camera is useful in situations where the CameraController (in 
    // different applications) might maintain multiple cameras with perhaps
    // different views of the world.  It is not strictly necessary for
    // the purposes of the current MOUT sample, but adds a degree of 
    // extendability for later modifications.
    m_pkCameraController->DrawAllCameras();
}
//---------------------------------------------------------------------------
void WorldManager::DrawWorld(NiCamera* pkCamera)
{
    // Draw main scene
    assert(m_spScene && m_spScene->IsVisualObject());
    assert(m_spSkyDome && m_spSkyDome->IsVisualObject());
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    //
    // DISABLED alpha sorter 
    //
    assert(!pkRenderer->GetSorter());
    
    // Draw skydome
    m_spSkyDome->CullShow(pkCamera);

    //
    // ENABLE texture/alpha sorter 
    //
    // If the sorter fails to start, then set the sorter on the
    // renderer to NULL for the duration of the Click pass
    NiAccumulator* pkSorter = m_spFastAlphaSorter;
    assert(pkSorter);
    bool bStart = pkSorter->StartAccumulating(pkCamera);
    assert(bStart);
    pkRenderer->SetSorter(pkSorter);

    // Draw the rest of the main scene (props, platforms, etc) -- note
    // this currently also draws the terrain
    m_spScene->CullShow(pkCamera);

    //
    // DISABLE alpha sorter
    //
    // No sorter needed for the characters since they don't have alpha 
    // (Shadows are an exception, but since they're 
    // drawn after the scene, it should be fine)
    pkRenderer->SetSorter(NULL);

    // Draw other characters
    m_pkSoldier->Draw(pkCamera);

    // Buildings are drawn separately for property state swapping -- it also
    // occurs intentionally after drawing everything else...
    // It is done in two-passes -- first for opaque buildings and
    // then again for blocked/transparent ones -- effectively making
    // it a manual sorter for the buildings themselves.
    DrawBuildings(m_spBuildings, pkCamera, true);
    DrawBuildings(m_spBuildings, pkCamera, false);

    // 
    // ENABLE alpha sorter
    //
    // ...to finish accumulating
    pkRenderer->SetSorter(pkSorter);
    // FinishAccumulating to draw the accumulated stuff 
    // after all opaques are drawn
    pkRenderer->GetSorter()->FinishAccumulating();

    //
    // DISABLE the alpha sorter to exit routine
    //
    pkRenderer->SetSorter(NULL);
}
//---------------------------------------------------------------------------
void WorldManager::DrawBuildings(NiAVObject* pkObject, NiCamera* pkCamera,
    bool bOpaque)
{
    // This function traverses the building scene graph and searches
    // for NiGeometry derived objects that have an instance of 
    // NiBooleanExtraData on them that is named "blocker?" and a value of 
    // 'true'.  When it finds said object, it temporarily swaps in
    // the replacement NiPropertyState that puts the building in x-ray mode.
    // It also sets the texture set used by the NiPropertyState to be that
    // object's last set of texture coordinates -- which is a set of UVs 
    // explicitly created by the artist for this purpose alone.
    if (NiIsKindOf(NiGeometry, pkObject))
    {
        NiBooleanExtraData* pkED = NiDynamicCast(NiBooleanExtraData, 
            pkObject->GetExtraData("blocker?"));
        assert(pkED);

        NiGeometry* pkGeom = (NiGeometry*)pkObject;

        if (bOpaque)
        {
            if (!pkED->GetValue())
            {        
                pkGeom->CullShow(pkCamera);
            }
        }
        else
        {
            if (pkED->GetValue())
            {        
                // Swap property states and draw
                NiPropertyStatePtr spHold = pkGeom->GetPropertyState();

                // Set texture coordinate slot to the object's last texture set
                unsigned int uiTexSet = pkGeom->GetTextureSets();
                NiTexturingProperty* pkTex = m_spBlockedPropertyState->
                    GetTexturing();
                assert(pkTex);
                pkTex->SetBaseTextureIndex(uiTexSet - 1);

                pkGeom->SetPropertyState(m_spBlockedPropertyState);
                pkGeom->CullShow(pkCamera);
                pkGeom->SetPropertyState(spHold);

                // Reset for next frame
                pkED->SetValue(false);
            }
        }

        return;
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);

            if (pkChild)
                DrawBuildings(pkChild, pkCamera, bOpaque);
        }
    }
}
//---------------------------------------------------------------------------
NiNodePtr WorldManager::OpenNif(const char* pcNifName)
{
    NiStream kStream;
    if (!kStream.Load(NiApplication::ConvertMediaFilename(pcNifName)))
        return NULL;

    // Assumes a specific NIF layout -- be careful
    assert(NiIsKindOf(NiNode, kStream.GetObjectAt(0)));
    NiNodePtr spNode = (NiNode*)kStream.GetObjectAt(0);

    return spNode;
}
//---------------------------------------------------------------------------
NiNodePtr WorldManager::OpenNifAndPrepack(const char* pcNifName)
{
    NiNodePtr spNode = OpenNif(pcNifName);

	if (!spNode)
		return NULL;

    spNode->UpdateProperties();
    spNode->UpdateEffects(); 
    RecursivePrepack(spNode);

    return spNode;
}
//---------------------------------------------------------------------------
void WorldManager::RecursivePrepack(NiAVObject* pkObject)
{
    if (pkObject->GetAppCulled())
    {
        return;
    }

    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    assert(pkRenderer);

    bool bDynamic = false;
    if (!(pkRenderer->GetFlags() & NiRenderer::CAPS_HARDWARESKINNING))
    {
        bDynamic = true;
    }

    if (NiIsKindOf(NiGeometry, pkObject))
    {
        NiGeometry* pkGeom = (NiGeometry*)pkObject;

        // Search for morpher controllers
        NiTimeController* pkController;

        for (pkController = pkObject->GetControllers(); 
            pkController != NULL; pkController = pkController->GetNext())
        {
            if (NiIsKindOf(NiGeomMorpherController, pkController))
                bDynamic = true;
        }

        NiGeometryData::Consistency eFlags = bDynamic ? 
            NiGeometryData::VOLATILE : NiGeometryData::STATIC;
        pkGeom->SetConsistency(eFlags);

        unsigned int uiPrecacheFlags = 0;

        pkGeom->GetModelData()->SetCompressFlags(NiGeometryData::COMPRESS_ALL);

        NiTexturingProperty* pkTexProp = (NiTexturingProperty*)
            pkObject->GetProperty(NiProperty::TEXTURING);
        if (pkTexProp)
        {
            uiPrecacheFlags |= NiRenderer::GetPrecacheFlags(pkTexProp);
        }
        
        pkRenderer->PrecacheGeometry(pkGeom, uiPrecacheFlags, NULL);
    }
    
    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursivePrepack(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void WorldManager::ConfirmShader(NiAVObject* pkObject)
{
    NiDX9Renderer* pkDXRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();
    const D3DCAPS9* pkCaps = pkDXRenderer->GetDeviceCaps();

    if (pkCaps->MaxSimultaneousTextures < 4 ||
        pkCaps->MaxTextureBlendStages < 4 ||
        1)
    {
        // Need to use simpler 2-pass shader that uses 
        // only 2 textures/stages per pass
        RecursiveConfirmShader(pkObject, 
            NiD3DShaderFactory::GetD3DShaderFactory());
    }
}
//---------------------------------------------------------------------------
void WorldManager::RecursiveConfirmShader(NiAVObject* pkObject, 
    NiD3DShaderFactory* pkFactory)
{
    if (NiIsKindOf(NiGeometry, pkObject))
    {
        NiGeometry* pkGeom = (NiGeometry*)pkObject;

        NiShader* pkShader = pkGeom->GetShader();
        if (pkShader)
        {
            // Implementation 1 of this shader is the 2-pass version
            const char* pcShaderName = pkShader->GetName();
            assert (pkShader->GetImplementation() == 0 ||
                pkShader->GetImplementation() == 
                NiShader::DEFAULT_IMPLEMENTATION);
            pkFactory->Geometry_AttachShader(pkGeom,pcShaderName, 1);
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        unsigned int uiArraySize = pkNode->GetArrayCount();
        for (unsigned int i = 0; i < uiArraySize; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursiveConfirmShader(pkChild, pkFactory);
        }
    }
}
//---------------------------------------------------------------------------
bool WorldManager::ProcessBuildings(NiAVObject* pkObj)
{
    // This function traverses the building scene graph and searches
    // for all NiGeometry derived objects to add an instance of 
    // NiBooleanExtraData on them that is named "blocker?".  This piece of
    // NiBooleanExtraData is used in both SetAsSoldierBlocker and
    // DrawBuildings to identify objects that block the view of the soldier
    // in a given frame.
    if (NiIsKindOf(NiGeometry, pkObj))
    {
        NiBooleanExtraData* pkED = new NiBooleanExtraData(false);
        if (!pkED)
            return false;

        pkObj->AddExtraData("blocker?", pkED);

        return true;
    }

    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                ProcessBuildings(pkChild);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
NiAVObject* WorldManager::GetObjectByType(NiAVObject* pkObject, 
    const NiRTTI* pkRTTI)
{
    if (pkObject->IsKindOf(pkRTTI))
        return pkObject;

    else if (pkObject->IsKindOf(&NiNode::m_RTTI))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                NiAVObject* pkReturn = GetObjectByType(pkChild, pkRTTI);
                if (pkReturn)
                    return pkReturn;
            }
        }
    }
    return 0;
}
//---------------------------------------------------------------------------
NiAVObject* WorldManager::GetFirstSceneObjectByName(const char* pcName,
    NiAVObject* pkGraph)
{
    assert(pcName);
    assert(pkGraph);

    if (pkGraph->GetName() && strstr(pkGraph->GetName(), pcName))
    {
        return pkGraph;
    }

    NiNode* pkNode = NiDynamicCast(NiNode, pkGraph);

    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                NiAVObject* pkReturn = 
                    GetFirstSceneObjectByName(pcName, pkChild);

                if (pkReturn)
                    return pkReturn;
            }
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
void WorldManager::Log(const char* pacFmt, ...)
{
#if defined(_DEBUG)
    char acTemp[2048];
    
    va_list args;
    va_start(args, pacFmt);
    vsprintf(acTemp, pacFmt, args);
    va_end(args);

    NiOutputDebugString(acTemp);
#endif  //#if defined(_DEBUG)
}
//---------------------------------------------------------------------------

