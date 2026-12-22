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

#ifndef INFOSCREEN_H
#define INFOSCREEN_H

#include "ControllerInfoSubScreen.h"

// InfoScreen represents a full screen of controller info screens.
//
class InfoScreen : public NiRefObject
{
protected:
    InfoScreen();

public:
    virtual ~InfoScreen();

    virtual bool Initialize(const char* pacLabel, 
        NiInputSystem* pkInputSystem, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual NiInputSystem* GetInputSystem() const;
    virtual NiScreenSpaceCamera* GetCamera() const;
    virtual NiFont* GetFont() const;

    virtual void SetActive(bool bActive);

    virtual void Render(NiRenderer* pkRenderer);
    virtual void Update(float fTime);

    ControllerInfoSubScreen* GetSubScreen(unsigned int uiPort);
    virtual bool HandleNewDevice(NiInputDevice* pkNewDevice);

protected:
    virtual bool CreateLabelString(const char* pacLabel);

    bool GetSubScreenPosition(unsigned int uiPort, int& iX, int& iY);
    virtual bool CreateInfoSubScreens();
    virtual bool CreateKeyboardSubScreen(NiInputKeyboard* pkKeyboard) = 0;
    virtual bool CreateMouseSubScreen(NiInputMouse* pkMouse) = 0;
    virtual bool CreateGamePadSubScreen(NiInputGamePad* pkGamePad) = 0;

    // Width and height of the screen
    unsigned int m_uiWidth;
    unsigned int m_uiHeight;
    // InputSystem
    NiInputSystemPtr m_spInputSystem;
    // Screen space camera used to render the screen
    NiScreenSpaceCameraPtr m_spScreenSpaceCamera;
    // Font to render strings in
    NiFontPtr m_spFont;
    // Label string
    NiColorA m_kColor;
    int m_iLabelPosX;
    int m_iLabelPosY;
    NiString2DPtr m_spLabel;
    int m_iLabel2PosX;
    int m_iLabel2PosY;
    NiString2DPtr m_spLabel2;
    // Info Screens
    ControllerInfoSubScreenPtr m_aspInfoScreens[4];
};

NiSmartPointer(InfoScreen);

#include "InfoScreen.inl"

#endif  //#ifndef INFOSCREEN_H
