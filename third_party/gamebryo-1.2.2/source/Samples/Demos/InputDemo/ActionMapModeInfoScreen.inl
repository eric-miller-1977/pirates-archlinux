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
// ActionMapModeInfoScreen inline functions
//---------------------------------------------------------------------------
inline ActionMapModeInfoScreen::ActionMapModeInfoScreen() :
    InfoScreen()
{
}
//---------------------------------------------------------------------------
inline ActionMapModeInfoScreen::~ActionMapModeInfoScreen()
{
}
//---------------------------------------------------------------------------
inline InfoScreen* ActionMapModeInfoScreen::Create(
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    ActionMapModeInfoScreen* pkActionMapScreen = 
        new ActionMapModeInfoScreen();
    if (pkActionMapScreen)
    {
        if (!pkActionMapScreen->Initialize(pkInputSystem, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkActionMapScreen;
            pkActionMapScreen = 0;
        }
    }

    return pkActionMapScreen;
}
//---------------------------------------------------------------------------
