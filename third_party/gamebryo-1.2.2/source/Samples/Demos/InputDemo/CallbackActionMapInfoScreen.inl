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
// CallbackActionMapInfoScreen inline functions
//---------------------------------------------------------------------------
inline CallbackActionMapInfoScreen::CallbackActionMapInfoScreen() :
    InfoScreen()
{
}
//---------------------------------------------------------------------------
inline CallbackActionMapInfoScreen::~CallbackActionMapInfoScreen()
{
}
//---------------------------------------------------------------------------
inline InfoScreen* CallbackActionMapInfoScreen::Create(
    NiInputSystem* pkInputSystem, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    CallbackActionMapInfoScreen* pkCallbackActionMapScreen = 
        new CallbackActionMapInfoScreen();
    if (pkCallbackActionMapScreen)
    {
        if (!pkCallbackActionMapScreen->Initialize(pkInputSystem, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkCallbackActionMapScreen;
            pkCallbackActionMapScreen = 0;
        }
    }

    return pkCallbackActionMapScreen;
}
//---------------------------------------------------------------------------
