// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION //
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

#include "MOUT.h"
#include "WorldManager.h"

#include <NiDX9Renderer.h>
#include "ShaderHelper.h"

#if !defined(_DX9)
#error MOUT COMPILE ERROR: MOUT only supports DX9 versions of NiApplication.
#endif

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    // Add data files will hence be loaded relative to this relative-path 
    // folder and its sub-folders
    SetMediaPath("../../Data/");

    return new MOUT;
}
//---------------------------------------------------------------------------
MOUT::MOUT() : NiApplication("MOUT Gamebryo S|T Application", 800, 600)
{
    m_pkShaderHelper = 0;
}
//---------------------------------------------------------------------------
MOUT::~MOUT()
{
    delete m_pkShaderHelper;
}
//---------------------------------------------------------------------------
bool MOUT::Initialize()
{
    if (!CreateRenderer() )
        return false;

    if (GetFullscreen())
        HidePointer();

	// Create the NiApplication platform independent input system
    if (!CreateInputSystem())
        return false;

     m_pkShaderHelper = new ShaderHelper();
     if (m_pkShaderHelper)
     {
            char* pacProgramDirectory = "";
            m_pkShaderHelper->SetupShaderSystem(pacProgramDirectory);
     }

    if (!CreateScene())
        return false;

    SetMaxFrameRate(60.0f);

    return true;
}
//---------------------------------------------------------------------------
void MOUT::Terminate()
{
    WorldManager::Destroy();
    NiApplication::Terminate();
    ShowPointer();
}
//---------------------------------------------------------------------------
bool MOUT::CreateRenderer()
{
    unsigned int uiWidth = 1024;
    unsigned int uiHeight = 768;
    unsigned int uiRefreshRate = NiDX9Renderer::REFRESHRATE_DEFAULT;

    if (ms_pkCommand)
    {
        if (ms_pkCommand->Boolean("debug"))
            return NiApplication::CreateRenderer();

        int iTemp;
        if (ms_pkCommand->Integer("width", iTemp))
            uiWidth = (unsigned int)iTemp;
        else if (ms_pkCommand->Integer("w", iTemp))
            uiWidth = (unsigned int)iTemp;

        if (ms_pkCommand->Integer("height", iTemp))
            uiHeight = (unsigned int)iTemp;
        else if (ms_pkCommand->Integer("h", iTemp))
            uiHeight = (unsigned int)iTemp;

        if (ms_pkCommand->Integer("refresh", iTemp))
            uiRefreshRate = (unsigned int)iTemp;
    }

    // Create a DX9 renderer 
    m_spRenderer = NiDX9Renderer::Create(uiWidth, uiHeight,
		NiDX9Renderer::USE_FULLSCREEN, m_pkAppWindow->GetWindowReference(),
        m_pkAppWindow->GetWindowReference(), 
        D3DADAPTER_DEFAULT, 
        NiDX9Renderer::DEVDESC_PURE,
		NiDX9Renderer::FBFMT_UNKNOWN,
		NiDX9Renderer::DSFMT_UNKNOWN, 
		NiDX9Renderer::PRESENT_INTERVAL_ONE,
		NiDX9Renderer::SWAPEFFECT_DEFAULT,
		NiDX9Renderer::FBMODE_DEFAULT, 1,
        uiRefreshRate);

    if (!m_spRenderer)
    {
        WorldManager::Log("MOUT::CreateRender -- Renderer Creation Failure");
        return false;
    }

    if (!ms_pkCommand || !ms_pkCommand->Boolean("debug"))
    {
        HidePointer();
    }

    return true;
}
//---------------------------------------------------------------------------
bool MOUT::CreateScene()
{
    // The world manager is the communications hub for the entire application.
    // Think of it as the uber-manager for the MOUT demo.
    // It creates sub-managers for camera, characters, terrain, collision, etc.
    if (!WorldManager::Create())
    {
        WorldManager::Log("MOUT::CreateScene -- "
            "WorldManager Creation Failed\n");
        return false;
    }

    if (!WorldManager::Get()->LoadWorld())
    {
        WorldManager::Log("MOUT::CreateScene -- "
            "WorldManager Loading Failed\n");
        return false;
    }

    // MOUT does NOT use the NiApplication m_spScene, instead a scene
    // reference is maintained in the WorldManager
    assert(!m_spScene);

	return true;
}
//---------------------------------------------------------------------------
void MOUT::OnIdle()
{
    // MeasureTime will return false if insufficient time has passed to 
    // maintain the maximum frame rate.
    if (!MeasureTime())
        return;

    NiApplication::UpdateInput();

    // The WorldManager is used to dispatch both Updates and drawing.
    WorldManager* pkWorld = WorldManager::Get();   
    assert(pkWorld);

    pkWorld->Update(m_fAccumTime);
    pkWorld->Draw();

    // Handle auxilliary user input -- character movement and mouselook
    // are handled in the Soldier and CameraController, respectively.
    NiInputKeyboard* pkKB = GetInputSystem()->GetKeyboard();

    if (!pkKB)
        return;

    if (pkKB->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        QuitApplication();

    if (pkKB->KeyWasPressed(NiInputKeyboard::KEY_F1))
        WorldManager::Get()->ToggleWireframe();
}
//---------------------------------------------------------------------------
