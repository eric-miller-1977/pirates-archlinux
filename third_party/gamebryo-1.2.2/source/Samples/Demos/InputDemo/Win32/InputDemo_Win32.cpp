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

#include "InputDemo.h"

//---------------------------------------------------------------------------
NiInputSystem::CreateParams* InputDemo::GetInputCreationParameters()
{
    // Create and initialize parameters for the input system
    NiDI8InputSystem::DI8CreateParams* pkParams = 
        new NiDI8InputSystem::DI8CreateParams;
    assert(pkParams);

    pkParams->SetOwnerInstance(GetInstanceReference());
    pkParams->SetOwnerWindow(GetWindowReference());

    // Set the names to show for the controls in the DI config screen
    pkParams->SetControlMapName(NiDI8InputSystem::AXIS_0_H,
        "TEST: Stick 1 Horz");
    pkParams->SetControlMapName(NiDI8InputSystem::AXIS_0_V,
        "TEST: Stick 1 Vert");
    pkParams->SetControlMapName(NiDI8InputSystem::AXIS_1_H,
        "TEST: Stick 2 Horz");
    pkParams->SetControlMapName(NiDI8InputSystem::AXIS_1_V,
        "TEST: Stick 2 Vert");
    pkParams->SetControlMapName(NiDI8InputSystem::POV_DPAD,
        "TEST: D-Pad (LUP/DOWN/LEFT/RIGHT)");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_RUP,
        "TEST: R UP");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_RDOWN,
        "TEST: R DOWN");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_RLEFT,
        "TEST: R LEFT");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_RRIGHT,
        "TEST: R RIGHT");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_L1,
        "TEST: L1");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_R1,
        "TEST: R1");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_START,
        "TEST: START");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_SELECT,
        "TEST: SELECT");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_L2,
        "TEST: L2");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_R2,
        "TEST: R2");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_A,
        "TEST: A");
    pkParams->SetControlMapName(NiDI8InputSystem::BUTTON_B,
        "TEST: B");

    return pkParams;
}
//---------------------------------------------------------------------------
// {FC88628C-D016-4354-A6B9-EDDA20CBA285}
static const GUID s_kInputDemoGUID = { 0xfc88628c, 0xd016, 0x4354, 
    { 0xa6, 0xb9, 0xed, 0xda, 0x20, 0xcb, 0xa2, 0x85 } };
//---------------------------------------------------------------------------
NiActionMap* InputDemo::CreateNewActionMap(const char* pacName)
{
    // The Win32 version needs to pass in the guid
    return new NiActionMap(pacName, (void*)&s_kInputDemoGUID);
}
//---------------------------------------------------------------------------
