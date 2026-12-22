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
#include "LogoSplashScreen.h"
#include "MadLab.h"

#include <NiSourceTexture.h>
#include <NiApplication.h>

//---------------------------------------------------------------------------
// In the case of the logo splash, we know what the image file is. So, we can
// streamline the Initialize function to actually load the image directly.
//---------------------------------------------------------------------------
bool LogoSplashScreen::Initialize(NiRenderer* pkRenderer)
{
    // We need to clear out any existing textures, just to be safe...
    Shutdown();

    if (!SplashScreen::Initialize(pkRenderer))
        return false;

    // Reset this flag, in case we fail in our specific initialization
    m_bInitialized = false;

    // Create the logo image...
    if (!SetImage(0, "NDL.TGA"))
        return false;

    // Set the current image...
    if (!SetCurrentImage(0))
        return false;

    m_bInitialized = true;
    
    return true;
}
//---------------------------------------------------------------------------
// The Logo appears in the lower right corner of the screen.
//---------------------------------------------------------------------------
bool LogoSplashScreen::DetermineImagePosition(int iImage, 
    NiTexture* pkTexture, unsigned int uiBackBuffW, unsigned int uiBackBuffH, 
    unsigned int& uiWidth, unsigned int& uiHeight,
    unsigned int& uiLeft, unsigned int& uiTop)
{
    if (!pkTexture)
        return false;

    // The logo appears in the lower right-hand corner of the screen
    // Determine the proper position values...
    uiWidth = pkTexture->GetWidth();
    uiHeight = pkTexture->GetHeight();
#if defined(_XBOX)
    uiLeft = -42 - uiWidth;
    uiTop = -42 - uiHeight;
#else   //#if defined(_XBOX)
    uiLeft = -30 - uiWidth;
    uiTop = -30 - uiHeight;
#endif  //#if defined(_XBOX)

    return true;
}
//---------------------------------------------------------------------------
