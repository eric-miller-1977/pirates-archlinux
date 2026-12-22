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

#ifndef NIINPUTPS2GAMEPAD_H
#define NIINPUTPS2GAMEPAD_H

#include "NiInputGamePad.h"
#include "NiInput_PS2.h"

class NIINPUT_ENTRY NiInputPS2GamePad : public NiInputGamePad
{
    NiDeclareRTTI;

public:
    virtual ~NiInputPS2GamePad();

    //
    virtual NiInputErr UpdateDevice();

    // rumble
    virtual unsigned int GetMotorCount() const;
    virtual unsigned int GetRumbleRange(unsigned int uiMotor) const;
    virtual void SetRumbleValue(unsigned int uiMotor, unsigned int uiValue,
        bool bCommit);
    virtual void GetRumbleValue(unsigned int uiMotor, unsigned int& uiValue)
        const;
    virtual void StartRumble();
    virtual void StopRumble(bool bQuickStop = false);

    // *** begin NDL internal use only ***
    void UpdateStatus();
    NiInputPS2GamePad(NiInputDevice::Description* pkDescription,
        int iStickRangeLow, int iStickRangeHigh);
    // *** end NDL internal use only ***

protected:
    static u_long128 ms_aauqPadDmaBuf[][scePadDmaBufferMax] 
        __attribute__((aligned(64)));

    enum BusyState
    {
        OPENED,
        REQUEST_MODE,
        REQUEST_PRESSURE_SENSITIVE,
        REQUEST_ACTUATOR,
        DONE_INIT
    };

    void SetErrorState();
    void UpdateBusyState();
    void InitActuatorData();
    void HandleDigitalButton(unsigned int uiState,
        unsigned int uiMask, Button eButton);
    void HandleAnalogButton(unsigned char ucValue, Button eButton);

    BusyState m_eBusyState;
    enum
    {
        MAX_ACTUATORS = 6
    };

    bool m_bAsync;
    bool m_bPressureSensitive;
    bool m_bAnalog;
    unsigned int m_uiActuators;
    unsigned char m_aucActuatorMax[MAX_ACTUATORS];
    unsigned char m_aucActuatorData[MAX_ACTUATORS];
};

NiSmartPointer(NiInputPS2GamePad);

#endif  // #ifndef NIINPUTPS2GAMEPAD_H
