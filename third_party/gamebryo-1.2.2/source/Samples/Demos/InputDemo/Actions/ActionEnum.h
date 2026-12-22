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

#ifndef ACTIONENUMS_H
#define ACTIONENUMS_H

//
namespace ActionEnum
{
    enum
    {
        // GamePad-specific actions
        ACTION_GP_BTN_START = 0,
        ACTION_GP_BTN_SELECT_WITH_R1,
        ACTION_GP_LEFT_H_RANGE_0, 
        ACTION_GP_LEFT_H_RANGE_1, 
        ACTION_GP_LEFT_V_RANGE_0, 
        ACTION_GP_LEFT_V_RANGE_1, 
        ACTION_GP_RIGHT_H_RANGE_0, 
        ACTION_GP_RIGHT_H_RANGE_1, 
        ACTION_GP_RIGHT_V_RANGE_0, 
        ACTION_GP_RIGHT_V_RANGE_1, 
        // Keyboard-specific actions
        ACTION_KB_ESCAPE,
        ACTION_KB_ENTER,
        ACTION_KB_S_WITH_LALT,
        // Mouse-specific actions
        ACTION_M_AXIS_X,
        ACTION_M_AXIS_Y,
        ACTION_M_AXIS_Z,
        ACTION_M_BUTTON_RIGHT,
        ACTION_M_BUTTON_MIDDLE_WITH_LEFT,
        ACTION_M_BUTTON_LEFT_WITH_LCTRL,
        // Generic 'cross-device' actions
        // These will be mapped to multiple inputs
        ACTION_CROSS_DEVICE_0,
        ACTION_CROSS_DEVICE_1,
        // Device-specific actions
        // These will be mapped just to the device in their
        // respective ports (ACTION_DEVSPECIFIC_<PORT>
        ACTION_DEVICE_SPECIFIC_0,
        ACTION_DEVICE_SPECIFIC_1,
        ACTION_DEVICE_SPECIFIC_2,
        ACTION_DEVICE_SPECIFIC_3
    };
}

#endif  //#ifndef ACTIONENUMS_H
