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
// ActionMapModeInfoSubScreen inline functions
//---------------------------------------------------------------------------
inline ActionMapModeInfoSubScreen::ActionMapModeInfoSubScreen() :
    ControllerInfoSubScreen()
{
}
//---------------------------------------------------------------------------
inline ActionMapModeInfoSubScreen::~ActionMapModeInfoSubScreen()
{
    m_spInputDevice = 0;
}
//---------------------------------------------------------------------------
inline ControllerInfoSubScreen* ActionMapModeInfoSubScreen::Create(
    int iPosX, int iPosY, NiInputDevice* pkInputDevice, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    ActionMapModeInfoSubScreen* pkSubScreen = 
        new ActionMapModeInfoSubScreen();
    if (pkSubScreen)
    {
        if (!pkSubScreen->Initialize(iPosX, iPosY, pkInputDevice, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkSubScreen;
            pkSubScreen = 0;
        }
    }

    return pkSubScreen;
}
//---------------------------------------------------------------------------
inline NiInputDevice* ActionMapModeInfoSubScreen::GetInputDevice()
{
    return m_spInputDevice;
}
//---------------------------------------------------------------------------
