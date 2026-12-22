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
inline SplashScreen::SplashScreen() :
    m_bInitialized(0),
    m_spScreenTexture(0),
    m_iCurrImage(-1)
{
    m_aspImages.RemoveAll();
}
//---------------------------------------------------------------------------
inline SplashScreen::~SplashScreen()
{
    Shutdown();
}
//---------------------------------------------------------------------------
inline SplashScreen* SplashScreen::Create(NiRenderer* pkRenderer)
{
    SplashScreen* pkSplashScreen = new SplashScreen();
    if (pkSplashScreen)
    {
        if (pkSplashScreen->Initialize(pkRenderer) == false)
        {
            delete pkSplashScreen;
            pkSplashScreen = 0;
        }
    }

    return pkSplashScreen;
}
//---------------------------------------------------------------------------
inline bool SplashScreen::IsInitialized(void)
{
    return m_bInitialized;
}
//---------------------------------------------------------------------------
inline int SplashScreen::GetCurrentImage(void)
{
    return m_iCurrImage;
}
//---------------------------------------------------------------------------
inline NiScreenTexture* SplashScreen::GetScreenTexture(void)
{
    return m_spScreenTexture;
}
//---------------------------------------------------------------------------
