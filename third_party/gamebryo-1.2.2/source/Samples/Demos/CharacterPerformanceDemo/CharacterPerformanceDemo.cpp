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

#include "CharacterPerformanceDemo.h"
#include "PerformanceOptimizing.h"
#include "CameraController.h"
#include "MenuManager.h"

#if defined(PS2)
#include <NiPS2Renderer.h>
#endif

#if defined(WIN32)
#include <NiShaderFactory.h>
#include <NiD3DRendererHeaders.h>

// Any shaders loaded in the NIFs are assumed to be version 1.1.
// Note: Alternatively, we could do a version check on a NIF-by-NIF basis.
#define MINIMUM_PIXELSHADER_VERSION    0x101
#define MINIMUM_VERTEXSHADER_VERSION   0x101

// We will trigger lib vs dll builds based on the NIMAIN_IMPORT define.
#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.
    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
    #undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "NiBinaryShaderLibDX8")
        #pragma comment(lib, "NSBShaderLibDX8")
        #pragma comment(lib, "NSFParserLibDX8")
    #elif defined(_DX9)
        #pragma comment(lib, "NiBinaryShaderLibDX9")
        #pragma comment(lib, "NSBShaderLibDX9")
        #pragma comment(lib, "NSFParserLibDX9")
    #elif defined(_XBOX)
        #pragma comment(lib, "NiBinaryShaderLib")
        #pragma comment(lib, "NSBShaderLib")
        #pragma comment(lib, "NSFParserLib")
    #endif

#endif  //#if !defined(NIMAIN_IMPORT)

// Setup the library and parser files we will be using
#if defined(_DX8)
    #if defined(_DEBUG)
        char* CharacterPerformanceDemo::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.dp8",
                ""
            };

        char* CharacterPerformanceDemo::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.dl8", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* CharacterPerformanceDemo::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.np8",
                ""
            };

        char* CharacterPerformanceDemo::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.nl8", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_DX9)
    #if defined(_DEBUG)
        char* CharacterPerformanceDemo::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.dp9", 
                ""
            };

        char* CharacterPerformanceDemo::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.dl9", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* CharacterPerformanceDemo::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.np9", 
                ""
            };
        
        char* CharacterPerformanceDemo::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.nl9", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_XBOX)
    char* CharacterPerformanceDemo::ms_apszShaderParsers[] = 
        {
            "NSFParserLib.npx", 
            ""
        };

    char* CharacterPerformanceDemo::ms_apszShaderLibraries[] = 
        {
            "NSBShaderLib.nlx", 
            ""
        };
#endif
#endif  //#if defined(WIN32)

#if defined(WIN32)
    #define _USE_SHADER_MODELS_
#endif  //#if defined(WIN32)

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new CharacterPerformanceDemo;
}
//---------------------------------------------------------------------------
CharacterPerformanceDemo::CharacterPerformanceDemo() :
    NiApplication("CharacterPerformanceDemo", 1024, 768), 
    m_pkPerfOpt(0), 
    m_spAlphaSorter(0), 
    m_pkCameraController(0)
{
#if defined (WIN32) && !defined(_XBOX)
    SetMediaPath("../../DATA/WIN32/");
#elif defined(_XBOX)
    SetMediaPath("D:/DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("../DATA/PS2/");
#endif

    strcpy(m_acFilename, "");
    if (GetCommand())
    {
        GetCommand()->Filename(m_acFilename);
    }

#if defined(VTUNE)
    m_bRendererDialog = false;
#endif
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::HandleKeyboard()
{
    assert(m_spInputSystem);

    NiInputKeyboard* pkKeyboard = m_spInputSystem->GetKeyboard();

    if (!pkKeyboard)
        return;


    m_fHorz = 0.0f;
    m_fVert = 0.0f;
    m_fZoomVel = 1.0f;

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_A))
    {
        m_fHorz = 1.0f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_D))
    {
        m_fHorz = -1.0f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_W))
    {
        m_fVert = 1.0f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_S))
    {
        m_fVert = -1.0f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_R))
    {
        m_fZoomVel = 1.0505050505f;
    }

    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_F))
    {
        m_fZoomVel = 0.95f;
    }

}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::HandleGamePad()
{

    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (!pkGamePad)
        return;

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
    {
        if (!pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
            m_fZoomVel = 0.95f;
    }
    else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
    {
        m_fZoomVel = 1.0505050505f;
    }
    else
    {
        m_fZoomVel = 1.0f;
    }
    
    ReadAnalogStick(NiInputGamePad::NIGP_STICK_RIGHT, m_fHorz, m_fVert);
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::Terminate()
{
    delete m_pkPerfOpt;
    delete m_pkCameraController;
    m_spAlphaSorter = 0;

    PerformanceOptimizing::ClearAnimatedModelFiles();

    MenuManager::Destroy();

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::CreateScene()
{    
#if defined(_USE_SHADER_MODELS_)
    bool bLoadShaderModels = true;
    // Register our shader libraries
    if (!CardMatchesShaderVersion() || !SetupShaderSystem())
    {
        bLoadShaderModels = false;
    }
#endif  //#if defined(_USE_SHADER_MODELS_)

    NiStream kStream;
    if (!kStream.Load(ConvertMediaFilename("CPDROOM.NIF")))
        return false;
    
    assert (NiIsKindOf(NiNode, kStream.GetObjectAt(0)));
    assert (NiIsKindOf(NiCamera, kStream.GetObjectAt(1)));

    m_spScene = (NiNode*)kStream.GetObjectAt(0);
    m_spCamera = (NiCamera*)kStream.GetObjectAt(1);

    // create camera controller
    m_spScene->Update(0.0f);
    m_pkCameraController = new CameraController(m_spCamera);

    // mesh container
    NiTriShape* pkMeshContainer = (NiTriShape*) 
        m_spScene->GetObjectByName("MeshContainer");

    m_pkCameraController->Initialize(
        pkMeshContainer->GetWorldBound().GetRadius());

    PerformanceOptimizing::SetRecursivePrecacheGeometryFunction(
        CharacterPerformanceDemo::PrecacheGeometryRecursive);

    // Create frame rate
    m_pkFrameRate = new NiFrameRate();
    if (m_pkFrameRate)
    {
        m_pkFrameRate->SetColor(NiColor(1.0f, 0.0f, 0.0f));
        m_pkFrameRate->Init(true);

        m_pkFrameRate->SetLocation(32.0f, 32.0f);

        EnableFrameRate(false);
    }
    PerformanceOptimizing::SetFrameRate(m_pkFrameRate);

    PerformanceOptimizing::ClearAnimatedModelFiles();

    // Add KFM specified by command line
    unsigned int uiLength = strlen(m_acFilename);
    if (uiLength > 4)
    {
        if (toupper(m_acFilename[uiLength-3]) == 'K' && 
            toupper(m_acFilename[uiLength-2]) == 'F' &&
            toupper(m_acFilename[uiLength-1]) == 'M')
        {
            PerformanceOptimizing::AddAnimatedModelFile(m_acFilename);
        }
    }

    // Add default KFM's
    PerformanceOptimizing::AddAnimatedModelFile("LB-SelfLit.KFM");

#if defined(_USE_SHADER_MODELS_)
    if (bLoadShaderModels)
    {
        PerformanceOptimizing::AddAnimatedModelFile(
            "LB-MPS-Shader.KFM");
    }
#endif  //#if defined(_USE_SHADER_MODELS_)

    PerformanceOptimizing::AddAnimatedModelFile("LB-DynaLit.KFM");

#if defined(_USE_SHADER_MODELS_)
    if (bLoadShaderModels)
    {
        PerformanceOptimizing::AddAnimatedModelFile("LB-Lit-Shader.KFM");
    }
#endif  //#if defined(_USE_SHADER_MODELS_)

    PerformanceOptimizing::AddAnimatedModelFile("LM-SelfLit.KFM");

    PerformanceOptimizing::AddAnimatedModelFile("LM-DynaLit.KFM");

    m_pkPerfOpt = PerformanceOptimizing::Create(m_spCamera, 
        m_spScreenSpaceCamera, m_spScene, pkMeshContainer);

    pkMeshContainer->GetParent()->DetachChild(pkMeshContainer);

    // Menu
    MenuManager::Create(m_spScreenSpaceCamera);

    return true;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::CreateCamera()
{
    // camera creation handled in CreateScene
    return true;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::ProcessInput()
{
    HandleKeyboard();

    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    // Don't process the game pad if the keyboard is in use
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_A) || 
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_D) || 
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_W) || 
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_S) || 
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_R) || 
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_F))
        {
            return;
        }
    }

    HandleGamePad();

}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::ReadAnalogStick(NiInputGamePad::Sticks eStick, 
    float& fHorz, float& fVert)
{
    int iHorz; 
    int iVert;

    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);

    if (!pkGamePad)
        return;

    pkGamePad->GetStickValue(eStick, iHorz, iVert);

    fHorz = (float)iHorz / 100.0f;
    fVert = (float)fVert / 100.0f;
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::OnIdle()
{
    if (!MeasureTime())
        return;    

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    MenuManager::Get()->UpdateMenu(m_fAccumTime);

    m_pkPerfOpt->m_kTimerOnIdle.Start();

    m_pkCameraController->UpdateCamera(m_pkPerfOpt->GetCenter(), m_fHorz,
        m_fVert, m_fZoomVel);

    m_pkPerfOpt->Update(m_fAccumTime);

    RenderScene();
    m_pkPerfOpt->m_kTimerOnIdle.Stop();
    m_pkPerfOpt->m_uiLastOnIdleTime = m_pkPerfOpt->m_kTimerOnIdle.GetTime();


}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::RenderScene()
{
    if (m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample();
        m_pkFrameRate->Update();
    }

    // Override NiCamera::Click
    m_pkPerfOpt->m_kTimerClear.Start();
    m_spCamera->Clear(NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_BACKBUFFER);
    m_pkPerfOpt->m_kTimerClear.Stop();

    m_pkPerfOpt->m_kTimerClick.Start();
    // renderer camera port settings
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());

    m_spRenderer->BeginPaint();

    {
        // Start the sorter if it exists
        if (m_spAlphaSorter)
        {
            // If the sorter fails to start, then set the sorter on the
            // renderer to NULL for the duration of the Click pass
            if (!m_spAlphaSorter->StartAccumulating(m_spCamera))
                m_spRenderer->SetSorter(NULL);
        }    

        m_pkPerfOpt->Render();

        // If there was an active sorter during the rendering pass, close it
        if (m_spRenderer->GetSorter())
            m_spRenderer->GetSorter()->FinishAccumulating();
    }

    m_spRenderer->EndPaint();

    assert(m_spScreenSpaceCamera);
    m_spScreenSpaceCamera->Click();

    m_pkPerfOpt->m_kTimerClick.Stop();

    m_pkPerfOpt->m_kTimerSwap.Start();
    m_spCamera->SwapBuffers();
    m_pkPerfOpt->m_kTimerSwap.Stop();
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::PrecacheGeometryRecursive(
    NiAVObject* pkAVObject, bool bBLODOnly)
{

    if (bBLODOnly)
    {
        // handle extra skin instances held by bone lod controllers
        NiBoneLODController* pkBLOD = NiGetController(NiBoneLODController, 
            pkAVObject);
        if (pkBLOD)
        {
            NiTSet<NiTriBasedGeom*> kGeoms;
            NiTSet<NiSkinInstance*> kInstances;

            pkBLOD->GetSkinData(kGeoms, kInstances);

            assert (kGeoms.GetSize() == kInstances.GetSize());

            for (unsigned int ui = 0; ui < kGeoms.GetSize(); ui++)
            {
                // do not mark these skin instances as static, the geometry
                // data will be thrown away later
                NiSkinInstancePtr spOriginalSkin = kGeoms.GetAt(ui)->GetSkinInstance();
                kGeoms.GetAt(ui)->SetSkinInstance(kInstances.GetAt(ui));
                NiRenderer::GetRenderer()->PrecacheGeometry(kGeoms.GetAt(ui), 0, 0);
                kGeoms.GetAt(ui)->SetSkinInstance(spOriginalSkin);
            }
        }
    }

    else
    {
        if (NiIsKindOf(NiGeometry, pkAVObject))
        {
            NiGeometry* pkGeom = (NiGeometry*)pkAVObject;
            if (pkGeom)
            {
                bool bSkip = false;

                // We do not want to precache particles
                if (NiIsKindOf(NiParticles, pkAVObject))
                    bSkip = true;

#if defined(NGC)
                // Search for spherical environment mapped objects -- 
                // this condition for being a dynamic object is 
                // currently unique to GameCube
                NiDynamicEffectState* pkState = pkGeom->GetEffectState();

                if (pkState)
                {
                    NiTextureEffect* pkEffect = pkState->GetEnvironmentMap();
                    if (pkEffect)
                    {
                        assert(pkEffect->GetTextureType() == 
                            NiTextureEffect::ENVIRONMENT_MAP);
                        if (pkEffect->GetTextureCoordGen() == 
                            NiTextureEffect::SPHERE_MAP)
                        {
                            bSkip = true;
                        }
                    }
                }
#endif

#if defined(PS2)
                unsigned int uiFlags = NiRenderer::VERTEX_FLAG_WRAP_ALL;
#else
                unsigned int uiFlags = 0;
#endif
                NiGeometryData::Consistency eConsistency =
                    NiGeometryData::STATIC;

                // We need to ensure that there is no morpher controller attached.
                // If there is, we do NOT want to use the static flag.
                NiTimeController* pkCtrl;
                for (pkCtrl = pkGeom->GetControllers(); pkCtrl != NULL;
                     pkCtrl = pkCtrl->GetNext())
                {
                    if (pkCtrl->IsVertexController())
                    {
                        eConsistency = NiGeometryData::VOLATILE;
                        break;
                    }
                }

                // Skinned geometry without partitions must not be precached
                // with the static flag
                NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
                if (pkSkin && (pkSkin->GetSkinPartition() == 0 || 
                    (NiRenderer::GetRenderer()->GetFlags() & 
                    NiRenderer::CAPS_HARDWARESKINNING) == 0))
                {
                    eConsistency = NiGeometryData::VOLATILE;
                }

                pkGeom->GetModelData()->SetConsistency(eConsistency);

                if (!bSkip)
                {
                    NiRenderer::GetRenderer()->PrecacheGeometry(pkGeom, uiFlags,
                        NULL);
                }
            }
        }
    }
    if (NiIsKindOf(NiNode, pkAVObject))
    {
        NiNode* pkNode = (NiNode*)pkAVObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if(pkChild)
                PrecacheGeometryRecursive(pkChild, bBLODOnly);
        }
    }
}
//---------------------------------------------------------------------------
void CharacterPerformanceDemo::RemoveLights(NiAVObject* pkObj)
{
    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;

        pkNode->DetachAllEffects();

        for (unsigned int i=0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RemoveLights(pkChild);
        }
    }
}
//---------------------------------------------------------------------------

#if defined(WIN32)
//---------------------------------------------------------------------------
// NiShader Testing Functions
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::SetupShaderSystem()
{
    // Setup the error callback
    NiShaderFactory::RegisterErrorCallback(ShaderErrorCallback);

    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers())
    {
        NiMessageBox("Failed to run shader parsers!", "ERROR");
        return false;
    }

    if (!RegisterShaderLibraries())
    {
        NiMessageBox("Failed to register shader libraries!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::RunShaderParsers()
{
#if !defined(NIMAIN_IMPORT)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif

    int iIndex = 0;
    char* pszLibName = ms_apszShaderParsers[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

#if defined(_XBOX)
        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            pszLibName, "D:\\Data\\Shaders\\", true);
#else   //#if defined(_XBOX)
        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            pszLibName, getenv("NDL_SHADER_LIBRARY_PATH"), true);
#endif  //#if defined(_XBOX)

        char szTemp[256];
        sprintf(szTemp, "Parsed %d shaders from %s!\n", uiCount, pszLibName);
        NiOutputDebugString(szTemp);

        iIndex++;
        pszLibName = ms_apszShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::RegisterShaderLibraries()
{
#if !defined(NIMAIN_IMPORT)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif

    char acProgDir[256];
#if defined(_XBOX)
    strcpy (acProgDir, "D:\\DATA\\SHADERS");
#else   //#if defined(_XBOX)
    char* acShaderLibraryPath = getenv("NDL_SHADER_LIBRARY_PATH");
    if (acShaderLibraryPath)
        strcpy(acProgDir, acShaderLibraryPath);
    else
        acProgDir[0] = '\0';
#endif  //#if defined(_XBOX)
#if defined(_DX9)
    strcat(acProgDir, "\\Data\\DX9");
#elif defined(_DX8)
    strcat(acProgDir, "\\Data\\DX8");
#elif defined(_XBOX)
    strcat(acProgDir, "\\Data\\XBox");
#endif
    NiOutputDebugString(acProgDir);

    NiShaderFactory::AddShaderProgramFileDirectory(acProgDir);

    unsigned int uiCount = 1;
    char* apszDirectories[1];
#if defined(_XBOX)
    apszDirectories[0] = "D:\\Data\\";
#else   //#if defined(_XBOX)
    apszDirectories[0] = getenv("NDL_SHADER_LIBRARY_PATH");
#endif  //#if defined(_XBOX)

    int iIndex = 0;
    char* pszLibName = ms_apszShaderLibraries[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pszLibName, 
            uiCount, apszDirectories, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        iIndex++;
        pszLibName = ms_apszShaderLibraries[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::LibraryClassCreate(const char* pszLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* pszDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;
    // In DLL-based builds, these functions won't be defined!
#if !defined(NIMAIN_IMPORT)
    char szTemp[_MAX_PATH];
    strcpy(szTemp, pszLibFile);
    if (strstr(szTemp, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pszDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if !defined(NIMAIN_IMPORT)

    return false;
}
//---------------------------------------------------------------------------
unsigned int CharacterPerformanceDemo::RunParser(const char* pszLibFile, 
    NiRenderer* pkRenderer, const char* pszDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if !defined(NIMAIN_IMPORT)
    char szTemp[_MAX_PATH];
    strcpy(szTemp, pszLibFile);
    if (strstr(szTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pszDirectory, 
            bRecurseSubFolders);
    }
#endif  //#if !defined(NIMAIN_IMPORT)

    return 0;
}
//---------------------------------------------------------------------------
unsigned int CharacterPerformanceDemo::ShaderErrorCallback(
    const char* pacError, NiShaderError eError, bool bRecoverable)
{
    NiMessageBox(pacError, "Shader Error");
    NiOutputDebugString("ERROR: ");
    NiOutputDebugString(pacError);
    PerformanceOptimizing::ms_bShaderError = true;

    return 0;
}
//---------------------------------------------------------------------------
bool CharacterPerformanceDemo::CardMatchesShaderVersion()
{
#if defined(_XBOX)
    return true;
#elif defined(WIN32)
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*) pkRenderer;

    DWORD dwVertexShaderVersion = pkD3DRenderer->GetVertexShaderVersion();
    WORD dwVertexMainVersion = LOWORD(dwVertexShaderVersion);
    WORD dwVertexMinorVersion = HIWORD(dwVertexShaderVersion);
    DWORD dwPixelShaderVersion = pkD3DRenderer->GetPixelShaderVersion();
    WORD dwPixelMainVersion = LOWORD(dwPixelShaderVersion);
    WORD dwPixelMinorVersion = HIWORD(dwPixelShaderVersion);

    if (dwVertexMainVersion >= MINIMUM_VERTEXSHADER_VERSION && 
        dwPixelMainVersion >= MINIMUM_PIXELSHADER_VERSION)
    {
        return true;
    }
#endif //#if defined (WIN32)
    return false;
}
//---------------------------------------------------------------------------
#endif  //#if defined(WIN32)
