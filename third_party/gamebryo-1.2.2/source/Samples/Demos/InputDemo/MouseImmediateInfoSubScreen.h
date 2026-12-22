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

#ifndef MOUSEIMMEDIATEINFOSUBSCREEN_H
#define MOUSEIMMEDIATEINFOSUBSCREEN_H

#include "ControllerInfoSubScreen.h"

class MouseImmediateInfoSubScreen : public ControllerInfoSubScreen
{
protected:
    MouseImmediateInfoSubScreen();

public:
    virtual ~MouseImmediateInfoSubScreen();

    static ControllerInfoSubScreen* Create(int iPosX, int iPosY, 
        NiInputMouse* pkMouse, NiFont* pkFont, 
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

    enum String
    {
        MI_STRING_LABEL = 0,
        MI_STRING_TYPE,
        MI_STRING_STATUS,
        MI_STRING_AXIS_X,
        MI_STRING_AXIS_Y,
        MI_STRING_AXIS_Z,
        MI_STRING_LEFT,
        MI_STRING_RIGHT,
        MI_STRING_MIDDLE,
        MI_STRING_X1,
        MI_STRING_X2,
        MI_STRING_X3,
        MI_STRING_X4,
        MI_STRING_X5,
        //
        MI_STRING_COUNT
    };

    enum StaticStringPosition
    {
        STATIC_LABEL_X      = 140,
        STATIC_LABEL_Y      = 0,
        STATIC_TYPE_X       = 140,
        STATIC_TYPE_Y       = 20,
        STATIC_AXIS_X_X     = 0, 
        STATIC_AXIS_X_Y     = 50, 
        STATIC_AXIS_Y_X     = 50, 
        STATIC_AXIS_Y_Y     = 50, 
        STATIC_AXIS_Z_X     = 100, 
        STATIC_AXIS_Z_Y     = 50, 
        STATIC_LEFT_X       = 0, 
        STATIC_LEFT_Y       = 70, 
        STATIC_RIGHT_X      = 40, 
        STATIC_RIGHT_Y      = 70, 
        STATIC_MIDDLE_X     = 80, 
        STATIC_MIDDLE_Y     = 70, 
        STATIC_X1_X         = 0, 
        STATIC_X1_Y         = 90, 
        STATIC_X2_X         = 40, 
        STATIC_X2_Y         = 90, 
        STATIC_X3_X         = 80, 
        STATIC_X3_Y         = 90, 
        STATIC_X4_X         = 120, 
        STATIC_X4_Y         = 90, 
        STATIC_X5_X         = 160, 
        STATIC_X5_Y         = 90
    };

    enum DynamicStringPosition
    {
        DYNAMIC_STATUS_X     = 140,
        DYNAMIC_STATUS_Y     = 40,
        DYNAMIC_AXIS_X_X     = 20, 
        DYNAMIC_AXIS_X_Y     = 50, 
        DYNAMIC_AXIS_Y_X     = 70, 
        DYNAMIC_AXIS_Y_Y     = 50, 
        DYNAMIC_AXIS_Z_X     = 120, 
        DYNAMIC_AXIS_Z_Y     = 50, 
        DYNAMIC_LEFT_X       = 25, 
        DYNAMIC_LEFT_Y       = 70, 
        DYNAMIC_RIGHT_X      = 65, 
        DYNAMIC_RIGHT_Y      = 70, 
        DYNAMIC_MIDDLE_X     = 105, 
        DYNAMIC_MIDDLE_Y     = 70, 
        DYNAMIC_X1_X         = 25, 
        DYNAMIC_X1_Y         = 90, 
        DYNAMIC_X2_X         = 65, 
        DYNAMIC_X2_Y         = 90, 
        DYNAMIC_X3_X         = 105, 
        DYNAMIC_X3_Y         = 90, 
        DYNAMIC_X4_X         = 145, 
        DYNAMIC_X4_Y         = 90, 
        DYNAMIC_X5_X         = 185, 
        DYNAMIC_X5_Y         = 90
    };

    NiInputMousePtr m_spMouse;
};

NiSmartPointer(MouseImmediateInfoSubScreen);

#include "MouseImmediateInfoSubScreen.inl"

#endif  //#ifndef MOUSEIMMEDIATEINFOSUBSCREEN_H
