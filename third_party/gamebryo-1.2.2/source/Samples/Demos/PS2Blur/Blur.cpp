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

#include "Blur.h"
#include <NiPS2Renderer.h>

enum
{
    MAX_STR_LEN = 40,
};

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new Blur;
}
//---------------------------------------------------------------------------
Blur::Blur() : NiApplication("Blur", 640, 480), m_kText(MAX_STR_LEN)
{
    m_bFreeze = false;
}
//---------------------------------------------------------------------------
bool Blur::CreateScene()
{
    NiStream kStream;
    if (!kStream.Load(ConvertMediaFilename("Spitfire.nif")))
        return false;

    m_spScene = (NiNode*) kStream.GetObjectAt(0);

    NiMatrix3 kYRot;
    kYRot.MakeYRotation(-1.0f);

    NiMatrix3 kZRot;
    kZRot.MakeZRotation(-2.2f);

    m_spScene->SetRotate(kZRot * kYRot);
    m_spScene->SetTranslate(NiPoint3(30.0f, 0.0f, 0.0f));

    // This partial viewport is used for rendering (by passing it to
    // NiCamera::SetViewport) and for performing the blur (by passing it to
    // NiPS2Renderer::RenderBlur). This is done to allow us to diplay
    // unblurred status information on the part of the screen excluded by this
    // viewport.

    m_kPort.m_left = 0.0f;
    m_kPort.m_right = 1.0f;
    m_kPort.m_top = 0.88f;
    m_kPort.m_bottom = 0.0f;
    m_spCamera->SetViewPort(m_kPort);

    // The alpha argument to RenderBlur indicates the opacity of the blur.

    m_fAlpha = 0.5f;

    // The RenderBlur function takes two unsigned int "enlarge" arguments, one
    // for X and one for Y. We store a single float and use that value for both
    // the X and Y enlarge arguments. Storing the value as a float makes the
    // user interface more convenient, since it allows us to adjust the value
    // by a fractional amount per frame when the RUP or RDOWN button is held
    // down.

    m_fEnlarge = 0.0f;

    // Initialize the status string.

    m_kText.SetTextOrigin(32, 0);
    SetScreenText();
    m_spCamera->AttachScreenTexture(m_kText.GetScreenTexture());

    return true;
}
//---------------------------------------------------------------------------
void Blur::SetScreenText()
{
    char acStr[MAX_STR_LEN];

    // Even though m_fAlpha and m_fEnlarge are unsigned, convert to int since
    // that is faster than converting to unsigned int on the PS2.

    int iAlpha = (int) (128.0f * m_fAlpha);
    int iEnlarge = (int) m_fEnlarge;

    sprintf(acStr, "alpha = %d / 128 enlarge = %d", iAlpha, iEnlarge);
    m_kText.SetString(acStr);
}
//---------------------------------------------------------------------------
void Blur::OnIdle()
{
    UpdateInput();
    ProcessInput();

    // Call NiRenderer::ClearBuffer directly instead of NiCamera::Clear so
    // that we can override the camera's partial viewport with a full
    // viewport. The viewport is the first argument to NiRenderer::ClearBuffer.
    // A NULL viewport corresponds to the entire screen.

    if (!m_bFreeze)
    {
        SceneRotateY(0.1f);
        m_spScene->UpdateSelected(0.0f);
    }

    m_spRenderer->ClearBuffer(NULL, NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    m_spCamera->Click();

    NiPS2Renderer* pkRender = NiSmartPointerCast(NiPS2Renderer, m_spRenderer);
    int iEnlarge = (int) m_fEnlarge;
    pkRender->RenderBlur(&m_kPort, m_fAlpha, iEnlarge, iEnlarge);

    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void Blur::ProcessInput()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0, 0);
    assert(pkGamePad != NULL);

    unsigned int uiButtons = pkGamePad->GetCurrentButtons();
    unsigned int uiNewButtons = pkGamePad->GetNewButtons();

    if (uiButtons == 0)
        return;

    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();

    if (uiButtons & NiInputGamePad::NIGP_MASK_RLEFT)
    {
        m_fAlpha -= 0.005f;
        m_fAlpha = NiMax(m_fAlpha, 0.0f);
        SetScreenText();
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_RRIGHT)
    {
        m_fAlpha += 0.005f;
        m_fAlpha = NiMin(m_fAlpha, 1.0f);
        SetScreenText();
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_RUP)
    {
        m_fEnlarge += 0.1f;
        SetScreenText();
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_RDOWN)
    {
        m_fEnlarge -= 0.1f;
        m_fEnlarge = NiMax(m_fEnlarge, 0.0f);
        SetScreenText();
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LUP)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateZ(0.1f);
        else
            SceneTranslateY(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LDOWN)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateZ(-0.1f);
        else
            SceneTranslateY(fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LLEFT)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateY(0.1f);
        else
            SceneTranslateZ(fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LRIGHT)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateY(-0.1f);
        else
            SceneTranslateZ(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_L1)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateX(-0.1f);
        else
            SceneTranslateX(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_L2)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateX(0.1f);
        else
            SceneTranslateX(fFactor);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_START)
    {
        m_bFreeze = !m_bFreeze;
    }

    m_spScene->UpdateSelected(0.0f);
}
//---------------------------------------------------------------------------
void Blur::SceneTranslateX(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.x -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void Blur::SceneTranslateY(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.y -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void Blur::SceneTranslateZ(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.z -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void Blur::SceneRotateX(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeXRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}
//---------------------------------------------------------------------------
void Blur::SceneRotateY(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeYRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}
//---------------------------------------------------------------------------
void Blur::SceneRotateZ(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeZRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}

