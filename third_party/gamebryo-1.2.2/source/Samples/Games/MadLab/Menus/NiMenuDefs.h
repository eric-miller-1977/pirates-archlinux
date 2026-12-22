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
//
// For lack of a cleaner place to put these 'defines'
#ifndef NIMENUDEFS_H
#define NIMENUDEFS_H

enum MenuCmd
{
    MENUCMD_CONTINUE    = 0,    // Continue processing menus
    MENUCMD_STOP,               // Stop processing menus
    MENUCMD_CLOSE,              // Close the menu
    MENUCMD_EXITAPP,            // Exit the application
    MENUCMD_TOGGLEFPS,          // Toggle the frame rate display
    MENUCMD_OPENROOMMENU,       // Open the room jump menu
    MENUCMD_ROOMJUMP,           // Jump to room
    MENUCMD_ERROR
};

enum NiMenuControlMode
{
    NIMENU_CONTROL_KEYBOARD = 0,
    NIMENU_CONTROL_GAMEPAD
};

#endif  //#ifndef NIMENUDEFS_H
