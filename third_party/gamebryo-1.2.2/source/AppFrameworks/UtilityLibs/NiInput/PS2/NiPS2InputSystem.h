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

#ifndef NIPS2INPUTSYSTEM_H
#define NIPS2INPUTSYSTEM_H

#include "NiInputSystem.h"

class NIINPUT_ENTRY NiPS2InputSystem : public NiInputSystem
{
    NiDeclareRTTI;

public:
    // DirectInput Create Params
    class PS2CreateParams : public CreateParams
    {
        NiDeclareRTTI;
    public:
        PS2CreateParams();
        PS2CreateParams(NiRenderer* pkRenderer, 
            NiActionMap* pkActionMap = 0,
            unsigned int uiGamePads = MAX_GAMEPADS,
            int iRangeLow = 0, int iRangeHigh = 0);
    };

    // The constructor should NEVER be called by anyone but the
    // static NiInputSystem::Create function! It's public due to
    // the static function needing to access it.
    NiPS2InputSystem();

    virtual ~NiPS2InputSystem();

    // Gamepad - will attempt to open the gamepad at the given
    // port and slot
    virtual NiInputGamePad* OpenGamePad(unsigned int uiPort, 
        unsigned int uiSlot);

    // 
    virtual NiInputErr HandleDeviceChanges();
    virtual NiInputErr HandleRemovals();
    virtual NiInputErr HandleInsertions();

    // *** begin NDL internal use only ***
    //
    virtual NiInputErr Initialize(CreateParams* pkParams);
    virtual NiInputErr Shutdown();

    virtual NiInputErr EnumerateDevices();
    virtual NiInputErr CheckEnumerationStatus();
    // *** end NDL internal use only ***

protected:
    bool PS2DeviceInstanceToNiInputDescription(
        NiInputDevice::Description* pkNiDesc);
    virtual NiInputErr ConfigureDevices();
};

NiSmartPointer(NiPS2InputSystem);

#include "NiPS2InputSystem.inl"

#endif  //#ifndef NIPS2INPUTSYSTEM_H
