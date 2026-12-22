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

#include "ScreenPosition.h"
#include <NiPS2Renderer.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new ScreenPosition;
}
//---------------------------------------------------------------------------
ScreenPosition::ScreenPosition() : NiApplication("ScreenPosition", 640, 480)
{
}

//---------------------------------------------------------------------------
bool ScreenPosition::CreateScene()
{
    m_spScene = new NiNode;

    NiPoint3 akVerts[4] = 
    {
        NiPoint3(0.0f, 0.0f, 0.0f),
        NiPoint3(1.0f, 0.0f, 0.0f),
        NiPoint3(1.0f, 1.0f, 0.0f),
        NiPoint3(0.0f, 1.0f, 0.0f)
    };

    NiPoint2 akTex[4] =
    {
        NiPoint2(0.0f, 1.0f),
        NiPoint2(1.0f, 1.0f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f)
    };

    m_pkScreenPolygon = new NiScreenPolygon(4, akVerts, akTex, NULL);

    NiTexturingProperty* pkTexProp = 
        new NiTexturingProperty(ConvertMediaFilename("border.tga"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    m_pkScreenPolygon->AttachProperty(pkTexProp);

    m_spCamera->AttachScreenPoly(m_pkScreenPolygon);

    return true;
}
//---------------------------------------------------------------------------
void ScreenPosition::OnIdle()
{
    UpdateInput();
    ProcessInput();
    m_spCamera->Click();
    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void ScreenPosition::AdjustScreenPosition(int iDeltaX, int iDeltaY)
{
    NiPS2Renderer* pkRender = NiSmartPointerCast(NiPS2Renderer, m_spRenderer);
    unsigned short usDX, usDY;

    pkRender->GetDisplayPosition(usDX, usDY);

    int iDX = usDX + iDeltaX;

    // Clamp iDX to unsigned 12-bit value, since that it is its representation
    // in the GS DISPLAY registers:
    iDX = NiMax(0, iDX);
    iDX = NiMin(0xfff, iDX);

    int iDY = usDY + iDeltaY;

    // Clamp iDY to unsigned 11-bit value, since that it is its representation
    // in the GS DISPLAY registers:
    iDY = NiMax(0, iDY);
    iDY = NiMin(0x7ff, iDY);

    pkRender->SetDisplayPosition(iDX, iDY);
}
//---------------------------------------------------------------------------
void ScreenPosition::ResetScreenPosition()
{
    NiPS2Renderer* pkRender = NiSmartPointerCast(NiPS2Renderer, m_spRenderer);

    pkRender->ResetDisplayPosition();
}
//---------------------------------------------------------------------------
void ScreenPosition::ProcessInput()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0, 0);
    assert(pkGamePad != NULL);

    unsigned int uiButtons = pkGamePad->GetCurrentButtons();
    unsigned int uiNewButtons = pkGamePad->GetNewButtons();

    if (uiButtons == 0)
        return;

    if (uiButtons & NiInputGamePad::NIGP_MASK_LUP)
    {
        AdjustScreenPosition(0, -1);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LDOWN)
    {
        AdjustScreenPosition(0, 1);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LLEFT)
    {
        AdjustScreenPosition(-1, 0);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LRIGHT)
    {
        AdjustScreenPosition(1, 0);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_START)
    {
        ResetScreenPosition();
    }
}