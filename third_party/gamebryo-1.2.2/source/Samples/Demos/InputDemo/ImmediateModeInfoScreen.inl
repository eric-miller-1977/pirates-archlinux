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
// ImmediateModeInfoScreen inline functions
//---------------------------------------------------------------------------
inline ImmediateModeInfoScreen::ImmediateModeInfoScreen() :
    InfoScreen()
{
}
//---------------------------------------------------------------------------
inline ImmediateModeInfoScreen::~ImmediateModeInfoScreen()
{
}
//---------------------------------------------------------------------------
inline InfoScreen* ImmediateModeInfoScreen::Create(
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    ImmediateModeInfoScreen* pkImmediateScreen = 
        new ImmediateModeInfoScreen();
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
