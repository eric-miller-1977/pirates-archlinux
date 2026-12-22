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

#include "ProfileSample.h"
#include <NiProfile.h>
#include <NiAnimation.h>
#include <NiParticle.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new ProfileSample;
}
//---------------------------------------------------------------------------
ProfileSample::ProfileSample() : NiApplication("ProfileSample", 640, 480)
{
}
//---------------------------------------------------------------------------
bool ProfileSample::CreateScene()
{
    // load the model
    NiStream kStream;
    if (!kStream.Load(ConvertMediaFilename("Dragon.nif")))
        return false;

    m_spScene = (NiNode*)kStream.GetObjectAt(0);
    m_spCamera = (NiCamera*)kStream.GetObjectAt(1);

    if (!(m_spScene && m_spCamera))
        return false;

    m_pkFrameRate = new NiFrameRate;
    m_pkFrameRate->Init(true);
    EnableFrameRate(true);

    // set all NiKeyframeControllers to loop
    LoopAnimations(m_spScene);

    // using UpdateSelected in OnIdle, must do complete Update at least once
    m_spScene->Update(0.0f);
    // using UpdateSelected requires initializing local NiNode bounds
    m_spScene->UpdateNodeBound();

    // Set an alpha accumulator as the sorter for the renderer.
    m_spRenderer->SetSorter(new NiAlphaAccumulator);

    return true;
}
//---------------------------------------------------------------------------
bool ProfileSample::CreateCamera()
{
    // m_spCamera grabbed from NIF file in CreateScene
    return true;
}
//---------------------------------------------------------------------------
bool ProfileSample::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void ProfileSample::DumpProfileStats()
{
    NIPROFILE_EVAL(NiProfile::WriteAllStatisticsToLog(m_spScene));

    NIPROFILE_EVAL(NILOG(NIMESSAGE_PROFILE_0,
        "MyProcess      : %9d\r\n"
        "Update         : %9d\r\n"
        "Clear          : %9d\r\n"
        "Click          : %9d\r\n"
        "Swap           : %9d\r\n"
        "Total OnIdle   : %9d\r\n", m_kTimerMyProcess.GetTime(), 
        m_kTimerUpdate.GetTime(), m_kTimerClear.GetTime(),
        m_kTimerClick.GetTime(), m_kTimerSwap.GetTime(), 
        m_kTimerOnIdle.GetTime()));
}
//---------------------------------------------------------------------------
void ProfileSample::ProcessInput()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
        {
            NIPROFILE_EVAL(DumpProfileStats());
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
        {
            NIPROFILE_EVAL(NiProfile::ResetCallCounts(m_spScene));
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }
    }


    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
        {
            NIPROFILE_EVAL(DumpProfileStats());
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            NIPROFILE_EVAL(NiProfile::ResetCallCounts(m_spScene));
        }

        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            NiOutputDebugString("Exiting ProfileSample\n");
            QuitApplication();
        }
    }
}
//---------------------------------------------------------------------------
void ProfileSample::MyProcess()
{
    // This function exists only as an example for profiling

    unsigned int ui = 0;
    while(++ui < 100)
        m_spScene->GetObjectByName("FindMe");
}
//---------------------------------------------------------------------------
void ProfileSample::OnIdle(void)
{
    // MeasureTime returns false if the frame rate is over the pre-set limit
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    NIPROFILE_EVAL(m_kTimerOnIdle.Start());

    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample();
        m_pkFrameRate->Update();
    }

    NIPROFILE_EVAL(m_kTimerMyProcess.Start());
    MyProcess();
    NIPROFILE_EVAL(m_kTimerMyProcess.Stop());

    NIPROFILE_EVAL(m_kTimerUpdate.Start());
    m_spScene->UpdateSelected(m_fAccumTime);
    NIPROFILE_EVAL(m_kTimerUpdate.Stop());

    NIPROFILE_EVAL(m_kTimerClear.Start());
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    NIPROFILE_EVAL(m_kTimerClear.Stop());

    NIPROFILE_EVAL(m_kTimerClick.Start());
    m_spCamera->Click();
    assert(m_spScreenSpaceCamera);
    m_spScreenSpaceCamera->Click();
    NIPROFILE_EVAL(m_kTimerClick.Stop());

    NIPROFILE_EVAL(m_kTimerSwap.Start());
    m_spCamera->SwapBuffers();
    NIPROFILE_EVAL(m_kTimerSwap.Stop());

    m_iClicks++;
    NIPROFILE_EVAL(m_kTimerOnIdle.Stop());
}
//---------------------------------------------------------------------------
void ProfileSample::LoopAnimations(NiAVObject* pkObject)
{
    NiTransformController* pkCtrl = NiGetController(NiTransformController, 
        pkObject);
    if (pkCtrl)
        pkCtrl->SetCycleType(NiTimeController::LOOP);

    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                LoopAnimations(pkChild);
        }
    }
}
//---------------------------------------------------------------------------


