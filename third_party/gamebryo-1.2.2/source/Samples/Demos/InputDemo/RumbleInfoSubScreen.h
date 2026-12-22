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

#ifndef RUMBLEINFOSUBSCREEN_H
#define RUMBLEINFOSUBSCREEN_H

#include "ControllerInfoSubScreen.h"

//
// The RumbleInfoSubScreen displays the rumble information for a given
// device.
//
class RumbleInfoSubScreen : public ControllerInfoSubScreen
{
protected:
    RumbleInfoSubScreen();

public:
    virtual ~RumbleInfoSubScreen();

    static ControllerInfoSubScreen* Create(int iPosX, int iPosY, 
        NiInputGamePad* pkGamePad, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual bool Initialize(int iPosX, int iPosY, 
        NiInputDevice* pkInputDevice, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual NiInputDevice* GetInputDevice();

    virtual void SetActive(bool bActive);

    virtual void Render(NiRenderer* pkRenderer);
    virtual void Update(float fTime);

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
        STRING_VALUE_PRIMARY,
        STRING_VALUE_SECONDARY,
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
        DYNAMIC_STATUS_X            = 140,
        DYNAMIC_STATUS_Y            = 40,
        DYNAMIC_VALUE_PRIMARY_X     = 20,
        DYNAMIC_VALUE_PRIMARY_Y     = 140,
        DYNAMIC_VALUE_SECONDARY_X   = 20,
        DYNAMIC_VALUE_SECONDARY_Y   = 160
    };

    NiInputGamePadPtr m_spGamePad;
    float m_fPrimary;
    float m_fSecondary;
};

NiSmartPointer(RumbleInfoSubScreen);

#include "RumbleInfoSubScreen.inl"

#endif  //#ifndef RUMBLEINFOSUBSCREEN_H
