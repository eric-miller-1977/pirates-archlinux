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

#include "ShaderSample.h"
#include "ShaderEffect.h"

#include <NiAnimation.h>
#include <NiD3DShaderProgramFactory.h>

NiTSet<ShaderEffect*>* ShaderSample::ms_pkShaderEffects = NULL;

bool ShaderSample::ms_bNSFParserRun = false;
bool ShaderSample::ms_bNSBLoaderRun = false;
bool ShaderSample::ms_bFXLoaderRun = false;

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new ShaderSample;
}
//---------------------------------------------------------------------------
ShaderSample::ShaderSample() : 
    NiApplication("ShaderSample",640,480),
    m_uiCurrentEffect(0),
    m_fCurrentEffectInitTime(0.0f),
    m_fFrameTime(0.0f)
{
}
//---------------------------------------------------------------------------
ShaderSample::~ShaderSample()
{
    assert (ms_pkShaderEffects == 0);
}
//---------------------------------------------------------------------------
bool ShaderSample::CreateScene()
{
    char* pcProgDir = 
#if defined(_XBOX)
        "D:\\Data\\Shaders\\XBox";
#elif defined(_DX8)
        "../../Data/Shaders/DX8";
#elif defined(_DX9)
        "../../Data/Shaders/DX9";
#endif

    assert (NiD3DShaderProgramFactory::GetInstance());
    NiD3DShaderProgramFactory::GetInstance()->AddProgramDirectory(
        pcProgDir);

    // Set up the initial effect
    // Make sure to fill in m_spScene!
    unsigned int uiNumEffects = ms_pkShaderEffects->GetSize();
    if (uiNumEffects == 0)
        return false;
    unsigned int uiOffset = 0;

    for (unsigned int i = 0; i < uiNumEffects; i++)
    {
        ShaderEffect* pkEffect = ms_pkShaderEffects->GetAt(i - uiOffset);
        if (pkEffect)
        {
            if (!pkEffect->Init(m_spRenderer, m_spCamera))
            {
                pkEffect->Shutdown();
                ms_pkShaderEffects->RemoveAt(i - uiOffset);
                // NiTSets remain packed, so back up one slot
                uiOffset++;
            }
        }
    }

    if (ms_pkShaderEffects->GetSize() == 0)
    {
        NiMessageBox("This application cannot run because it cannot detect "
            "hardware support for any of the effects it demonstrates.", 
            "Shader Support Not Found");
        return false;
    }

    EnableCurrentEffect();

    assert (m_spScene);

    return true;
}
//---------------------------------------------------------------------------
bool ShaderSample::Initialize()
{
    if (!NiApplication::Initialize())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void ShaderSample::Terminate()
{
    // Shut them down...
    DisableCurrentEffect();

    unsigned int uiNumEffects = ms_pkShaderEffects->GetSize();
    for (unsigned int i = 0; i < uiNumEffects; i++)
    {
        ShaderEffect* pkEffect = ms_pkShaderEffects->GetAt(i);
        if (pkEffect)
        {
            pkEffect->Shutdown();
        }
    }

    ms_pkShaderEffects->RemoveAll();

    delete ms_pkShaderEffects;
    ms_pkShaderEffects = NULL;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void ShaderSample::OnIdle()
{
    float fLastFrame = m_fLastFrame;
    if (MeasureTime() == false)
        return;

    m_fFrameTime = fLastFrame - m_fAccumTime;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    ShaderEffect* pkCurrentEffect = ms_pkShaderEffects->GetAt(
        m_uiCurrentEffect);
    assert (pkCurrentEffect);

    pkCurrentEffect->UpdateScene(m_fAccumTime - m_fCurrentEffectInitTime);
    pkCurrentEffect->RenderFrame();
}
//---------------------------------------------------------------------------
void ShaderSample::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void ShaderSample::HandleKeyboard()
{
    // Check that the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    
    if (!pkKeyboard)
        return;

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
    {
        NextEffect();
    }

    ShaderEffect* pkCurrentEffect = ms_pkShaderEffects->GetAt(
        m_uiCurrentEffect);
    assert (pkCurrentEffect);

    pkCurrentEffect->HandleKeyboard(pkKeyboard, m_fFrameTime);
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        NiOutputDebugString("Exiting ShaderSample!\n");
        QuitShaderSample();
    }
}
//---------------------------------------------------------------------------
void ShaderSample::HandleGamePad()
{
    // Check the gamepad exists
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    
    if (!pkGamePad)
        return;

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
    {
        NextEffect();
    }

    ShaderEffect* pkCurrentEffect = ms_pkShaderEffects->GetAt(
        m_uiCurrentEffect);
    assert (pkCurrentEffect);

    pkCurrentEffect->HandleGamePad(pkGamePad, m_fFrameTime);
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting ShaderSample!\n");
        QuitShaderSample();
    }
}
//---------------------------------------------------------------------------
void ShaderSample::NextEffect()
{
    DisableCurrentEffect();

    if (++m_uiCurrentEffect >= ms_pkShaderEffects->GetSize())
        m_uiCurrentEffect = 0;

    EnableCurrentEffect();
}
//---------------------------------------------------------------------------
void ShaderSample::DisableCurrentEffect()
{
    if (m_uiCurrentEffect > ms_pkShaderEffects->GetSize())
    {
        ShaderEffect* pkCurrentEffect = ms_pkShaderEffects->GetAt(
            m_uiCurrentEffect);
        assert (pkCurrentEffect);

        pkCurrentEffect->Disable();
    }

    m_spScene = NULL;
}
//---------------------------------------------------------------------------
void ShaderSample::EnableCurrentEffect()
{
    ShaderEffect* pkCurrentEffect = ms_pkShaderEffects->GetAt(
        m_uiCurrentEffect);
    assert (pkCurrentEffect);

    if (!pkCurrentEffect->GetInitialized())
        pkCurrentEffect->Init(m_spRenderer, m_spCamera);

    pkCurrentEffect->Enable();

    m_spScene = pkCurrentEffect->GetScene();
    m_fCurrentEffectInitTime = m_fAccumTime;
}
//---------------------------------------------------------------------------
void ShaderSample::QuitShaderSample()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
void ShaderSample::RegisterEffect(ShaderEffect* pkEffect)
{
    if (ms_pkShaderEffects == NULL)
        ms_pkShaderEffects = new NiTSet<ShaderEffect*>;
    ms_pkShaderEffects->Add(pkEffect);
}
//---------------------------------------------------------------------------
bool ShaderSample::GetNSFParserRun()
{
    return ms_bNSFParserRun;
}
//---------------------------------------------------------------------------
void ShaderSample::SetNSFParserRun(bool bRun)
{
    ms_bNSFParserRun = bRun;
}
//---------------------------------------------------------------------------
bool ShaderSample::GetNSBLoaderRun()
{
    return ms_bNSBLoaderRun;
}
//---------------------------------------------------------------------------
void ShaderSample::SetNSBLoaderRun(bool bRun)
{
    ms_bNSBLoaderRun = bRun;
}
//---------------------------------------------------------------------------
bool ShaderSample::GetFXLoaderRun()
{
    return ms_bFXLoaderRun;
}
//---------------------------------------------------------------------------
void ShaderSample::SetFXLoaderRun(bool bRun)
{
    ms_bFXLoaderRun = bRun;
}
//---------------------------------------------------------------------------

