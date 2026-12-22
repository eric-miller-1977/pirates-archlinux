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
//---------------------------------------------------------------------------
// GamePadImmedaiteInfoSubScreen inline functions
//---------------------------------------------------------------------------
inline GamePadImmediateInfoSubScreen::GamePadImmediateInfoSubScreen() :
    ControllerInfoSubScreen()
{
}
//---------------------------------------------------------------------------
inline GamePadImmediateInfoSubScreen::~GamePadImmediateInfoSubScreen()
{
    m_aspStickBackground[0] = 0;
    m_aspStickBackground[1] = 0;
    m_aspStickIcon[0] = 0;
    m_aspStickIcon[1] = 0;
    m_spGamePad = 0;
}
//---------------------------------------------------------------------------
inline ControllerInfoSubScreen* GamePadImmediateInfoSubScreen::Create(
    int iPosX, int iPosY, NiInputGamePad* pkGamePad, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    GamePadImmediateInfoSubScreen* pkSubScreen = 
        new GamePadImmediateInfoSubScreen();
    if (pkSubScreen)
    {
        if (!pkSubScreen->Initialize(iPosX, iPosY, pkGamePad, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkSubScreen;
            pkSubScreen = 0;
        }
    }

    return pkSubScreen;
}
//---------------------------------------------------------------------------
inline NiInputDevice* GamePadImmediateInfoSubScreen::GetInputDevice()
{
    return m_spGamePad;
}
//---------------------------------------------------------------------------
