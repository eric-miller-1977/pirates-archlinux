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
//---------------------------------------------------------------------------
#include "NiApplication.h"
#include "NiPS2InputSystem.h"
#include "NiFile.h"
#include "libgraph.h"

#include <sifdev.h>
#include <sifrpc.h>
#include <libpad.h>
#include <libcdvd.h>

NiApplication* NiApplication::ms_pkApplication = 0;
NiInstanceRef NiApplication::ms_pInstance = 0;
NiAcceleratorRef NiApplication::ms_pAccel = 0;
NiCommand* NiApplication::ms_pkCommand = 0;

char NiApplication::ms_acMediaPath[256] = "../Data/";
char NiApplication::ms_acModulePath[256] = "host:../../../../sdk/PS2/";
const char* NiApplication::ms_pcArgV0 = 0;
char NiApplication::ms_acTempMediaFilename[256];
int NiApplication::ms_iMedia = SCECdCD;

//---------------------------------------------------------------------------
NiApplication::NiApplication(const char* pWindowCaption, unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiMenuID, 
    unsigned int uiNumStatusPanes, unsigned int uiBitDepth)
{
    m_pkAppWindow = new NiAppWindow(pWindowCaption, uiWidth, uiHeight, 
        uiNumStatusPanes);

    m_uiMenuID = uiMenuID;

    const char* pcPrefix = NiFile::GetFileLoadingPrefix();
    bool bInitCDROM = (pcPrefix[0] == '\\' ||
        strncmp(pcPrefix, "cdrom0:\\", 8) == 0);

    if (ms_pkCommand != NULL)
    {
        char acString[256];

        // "-fileprefix" argument, if specified, applies to both the file
        // loading prefix used by NiFile and the module prefix used by
        // NiApplication. This is used by the MAX/Maya viewer.

        if (ms_pkCommand->String("fileprefix", acString))
        {
            NiFile::SetFileLoadingPrefix(acString);
            SetModulePath(acString);
        }
    }
        
    // Don't reboot IOP, initialize CD, or load sio2man.irx and padman.irx if
    // using ATWINMON.
    if (strncmp(ms_pcArgV0, "atfile", 6))
    {
        char acLoadPath[256];

        sceSifInitRpc(0);

        // Skip CD initialization and IOP reboot if using ProView
        if (ms_pkCommand == NULL || !ms_pkCommand->Boolean("proview"))
        {
            if (bInitCDROM)
            {
                sceCdInit(SCECdINIT);
                sceCdMmode(ms_iMedia);
            }
            
            strcpy(acLoadPath, ms_acModulePath);
            strcat(acLoadPath, IOP_IMAGE_FILE);
            
            while (!sceSifRebootIop(acLoadPath))
            {
            }
            
            while (!sceSifSyncIop())
            {
            }
            
            sceSifInitRpc(0);
            
            if (bInitCDROM)     // must init cdrom again after reboot
            {
                sceCdInit(SCECdINIT);
                sceCdMmode(ms_iMedia);
            }
            sceFsReset();
        }
    
        strcpy(acLoadPath, ms_acModulePath);
        strcat(acLoadPath, "SIO2MAN.IRX");
        if (sceSifLoadModule(acLoadPath, 0, NULL) < 0)
        {
            fputs("Cannot load sio2man module\n", stderr);
            exit(0);
        }

        strcpy(acLoadPath, ms_acModulePath);
        strcat(acLoadPath, "PADMAN.IRX");
        if (sceSifLoadModule(acLoadPath, 0, NULL) < 0)
        {
            fputs("Cannot load padman module\n", stderr);
            exit(0);
        }
    }
    else
    {
        // Programs run through ATWINMON don't seem to work if this
        // function is not called prior to calling scePadInit().
        sceFsInit();
    }

    NiInit();

    if (GetCommand() == NULL)
    {
        const char* pcCmdLineFilename;
        if (bInitCDROM)
            pcCmdLineFilename = "CMDLINE.TXT";
        else
            pcCmdLineFilename = "./CMDLINE.TXT";
        
        NiFile kCmdLineFile(pcCmdLineFilename, NiFile::READ_ONLY);

        if (kCmdLineFile)
        {
            enum
            {
                MAX_COMMANDLINE_LEN = 1024
            };

            char acCmdLine[MAX_COMMANDLINE_LEN];
            kCmdLineFile.GetLine(acCmdLine, MAX_COMMANDLINE_LEN);
            NiApplication::SetCommandLine(acCmdLine);
        }
    }

    // performance measurements (display in status pane 0 if enabled)
    m_fLastTime = -1.0f;
    m_fAccumTime = 0.0f;
    m_fCurrentTime = 0.0f;
    m_fDeltaTime = 0.0f;
    m_iClicks = 0;
    m_iTimer = 1;
    m_iMaxTimer = 30;
    m_fFrameRate = 0.0f;

    m_pkFrameRate = NULL;
    m_bFrameRateEnabled = false;
    m_fMinFramePeriod = 1.0f/100.0f;
    m_fLastFrame = 0.0f;

    // Renderer defaults, change these in the NiApplication-derived class
    // constructor from command line information or other.
    m_bFullscreen = true;
    m_bStencil = false;
    m_bRendererDialog = false;

    m_bBrowsingVRAM = false;
    m_bField = true;
    m_bBlend = true;
    m_uiVideoMode = SCE_GS_NTSC;
    m_iClut8Pages = 1;
    m_iClut4Pages = 1;
    m_uiZBPSM = SCE_GS_PSMZ24;
    m_uiFBPSM = SCE_GS_PSMCT32;
    m_bAlternateFrontBuffer = false;

    m_bQuitApp = false;

    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    // the unique application instance
    ms_pkApplication = this;
}
//---------------------------------------------------------------------------
NiApplication::~NiApplication()
{
    // Ensure image converter that was used during application is deleted now
    // to free any NiObject derived members contained in NiStreams of image
    // readers.  Otherwise NiApplication will claim object leaks.
    NiImageConverter::SetImageConverter(new NiImageConverter);

    delete ms_pkCommand;    
    delete m_pkAppWindow;

    NiShutdown();    
}
//---------------------------------------------------------------------------
void NiApplication::SetCommandLine(char* pcCommandLine)
{
    if (!pcCommandLine)
        return;

    int iLength = strlen(pcCommandLine);
    if (iLength == 0)
        return;

    ms_pkCommand = new NiCommand(pcCommandLine);
}
//---------------------------------------------------------------------------
void NiApplication::SetCommandLine(int iArgc, char** ppcArgv)
{
    ms_pkCommand = new NiCommand(iArgc, ppcArgv);
}
//---------------------------------------------------------------------------
void NiApplication::CommandSelectRenderer()
{
}
//---------------------------------------------------------------------------
bool NiApplication::CreateScene()
{
    m_spScene = new NiNode;
    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateCamera()
{
    m_spCamera = new NiCamera;
    assert(m_spCamera);
    NiRect<float> kPort(0.0f, 1.0f, 1.0f, 0.0f);
    NiCamera::Frustum kFrustum(-0.25f, 0.25f, 0.1875f, -0.1875f,
        1.0f, 1000.0f);
    m_spCamera->SetViewFrustum(kFrustum);
    m_spCamera->SetViewPort(kPort);
    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateScreenSpaceCamera()
{
    // Do nothing by default - applications that require an
    // NiScreenSpaceCamera will need to make one themselves.
    return true;
}
//---------------------------------------------------------------------------
bool NiApplication::CreateRenderer()
{
    unsigned int uiWidth = 640;
    if (ms_pkCommand->Boolean("noblend"))
    {
        m_bBlend = false;
    }
    else if (ms_pkCommand->Boolean("frame"))
    {
        m_bField = m_bBlend = false;
    }
    unsigned int uiHeight = m_bField ? 448 : 224;
    if (ms_pkCommand->Boolean("pal"))
    {
        m_uiVideoMode = SCE_GS_PAL;
    }

    ms_pkCommand->Integer("cluts8", m_iClut8Pages);
    ms_pkCommand->Integer("cluts4", m_iClut4Pages);
      
    if (ms_pkCommand->Boolean("z16"))
    {
        m_uiZBPSM = SCE_GS_PSMZ16S;
    }

    NiPS2Renderer::FrontBufferParams* pkFront = m_bAlternateFrontBuffer ?
        &m_kFront : NULL;

    NiPS2Renderer* pkRenderer = new NiPS2Renderer(uiWidth, uiHeight,
        m_uiFBPSM, m_uiZBPSM, true, m_uiVideoMode, !m_bField, m_bBlend,
        1024, 128, m_iClut8Pages, m_iClut4Pages, pkFront);
    m_spRenderer = pkRenderer;

    if (ms_pkCommand->Boolean("novsync"))
        pkRenderer->SetVSync(false);

    m_spRenderer->SetBackgroundColor(NiColor(0.5f, 0.5f, 0.5f));
    return true;
}
//---------------------------------------------------------------------------
void NiApplication::ConfigureInputDevices()
{
    m_spInputSystem->ConfigureDevices();
}
//---------------------------------------------------------------------------
bool NiApplication::MeasureTime()
{
    // start performance measurements
    if (m_fLastTime == -1.0f)
    {
        m_fLastTime = (float) NiGetCurrentTimeInSec();
        m_fAccumTime = 0.0f;
        m_iClicks = 0;
    }

    // measure time
    m_fCurrentTime = (float) NiGetCurrentTimeInSec();
    m_fDeltaTime = m_fCurrentTime - m_fLastTime;
    if (m_fDeltaTime < 0.0f)
        m_fDeltaTime = 0.0f;
    m_fLastTime = m_fCurrentTime;
    m_fAccumTime += m_fDeltaTime;

   // frame rate limiter
   if (m_fAccumTime < (m_fLastFrame + m_fMinFramePeriod))
        return false;

    m_fLastFrame = m_fAccumTime;

    return true;
}
//---------------------------------------------------------------------------
void NiApplication::DrawFrameRate()
{
    if (--m_iTimer == 0)
    {
        if (m_fAccumTime > 0.0f)
            m_fFrameRate = m_iClicks / m_fAccumTime;
        else
            m_fFrameRate = 0.0f;

        // Conversion from float to int truncates, so round by adding 0.5f:
        int iFrameRate = (int) (m_fFrameRate + 0.5f);
        printf("fps: %d\n", iFrameRate);
        
        m_iTimer = m_iMaxTimer;
    }
}
//---------------------------------------------------------------------------
bool NiApplication::Initialize()
{
    if (!CreateCamera())
        return false;

    if (!CreateRenderer())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    if (!CreateInputSystem())
        return false;

    if (!CreateScene())
        return false;

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);

    m_spScene->Update(0.0f);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    m_spCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void NiApplication::Terminate()
{
    if (m_pkFrameRate)
    {
        if (m_bFrameRateEnabled)
            m_pkFrameRate->RemoveFromCamera(m_spScreenSpaceCamera);
        m_pkFrameRate->Shutdown();
        delete m_pkFrameRate;
        m_pkFrameRate = NULL;
    }
       
    if (m_spCamera)
    {
        m_spCamera->SetScene(0);
        m_spCamera->SetRenderer(0);
    }

    if (m_spScreenSpaceCamera)
    {
        m_spScreenSpaceCamera->SetScene(0);
        m_spScreenSpaceCamera->SetRenderer(0);
        m_spScreenSpaceCamera = 0;
    }

    m_spInputSystem = 0;
    m_spScene = 0;
    m_spCamera = 0;
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
void NiApplication::CreateMenuBar()
{
}
//---------------------------------------------------------------------------
void NiApplication::EnableFrameRate(bool bEnable)
{
    assert(m_spScreenSpaceCamera != NULL ||
        !"Make sure NiApplication::CreateScreenSpaceCamera is overridden "
        "to create an NiScreenSpaceCamera!");

    if (m_pkFrameRate)
    {
        if (m_bFrameRateEnabled != bEnable)
        {
            if (bEnable)
                m_pkFrameRate->AddToCamera(m_spScreenSpaceCamera);
            else
                m_pkFrameRate->RemoveFromCamera(m_spScreenSpaceCamera);
        }
           
        m_bFrameRateEnabled = bEnable;
    }
}
//---------------------------------------------------------------------------
void NiApplication::HidePointer()
{
}

//---------------------------------------------------------------------------
void NiApplication::ShowPointer()
{
}
//---------------------------------------------------------------------------
void NiApplication::SetMediaPath(const char* pcPath)
{
    strncpy(ms_acMediaPath, pcPath, 256);
}
//---------------------------------------------------------------------------
const char* NiApplication::GetMediaPath()
{
    return ms_acMediaPath;
}
//---------------------------------------------------------------------------
const char* NiApplication::ConvertMediaFilename(const char* pcFilename)
{
    strcpy(ms_acTempMediaFilename, ms_acMediaPath);
    strcat(ms_acTempMediaFilename, pcFilename);
    return ms_acTempMediaFilename;
}
//---------------------------------------------------------------------------
void NiApplication:: SetModulePath(const char* pcPath)
{
    strncpy(ms_acModulePath, pcPath, 256);
}
//---------------------------------------------------------------------------
const char* NiApplication::GetModulePath()
{
    return ms_acModulePath;
}
//---------------------------------------------------------------------------
void NiApplication::SetArgV0(const char* pcPath)
{
    ms_pcArgV0 = pcPath;    
}
//---------------------------------------------------------------------------
const char* NiApplication::GetArgV0()
{
    return ms_pcArgV0;
}
//---------------------------------------------------------------------------
void NiApplication::UpdateInput()
{
    if (!m_spInputSystem)
    {
        return;
    }

    // If there are action maps defined the update with action maps
    // if not then just update all of the devices
    if (m_spInputSystem->GetMode() == NiInputSystem::MAPPED)
    {
        if (m_spInputSystem->UpdateActionMap() == NIIERR_DEVICELOST)
            m_spInputSystem->HandleDeviceChanges();
    }
    else
    {
        if (m_spInputSystem->UpdateAllDevices() == NIIERR_DEVICELOST)
            m_spInputSystem->HandleDeviceChanges();
    }
}
//---------------------------------------------------------------------------
void NiApplication::ProcessInput()
{
}
//---------------------------------------------------------------------------
bool NiApplication::CreateInputSystem()
{
    NiInputSystem::CreateParams* pkParams = GetInputSystemCreateParams();
    assert(pkParams != NULL);

    // Create the input system
    m_spInputSystem = NiInputSystem::Create(pkParams);
    delete pkParams;
    
    assert(m_spInputSystem != NULL);

    // Wait for device enumeration to finish.
    
    NiInputErr eStatus;

    do
    {
        sceGsSyncV(0);
        eStatus = m_spInputSystem->CheckEnumerationStatus();

        assert(eStatus == NIIERR_ENUM_COMPLETE ||
            eStatus == NIIERR_ENUM_NOTCOMPLETE);

    } while (eStatus != NIIERR_ENUM_COMPLETE);
    
    return true;
}
//---------------------------------------------------------------------------
NiInputSystem::CreateParams* NiApplication::GetInputSystemCreateParams()
{
    NiPS2InputSystem::PS2CreateParams* pkParams = 
        new NiPS2InputSystem::PS2CreateParams();

    assert(pkParams);
    pkParams->SetAxisRange(-100, +100);

    return pkParams;
}
//---------------------------------------------------------------------------
void NiApplication::MainLoop()
{
    while (!m_bQuitApp)
    {
        OnIdle();
    }
}
//---------------------------------------------------------------------------
void NiApplication::QuitApplication()
{
    m_bQuitApp = true;
}
//---------------------------------------------------------------------------
void NiApplication::ToggleVRAMBrowseMode()
{
    NiPS2Renderer* pkRender = NiSmartPointerCast(NiPS2Renderer, m_spRenderer);
    m_bBrowsingVRAM ^= 1;

    if (m_bBrowsingVRAM)
    {
        // Set the VRAM display to the start of texture memory (beyond the
        // 2 frame buffers and the Z buffer:
        unsigned int uiAddr = pkRender->GetTextureStartPage();
        pkRender->SetDisplayFrameBuffers(uiAddr, uiAddr);
    }
    else
    {
        pkRender->ResetDisplayFrameBuffers();
    }
}
//---------------------------------------------------------------------------
void NiApplication::ScrollVRAM(int iDelta)
{
    if (m_bBrowsingVRAM)
    {
        NiPS2Renderer* pkRender =
            NiSmartPointerCast(NiPS2Renderer, m_spRenderer);
        
        unsigned int uiFBP0, uiFBP1;
        pkRender->GetDisplayFrameBuffers(uiFBP0, uiFBP1);
        int iNewAddr = uiFBP0 + iDelta * pkRender->GetFrontBufferPageWidth();
        pkRender->SetDisplayFrameBuffers(iNewAddr, iNewAddr);
    }
}
//---------------------------------------------------------------------------
void NiApplication::OnIdle()
{
    // MeasureTime returns false if the frame rate is over the pre-set limit
    if (!MeasureTime())
        return;

    UpdateInput();
    ProcessInput();

    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample();
        m_pkFrameRate->Update();
    }

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();

    if (m_spScreenSpaceCamera)
        m_spScreenSpaceCamera->Click();

    m_spCamera->SwapBuffers();

    m_iClicks++;
}
