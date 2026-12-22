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
#include "MRenderer.h"
#include "MSharedData.h"
#include <NiD3DShaderFactory.h>
#include <NiShaderToolkit.h>
#include <NiShaderHelpers.h>

using namespace NiManagedToolInterface;
using namespace System::Threading;

#define USE_SHADER_SYSTEM

MColor::MColor(float fr, float fg, float fb)
{
    r = fr;
    g = fg;
    b = fb;
}
//---------------------------------------------------------------------------
MRenderer::MRenderer()
{
    ActiveCamera = new MCamera();
    m_pkRenderer = NULL;
    m_pkStatManager = NULL;
    m_iWidth = 0;
    m_iHeight = 0;
    m_strAppStartupPath = NULL;
    m_pkScreenConsole = NULL;
    m_pkColor = new MColor(1.0f, 0.0f, 0.0f);
    m_pcActiveMode = new char[512];
    sprintf(m_pcActiveMode, "Sequence");
    m_bFrameRateEnabled = true;
    m_bActiveModeEnabled = true;
    m_bLODStatsEnabled = true;
    NiD3DUtility::SetLogEnabled(false);
}
//---------------------------------------------------------------------------
MRenderer::~MRenderer()
{
    m_pkStatManager = NULL;
    m_pkRenderer = NULL;
    ActiveCamera = NULL;
    m_strAppStartupPath = NULL;
    NiScreenConsole::SetDefaultFontPath(NULL);
}
//---------------------------------------------------------------------------
void MRenderer::Lock()
{
    if (m_uiLockCount == 0)
    {
        Monitor::Enter(this);
    }
    m_uiLockCount++;
}
//---------------------------------------------------------------------------
void MRenderer::Unlock()
{
    m_uiLockCount--;
    if (m_uiLockCount == 0)
    {
        Monitor::Exit(this);
    }
}
//---------------------------------------------------------------------------
bool MRenderer::Create(IntPtr hWnd, IntPtr hRootWnd)
{
    if (m_pkRenderer != NULL)
        return false;

    m_hRendererWnd = (HWND) hWnd.ToInt32();
    m_hRootWnd =  (HWND) hRootWnd.ToInt32();

    // Create a Direct3D renderer.
    m_pkRenderer = NiDX9Renderer::Create(0, 0,
        NiDX9Renderer::USE_MULTITHREADED, m_hRendererWnd, m_hRootWnd);
    
    if (!m_pkRenderer)
    {
        return false;
    }

     // Add an alpha accumulator to the the renderer.
    NiAlphaAccumulator* pkAlpha = new NiAlphaAccumulator;
    m_pkRenderer->SetSorter(pkAlpha);

    RECT rect;
    ::GetClientRect(m_hRendererWnd, &rect);
    m_iWidth = rect.right;
    m_iHeight = rect.bottom;

    m_pkRenderer->IncRefCount();

    // Background color for renderer
    NiColor kColor;
    kColor.r = m_pkColor->r;
    kColor.g = m_pkColor->g;
    kColor.b = m_pkColor->b;
    m_pkRenderer->SetBackgroundColor(kColor);

    CreateShaderSystem();

    if (m_pkRendererCreatedDelegate != NULL)
    {
        m_pkRendererCreatedDelegate();
    }
   
    HMODULE hCgCheck = LoadLibrary("Cg.dll");
    if (hCgCheck)
    {
        FreeLibrary(hCgCheck);

        // Load Cg Shader Library, if it exists
        const char* const pcCgShaderLibName = "NiCgShaderLib"
            "DX9"
            "12"
            "VC71"
#if defined(_DEBUG)
            "D"
#endif //#if defined(_DEBUG)
            ".dll";
        
        m_hNiCgShaderLib = LoadLibrary(pcCgShaderLibName);
        if (m_hNiCgShaderLib)
        {
            unsigned int (*pfnGetCompilerVersionFunc)(void) =
                (unsigned int (*)(void))GetProcAddress(m_hNiCgShaderLib, 
                "GetCompilerVersion");
            if (pfnGetCompilerVersionFunc)
            {
                unsigned int uiPluginVersion = pfnGetCompilerVersionFunc();
                if (uiPluginVersion != (_MSC_VER))
                {
                    FreeLibrary(m_hNiCgShaderLib);
                }
            }
        }
    }
    
    ReloadShaders();
    CreateScreenConsole();
    EnableFrameRate(m_bFrameRateEnabled);
    EnableLODStats(m_bLODStatsEnabled);
    EnableActiveMode(m_bActiveModeEnabled);
/*    

    ReInitializeScene();

    m_pkInputManager->CreateInputSystem( m_pkRenderer, false, 
        (HINSTANCE)ghModule, m_hRootWnd);

*/
    return true;
}
//---------------------------------------------------------------------------
bool MRenderer::ReCreate()
{
    // We must have a renderer first.
    if (!m_pkRenderer)
        return false;

    RECT rect;
    ::GetClientRect(m_hRendererWnd,&rect);

    if (rect.right < 32 || rect.bottom < 32)
    {
        if (m_pkRendererReCreatedDelegate != NULL)
        {
            m_pkRendererReCreatedDelegate();
        }
        return true;
    }

    Lock();
    m_iWidth = rect.right;
    m_iHeight = rect.bottom;

    NiDX9Renderer* pkDX9Renderer = NiSmartPointerCast(NiDX9Renderer,
        m_pkRenderer);
    assert(pkDX9Renderer);
    pkDX9Renderer->Recreate(0, 0, NiDX9Renderer::USE_MULTITHREADED,
        m_hRendererWnd);

    if (m_pkRendererReCreatedDelegate != NULL)
    {
        m_pkRendererReCreatedDelegate();
    }
    Unlock();
    
    return true;
}
//---------------------------------------------------------------------------
void MRenderer::Destroy()
{
    Lock();

    EnableFrameRate(false);
    EnableLODStats(false);
    EnableActiveMode(false);
    if (m_pkScreenConsole)
    {
        m_pkScreenConsole->DecRefCount();
        m_pkScreenConsole = NULL;
    }

    if (ActiveCamera)
        ActiveCamera->DeleteContents();
    ActiveCamera = NULL;
    
    if (m_hNiCgShaderLib)
        FreeLibrary(m_hNiCgShaderLib);

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    if (pkData)
    {
        for (unsigned int ui = 0; ui < pkData->GetSceneArrayCount(); ui++)
        {
            NiAVObject* pkObject = pkData->GetScene(ui);
            if (pkObject)
            {
                m_pkRenderer->PurgeAllRendererData(pkObject);
            }
        }
    }
    pkData->Unlock();

    if (m_pkRenderer)
    {
        m_pkRenderer->DecRefCount();
        m_pkRenderer = NULL;
    }
    Unlock();
}
//---------------------------------------------------------------------------
void MRenderer::DeleteContents()
{
    Destroy();
}
//---------------------------------------------------------------------------
void MRenderer::ClearClickSwap()
{
    Lock();
    if (m_pkRenderer && ActiveCamera)
    {
        NiCamera* pkCamera = ActiveCamera->GetCamera();
        if (pkCamera)
        {
            MSharedData* pkData = MSharedData::Instance;
            pkData->Lock();

            UpdateScreenConsole();
            
            m_pkStatManager->StartClearTimer();
            Clear(pkCamera);
            m_pkStatManager->StopClearTimer();

            m_pkStatManager->StartClickTimer();
            Click(pkCamera);
            m_pkStatManager->StopClickTimer();
            
            m_pkStatManager->StartSwapTimer();
            SwapBuffers(pkCamera);
            m_pkStatManager->StopSwapTimer();

            m_pkStatManager->SampleFrameRate();
            pkData->Unlock();
        }
    }
    Unlock();
}
//---------------------------------------------------------------------------
void MRenderer::Clear(NiCamera* pkCamera)
{
    assert(m_uiLockCount > 0);
    const NiRect<float>& kViewPort = pkCamera->GetViewPort();
    m_pkRenderer->ClearBuffer(&kViewPort, 
        NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER );   
}
//---------------------------------------------------------------------------
void MRenderer::Click(NiCamera* pkCamera)
{
    assert(m_uiLockCount > 0);
    const NiFrustum& kViewFrustum = pkCamera->GetViewFrustum();
    const NiPoint3& kTranslate = pkCamera->GetWorldLocation();
    const NiPoint3& kWorldDir = pkCamera->GetWorldDirection();
    const NiPoint3& kWorldUp = pkCamera->GetWorldUpVector();
    const NiPoint3& kWorldRight= pkCamera->GetWorldRightVector();
    const NiRect<float>& kPort = pkCamera->GetViewPort();

    // renderer camera port settings
    if (kViewFrustum.m_bOrtho)
    {
        // Not equipped to handle asymetric viewplanes at this point.
        // This affects culling-planes, portals, etc. Currently, there
        // is not a compelling reason for this feature.
        assert((kViewFrustum.m_fLeft + kViewFrustum.m_fRight) == 0.0f);
        assert((kViewFrustum.m_fTop + kViewFrustum.m_fBottom) == 0.0f);
    }
    
    m_pkRenderer->SetCameraData(kTranslate, kWorldDir, 
        kWorldUp, kWorldRight, kViewFrustum, kPort);

    m_pkRenderer->BeginPaint();
   
    if (pkCamera->GetRenderer() != m_pkRenderer)
        pkCamera->SetRenderer(m_pkRenderer);

    // Store the current sorter
    NiAccumulatorPtr spOriginalSorter = m_pkRenderer->GetSorter();
    
    // Start the sorter if it exists
    if (spOriginalSorter)
    {
        // If the sorter fails to start, the set the sorter on the
        // renderer to NULL for the duration fo the Click pass
        if (false == NiVirtualBoolBugWrapper::NiAccumulator_StartAccumulating(spOriginalSorter, pkCamera))
            m_pkRenderer->SetSorter(NULL);
    }    

    

    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    if (pkData)
    {
        for (unsigned int ui = 0; ui < pkData->GetSceneArrayCount(); ui++)
        {
            NiAVObject* pkObject = pkData->GetScene(ui);
            if (pkObject)
            {
                if (pkObject->IsVisualObject())
                {   
                    try
                    {
                        pkObject->CullShow(pkCamera);
                    }
                    catch (Exception*)
                    {
                        char acString[1024];
                        sprintf(acString, "Exception in CullShow. SceneID: %d",
                            ui);
                        MLogger::LogDebug(acString);
                    }
                }
            }
        }
    }
    pkData->Unlock();

    
    // If there was an active sorter during the rendering pass, close it
    if (m_pkRenderer->GetSorter())
        m_pkRenderer->GetSorter()->FinishAccumulating();

    // restore the original sorter (in case we NULLed it out)
    m_pkRenderer->SetSorter(spOriginalSorter);


    pkCamera->DrawScreenPolys();
    pkCamera->DrawScreenTextures();
    
    m_pkRenderer->EndPaint();
}
//---------------------------------------------------------------------------
void MRenderer::SwapBuffers(NiCamera* pkCamera)
{
    assert(m_uiLockCount > 0);
    if (m_pkRenderer)
        m_pkRenderer->SwapBuffers();
}
//---------------------------------------------------------------------------
void MRenderer::CreateShaderSystem()
{
    NiShaderToolkit* pkShaderKit = NiShaderToolkit::CreateToolkit();
    char* pcShaderPath = getenv("NDL_SHADER_LIBRARY_PATH");

#ifdef USE_SHADER_SYSTEM

    if (pcShaderPath == NULL)
    {
        const char* pcWarning = "The environment variable "
            "NDL_SHADER_LIBRARY_PATH must\nbe defined for this application"
            " to properly execute.";
        MessageBox(NULL, 
            pcWarning,
            "Missing Environment Variable", MB_OK | MB_ICONERROR);
        MLogger::LogWarning(pcWarning);
    }
    else
    {
        pkShaderKit->LoadFromDLL(pcShaderPath);
        char acShaderDir[2048];
        sprintf(acShaderDir, "%s%s", pcShaderPath, "\\Data\\DX9\\");
        NiShaderToolkit::GetToolkit()->SetShaderDirectory(acShaderDir);
        pkShaderKit->ReIndex();

        MLogger::LogGeneral("Loaded Shader Library");
    }
#endif
}
//---------------------------------------------------------------------------
void MRenderer::ReloadShaders()
{
#ifdef USE_SHADER_SYSTEM
    Lock();
    MLogger::LogGeneral("Reloading Shaders");
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();

    // Unregister shaders in all of the scenes
    for (unsigned int ui = 0; ui < pkData->GetSceneArrayCount(); ui++)
    {
        NiAVObject* pkScene = pkData->GetScene(ui);
        if (pkScene)
        {
            NiShaderHelpers::UnRegisterShaders(pkScene, m_pkRenderer, true);
        }
    }
    NiShaderToolkit::UnloadShaders();
    // Purge all existing renderer data for the scene
    for (unsigned int ui = 0; ui < pkData->GetSceneArrayCount(); ui++)
    {
        NiAVObject* pkScene = pkData->GetScene(ui);
        if (pkScene)
        {
            m_pkRenderer->PurgeAllRendererData(pkScene);
        }
    }

    NiShaderToolkit::ReloadShaders();

    // Re-register all existing shaders.
    bool bSet = false;
    for (unsigned int ui = 0; ui < pkData->GetSceneArrayCount(); ui++)
    {
        NiAVObject* pkScene = pkData->GetScene(ui);
        if (pkScene)
        {
            NiShaderHelpers::RegisterShaders(pkScene, m_pkRenderer);
            bSet = true;
        }
    }
    
    // If we don't have a scene graph, we still need to 
    // register the shader library directories. 
    if (!bSet)
    {
        NiShaderToolkit::UpdateShaderDirectory();
    }

    pkData->Unlock();
    Unlock();
#endif
}
//---------------------------------------------------------------------------
void MRenderer::Init(String* strAppStartupPath, 
    MStatisticsManager* pkStatManager)
{
    m_strAppStartupPath = strAppStartupPath;
    m_pkStatManager = pkStatManager;
}
//---------------------------------------------------------------------------
void MRenderer::Shutdown()
{
    NiShaderToolkit::DestroyToolkit();
}
//---------------------------------------------------------------------------
void MRenderer::EnableFrameRate(bool bEnable)
{
    assert (m_pkScreenConsole != NULL);
    m_bFrameRateEnabled = bEnable;
}
//---------------------------------------------------------------------------
void MRenderer::EnableLODStats(bool bEnable)
{
    assert (m_pkScreenConsole != NULL);
    m_bLODStatsEnabled = bEnable;
}
//---------------------------------------------------------------------------
void MRenderer::EnableActiveMode(bool bEnable)
{
    assert (m_pkScreenConsole != NULL);
    m_bActiveModeEnabled = bEnable;
}
//---------------------------------------------------------------------------
void MRenderer::SetActiveModeString(String* strActiveMode)
{
    const char* pcMode = MStringToCharPointer(strActiveMode);
    sprintf(m_pcActiveMode, "%s", pcMode);
    MFreeCharPointer(pcMode);
}
//---------------------------------------------------------------------------
void MRenderer::CreateScreenConsole()
{
    if(!m_pkScreenConsole)
    {
        m_pkScreenConsole = new NiScreenConsole();
        m_pkScreenConsole->IncRefCount();
        m_pkScreenConsole->SetCamera(ActiveCamera->GetCamera());

        const char* pcPath = MStringToCharPointer(String::Concat(
            m_strAppStartupPath, "..\\..\\"));
        NiScreenConsole::SetDefaultFontPath(pcPath);
        MFreeCharPointer(pcPath);

        m_pkScreenConsole->SetDimensions(NiPoint2(800.0f, 600.0f));
        m_pkScreenConsole->SetOrigin(NiPoint2(9.0f, 0.0f));
        m_pkScreenConsole->SetFont(m_pkScreenConsole->CreateConsoleFont());
        m_pkScreenConsole->Enable(true);
    }
}
//---------------------------------------------------------------------------
void MRenderer::UpdateScreenConsole()
{
    if(m_pkScreenConsole && ActiveCamera->GetCamera())
    {
        // Peformance Stats
        char acString[256];

        if (m_bActiveModeEnabled)
        {
            sprintf(acString, "Display Mode: %s", m_pcActiveMode);
        }
        else
        {
            acString[0] = '\0';
        }
        m_pkScreenConsole->SetLine(acString, 0);

        float fFrameRate = m_pkStatManager->GetFrameRate();
        if (m_bFrameRateEnabled)
        {
            sprintf(acString, "FPS: %.0f", fFrameRate);
        }
        else
        {
            acString[0] = '\0';
        }
        m_pkScreenConsole->SetLine(acString,1);

        if (m_bLODStatsEnabled)
        {
            MSharedData* pkSharedData = MSharedData::Instance;
            pkSharedData->Lock();

            NiActorManager* pkActorManager = 
                pkSharedData->GetActorManager();
            if (!pkActorManager)
            {
                acString[0] = '\0';
            }
            else
            {
                NiBoneLODController* pkBoneLOD = 
                    pkActorManager->GetBoneLODController();
                if (pkBoneLOD && pkBoneLOD->GetNumberOfBoneLODs() > 0)
                {
                    sprintf(acString, "LOD: %d of %d", 
                        pkBoneLOD->GetBoneLOD(), 
                        pkBoneLOD->GetNumberOfBoneLODs() - 1);
                }
                else
                {
                    acString[0] = '\0';
                }
            }
            pkSharedData->Unlock();
        }
        else
        {
            acString[0] = '\0';
        }
        m_pkScreenConsole->SetLine(acString, 2);
        m_pkScreenConsole->RecreateText();
    }
    else
        m_pkScreenConsole->SetCamera(NULL);
}
//---------------------------------------------------------------------------
HWND MRenderer::GetRenderWindowHandle()
{
    return m_hRendererWnd;
}
//---------------------------------------------------------------------------
String* MRenderer::GetRendererName()
{
    return "DirectX 9.0c";
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Events
//---------------------------------------------------------------------------
void MRenderer::add_OnRendererCreatedEvent(RendererCreatedEvent* pkEvent)
{
    m_pkRendererCreatedDelegate += pkEvent;
}
//---------------------------------------------------------------------------
void MRenderer::remove_OnRendererCreatedEvent(RendererCreatedEvent* pkEvent)
{
    m_pkRendererCreatedDelegate -= pkEvent;
}
//---------------------------------------------------------------------------
void MRenderer::raise_OnRendererCreatedEvent()
{
    if (m_pkRendererCreatedDelegate)
    {
        m_pkRendererCreatedDelegate();
    }
}
//---------------------------------------------------------------------------
void MRenderer::add_OnRendererReCreatedEvent(RendererReCreatedEvent* pkEvent)
{
    m_pkRendererReCreatedDelegate += pkEvent;
}
//---------------------------------------------------------------------------
void MRenderer::remove_OnRendererReCreatedEvent(RendererReCreatedEvent* pkEvent)
{
    m_pkRendererReCreatedDelegate -= pkEvent;
}
//---------------------------------------------------------------------------
void MRenderer::raise_OnRendererReCreatedEvent()
{
    if (m_pkRendererReCreatedDelegate != NULL)
    {
        m_pkRendererReCreatedDelegate();
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Properties
//---------------------------------------------------------------------------
bool MRenderer::get_Active()
{
    return m_pkRenderer != NULL;
}
//---------------------------------------------------------------------------
int MRenderer::get_Width()
{
    return m_iWidth;
}
//---------------------------------------------------------------------------
int MRenderer::get_Height()
{
    return m_iHeight;
}
//---------------------------------------------------------------------------
MColor* MRenderer::get_Color()
{
    return m_pkColor;
}
//---------------------------------------------------------------------------
void MRenderer::set_Color(MColor* pkColor)
{
    m_pkColor = pkColor;

    if (m_pkRenderer)
    {
        NiColor kColor;
        kColor.r = pkColor->r;
        kColor.g = pkColor->g;
        kColor.b = pkColor->b;
        Lock();
        m_pkRenderer->SetBackgroundColor(kColor);
        Unlock();
    }
}
//---------------------------------------------------------------------------
bool MRenderer::get_ShowFrameRate()
{
    return m_bFrameRateEnabled;
}
//---------------------------------------------------------------------------
void MRenderer::set_ShowFrameRate(bool bEnable)
{
    EnableFrameRate(bEnable);
}
//---------------------------------------------------------------------------
bool MRenderer::get_ShowLODStats()
{
    return m_bLODStatsEnabled;
}
//---------------------------------------------------------------------------
void MRenderer::set_ShowLODStats(bool bEnable)
{
    EnableLODStats(bEnable);
}
//---------------------------------------------------------------------------
bool MRenderer::get_ShowActiveMode()
{
    return m_bActiveModeEnabled;
}
//---------------------------------------------------------------------------
void MRenderer::set_ShowActiveMode(bool bEnable)
{
    EnableActiveMode(bEnable);
}
//---------------------------------------------------------------------------

