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

#ifndef ACTIONMAPMODEINFOSUBSCREEN_H
#define ACTIONMAPMODEINFOSUBSCREEN_H

#include "ControllerInfoSubScreen.h"

class ActionMapModeInfoSubScreen : public ControllerInfoSubScreen
{
protected:
    ActionMapModeInfoSubScreen();

public:
    virtual ~ActionMapModeInfoSubScreen();

    static ControllerInfoSubScreen* Create(int iPosX, int iPosY, 
        NiInputDevice* pkInputDevice, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual bool Initialize(int iPosX, int iPosY, 
        NiInputDevice* pkInputDevice, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual NiInputDevice* GetInputDevice();

    virtual void SetActive(bool bActive);

    // This will be called by the ActionMapModeInfoScreen when
    // processing actions.
    virtual void AddString(const char* pacString);
    virtual void ClearStrings();

protected:
    virtual bool CreateStaticStrings();
    virtual bool CreateDynamicStrings();
    virtual bool UpdateDynamicStrings(float fTime);

    enum Strings
    {
        STRING_LABEL = 0,
        STRING_TYPE,
        STRING_STATUS,
        STRING_DIRECTIONS,
        STRING_0,
        STRING_1,
        STRING_2,
        STRING_3,
        STRING_4,
        STRING_5,
        //
        STRING_COUNT
    };

    enum StaticStringPosition
    {
        STATIC_LABEL_X              = 140,
        STATIC_LABEL_Y              = 0,
        STATIC_TYPE_X               = 140,
        STATIC_TYPE_Y               = 20,
        STATIC_DIRECTIONS_X         = 140, 
        STATIC_DIRECTIONS_Y         = 60
    };

    enum DynamicStringPosition
    {
        DYNAMIC_STATUS_X    = 140,
        DYNAMIC_STATUS_Y    = 40,
        // Descending order - to have them 'scroll' up
        DYNAMIC_0_X         = 20, 
        DYNAMIC_0_Y         = 180, 
        DYNAMIC_1_X         = 20, 
        DYNAMIC_1_Y         = 160, 
        DYNAMIC_2_X         = 20, 
        DYNAMIC_2_Y         = 140, 
        DYNAMIC_3_X         = 20, 
        DYNAMIC_3_Y         = 120, 
        DYNAMIC_4_X         = 20, 
        DYNAMIC_4_Y         = 100, 
        DYNAMIC_5_X         = 20, 
        DYNAMIC_5_Y         = 80
    };

    NiInputDevicePtr m_spInputDevice;
};

NiSmartPointer(ActionMapModeInfoSubScreen);

#include "ActionMapModeInfoSubScreen.inl"

#endif  //#ifndef ACTIONMAPMODEINFOSUBSCREEN_H
