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

#ifndef KEYBOARDIMMEDIATEINFOSUBSCREEN_H
#define KEYBOARDIMMEDIATEINFOSUBSCREEN_H

#include "ControllerInfoSubScreen.h"

class KeyboardImmediateInfoSubScreen : public ControllerInfoSubScreen
{
protected:
    KeyboardImmediateInfoSubScreen();

public:
    virtual ~KeyboardImmediateInfoSubScreen();

    static ControllerInfoSubScreen* Create(int iPosX, int iPosY, 
        NiInputKeyboard* pkKeyboard, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual bool Initialize(int iPosX, int iPosY, 
        NiInputDevice* pkInputDevice, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual NiInputDevice* GetInputDevice();

    virtual void SetActive(bool bActive);

protected:
    virtual bool CreateStaticStrings();
    virtual bool CreateDynamicStrings();
    virtual bool UpdateDynamicStrings(float fTime);

    virtual void AddStringToCurrentDynamicString(char* pacSrc);

    enum Strings
    {
        KI_STATIC_LABEL = 0,
        KI_STATIC_TYPE,
        KI_STRING_STATUS,
        KI_STRING_LINE_0,
        KI_STRING_LINE_1,
        KI_STRING_LINE_2,
        KI_STRING_LINE_3,
        KI_STRING_LINE_4,
        KI_STRING_LINE_5,
        KI_STRING_LINE_6,
        //
        KI_STRING_COUNT
    };

    enum StaticStringPosition
    {
        STATIC_LABEL_X      = 140,
        STATIC_LABEL_Y      = 0,
        STATIC_TYPE_X       = 140,
        STATIC_TYPE_Y       = 20
    };

    enum DynamicStringPosition
    {
        DYNAMIC_STATUS_X     = 140,
        DYNAMIC_STATUS_Y     = 40,
        DYNAMIC_LINE_0_X     = 0,
        DYNAMIC_LINE_0_Y     = 50,
        DYNAMIC_LINE_1_X     = 0,
        DYNAMIC_LINE_1_Y     = 70,
        DYNAMIC_LINE_2_X     = 0,
        DYNAMIC_LINE_2_Y     = 90,
        DYNAMIC_LINE_3_X     = 0,
        DYNAMIC_LINE_3_Y     = 110,
        DYNAMIC_LINE_4_X     = 0,
        DYNAMIC_LINE_4_Y     = 130,
        DYNAMIC_LINE_5_X     = 0,
        DYNAMIC_LINE_5_Y     = 150,
        DYNAMIC_LINE_6_X     = 0,
        DYNAMIC_LINE_6_Y     = 170
    };

    NiInputKeyboardPtr m_spKeyboard;
    int m_iCharWidth;
    unsigned int m_uiCurrString;
    char m_acTemp[100];
    int m_iCurrWidth;
};

NiSmartPointer(KeyboardImmediateInfoSubScreen);

#include "KeyboardImmediateInfoSubScreen.inl"

#endif  //#ifndef KEYBOARDIMMEDIATEINFOSUBSCREEN_H
