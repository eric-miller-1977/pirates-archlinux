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
// LogoSplashScreen inline functions
//---------------------------------------------------------------------------
inline LogoSplashScreen::LogoSplashScreen() : SplashScreen()
{
    m_aspImages.SetSize(1);
}
//---------------------------------------------------------------------------
inline LogoSplashScreen::~LogoSplashScreen()
{
    Shutdown();
}
//---------------------------------------------------------------------------
inline SplashScreen* LogoSplashScreen::Create(NiRenderer* pkRenderer)
{
    LogoSplashScreen* pkLogoSplashScreen = new LogoSplashScreen();
    if (pkLogoSplashScreen)
    {
        if (pkLogoSplashScreen->Initialize(pkRenderer) == false)
        {
            delete pkLogoSplashScreen;
            pkLogoSplashScreen = 0;
        }
    }

    return (SplashScreen*)pkLogoSplashScreen;
}
//---------------------------------------------------------------------------
