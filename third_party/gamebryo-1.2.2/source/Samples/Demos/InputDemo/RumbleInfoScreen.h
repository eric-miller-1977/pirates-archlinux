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

#ifndef RUMBLEINFOSCREEN_H
#define RUMBLEINFOSCREEN_H

#include "InfoScreen.h"

// RumbleInfoScreen
// This screen displays information for using rumble via the input system.
//
class RumbleInfoScreen : public InfoScreen
{
protected:
    RumbleInfoScreen();

public:
    virtual ~RumbleInfoScreen();

    static InfoScreen* Create(NiInputSystem* pkInputSystem, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual bool Initialize(NiInputSystem* pkInputSystem, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

protected:
    virtual bool CreateKeyboardSubScreen(NiInputKeyboard* pkKeyboard);
    virtual bool CreateMouseSubScreen(NiInputMouse* pkMouse);
    virtual bool CreateGamePadSubScreen(NiInputGamePad* pkGamePad);
};

NiSmartPointer(RumbleInfoScreen);

#include "RumbleInfoScreen.inl"

#endif  //#ifndef RUMBLEINFOSCREEN_H
