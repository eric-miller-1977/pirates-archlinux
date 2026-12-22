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
#include <NiPS2InputSystem.h>

//---------------------------------------------------------------------------
NiInputSystem::CreateParams* InputDemo::GetInputCreationParameters()
{
    NiPS2InputSystem::PS2CreateParams* pkParams = 
        new NiPS2InputSystem::PS2CreateParams;

    return pkParams;
}
//---------------------------------------------------------------------------
NiActionMap* InputDemo::CreateNewActionMap(const char* pacName)
{
    // The Win32 version needs to pass in a guid... We don't.
    return new NiActionMap(pacName, 0);
}
//---------------------------------------------------------------------------
