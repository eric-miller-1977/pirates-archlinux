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

#include "BackgroundLoad.h"
#include "NiScreenText.h"
#include <NiFile.h>
#include <NiAnimation.h>
#include <NiParticle.h>
#include <NiCollision.h>

enum
{
    MAX_STATUS_STR_LEN = 40
};

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
#if defined(_XBOX)
    SetMediaPath("D:/DATA/WIN32/");
#elif defined(WIN32)
    SetMediaPath("../../DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("../DATA/PS2/");
#endif

    return new BackgroundLoad;
}
//---------------------------------------------------------------------------
BackgroundLoad::BackgroundLoad() : NiApplication("BackgroundLoad", 640, 480)
{
    m_pkText = NULL;

#ifdef WIN32
    m_bMultiThread = true;
#endif
}
//---------------------------------------------------------------------------
bool BackgroundLoad::CreateScene()
{
    m_spScene = new NiNode;
    m_kStream.Load(ConvertMediaFilename("ROOM.NIF"));
    unsigned int uiObjects = m_kStream.GetObjectCount();

    for (unsigned int i = 0; i < uiObjects; i++)
    {
        NiObject* pkObject = m_kStream.GetObjectAt(i);

        if (NiIsKindOf(NiNode, pkObject))
        {
            m_spScene->AttachChild((NiNode*) pkObject);
        }
        else if (NiIsKindOf(NiCamera, pkObject))
        {
            m_spCamera = (NiCamera*) pkObject;
        }
    }

    m_kStream.BackgroundLoadBegin(ConvertMediaFilename("STUFF.NIF"));
    m_bWaiting = true;

    m_pkText = new NiScreenText(MAX_STATUS_STR_LEN, m_spScreenSpaceCamera,
        NiColorA::WHITE, "COURIER16.TGA", 11, 21, 23);
    m_pkText->SetTextOrigin(32, 32);
    m_pkText->SetVisible(true);

    return true;
}
//---------------------------------------------------------------------------
bool BackgroundLoad::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void BackgroundLoad::OnIdle()
{
    if (m_bWaiting)
    {
#if !defined(PS2)
        // On most platforms, we must sleep in order to give the streaming
        // thread a chance to run since the streaming thread has a lower
        // priority than the main thread. On the PS2, it is not necessary to
        // sleep since the loading thread can run when the main thread is
        // asleep waiting for vsync.
        NiSleep(1);
#endif

        NiStream::LoadState kLoadState;
        NiStream::ThreadStatus eStatus = m_kStream.BackgroundLoadPoll(
            &kLoadState);

        if (eStatus == NiStream::IDLE)
        {
            m_bWaiting = false;
            assert(m_kStream.GetObjectCount() == 1);
            NiNode* pkNode = (NiNode*) m_kStream.GetObjectAt(0);
            assert(NiIsKindOf(NiNode, pkNode));
            m_spScene->AttachChild(pkNode);

            kLoadState.m_fReadProgress = 1.0f;
            kLoadState.m_fLinkProgress = 1.0f;
        }

        char acStatus[MAX_STATUS_STR_LEN];
        sprintf(acStatus, "read: %d%% link: %d%%\n",
            (int) (100.0f * kLoadState.m_fReadProgress),
            (int) (100.0f * kLoadState.m_fLinkProgress));

        m_pkText->SetString(acStatus);
    }

    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    m_spScene->Update(m_fAccumTime);
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void BackgroundLoad::Terminate()
{
    delete m_pkText;
    m_kStream.BackgroundLoadFinish(); // in case of exit while still loading.
    m_kStream.RemoveAllObjects();
    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void BackgroundLoad::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void BackgroundLoad::HandleKeyboard()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (!pkKeyboard)
        return;

    // Check for quiting
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication();
    }
}
//---------------------------------------------------------------------------
void BackgroundLoad::HandleGamePad()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (!pkGamePad)
        return;

    // Check for Quiting
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        QuitApplication();
    }

}
//---------------------------------------------------------------------------
