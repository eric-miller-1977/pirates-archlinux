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
// ExitAppInfoScreen inline functions
//---------------------------------------------------------------------------
inline ExitAppInfoScreen::ExitAppInfoScreen() :
    InfoScreen()
{
}
//---------------------------------------------------------------------------
inline ExitAppInfoScreen::~ExitAppInfoScreen()
{
}
//---------------------------------------------------------------------------
inline InfoScreen* ExitAppInfoScreen::Create(
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    ExitAppInfoScreen* pkImmediateScreen = 
        new ExitAppInfoScreen();
    if (pkImmediateScreen)
    {
        if (!pkImmediateScreen->Initialize(pkInputSystem, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkImmediateScreen;
            pkImmediateScreen = 0;
        }
    }

    return pkImmediateScreen;
}
//---------------------------------------------------------------------------
