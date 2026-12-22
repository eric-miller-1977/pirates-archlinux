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

#include "Eturnum.h"
#include "CameraManager.h"
#include "Controllers/GlobalPositionAttributeController.h"
#include "Controllers/GlobalLightDirectionAttributeController.h"
#include "Controllers/GlobalLightColorAttributeController.h"
#include "PerspectiveMirror.h"
#include "SoundManager.h"
#include "Swoosh.h"

#include <NiAnimation.h>

#include <NiD3DRendererHeaders.h>

#include <NiD3DGeometryGroupManager.h>
#include <NiD3DShaderFactory.h>
#include <NiDX8Select.h>
#include <NiDX9Select.h>
#include <NiDynamicGeometryGroup.h>
#include <NiScreenPolygon.h>
#include <NiTriShape.h>
#include <NiTriShapeDynamicData.h>

#if defined(_LIB)
#include <NSBShaderLib.h>
#include <NSFParserLib.h>

#if defined(_DX9)
    #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
    #pragma comment(lib, "NSBShaderLibDX9.lib")
    #pragma comment(lib, "NSFParserLibDX9.lib")
#else   //#if defined(_DX9)
    #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
    #pragma comment(lib, "NSBShaderLibDX8.lib")
    #pragma comment(lib, "NSFParserLibDX8.lib")
#endif  //#if defined(_DX9)
#endif  //#if defined(_LIB)

#define APP_START_TIME -15.0000f

// Setup the library and parser files we will be using
#if defined(_DX8)
    #if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC60.dp8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC60.dl8", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC70.dp8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC70.dl8", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC71.dp8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC71.dl8", 
                    ""
                };
        #endif //_MSC_VER
    #else   //#if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC60.np8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC60.nl8", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC70.np8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC70.nl8", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX812VC71.np8",
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC71.nl8", 
                    ""
                };
        #endif //_MSC_VER
    #endif  //#if defined(_DEBUG)
#elif defined(_DX9)
    #if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC60.dp9", 
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC60.dl9", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC70.dp9", 
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC70.dl9", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC71.dp9", 
                    ""
                };

            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC71.dl9", 
                    ""
                };
        #endif //_MSC_VER
    #else   //#if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC60.np9", 
                    ""
                };
            
            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC60.nl9", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC70.np9", 
                    ""
                };
            
            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC70.nl9", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* Eturnum::ms_apszShaderParsers[] = 
                {
                    "NSFParserLibDX912VC71.np9", 
                    ""
                };
            
            char* Eturnum::ms_apszShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC71.nl9", 
                    ""
                };
        #endif //_MSC_VER
    #endif  //#if defined(_DEBUG)
#elif defined(_XBOX)
    char* Eturnum::ms_apszShaderParsers[] = 
        {
            "NSFParserLib.npx", 
            ""
        };

    char* Eturnum::ms_apszShaderLibraries[] = 
        {
            "NSBShaderLib.nlx", 
            ""
        };
#endif

//---------------------------------------------------------------------------
Eturnum::Eturnum() : 
    NiApplication("Eturnum", 800, 600)
{
    SetMediaPath("../../Data/");
    m_bFrameRateEnabled = false;
    m_fMouseScale = 3.0f;
    m_pkMirror = 0;
    m_pkSwoosh = 0;
    m_pkStaffLight = 0;
    m_pkSoundManager = 0;
    m_pkCameraManager = 0;

    m_bCripple = false;
    m_bNoFloorReflection = false;
    m_bMediumModel = false;

    NiTexture::SetMipmapByDefault(false);

#if defined(_DEBUG)
    m_bDebug = true;
#else
    m_bDebug = false;
#endif//#if defined(_DEBUG)

    if (GetCommand())
    {
#if defined(_DEBUG)
        bool bNoDebug = false;
        GetCommand()->Boolean("nodebug", bNoDebug);
        m_bDebug = !bNoDebug;
#else //#if defined(_DEBUG)
        GetCommand()->Boolean("debug", m_bDebug);
#endif//#if defined(_DEBUG)

        GetCommand()->Boolean("cripple", m_bCripple);
        GetCommand()->Boolean("noreflect", m_bNoFloorReflection);
        GetCommand()->Boolean("lessverts", m_bMediumModel);

        bool bConstant = false;
        GetCommand()->Boolean("constant", bConstant);
        m_kClock.EnableConstantLength(bConstant);
    }

}
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new Eturnum;
}
//---------------------------------------------------------------------------
bool Eturnum::CreateRenderer()
{
    //If we're running in release mode, we create a fullscreen device.
    if (!m_bDebug)
    {
        //Default the fullscreen to 1280x960 since this is a high-end demo.
        //The various command line switches can reduce or increase this
        //resuolution.
        int iWidth = 1280;
        int iHeight = 960;
        if (GetCommand())
        {
            bool bFlagFound;
            GetCommand()->Boolean("large", bFlagFound);
            if (bFlagFound)
            {
                iWidth = 1600;
                iHeight = 1200;
            }
            GetCommand()->Boolean("medium", bFlagFound);
            if (bFlagFound)
            {
                iWidth = 1024;
                iHeight = 768;
            }
            GetCommand()->Boolean("small", bFlagFound);
            if (bFlagFound)
            {
                iWidth = 800;
                iHeight = 600;
            }
        }

        m_spRenderer = NiD3DRenderer::Create(iWidth,
            iHeight, 
            NiD3DRenderer::USE_FULLSCREEN, 
            m_pkAppWindow->GetWindowReference(), 
            m_pkAppWindow->GetWindowReference(),
            D3DADAPTER_DEFAULT, 
            NiD3DRenderer::DEVDESC_PURE, 
            NiD3DRenderer::FBFMT_UNKNOWN, 
            NiD3DRenderer::DSFMT_UNKNOWN,
            NiD3DRenderer::PRESENT_INTERVAL_IMMEDIATE);
        if (m_spRenderer != NULL)
        {
            // Fullscreen device
            HidePointer();

            m_uiScreenWidth = iWidth;
            m_uiScreenHeight = iHeight;
        }
    }

    //Either fullscreen renderer creation failed or we are running in debug
    //mode.  Pass creation off to the appropriate NiDX#Select class to try and
    //create a windowed version or an alternate resolution fullscreen.
    if (m_spRenderer == NULL)
    {
#if defined(_DX8)
        m_spRenderer = NiDX8Select::CreateRenderer(
            m_pkAppWindow->GetWindowReference(), 
            m_pkAppWindow->GetRenderWindowReference(), m_bRendererDialog, 
            m_uiBitDepth, m_pkAppWindow->GetWidth(), 
            m_pkAppWindow->GetHeight(), m_bStencil, m_bMultiThread, m_bRefRast,
            m_bSWVertex, m_bFullscreen);
#elif defined(_DX9)
        m_spRenderer = NiDX9Select::CreateRenderer(
            m_pkAppWindow->GetWindowReference(), 
            m_pkAppWindow->GetRenderWindowReference(), m_bRendererDialog, 
            m_uiBitDepth, m_pkAppWindow->GetWidth(), 
            m_pkAppWindow->GetHeight(), m_bStencil, m_bMultiThread, m_bRefRast,
            m_bSWVertex, m_bNVPerfHUD, m_bFullscreen);
#endif
        m_uiScreenWidth = m_pkAppWindow->GetWidth();
        m_uiScreenHeight = m_pkAppWindow->GetHeight();
    }

    if (m_spRenderer == NULL)
    {
        NiOutputDebugString("AW: Renderer creation failure.\n");
        return false;
    }
    else
    {
        //Test shader support levels here.  Minimum spec is vs.1.1 and ps.1.4
#if defined(_DX8)
        D3DCAPS8 caps;
        NiDX8Renderer* pkDXRenderer = NiSmartPointerCast(NiDX8Renderer,
            m_spRenderer);
#elif defined(_DX9)
        D3DCAPS9 caps;
        NiDX9Renderer* pkDXRenderer = NiSmartPointerCast(NiDX9Renderer,
            m_spRenderer);
#endif
        pkDXRenderer->GetD3DDevice()->GetDeviceCaps(&caps);    
        if( caps.VertexShaderVersion < D3DVS_VERSION(1,1) ||
            caps.PixelShaderVersion < D3DPS_VERSION(1,4))
        {
            m_spRenderer = 0;
            ShowPointer();
            NiMessageBox("Eturnum requires support for vertex shader version\n"
                "1.1 and pixel shader version 1.4.  Your graphics hardware\n"
                "does not support these versions.", 
                "Insufficent Shader Support");
            return false;
        }
    }

    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    //Set an alpha sorter here since we'll need one for the swoosh and warp
    //effects.
    m_spRenderer->SetSorter(new NiAlphaAccumulator);
    NiRenderer* pkRenderer = m_spRenderer;

    //Turn off w-buffering.  We do not calculate the appropriate values in
    //our shaders to use w-buffering nor do we need it.
    ((NiD3DRenderer*)pkRenderer)->SetUseWBuffer(false);
    
    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::CreateScene()
{
    //Load Stream for the temple.  We attach any nodes to the scene and
    //cache any cameras in the cameras array.
    NiStream kRoomStream;
    bool bLoad = kRoomStream.Load(ConvertMediaFilename("Alien Temple.NIF"));
    if (!bLoad)
    {
        NiMessageBox("Failure to load Alien Temple.NIF",
            "File Failure");
    }
    int iObjectCount = kRoomStream.GetObjectCount();
    int i = 0;
    for (; i < iObjectCount; i++)
    {
        NiObject* pkObject = kRoomStream.GetObjectAt(i);
        if (NiIsKindOf(NiCamera, pkObject))
        {
            m_pkCameraManager->AddCamera((NiCamera*)pkObject);
            NiOutputDebugString("AW: Top level camera found.\n");
        }
        else if (NiIsKindOf(NiNode, pkObject))
        {
            m_spScene->AttachChild((NiNode*)pkObject);
        }
        else
        {
            NiOutputDebugString("AW: Unknown object type found in NIF.\n");
        }
    }
    
    //Load the warrior with the same procedure as the room.  This allows us
    //to have warrior relative cameras and room relative.
    NiStream kActorStream;
    bLoad = kActorStream.Load(ConvertMediaFilename("Alien Warrior.NIF"));
    if (!bLoad)
    {
        NiMessageBox("Failure to load Alien Warrior.NIF",
            "File Failure");
    }

    iObjectCount = kActorStream.GetObjectCount();
    for (i = 0; i < iObjectCount; i++)
    {
        NiObject* pkObject = kActorStream.GetObjectAt(i);
        if (NiIsKindOf(NiCamera, pkObject))
        {
            m_pkCameraManager->AddCamera((NiCamera*)pkObject);
            NiOutputDebugString("AW: Top level camera found.\n");
        }
        else if (NiIsKindOf(NiNode, pkObject))
        {
            //We use a sort adjust node here so we can control the sorting
            //behavior of the alien as his shader executes.  We control the
            //settings of the sort adjust node in the time-specific tasks
            //function.
            m_pkAlienNode = new NiSortAdjustNode;
            m_pkAlienNode->AttachChild((NiNode*)pkObject);
            m_spScene->AttachChild(m_pkAlienNode);

            //Precache LOD levels and set up for LOD switching.
            SetSkinLODNodes(m_pkAlienNode);
        }
        else
        {
            NiOutputDebugString("AW: Unknown object type found in NIF.\n");
        }
    }

    //Load the warrior with the same procedure as the room.  This allows us
    //to have warrior relative cameras and room relative.
    NiStream kWarpStream;
    bLoad = kWarpStream.Load(ConvertMediaFilename("Bars.NIF"));
    if (!bLoad)
    {
        NiMessageBox("Failure to load Bars.NIF",
            "File Failure");
    }

    iObjectCount = kWarpStream.GetObjectCount();
    for (i = 0; i < iObjectCount; i++)
    {
        NiObject* pkObject = kWarpStream.GetObjectAt(i);
        if (NiIsKindOf(NiCamera, pkObject))
        {
            m_pkCameraManager->AddCamera((NiCamera*)pkObject);
            NiOutputDebugString("AW: Top level camera found.\n");
        }
        else if (NiIsKindOf(NiNode, pkObject))
        {
            //Set up the warp bars and position.  These values were determined
            //empirically to fit the scene since the warp bars are such a special
            //case.
            m_pkWarpBars = new NiNode();
            m_pkWarpBars->AttachChild((NiNode*)pkObject);
            m_pkWarpBars->SetScale(0.65f);
            m_pkWarpBars->SetTranslate(0.0f, 0.0f, 125.0f);
            m_pkWarpBars->Update(0.0f);
            m_spScene->AttachChild(m_pkWarpBars);
        }
        else
        {
            NiOutputDebugString("AW: Unknown object type found in NIF.\n");
        }
    }
    m_pkCameraManager->SetCameraNames();

    //Attach a variety of controllers to the scene to handle the global 
    //shader attributes.
    SetGlobalAttributeControllers();

    RecursivePrepack(m_spScene);

    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::CreateCamera()
{
    //Take the camera by Name
    NiCamera* pkCamera = 0;
    pkCamera = m_pkCameraManager->GetCameraByName(
        "Cam- Alien follow cam");

    if (pkCamera == NULL)
        return false;

    m_spCamera = pkCamera;
    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::CreateMirror()
{
    if (m_bNoFloorReflection)
        return true;

    // Creates the mirror object that will render the reflected view, based
    // on the current position of the camera each frame.
    m_pkMirror = new PerspectiveMirror(m_spRenderer, m_spScene);
    if (!m_pkMirror)
        return false;
    
    NiNode* pkNode = (NiNode*)m_spScene->GetObjectByName("temple_floor");
    NiTriStrips* pkFloor;
    if (pkNode)
    {
        m_pkFloor = pkNode;
        pkFloor = (NiTriStrips*)pkNode->GetObjectByName("Editable Mesh");
    }
    else
    {
        NiMessageBox("Failed to find node for reflection attachment.", 
            "Reflection Failure");
        delete m_pkMirror;
        return false;
    }

    m_pkMirror->SetPlane(NiPoint3::ZERO,
        NiPoint3::UNIT_Z, NiPoint3::UNIT_Y);

    // Set the texture
    NiTexturingProperty* pkTP = (NiTexturingProperty*)pkFloor->
        GetProperty(NiProperty::TEXTURING);
    if (!pkTP)
        return false;

    //Clone the texturing property since there may be other items using it.
    NiTexturingProperty* pkNewProperty = (NiTexturingProperty*)pkTP->Clone();

    // Attach the mirror texture as a statically projected environment map
    NiTextureEffectPtr spMirrorEnvMap = new NiTextureEffect;
    spMirrorEnvMap->SetEffectTexture(m_pkMirror->GetImage());
    spMirrorEnvMap->SetTextureType(NiTextureEffect::ENVIRONMENT_MAP);
    spMirrorEnvMap->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    spMirrorEnvMap->SetTextureClamp(NiTexturingProperty::WRAP_S_WRAP_T);
    spMirrorEnvMap->SetTextureCoordGen(NiTextureEffect::WORLD_PERSPECTIVE);
    NiMatrix3 mat;
    mat.SetRow(0, 0.5f, 0.0f, 0.5f / 0.697f);
    mat.SetRow(1, 0.5f, 0.5f / 0.523f , 0.0f);
    mat.SetRow(2, 1.0f, 0.0f, 0.0f);
    spMirrorEnvMap->SetModelProjectionMatrix(mat);
    spMirrorEnvMap->SetModelProjectionTranslation(
        NiPoint3(0.0f, 0.0f, 0.0f));
    spMirrorEnvMap->AttachAffectedNode(pkNode);
    spMirrorEnvMap->SetSwitch(true);
    m_pkCameraManager->AttachTextureEffect(spMirrorEnvMap);
    spMirrorEnvMap->Update(0.0f);

    pkFloor->RemoveProperty(NiProperty::TEXTURING);
    pkFloor->AttachProperty(pkNewProperty);

    //Set the camera manager.  Since we're setting this effect up camera
    //relative, it must know about the camera manager.
    m_pkMirror->SetCameraManager(m_pkCameraManager);
    
    return (m_pkMirror != 0);
}
//---------------------------------------------------------------------------
bool Eturnum::Initialize()
{
    //Set the copy mode for the camera manager to have names.
    NiObjectNET::SetDefaultCopyType(NiObjectNET::COPY_EXACT);

    ResetTime();

    if (!CreateRenderer())
    {
        NiMessageBox("NiRenderer Creation Failure","NiRenderer Creation Failure");
        return false;
    }

    SetupShaderSystem();

    m_pkCameraManager = new CameraManager();
    m_pkCameraManager->SetParentApp(this);

    //Set the camera reset delay's based on whether or not the cripple flag
    //is in effect.
    if (m_bCripple)
        m_pkCameraManager->SetCameraResetDelay(5.0f);
    else
        m_pkCameraManager->SetCameraResetDelay(15.0f);

    //Initialize scene node.
    m_spScene = new NiNode;

#ifndef NO_SOUND
    // Create the sound manager
    m_pkSoundManager = new SoundManager;
    if (!m_pkSoundManager || !(m_pkSoundManager->Initialize()))
    {
        NiOutputDebugString("SoundManager Initialization Failed\n");
        return false;
    }
    
    //Turn on the music.
    m_pkSoundManager->PlayAmbientSound();
    NiAVObject* pkListener = m_pkSoundManager->GetListener();
    if (pkListener)
    {
        m_spScene->AttachChild(pkListener);
    }
#else
    m_pkSoundManager = 0;
#endif

    if (!CreateScreenSpaceCamera())
    {
        return false;
    }

    //Get system time and throw up the splash screen.
    float fTime = m_kClock.GetSystem();
    DisplaySplash("SPLASH.BMP");

    if (!CreateInputSystem())
        return false;

    if (!CreateScene())
    {
        return false;
    }
    if (!CreateCamera())
    {
        return false;
    }

    m_pkCameraManager->SetScreenSpaceCamera(m_spScreenSpaceCamera);

    //If five seconds have not elapsed which they should have given the 
    //enormity of our vertex and texture data, we busy wait to make sure
    //the splash is on screen.
    while (NiAbs(m_kClock.GetSystem() - fTime) < 5.0f)
    {
        NiSleep(500);;
    }

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);

    if (!CreateMirror())
        return false;

    m_spScene->Update(0.0f);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    if (!m_bDebug)
        SetCapture(m_pkAppWindow->GetRenderWindowReference());

    ResetTime();

    return true;
}
//---------------------------------------------------------------------------
void Eturnum::Terminate()
{
    ReleaseCapture();

    //We have to restore the cloned camera first so that there aren't any
    //odd dangling references when we get rid of the screen textures, etc...
    if (m_pkCameraManager)
        m_pkCameraManager->RestoreClonedCamera(m_spCamera);
    
    delete m_pkCameraManager;
    delete m_pkSoundManager;
    delete m_pkMirror;
    delete m_pkSwoosh;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void Eturnum::OnIdle()
{
    // Always Update and Process the input system.
    UpdateInput();

    ProcessInput();


    //Get the update time.  We apply the defined value APP_START_TIME to
    //compensate for the art starting at -15.0 seconds.  Ideally, we would
    //fix the art, but we ran into a limitation with the version of CStudio
    //we were using.
    float fUpdateNow = m_kClock.GetTime();
    fUpdateNow += APP_START_TIME;

    m_spScene->Update(fUpdateNow);

    //Only sample the swoosh if the clock is running and the constant frame
    //step has been taken.  
    if (m_kClock.IsRunning() || m_bSampleSwoosh)
    {
        m_pkSwoosh->TakeSample(fUpdateNow);
        m_bSampleSwoosh = false;
    }
    else if (m_bCripple && 
        (m_kClock.GetSystem() - m_fStopTime) > 10.0f)
    {
        ToggleTime();
    }

    float fPhase = 2.0f;
    DriveWarpBarAnimation(m_pkWarpBars, fUpdateNow);

    //Update the camera even if it is redundant at this point since the
    //camera may not be in the scene graph.
    m_pkCameraManager->Update(m_spCamera, fUpdateNow);

    //This block of code manages dynamic geometry so that we can use alt-tab.
#if defined (_DX8)
    NiDX8Renderer* pkDXRenderer = NiSmartPointerCast(NiDX8Renderer, 
        m_spRenderer);
    LPDIRECT3DDEVICE8 pkDevice = pkDXRenderer->GetD3DDevice();
#elif defined (_DX9)
    NiDX9Renderer* pkDXRenderer = NiSmartPointerCast(NiDX9Renderer, 
        m_spRenderer);
    LPDIRECT3DDEVICE9 pkDevice = pkDXRenderer->GetD3DDevice();
#endif

    HRESULT eRes = pkDevice->TestCooperativeLevel();
    if (eRes == D3DERR_DEVICENOTRESET)
    {
        NiGeometryGroup* pkGeomGroup = 
            m_pkSwoosh->GetGeometryGroup();
        NiD3DGeometryGroupManager* pkManager = 
            (NiD3DGeometryGroupManager*)NiGeometryGroupManager::GetManager();
        pkManager->RemoveObjectFromGroup(m_pkSwoosh->GetSwooshData());
        pkGeomGroup->Purge();
        pkManager->AddObjectToGroup(pkGeomGroup, m_pkSwoosh->GetSwooshData());
    }


    if (!m_bNoFloorReflection)
    {
        m_pkFloor->SetAppCulled(true);
        m_pkMirror->Update(m_spCamera);
        m_pkFloor->SetAppCulled(false);
    }

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
        NiRenderer::CLEAR_ZBUFFER);

    m_spCamera->Click();
    m_spScreenSpaceCamera->Click();

    m_spCamera->SwapBuffers();

    //Notify the clock that the next frame should start now.
    m_kClock.BeginFrame();

    //This function controls all tasks that are hardcoded to a specific time.
    DoTimeSpecificTasks(fUpdateNow);
}
//---------------------------------------------------------------------------
void Eturnum::RecursiveAddToLights(NiNode* pkLitNode, 
        NiAVObject* pkSceneGraph)
{
    if (NiIsKindOf(NiLight, pkSceneGraph))
    {
        ((NiLight*)pkSceneGraph)->AttachAffectedNode(pkLitNode);
    }
    else if (NiIsKindOf(NiNode, pkSceneGraph))
    {
        NiNode* pkNode = (NiNode*)pkSceneGraph;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursiveAddToLights(pkLitNode, pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void Eturnum::ProcessInput()
{
    float fNow = m_kClock.GetSystem();
    float fDelta = fNow - m_fLastSystemTime;

    //CAMERA MOVEMENT
    float fForward = 0.0f;
    float fStrafe = 0.0f;
    float fPitch = 0.0f;
    float fYaw = 0.0f;
    bool bMoved = false;

    NiInputKeyboard* pkKeyboard = m_spInputSystem->GetKeyboard();
    
    if (pkKeyboard)
    {
        //Forwards and backwards
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_W))
        {
            fForward += fDelta;
            bMoved = true;
        }
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_S))
        {
            fForward += -1.0f * fDelta;
            bMoved = true;
        }
        
        //Strafe
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_A))
        {
            fStrafe += -1.0f * fDelta;
            bMoved = true;
        }
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_D))
        {
            fStrafe += fDelta;
            bMoved = true;
        }
        
        //Yaw
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_J))
        {
            fYaw += -1.0f * fDelta;
            bMoved = true;
        }
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_L))
        {
            fYaw += fDelta;
            bMoved = true;
        }
        
        //Pitch
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_I))
        {
            fPitch += -1.0f * fDelta;
            bMoved = true;
        }
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_K))
        {
            fPitch += fDelta;
            bMoved = true;
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
        {
            ResetTime();
            m_pkCameraManager->RestoreClonedCamera(m_spCamera);
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_X))
        {
            ToggleTime();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_C))
        {
            m_pkCameraManager->RestoreClonedCamera(m_spCamera);
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
        {
            ChangeCamera(1);        
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q))
        {
            QuitApplication();
        }
        
        if (!m_bCripple)
        {
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
            {
                m_pkCameraManager->ToggleFrameRate();
            }
            
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_N))
            {
                NextSkinLOD();
            }
            
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_PERIOD))
            {
                m_pkCameraManager->ChangeTranslateSpeed(10.0f);
            }
            
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_COMMA))
            {
                m_pkCameraManager->ChangeTranslateSpeed(-10.0f);
            }
            
            if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_T) &&
                m_kClock.IsConstantLengthEnabled())
            {
                DoStep();
            }
        }
    }

    //If the camera moved, we need to update the stop time to the current
    //time so that the app knows at what point to turn time back on.
    if (bMoved)
    {
        m_fStopTime = fNow;
        m_pkCameraManager->MoveCamera(fForward, fStrafe, fPitch, fYaw);
    }

    //Handle mouse look here.
    ProcessMouse();

    ProcessGamepad(fNow);

    m_fLastSystemTime = fNow;
}
//---------------------------------------------------------------------------
void Eturnum::ProcessMouse()
{
    NiInputMouse* pkMouse = m_spInputSystem->GetMouse();
    
    if (!pkMouse)
        return;

    int iX, iY, iZ;
    pkMouse->GetPositionDelta(iX, iY, iZ);

    float fHorizontal = (float)(iX) / (float)m_uiScreenWidth;
    float fVertical = (float)(-iY) / (float)m_uiScreenHeight;

    const float fThreshold = 0.001f;
    if (NiAbs(fVertical) > fThreshold || 
        NiAbs(fHorizontal) > fThreshold)
    {
        m_pkCameraManager->MoveCamera(0.0f, 0.0f, 
            fVertical * m_fMouseScale, fHorizontal * m_fMouseScale);
        m_fStopTime = m_kClock.GetSystem();
    }

}
//---------------------------------------------------------------------------
//Process the gamepad and update the camera accordingly.  This contains 
//hardcoded logic to work with the Logitech Wingman line of controllers.
void Eturnum::ProcessGamepad(float fTime)
{
    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);

    if (!pkGamePad)
        return;

    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L1))
    {
        ChangeCamera(-1);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_R1))
    {
        ChangeCamera(1);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_START))
    {
        ResetTime();
        m_pkCameraManager->RestoreClonedCamera(m_spCamera);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
    {
        ToggleTime();
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
    {
        m_pkCameraManager->RestoreClonedCamera(m_spCamera);
    }
    
    if (!m_bCripple)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
        {
            m_pkCameraManager->ToggleFrameRate();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        {
            NextSkinLOD();
        }
    }
    


    //Check the values on the left analog.
    int iHorz, iVert;
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, iHorz, iVert);

    float fForward, fStrafe, fPitch, fYaw;

    //We'll scale movements by time delta to make things constant w.r.t. 
    //frame rate
    float fDelta = fTime - m_fLastSystemTime;

    fForward = -1.0f * ((float)iVert / 100.0f) * fDelta;

    //We don't need to invert the horizontal.
    fStrafe = ((float)iHorz / 100.0f) * fDelta;

    //Check values for the right analog.
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_RIGHT, iHorz, iVert);

    //Up on the stick tilts down, so negative values from the stick are good
    //in terms of providing the right rotations to the system.  BOSS_OVERRIDE
    //actually inverts the values to make them work such that up on the stick
    //tilts the view up.  I hear that the boss tends to like that.
    fPitch = ((float)iVert / 100.0f) * fDelta * 
        -1.0f;

    //Yaws are left-handed to the camera.  So, right is positive for both the
    //camera and the stick.
    fYaw = ((float)iHorz / 100.0f ) * fDelta;

    bool bRetVal = true;
    if (NiAbs(fForward) > 0.0001f || NiAbs(fStrafe) > 0.0001f || 
        NiAbs(fYaw) > 0.0001f || NiAbs(fPitch) > 0.0001f)
    {
        bRetVal = m_pkCameraManager->MoveCamera(fForward, fStrafe, fPitch,
           fYaw);
        m_fStopTime = m_kClock.GetSystem();
    }
    assert(bRetVal);
}
//---------------------------------------------------------------------------
//Reset simulation time to loop animation.
void Eturnum::ResetTime()
{
    m_kClock.Reset();
    m_kClock.Run();
    m_kClock.BeginFrame();

    m_fLastSystemTime = m_kClock.GetSystem();

    if (m_bCripple)
        m_kClock.SetMinFrameTime(true);
}
//---------------------------------------------------------------------------
void Eturnum::DoStep()
{
    m_kClock.Run();
    m_kClock.BeginFrame();
    m_kClock.Stop();
    m_bSampleSwoosh = true;
}
//---------------------------------------------------------------------------
//Ask the camera manager to cycle to the next camera.
bool Eturnum::ChangeCamera(int iDirection)
{
    m_pkCameraManager->RestoreClonedCamera(m_spCamera);

    if (iDirection <= 0)
        m_pkCameraManager->PrevCamera(m_spCamera);
    else
        m_pkCameraManager->NextCamera(m_spCamera);

    if (m_spCamera == 0)
        return false;

    m_spCamera->SetScene(m_spScene);
    m_spCamera->SetRenderer(m_spRenderer);
    return true;
}
//---------------------------------------------------------------------------
void Eturnum::RecursiveFindCameras(NiAVObject* pkSceneGraph)
{
    if (NiIsKindOf(NiCamera, pkSceneGraph))
    {
        m_pkCameraManager->AddCamera((NiCamera*)pkSceneGraph);
    }
    else if (NiIsKindOf(NiNode, pkSceneGraph))
    {
        NiNode* pkNode = (NiNode*)pkSceneGraph;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RecursiveFindCameras(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void Eturnum::SetGlobalAttributeControllers()
{
    //Set the warp bar texkill threshold.  This is the threshold in object
    //space z.  It was determined empirically.
    float fThreshold = -120.0f;
    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        "WarpBarTexKill", sizeof(float), &fThreshold);

    //Take care of establishing everything for the staff.
    NiAVObject* pkAVObject = 0;
    pkAVObject = m_pkAlienNode->GetObjectByName("node-staffend");
    assert(pkAVObject);

    //Set up the swoosh.
    m_pkStaffLight = pkAVObject;

    m_pkSwoosh = new Swoosh(m_spScene, pkAVObject, 
        m_kClock.GetTime() + APP_START_TIME);
    
    GlobalPositionAttributeController* pkController = 
        new GlobalPositionAttributeController("GlowLightPosition");

    pkController->SetTarget((NiObjectNET*)m_pkStaffLight);

    //Establish Light1's controllers.
    NiAVObject* pkNodeAbove = m_spScene->GetObjectByName("Light1");
    if (pkNodeAbove)
    {
        if (NiIsKindOf(NiNode, pkNodeAbove))
        {
            NiNode* pkLightNode = (NiNode*)pkNodeAbove;
            unsigned int uiChildren = pkLightNode->GetArrayCount();
            for (unsigned int i = 0; i < uiChildren; i++)
            {
                NiAVObject* pkChild = pkLightNode->GetAt(i);
                if (NiIsKindOf(NiDirectionalLight, pkChild))
                {
                    NiDirectionalLight* pkDirLight = 
                        (NiDirectionalLight*)pkChild;
                    GlobalLightDirectionAttributeController* pkDirControl =
                        new GlobalLightDirectionAttributeController(
                            "Light1Direction");
                    pkDirControl->SetTarget((NiObjectNET*)pkDirLight);
                    GlobalLightColorAttributeController* pkColControl =
                        new GlobalLightColorAttributeController(
                            "Light1Color");
                    pkColControl->SetTarget((NiObjectNET*)pkDirLight);
                    break;
                }
            }
        }
        else
        {
            NiOutputDebugString("AW: Object Light1 is not a node.\n");
        }
    }
    else
    {
        NiOutputDebugString("AW: Failure finding Light1\n");
    }

    //Establish Light2's controllers.
    pkNodeAbove = m_spScene->GetObjectByName("Light2");
    if (pkNodeAbove)
    {
        if (NiIsKindOf(NiNode, pkNodeAbove))
        {
            NiNode* pkLightNode = (NiNode*)pkNodeAbove;
            unsigned int uiChildren = pkLightNode->GetArrayCount();
            for (unsigned int i = 0; i < uiChildren; i++)
            {
                NiAVObject* pkChild = pkLightNode->GetAt(i);
                if (NiIsKindOf(NiDirectionalLight, pkChild))
                {
                    NiDirectionalLight* pkDirLight = 
                        (NiDirectionalLight*)pkChild;
                    GlobalLightDirectionAttributeController* pkDirControl =
                        new GlobalLightDirectionAttributeController(
                            "Light2Direction");
                    pkDirControl->SetTarget((NiObjectNET*)pkDirLight);
                    GlobalLightColorAttributeController* pkColControl =
                        new GlobalLightColorAttributeController(
                            "Light2Color");
                    pkColControl->SetTarget((NiObjectNET*)pkDirLight);
                    break;
                }
            }
        }
        else
        {
            NiOutputDebugString("AW: Object Light2 is not a node.\n");
        }
    }
    else
    {
        NiOutputDebugString("AW: Failure finding Light2\n");
    }
}
//---------------------------------------------------------------------------
void Eturnum::DriveWarpBarAnimation(NiAVObject* pkObject, float fUpdateTime)
{
    float fPhase = 2.0f;
    float fCos = NiCos(fPhase * fUpdateTime);
    float fSin = NiSin(fPhase * fUpdateTime);

    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        "Cosine", sizeof(float), &fCos);
    NiD3DShaderFactory::UpdateGlobalShaderConstant(
        "Sine", sizeof(float), &fSin);
}
//---------------------------------------------------------------------------
void Eturnum::DisplaySplash(const char* pcName)
{
    //Create the texturing property.
    NiTexturingProperty* pkTex = new NiTexturingProperty(
        ConvertMediaFilename(pcName));

    // use vertex colors
    NiVertexColorProperty* pkVertex = new NiVertexColorProperty;
    pkVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pkVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);

    // no alpha blending
    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(false);

    // don't test the z-buffer for screen polygons
    NiZBufferProperty* pkZProp = new NiZBufferProperty;
    pkZProp->SetZBufferTest(false);
    pkZProp->SetZBufferWrite(false);

    const float fDesiredAspect = 1.333f;

    //Create the screen polygon.  We know that the splash is created at
    //1024 by 768, so all we have to insure is that the screen polygon is
    //set up with a 4:3 aspect ratio.
    bool bBadAspect = false;
    float fAspect = (float)m_uiScreenWidth/(float)m_uiScreenHeight;
    if (NiAbs(fAspect - fDesiredAspect) > 0.01)
        bBadAspect = true;

    NiScreenPolygon* pkPoly = 0;
    if (bBadAspect)
    {
        NiOutputDebugString("AW: Splash aspect incorrect.\n");
    }

    // geometry
    NiPoint3 pPts[4] =
    {
        NiPoint3(0.0f, 0.0f, 0.01f),
        NiPoint3(1.0f, 0.0f, 0.01f),
        NiPoint3(1.0f, 1.0f, 0.01f),
        NiPoint3(0.0f, 1.0f, 0.01f)
    };

    // texture coordinates
    NiPoint2 pTUVs[4] =
    {
        NiPoint2(0.0f, 0.75f),
        NiPoint2(1.0f, 0.75f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f)
    };

    // colors
    NiColorA pCols[4] =
    {
        NiColorA(1.0f, 1.0f, 1.0f, 1.0f),
        NiColorA(1.0f, 1.0f, 1.0f, 1.0f),
        NiColorA(1.0f, 1.0f, 1.0f, 1.0f),
        NiColorA(1.0f, 1.0f, 1.0f, 1.0f)
    };

    pkPoly = new NiScreenPolygon(4,pPts,pTUVs,pCols);

    if (pkPoly)
    {
        pkPoly->AttachProperty(pkTex);
        pkPoly->AttachProperty(pkVertex);
        pkPoly->AttachProperty(pkAlpha);
        pkPoly->AttachProperty(pkZProp);

        NiScreenSpaceCameraPtr spScreenSpaceCamera = 
            new NiScreenSpaceCamera();
        
        NiScreenSpaceCamera* pkCam = spScreenSpaceCamera;

        pkCam->SetRenderer(m_spRenderer);
        pkCam->UpdateRenderTargetBounds();
        pkCam->AttachScreenPoly(pkPoly);
        pkCam->Update(0.0f);
        pkCam->Clear(NiRenderer::CLEAR_BACKBUFFER |
            NiRenderer::CLEAR_ZBUFFER);
        pkCam->Click();
        pkCam->SwapBuffers();
    }
    else
    {
        delete pkTex;
        delete pkAlpha;
        delete pkVertex;
        delete pkZProp;
    }
}
//---------------------------------------------------------------------------
void Eturnum::RecursivePrepack(NiAVObject* pkObject)
{
    if (pkObject->GetAppCulled())
        return;

    if (NiIsKindOf(NiTriBasedGeom, pkObject))
    {
        //Make sure we don't try to precache dynamic objects, in this case
        //the swoosh.

        NiTriBasedGeom* pkGeom = (NiTriBasedGeom*) pkObject;
        NiGeometryData* pkModelData = pkGeom->GetModelData();

        if (NiIsKindOf(NiTriShapeDynamicData, pkModelData))
        {
            return;
        }

        pkModelData->SetConsistency(NiGeometryData::STATIC);
        m_spRenderer->PrecacheGeometry(pkGeom, 0, NULL);
    }
    else if (NiIsKindOf(NiNode, pkObject))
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
void Eturnum::SetSkinLODNodes(NiAVObject* pkAlien)
{
    //Grab the two skin LODs and precache them.
    NiAVObject* pkNext = pkAlien->GetObjectByName("node Skin-Medium");
    if (pkNext)
    {
        m_apkSkinLODNodes[1] = (NiNode*)pkNext;
        RecursiveClearCullFlags(m_apkSkinLODNodes[1]);
        if (!m_bMediumModel)
            RecursivePrepack(m_apkSkinLODNodes[1]);
    }
    else
    {
        NiOutputDebugString("AW: Failed to find meidum res skin.\n");
        m_apkSkinLODNodes[1] = 0;
    }

    pkNext = pkAlien->GetObjectByName("node Skin-High");
    if (pkNext)
    {
        m_apkSkinLODNodes[0] = (NiNode*)pkNext;
        RecursiveClearCullFlags(m_apkSkinLODNodes[0]);
        if (m_bMediumModel)
            RecursivePrepack(m_apkSkinLODNodes[0]);
    }
    else
    {
        NiOutputDebugString("AW: Failed to find high res skin.\n");
        m_apkSkinLODNodes[0] = 0;
    }

    if (m_bMediumModel)
        NextSkinLOD(1);
    else
        NextSkinLOD(0);
}
//---------------------------------------------------------------------------
void Eturnum::NextSkinLOD(int iSkinNumber)
{
    if (iSkinNumber < 0)
        m_iCurrentSkinLOD = (m_iCurrentSkinLOD + 1) % NUM_SKIN_LODS;
    else
        m_iCurrentSkinLOD = iSkinNumber;

    for (int i = 0; i < NUM_SKIN_LODS; i++)
        m_apkSkinLODNodes[i]->SetAppCulled(true);

    m_apkSkinLODNodes[m_iCurrentSkinLOD]->SetAppCulled(false);
}
//---------------------------------------------------------------------------
void Eturnum::RecursiveClearCullFlags(NiNode* pkNode)
{
    pkNode->SetAppCulled(false);
    for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
    {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild)
        {
            if (NiIsKindOf(NiNode, pkChild))
                RecursiveClearCullFlags((NiNode*)pkChild);
            else
                pkChild->SetAppCulled(false);
        }
    }
}
//---------------------------------------------------------------------------
//This function encapsulates any tasks that must occur at a specific time in
//the application.
void Eturnum::DoTimeSpecificTasks(float fTime)
{
    //Loop the system when the animations reach the end.
    const float fAnimationLength = 92.0f;
    if (fTime > fAnimationLength)
    {
        float fSystem = m_kClock.GetSystem();
        m_pkSoundManager->RewindAmbientSound();
        m_pkSoundManager->SetAmbientGain(1.0f);
        DisplaySplash("SPLASH.BMP");
        while ((m_kClock.GetSystem() - fSystem) < 5.0f)
            NiSleep(500);
        ResetTime();
        m_pkCameraManager->RestoreClonedCamera(m_spCamera);
        return;
    }

    //Deal with swoosh sorting by disabling sorting on the alien at times.
    //The alien needs to be alpha sorted at the beginning and at the end 
    //because of the warp effect, but he should not be sorted during the 
    //normal walk cycle.  This works since the swoosh is only apparent
    //during the walk cycle.
    const float fNoSortStart = 5.0f;
    const float fNoSortStop = 80.0f;
    if ((fTime < fNoSortStop) && (fTime > fNoSortStart))
        m_pkAlienNode->SetSortingMode(NiSortAdjustNode::SORTING_OFF);
    else
        m_pkAlienNode->SetSortingMode(NiSortAdjustNode::SORTING_INHERIT);

    //Fade out the sound at the end.
    const float fSoundFadeStart = 86.0f;
    const float fSoundFadeEnd = 91.0f;
    if (fTime > fSoundFadeStart && fTime < fSoundFadeEnd)
    {
        float fGain = (fSoundFadeEnd- fTime) / 
            (fSoundFadeEnd - fSoundFadeStart);
        m_pkSoundManager->SetAmbientGain(fGain);
    }
    else if (fTime > fSoundFadeEnd)
    {
        m_pkSoundManager->SetAmbientGain(0.0f);
    }
    else
    {
        //This is a safety clause to make sure that we're full on.
        m_pkSoundManager->SetAmbientGain(1.0f);
    }
}
//---------------------------------------------------------------------------
// NiShader Functions
//---------------------------------------------------------------------------
bool Eturnum::SetupShaderSystem()
{
    NiShaderFactory::RegisterErrorCallback(ShaderErrorCallback);

    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers())
    {
        MessageBox(0, "Failed to run shader parsers!", "ERROR", MB_OK);
        return false;
    }

    if (!RegisterShaderLibraries())
    {
        MessageBox(0, "Failed to run shader parsers!", "ERROR", MB_OK);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::RunShaderParsers()
{
#if defined(_LIB)
    // This call doesn't HAVE to be surround by the _LIB check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif

    int iIndex = 0;
    char* pszLibName = ms_apszShaderParsers[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
#if defined(_DX9)
            pszLibName, "../../Shaders/DX9/", true);
#else
            pszLibName, "../../Shaders/DX8/", true);
#endif
        
        char szTemp[256];
        sprintf(szTemp, "Parsed %d shaders from %s!\n", uiCount, pszLibName);
        NiOutputDebugString(szTemp);

        iIndex++;
        pszLibName = ms_apszShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::RegisterShaderLibraries()
{
#if defined(_LIB)
    // This call doesn't HAVE to be surround by the _LIB check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif

    char* pszProgDir = 0;

#if defined(_DX9)
    pszProgDir = "./../../Shaders/DX9/";
#else
    pszProgDir = "./../../Shaders/DX8/";
#endif
    assert(pszProgDir);

    NiShaderFactory::AddShaderProgramFileDirectory(pszProgDir);

    unsigned int uiCount = 1;
    char* apszDirectories[1];
#if defined(_DX9)
    apszDirectories[0] = "../../Shaders/DX9/";
#else
    apszDirectories[0] = "../../Shaders/DX8/";
#endif

    int iIndex = 0;
    char* pszLibName = ms_apszShaderLibraries[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pszLibName, 
            uiCount, apszDirectories, true))
        {
            MessageBox(0, "Failed to load shader library!", "ERROR", MB_OK);
            return false;
        }

        iIndex++;
        pszLibName = ms_apszShaderLibraries[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool Eturnum::LibraryClassCreate(const char* pszLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* pszDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB)
    if (strstr((char*)pszLibFile, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pszDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB)

    return false;
}
//---------------------------------------------------------------------------
unsigned int Eturnum::RunParser(const char* pszLibFile, 
    NiRenderer* pkRenderer, const char* pszDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB)
    if (strstr((char*)pszLibFile, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pszDirectory, 
            bRecurseSubFolders);
    }
#endif  //#if defined(_LIB)

    return 0;
}
//---------------------------------------------------------------------------
unsigned int Eturnum::ShaderErrorCallback(const char* pacError, 
    NiShaderError eError, bool bRecoverable)
{
    NiMessageBox(pacError, "Shader Error");
    NiOutputDebugString("ERROR: ");
    NiOutputDebugString(pacError);

    return 0;
}
//---------------------------------------------------------------------------

