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

#ifndef GAMEPADIMMEDIATEINFOSUBSCREEN_H
#define GAMEPADIMMEDIATEINFOSUBSCREEN_H

#include "ControllerInfoSubScreen.h"

class GamePadImmediateInfoSubScreen : public ControllerInfoSubScreen
{
protected:
    GamePadImmediateInfoSubScreen();

public:
    virtual ~GamePadImmediateInfoSubScreen();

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
    bool CreateScreenGeometry();

    enum Strings
    {
        GPI_STRING_LABEL = 0,
        GPI_STRING_TYPE,
        GPI_STRING_STATUS,
        GPI_STRING_LEFT_HORZ,
        GPI_STRING_LEFT_VERT,
        GPI_STRING_RIGHT_HORZ,
        GPI_STRING_RIGHT_VERT,
        // These are in the same order as the GamePad.
        // This will make things easier in the update.
        GPI_STRING_LUP,
        GPI_STRING_LDOWN,
        GPI_STRING_LLEFT,
        GPI_STRING_LRIGHT,
        GPI_STRING_L1,
        GPI_STRING_L2,
        GPI_STRING_R1,
        GPI_STRING_R2,
        GPI_STRING_RUP,
        GPI_STRING_RDOWN,
        GPI_STRING_RLEFT,
        GPI_STRING_RRIGHT,
        GPI_STRING_A,
        GPI_STRING_B,
        GPI_STRING_START,
        GPI_STRING_SELECT,
        //
        GPI_STRING_COUNT
    };

    enum StaticStringPosition
    {
        STATIC_LABEL_X      = 140,
        STATIC_LABEL_Y      = 0,
        STATIC_TYPE_X       = 140,
        STATIC_TYPE_Y       = 20,
        STATIC_STATUS_X     = 140,
        STATIC_STATUS_Y     = 40,
        STATIC_LEFT_HORZ_X  = 0,
        STATIC_LEFT_HORZ_Y  = 70,
        STATIC_LEFT_VERT_X  = 65,
        STATIC_LEFT_VERT_Y  = 70,
        STATIC_RIGHT_HORZ_X = 140,
        STATIC_RIGHT_HORZ_Y = 70,
        STATIC_RIGHT_VERT_X = 205,
        STATIC_RIGHT_VERT_Y = 70,
        STATIC_LUP_X        = 0,
        STATIC_LUP_Y        = 90,
        STATIC_LDOWN_X      = 0,
        STATIC_LDOWN_Y      = 110,
        STATIC_LLEFT_X      = 0,
        STATIC_LLEFT_Y      = 130,
        STATIC_LRIGHT_X     = 0,
        STATIC_LRIGHT_Y     = 150,
        STATIC_L1_X         = 65,
        STATIC_L1_Y         = 90,
        STATIC_L2_X         = 65,
        STATIC_L2_Y         = 110,
        STATIC_R1_X         = 140,
        STATIC_R1_Y         = 90,
        STATIC_R2_X         = 140,
        STATIC_R2_Y         = 110,
        STATIC_RUP_X        = 205,
        STATIC_RUP_Y        = 90,
        STATIC_RDOWN_X      = 205,
        STATIC_RDOWN_Y      = 110,
        STATIC_RLEFT_X      = 205,
        STATIC_RLEFT_Y      = 130,
        STATIC_RRIGHT_X     = 205,
        STATIC_RRIGHT_Y     = 150,
        STATIC_A_X          = 65,
        STATIC_A_Y          = 130,
        STATIC_B_X          = 65,
        STATIC_B_Y          = 150,
        STATIC_START_X      = 140,
        STATIC_START_Y      = 130,
        STATIC_SELECT_X     = 140,
        STATIC_SELECT_Y     = 150
    };

    enum DynamicStringPosition
    {
        DYNAMIC_STATUS_X     = 140,
        DYNAMIC_STATUS_Y     = 40,
        DYNAMIC_LEFT_HORZ_X  = 22,
        DYNAMIC_LEFT_HORZ_Y  = 70,
        DYNAMIC_LEFT_VERT_X  = 82,
        DYNAMIC_LEFT_VERT_Y  = 70,
        DYNAMIC_RIGHT_HORZ_X = 162,
        DYNAMIC_RIGHT_HORZ_Y = 70,
        DYNAMIC_RIGHT_VERT_X = 227,
        DYNAMIC_RIGHT_VERT_Y = 70,
        DYNAMIC_LUP_X        = 22,
        DYNAMIC_LUP_Y        = 90,
        DYNAMIC_LDOWN_X      = 22,
        DYNAMIC_LDOWN_Y      = 110,
        DYNAMIC_LLEFT_X      = 22,
        DYNAMIC_LLEFT_Y      = 130,
        DYNAMIC_LRIGHT_X     = 22,
        DYNAMIC_LRIGHT_Y     = 150,
        DYNAMIC_L1_X         = 87,
        DYNAMIC_L1_Y         = 90,
        DYNAMIC_L2_X         = 87,
        DYNAMIC_L2_Y         = 110,
        DYNAMIC_R1_X         = 162,
        DYNAMIC_R1_Y         = 90,
        DYNAMIC_R2_X         = 162,
        DYNAMIC_R2_Y         = 110,
        DYNAMIC_RUP_X        = 227,
        DYNAMIC_RUP_Y        = 90,
        DYNAMIC_RDOWN_X      = 227,
        DYNAMIC_RDOWN_Y      = 110,
        DYNAMIC_RLEFT_X      = 227,
        DYNAMIC_RLEFT_Y      = 130,
        DYNAMIC_RRIGHT_X     = 227,
        DYNAMIC_RRIGHT_Y     = 150,
        DYNAMIC_A_X          = 87,
        DYNAMIC_A_Y          = 130,
        DYNAMIC_B_X          = 87,
        DYNAMIC_B_Y          = 150,
        DYNAMIC_START_X      = 162,
        DYNAMIC_START_Y      = 130,
        DYNAMIC_SELECT_X     = 162,
        DYNAMIC_SELECT_Y     = 150
    };

    enum StickPositions
    {
        LEFT_STICK_POS_X    = 30,
        LEFT_STICK_POS_Y    = 30,
        RIGHT_STICK_POS_X   = 240,
        RIGHT_STICK_POS_Y   = 30
    };

    NiScreenGeometryPtr m_aspStickBackground[2];
    NiScreenGeometryPtr m_aspStickIcon[2];

    NiInputGamePadPtr m_spGamePad;
};

NiSmartPointer(GamePadImmediateInfoSubScreen);

#include "GamePadImmediateInfoSubScreen.inl"

#endif  //#ifndef GAMEPADIMMEDIATEINFOSUBSCREEN_H
