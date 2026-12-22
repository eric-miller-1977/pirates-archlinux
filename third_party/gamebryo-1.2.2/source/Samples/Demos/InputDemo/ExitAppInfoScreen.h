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

#ifndef EXITAPPINFOSCREEN_H
#define EXITAPPINFOSCREEN_H

#include "InfoScreen.h"

// ExitAppInfoScreen
// This screen gives the user a chance to exit the application.
//
class ExitAppInfoScreen : public InfoScreen
{
protected:
    ExitAppInfoScreen();

public:
    virtual ~ExitAppInfoScreen();

    static InfoScreen* Create(NiInputSystem* pkInputSystem, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual bool Initialize(NiInputSystem* pkInputSystem, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual void Render(NiRenderer* pkRenderer);

protected:
    virtual bool CreateKeyboardSubScreen(NiInputKeyboard* pkKeyboard);
    virtual bool CreateMouseSubScreen(NiInputMouse* pkMouse);
    virtual bool CreateGamePadSubScreen(NiInputGamePad* pkGamePad);

    NiString2DPtr m_spExitString;
    NiString2DPtr m_spExitString2;
};

NiSmartPointer(ExitAppInfoScreen);

#include "ExitAppInfoScreen.inl"

#endif  //#ifndef EXITAPPINFOSCREEN_H
