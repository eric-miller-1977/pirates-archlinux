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
// RumbleInfoScreen inline functions
//---------------------------------------------------------------------------
inline RumbleInfoScreen::RumbleInfoScreen() :
    InfoScreen()
{
}
//---------------------------------------------------------------------------
inline RumbleInfoScreen::~RumbleInfoScreen()
{
}
//---------------------------------------------------------------------------
inline InfoScreen* RumbleInfoScreen::Create(
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    RumbleInfoScreen* pkRumbleScreen = new RumbleInfoScreen();
    if (pkRumbleScreen)
    {
        if (!pkRumbleScreen->Initialize(pkInputSystem, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkRumbleScreen;
            pkRumbleScreen = 0;
        }
    }

    return pkRumbleScreen;
}
//---------------------------------------------------------------------------
