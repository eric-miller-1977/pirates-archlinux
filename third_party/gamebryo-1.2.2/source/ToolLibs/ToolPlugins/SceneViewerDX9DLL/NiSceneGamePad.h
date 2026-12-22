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

#ifndef NISCENEGAMEPAD_H
#define NISCENEGAMEPAD_H

#include "NiRTLib.h"
#include "NiDevice.h"
#include <NiUniversalTypes.h>

class NiSceneGamePad : public NiDevice
{
public:
    // Buttons
    enum Button
    {
        GPAD_BUTTON_NONE    =  -1, 
        GPAD_BUTTON_LUP     =  0, 
        GPAD_BUTTON_LDOWN, 
        GPAD_BUTTON_LLEFT, 
        GPAD_BUTTON_LRIGHT, 
        GPAD_BUTTON_L1, 
        GPAD_BUTTON_L2, 
        GPAD_BUTTON_R1, 
        GPAD_BUTTON_R2, 
        GPAD_BUTTON_RUP, 
        GPAD_BUTTON_RDOWN, 
        GPAD_BUTTON_RLEFT, 
        GPAD_BUTTON_RRIGHT, 
        GPAD_BUTTON_A, 
        GPAD_BUTTON_B, 
        GPAD_BUTTON_START, 
        GPAD_BUTTON_SELECT, 
        GPAD_BUTTON_ENDOFLIST
    };

    //  Button Press Types
    //  SingleShot - only report the first press, ignoring until release
    //  Continuous - report if the button is pressed every process call
    enum PressType
    {
        GPAD_BPRESS_SINGLESHOT = 0, 
        GPAD_BPRESS_CONTINUOUS
    };

    //  AnalogStick - which analog control - up to four currently.
    enum AnalogStick
    {
        GPAD_ANALOG_NONE    = -1, 
        GPAD_ANALOG_ONE     =  0, 
        GPAD_ANALOG_TWO, 
        GPAD_ANALOG_THREE, 
        GPAD_ANALOG_FOUR, 
        GPAD_ANALOG_ALL
    };

    //  AnalogDirection - which axis of interest
    enum AnalogDirection
    {
        GPAD_ANALOG_DIR_NONE    = 0, 
        GPAD_ANALOG_DIR_HORZ    = 1, 
        GPAD_ANALOG_DIR_VERT, 
        GPAD_ANALOG_DIR_BOTH
    };

    enum AnalogValue
    {
        ANALOG_VALUE_LOW = 0, 
        ANALOG_VALUE_NONE = 128, 
        ANALOG_VALUE_HIGH = 255
    };

    // NDL reserves modifiers in the lower 16 bits - an application can
    // add its own modifiers in the upper 16 bits
    enum Modifiers
    { 
        GMOD_NONE   = 0x00000000, 
        GMOD_LUP    = 0x00000001, 
        GMOD_LDOWN  = 0x00000002, 
        GMOD_LLEFT  = 0x00000004, 
        GMOD_LRIGHT = 0x00000008, 
        GMOD_L1     = 0x00000010, 
        GMOD_L2     = 0x00000020, 
        GMOD_R1     = 0x00000040, 
        GMOD_R2     = 0x00000080, 
        GMOD_RUP    = 0x00000100, 
        GMOD_RDOWN  = 0x00000200, 
        GMOD_RLEFT  = 0x00000400, 
        GMOD_RRIGHT = 0x00000800, 
        GMOD_A      = 0x00001000, 
        GMOD_B      = 0x00002000, 
        GMOD_START  = 0x00004000, 
        GMOD_SELECT = 0x00008000
    };

    // construction
    NiSceneGamePad( NiInstanceRef kInstanceRef, 
                    NiWindowRef kWindowRef ,
                    unsigned int uiPort = 0, 
                    unsigned int uiSlot = 0, 
                    bool bUseDirectInput = false, 
                    unsigned int uiNumButtons = 16, 
                    unsigned int uiNumAnalog = 2);
    // destruction
    ~NiSceneGamePad();

    // open (initialize) the control pad
    bool Open( NiInstanceRef kInstanceRef, NiWindowRef kWindowRef );
    
    // Allows user to set range and deadzone
    // Returns a button, stick, and axis count
    // Useful in DirectInput
    bool Open(  NiInstanceRef kInstanceRef, 
                NiWindowRef kWindowRef ,
                unsigned char ucMinValue,     // min value for analog axis
                unsigned char ucMaxValue,       // max value for analog axis
                unsigned char ucPercentDeadzone,//  0 - 100, percentage dead zone
                unsigned int& uiButtonCount,    // returns button count
                unsigned int& uiJoyStickCount,  // returns stick count
                unsigned int& uiAxisCount);     // returns (analog) axis count

    // close the control pad
    bool Close();
    bool IsOpen();
    
    // Set press type for a single button
    PressType SetButtonPressType(Button eButton, PressType m_eType);
    // Set press type for a range of buttons
    void SetButtonPressType(PressType m_eType, Button eButtonStart, 
        unsigned int uiNumButtons);
              
    // Query state of gamepad
    bool ButtonIsDown(Button eButton, long* plModifiers = NULL);

    bool StickHasMoved(AnalogStick m_eStick, int& iX, int& iY);
    DeviceState GetDeviceStateForStick(AnalogStick m_eStick);
    void GetPreviousStickValue(AnalogStick m_eStick, unsigned char& ucHorz, 
        unsigned char& ucVert);
    
    void UpdateDevice();

    //  Check to see if control is analog
    bool IsAnalog();
    
    // Query state of the given analog stick
    // Note that the sticks will have a range from 0 to 255, with 127
    //   representing the center
    bool PollAnalogStick(AnalogStick m_eStick, unsigned char& ucHorz, 
        unsigned char& ucVert);

    unsigned int GetAnalogStickCount() { return m_uiNumAnalog;}

    // Get the current values for the axisMin, axisMax, and deadzone
    static unsigned char GetDeadZone() { return ms_ucDeadzone;};
    static unsigned char GetDeadZonePercentage() 
        { return ms_ucPercentageDeadzone;};
    static unsigned char GetAxisMinimum() { return ms_ucAxisMin;};
    static unsigned char GetAxisMaximum() { return ms_ucAxisMax;};
    
    // *** begin NDL internal use only ***
    
    // Keep track of state of gamepad
    void RecordButtonPress(Button eButton);
    void RecordButtonRelease(Button eButton);

    // create NI modifiers from platform-specific modifiers
    long GetModifiers();

    // Process
    //  Call this function (at least) once every frame to read the input
    void Process(NiInstanceRef kInstanceRef, NiWindowRef kWindowRef,
        float fTime);

    // *** end NDL internal use only ***

protected:
    class PadButton
    {
    public:
        //  Constructor/Destructor
        PadButton(unsigned int uiNiButtonMask, 
            PressType ePress = GPAD_BPRESS_SINGLESHOT);

        PressType GetPressType();
        void SetPressType(PressType ePress);
        long GetModifiers();
        bool RemoveModifiers(long m_lModifiers);
        bool IsPressed(long& m_lModifiers);

        PressType SetButtonPressed(long m_lModifiers);
        void SetButtonRelease();
    protected:
        PressType m_ePressType;         // Type of button
        unsigned int m_uiNiButtonMask;  // NI button mask value
        bool m_bPressed;                // TRUE if pressed
        long m_lModifiers;              // Modifiers when initially pressed
    };

    //  ANALOG SUPPORT
    //  Applications are responsible for determining dead-zones, etc. 
    //  (This may be changed as more sample/tutorial applications are ported 
    //  over to the consoles!)
    
    class PadAnalog
    {
    public:
        PadAnalog();

        unsigned char GetHorValue();
        void SetHorValue(unsigned char ucVal);
        unsigned char GetVerValue();
        void SetVerValue(unsigned char ucVal);

    protected:
        unsigned char m_ucHorValue;
        unsigned char m_ucVerValue;
    };

    bool m_bIsOpen;
    // Transform from platform-dependent button code to NI button code
    unsigned int NiTranslateButtonCode(unsigned int uiInput);
    
    PadButton* GrabPadButton(Button eButton);
    PadAnalog* GrabPadAnalog(AnalogStick eAnalog);

    NiDevice::DeviceState m_aeStickDeviceState[GPAD_ANALOG_ALL];
    unsigned char m_aucPrevX[GPAD_ANALOG_ALL];
    unsigned char m_aucPrevY[GPAD_ANALOG_ALL];

    float m_fLastUpdate;

    unsigned int m_uiPort;          //  Port of gamepad
    unsigned int m_uiSlot;          //  Slot of gamepad

    unsigned int m_uiButton;        //  Button state (NI)
    long m_lModifier;               //  Current modifier state

    // state of GamePad buttons
    unsigned int m_uiNumButtons;
    PadButton** m_ppkNiPadButton;

    // state of Analog controls
    unsigned int m_uiNumAnalog;
    PadAnalog** m_ppkNiPadAnalog;

    // useful numerics about the device and used for setting it by the user
    static unsigned char ms_ucAxisMin;
    static unsigned char ms_ucAxisMax;
    static unsigned char ms_ucDeadzone;
    static unsigned char ms_ucPercentageDeadzone;
};

#include "NiSceneGamePad.inl"

#endif // NISCENEGAMEPAD_H
