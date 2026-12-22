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
// SplashScreen inline functions
//---------------------------------------------------------------------------
inline RoomSplashScreen::RoomSplashScreen() : SplashScreen()
{
    m_aspImages.SetSize(2);
}
//---------------------------------------------------------------------------
inline RoomSplashScreen::~RoomSplashScreen()
{
    Shutdown();
}
//---------------------------------------------------------------------------
inline SplashScreen* RoomSplashScreen::Create(NiRenderer* pkRenderer)
{
    RoomSplashScreen* pkSplashScreen = new RoomSplashScreen();
    if (pkSplashScreen)
    {
        if (pkSplashScreen->Initialize(pkRenderer) == false)
        {
            delete pkSplashScreen;
            pkSplashScreen = 0;
        }
    }

    return (SplashScreen*)pkSplashScreen;
}
//---------------------------------------------------------------------------
