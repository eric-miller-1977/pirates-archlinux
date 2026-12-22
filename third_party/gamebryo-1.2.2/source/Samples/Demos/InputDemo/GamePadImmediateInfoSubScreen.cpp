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
#include "GamePadImmediateInfoSubScreen.h"
#include "InputDemo.h"

//---------------------------------------------------------------------------
bool GamePadImmediateInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (pkInputDevice->GetType() != NiInputDevice::NIID_GAMEPAD)
        return false;

    m_spGamePad = (NiInputGamePad*)pkInputDevice;

    if (!ControllerInfoSubScreen::Initialize(iPosX, iPosY, pkFont, 
        pkScreenSpaceCamera))
    {
        return false;
    }

    if (!CreateScreenGeometry())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void GamePadImmediateInfoSubScreen::SetActive(bool bActive)
{
    if (bActive)
    {
        // Attach the screen geometry instances to the camera.
        m_spScreenSpaceCamera->AttachScreenGeometry(m_aspStickBackground[0]);
        m_spScreenSpaceCamera->AttachScreenGeometry(m_aspStickBackground[1]);
        m_spScreenSpaceCamera->AttachScreenGeometry(m_aspStickIcon[0]);
        m_spScreenSpaceCamera->AttachScreenGeometry(m_aspStickIcon[1]);
        m_spScreenSpaceCamera->GetScene()->Update(0.0f);
    }
    else
    {
        // Detach the screen geometry instances from the camera.
        m_spScreenSpaceCamera->DetachScreenGeometry(m_aspStickBackground[0]);
        m_spScreenSpaceCamera->DetachScreenGeometry(m_aspStickBackground[1]);
        m_spScreenSpaceCamera->DetachScreenGeometry(m_aspStickIcon[0]);
        m_spScreenSpaceCamera->DetachScreenGeometry(m_aspStickIcon[1]);
        m_spScreenSpaceCamera->GetScene()->Update(0.0f);
    }
}
//---------------------------------------------------------------------------
void GamePadImmediateInfoSubScreen::Render(NiRenderer* pkRenderer)
{
    // The screen geometry should have already been rendered by the
    // ScreenSpaceCamera in the InputDemo::OnIdle function.
    // All that is needed now is to render the strings. This is accomplished
    // in the base class - this function was put here just to allow for
    // explaining this fact.
    ControllerInfoSubScreen::Render(pkRenderer);
}
//---------------------------------------------------------------------------
void GamePadImmediateInfoSubScreen::Update(float fTime)
{
    // Update the position of the stick icons
    int iHorz[2];
    int iVert[2];

    m_spGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, 
        iHorz[0], iVert[0]);
    m_spGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_RIGHT, 
        iHorz[1], iVert[1]);

    float fX;
    float fY;

    fX = (float)(m_iPosX + LEFT_STICK_POS_X + iHorz[0]) + 5.0f;
    fY = (float)(m_iPosY + LEFT_STICK_POS_Y + iVert[0]) + 5.0f;
    m_aspStickIcon[0]->SetTranslate(fX, fY, 0.0f);
    m_aspStickIcon[0]->Update(fTime);

    fX = (float)(m_iPosX + RIGHT_STICK_POS_X + iHorz[1]) + 5.0f;
    fY = (float)(m_iPosY + RIGHT_STICK_POS_Y + iVert[1]) + 5.0f;
    m_aspStickIcon[1]->SetTranslate(fX, fY, 0.0f);
    m_aspStickIcon[1]->Update(fTime);

    // We will call the base class Update now, which in turn will call
    // the function to update the dynamic strings.
    ControllerInfoSubScreen::Update(fTime);
}
//---------------------------------------------------------------------------
bool GamePadImmediateInfoSubScreen::CreateStaticStrings()
{
    m_uiStaticStringCount = GPI_STRING_COUNT;
    m_pspStaticStrings = new NiString2DPtr[m_uiStaticStringCount];
    assert(m_pspStaticStrings);

    NiColorA kColor(0.0f, 0.2f, 1.0f, 1.0f);

    char acTemp[64];

    sprintf(acTemp, "PORT %d", m_spGamePad->GetPort());
    m_pspStaticStrings[GPI_STRING_LABEL] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, acTemp, kColor, 
        m_iPosX + STATIC_LABEL_X, m_iPosY + STATIC_LABEL_Y);
    m_pspStaticStrings[GPI_STRING_TYPE] = new NiString2D(m_spFont, 
        NiFontString::CENTERED | NiFontString::COLORED, 16, "GamePad", 
        kColor, 
        m_iPosX + STATIC_TYPE_X, m_iPosY + STATIC_TYPE_Y);
    m_pspStaticStrings[GPI_STRING_STATUS] = 0;
    m_pspStaticStrings[GPI_STRING_LEFT_HORZ] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "H :", kColor, 
        m_iPosX + STATIC_LEFT_HORZ_X, m_iPosY + STATIC_LEFT_HORZ_Y);
    m_pspStaticStrings[GPI_STRING_LEFT_VERT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "V :", kColor, 
        m_iPosX + STATIC_LEFT_VERT_X, m_iPosY + STATIC_LEFT_VERT_Y);
    m_pspStaticStrings[GPI_STRING_RIGHT_HORZ] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "H :", kColor, 
        m_iPosX + STATIC_RIGHT_HORZ_X, m_iPosY + STATIC_RIGHT_HORZ_Y);
    m_pspStaticStrings[GPI_STRING_RIGHT_VERT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "V :", kColor, 
        m_iPosX + STATIC_RIGHT_VERT_X, m_iPosY + STATIC_RIGHT_VERT_Y);
    m_pspStaticStrings[GPI_STRING_L1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "L1:", kColor, 
        m_iPosX + STATIC_L1_X, m_iPosY + STATIC_L1_Y);
    m_pspStaticStrings[GPI_STRING_L2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "L2:", kColor, 
        m_iPosX + STATIC_L2_X, m_iPosY + STATIC_L2_Y);
    m_pspStaticStrings[GPI_STRING_R1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "R1:", kColor, 
        m_iPosX + STATIC_R1_X, m_iPosY + STATIC_R1_Y);
    m_pspStaticStrings[GPI_STRING_R2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "R2:", kColor, 
        m_iPosX + STATIC_R2_X, m_iPosY + STATIC_R2_Y);
    m_pspStaticStrings[GPI_STRING_A] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "A :", kColor, 
        m_iPosX + STATIC_A_X, m_iPosY + STATIC_A_Y);
    m_pspStaticStrings[GPI_STRING_B] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "B :", kColor, 
        m_iPosX + STATIC_B_X, m_iPosY + STATIC_B_Y);
    m_pspStaticStrings[GPI_STRING_START] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "ST:", kColor, 
        m_iPosX + STATIC_START_X, m_iPosY + STATIC_START_Y);
    m_pspStaticStrings[GPI_STRING_SELECT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "SE:", kColor, 
        m_iPosX + STATIC_SELECT_X, m_iPosY + STATIC_SELECT_Y);
    m_pspStaticStrings[GPI_STRING_LUP] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "LU:", kColor, 
        m_iPosX + STATIC_LUP_X, m_iPosY + STATIC_LUP_Y);
    m_pspStaticStrings[GPI_STRING_LDOWN] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "LD:", kColor, 
        m_iPosX + STATIC_LDOWN_X, m_iPosY + STATIC_LDOWN_Y);
    m_pspStaticStrings[GPI_STRING_LLEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "LL:", kColor, 
        m_iPosX + STATIC_LLEFT_X, m_iPosY + STATIC_LLEFT_Y);
    m_pspStaticStrings[GPI_STRING_LRIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "LR:", kColor, 
        m_iPosX + STATIC_LRIGHT_X, m_iPosY + STATIC_LRIGHT_Y);
    m_pspStaticStrings[GPI_STRING_RUP] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "RU:", kColor, 
        m_iPosX + STATIC_RUP_X, m_iPosY + STATIC_RUP_Y);
    m_pspStaticStrings[GPI_STRING_RDOWN] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "RD:", kColor, 
        m_iPosX + STATIC_RDOWN_X, m_iPosY + STATIC_RDOWN_Y);
    m_pspStaticStrings[GPI_STRING_RLEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "RL:", kColor, 
        m_iPosX + STATIC_RLEFT_X, m_iPosY + STATIC_RLEFT_Y);
    m_pspStaticStrings[GPI_STRING_RRIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 16, "RR:", kColor, 
        m_iPosX + STATIC_RRIGHT_X, m_iPosY + STATIC_RRIGHT_Y);

    return true;
}
//---------------------------------------------------------------------------
bool GamePadImmediateInfoSubScreen::CreateDynamicStrings()
{
    m_uiDynamicStringCount = GPI_STRING_COUNT;
    m_pspDynamicStrings = new NiString2DPtr[m_uiDynamicStringCount];
    assert(m_pspDynamicStrings);

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    char acTemp[64];

    m_pspDynamicStrings[GPI_STRING_LABEL] = 0;
    acTemp[0] = 0;
    m_pspDynamicStrings[GPI_STRING_STATUS] = new NiString2D(m_spFont, 
        NiFontString::COLORED | NiFontString::CENTERED, 64, 
        acTemp, kColor, 
        m_iPosX + DYNAMIC_STATUS_X, m_iPosY + DYNAMIC_STATUS_Y);
    sprintf(acTemp, "%4d", 0);
    m_pspDynamicStrings[GPI_STRING_LEFT_HORZ] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LEFT_HORZ_X, m_iPosY + DYNAMIC_LEFT_HORZ_Y);
    m_pspDynamicStrings[GPI_STRING_LEFT_VERT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LEFT_VERT_X, m_iPosY + DYNAMIC_LEFT_VERT_Y);
    m_pspDynamicStrings[GPI_STRING_RIGHT_HORZ] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RIGHT_HORZ_X, m_iPosY + DYNAMIC_RIGHT_HORZ_Y);
    m_pspDynamicStrings[GPI_STRING_RIGHT_VERT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RIGHT_VERT_X, m_iPosY + DYNAMIC_RIGHT_VERT_Y);

    sprintf(acTemp, "%c (%3d)", 'O', 0);
    m_pspDynamicStrings[GPI_STRING_L1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_L1_X, m_iPosY + DYNAMIC_L1_Y);
    m_pspDynamicStrings[GPI_STRING_L2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_L2_X, m_iPosY + DYNAMIC_L2_Y);
    m_pspDynamicStrings[GPI_STRING_R1] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_R1_X, m_iPosY + DYNAMIC_R1_Y);
    m_pspDynamicStrings[GPI_STRING_R2] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_R2_X, m_iPosY + DYNAMIC_R2_Y);
    m_pspDynamicStrings[GPI_STRING_A] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_A_X, m_iPosY + DYNAMIC_A_Y);
    m_pspDynamicStrings[GPI_STRING_B] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_B_X, m_iPosY + DYNAMIC_B_Y);
    m_pspDynamicStrings[GPI_STRING_START] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_START_X, m_iPosY + DYNAMIC_START_Y);
    m_pspDynamicStrings[GPI_STRING_SELECT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_SELECT_X, m_iPosY + DYNAMIC_SELECT_Y);
    m_pspDynamicStrings[GPI_STRING_LUP] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LUP_X, m_iPosY + DYNAMIC_LUP_Y);
    m_pspDynamicStrings[GPI_STRING_LDOWN] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LDOWN_X, m_iPosY + DYNAMIC_LDOWN_Y);
    m_pspDynamicStrings[GPI_STRING_LLEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LLEFT_X, m_iPosY + DYNAMIC_LLEFT_Y);
    m_pspDynamicStrings[GPI_STRING_LRIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_LRIGHT_X, m_iPosY + DYNAMIC_LRIGHT_Y);
    m_pspDynamicStrings[GPI_STRING_RUP] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RUP_X, m_iPosY + DYNAMIC_RUP_Y);
    m_pspDynamicStrings[GPI_STRING_RDOWN] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RDOWN_X, m_iPosY + DYNAMIC_RDOWN_Y);
    m_pspDynamicStrings[GPI_STRING_RLEFT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RLEFT_X, m_iPosY + DYNAMIC_RLEFT_Y);
    m_pspDynamicStrings[GPI_STRING_RRIGHT] = new NiString2D(m_spFont, 
        NiFontString::COLORED, 64, acTemp, kColor, 
        m_iPosX + DYNAMIC_RRIGHT_X, m_iPosY + DYNAMIC_RRIGHT_Y);

    return true;
}
//---------------------------------------------------------------------------
bool GamePadImmediateInfoSubScreen::UpdateDynamicStrings(float fTime)
{
    if (!m_spGamePad)
        return false;

    // Set the status string
    // Set the status string
    InputDemo::SetDeviceStatusString(m_spGamePad, 
        m_pspDynamicStrings[GPI_STRING_STATUS]);

    // Poll the analog sticks and update the strings accordingly
    // We will read the horizontal and vertical values, and display them
    int iHorz;
    int iVert;

    // Left stick
    m_spGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, 
        iHorz, iVert);
    m_pspDynamicStrings[GPI_STRING_LEFT_HORZ]->sprintf("%4d", iHorz);
    m_pspDynamicStrings[GPI_STRING_LEFT_VERT]->sprintf("%4d", iVert);
    // Right stick
    m_spGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_RIGHT, 
        iHorz, iVert);
    m_pspDynamicStrings[GPI_STRING_RIGHT_HORZ]->sprintf("%4d", iHorz);
    m_pspDynamicStrings[GPI_STRING_RIGHT_VERT]->sprintf("%4d", iVert);

    // Poll the state of each button, and update the strings accordingly
    // We will show an 'X' if pressed, 'O' if not, followed by the analog 
    // value of the button
    bool bDown;
    unsigned char ucValue;

    for (unsigned int ui = NiInputGamePad::NIGP_LUP; 
        ui < NiInputGamePad::NIGP_NUMBUTTONS; ui++)
    {
        // Determine if the button is pressed (digital)
        bDown = m_spGamePad->ButtonIsDown((NiInputGamePad::Button)ui);
        // Get the analog value of the button
        ucValue = m_spGamePad->ButtonState((NiInputGamePad::Button)ui);
        
        m_pspDynamicStrings[GPI_STRING_LUP + ui]->sprintf("%c %3d",
            bDown ? 'X' : 'O', ucValue);
    }

    return true;
}
//---------------------------------------------------------------------------
bool GamePadImmediateInfoSubScreen::CreateScreenGeometry()
{
    NiPoint2* pkTUVs = new NiPoint2[4];
    pkTUVs[0] = NiPoint2(0.0f, 0.0f);
    pkTUVs[1] = NiPoint2(0.0f, 1.0f);
    pkTUVs[2] = NiPoint2(1.0f, 1.0f);
    pkTUVs[3] = NiPoint2(1.0f, 0.0f);
    NiPoint2* pkPts = new NiPoint2[4];
    pkPts[0] = NiPoint2( 0.0f,  0.0f);
    pkPts[1] = NiPoint2( 0.0f, 70.0f);
    pkPts[2] = NiPoint2(70.0f, 70.0f);
    pkPts[3] = NiPoint2(70.0f,  0.0f);
    m_aspStickBackground[0] = new NiScreenGeometry(new NiScreenGeometryData);
    m_aspStickBackground[0]->SetName("StickBackground0");
    m_aspStickBackground[0]->SetPixelAccurate(true);
    m_aspStickBackground[0]->AddScreenElement(4, pkPts, 0, pkTUVs, 1);

    pkTUVs = new NiPoint2[4];
    pkTUVs[0] = NiPoint2(0.0f, 0.0f);
    pkTUVs[1] = NiPoint2(0.0f, 1.0f);
    pkTUVs[2] = NiPoint2(1.0f, 1.0f);
    pkTUVs[3] = NiPoint2(1.0f, 0.0f);
    pkPts = new NiPoint2[4];
    pkPts[0] = NiPoint2( 0.0f,  0.0f);
    pkPts[1] = NiPoint2( 0.0f, 70.0f);
    pkPts[2] = NiPoint2(70.0f, 70.0f);
    pkPts[3] = NiPoint2(70.0f,  0.0f);
    m_aspStickBackground[1] = new NiScreenGeometry(new NiScreenGeometryData);
    m_aspStickBackground[1]->SetName("StickBackground1");
    m_aspStickBackground[1]->SetPixelAccurate(true);
    m_aspStickBackground[1]->AddScreenElement(4, pkPts, 0, pkTUVs, 1);

    NiTexturingProperty* pkStickLoc = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("StickLoc.tga"));
    pkStickLoc->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pkStickLoc->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_aspStickBackground[0]->AttachProperty(pkStickLoc);
    m_aspStickBackground[0]->UpdateGeometryData();
    m_aspStickBackground[0]->SetTranslate(
        m_iPosX + 0.0f, m_iPosY + 0.0f, 0.5f);
    m_aspStickBackground[1]->AttachProperty(pkStickLoc);
    m_aspStickBackground[1]->UpdateGeometryData();
    m_aspStickBackground[1]->SetTranslate(
        m_iPosX + 210.0f, m_iPosY + 0.0f, 0.5f);

    NiTexturingProperty* pkTextIcon = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("Cross.tga"));
    pkTextIcon->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pkTextIcon->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);

    NiAlphaProperty* pkAlphaProperty = new NiAlphaProperty();
    pkAlphaProperty->SetAlphaBlending(true);

    pkTUVs = new NiPoint2[4];
    pkTUVs[0] = NiPoint2(0.0f, 0.0f);
    pkTUVs[1] = NiPoint2(0.0f, 1.0f);
    pkTUVs[2] = NiPoint2(1.0f, 1.0f);
    pkTUVs[3] = NiPoint2(1.0f, 0.0f);
    pkPts = new NiPoint2[4];
    pkPts[0] = NiPoint2(-5.0f, -5.0f);
    pkPts[1] = NiPoint2(-5.0f,  5.0f);
    pkPts[2] = NiPoint2( 5.0f,  5.0f);
    pkPts[3] = NiPoint2( 5.0f, -5.0f);
    m_aspStickIcon[0] = new NiScreenGeometry(new NiScreenGeometryData);
    m_aspStickIcon[0]->SetName("StickIcon0");
    m_aspStickIcon[0]->SetPixelAccurate(true);
    m_aspStickIcon[0]->AddScreenElement(4, pkPts, 0, pkTUVs, 1);

    pkTUVs = new NiPoint2[4];
    pkTUVs[0] = NiPoint2(0.0f, 0.0f);
    pkTUVs[1] = NiPoint2(0.0f, 1.0f);
    pkTUVs[2] = NiPoint2(1.0f, 1.0f);
    pkTUVs[3] = NiPoint2(1.0f, 0.0f);
    pkPts = new NiPoint2[4];
    pkPts[0] = NiPoint2(-5.0f, -5.0f);
    pkPts[1] = NiPoint2(-5.0f,  5.0f);
    pkPts[2] = NiPoint2( 5.0f,  5.0f);
    pkPts[3] = NiPoint2( 5.0f, -5.0f);
    m_aspStickIcon[1] = new NiScreenGeometry(new NiScreenGeometryData);
    m_aspStickIcon[1]->SetName("StickIcon1");
    m_aspStickIcon[1]->SetPixelAccurate(true);
    m_aspStickIcon[1]->AddScreenElement(4, pkPts, 0, pkTUVs, 1);

    m_aspStickIcon[0]->AttachProperty(pkTextIcon);
    m_aspStickIcon[0]->AttachProperty(pkAlphaProperty);
    m_aspStickIcon[0]->UpdateGeometryData();
    m_aspStickIcon[0]->SetTranslate(
        (float)(m_iPosX + LEFT_STICK_POS_X), 
        (float)(m_iPosY + LEFT_STICK_POS_Y), 0.5f);
    m_aspStickIcon[1]->AttachProperty(pkTextIcon);
    m_aspStickIcon[1]->AttachProperty(pkAlphaProperty);
    m_aspStickIcon[1]->UpdateGeometryData();
    m_aspStickIcon[1]->SetTranslate(
        (float)(m_iPosX + RIGHT_STICK_POS_X), 
        (float)(m_iPosY + RIGHT_STICK_POS_Y), 0.5f);

    return true;
}
//---------------------------------------------------------------------------
