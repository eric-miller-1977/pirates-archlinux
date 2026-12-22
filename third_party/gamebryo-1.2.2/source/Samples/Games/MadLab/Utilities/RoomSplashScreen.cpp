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
#include "RoomSplashScreen.h"
#include "MadLab.h"

#include <NiSourceTexture.h>
#include <NiApplication.h>

//---------------------------------------------------------------------------
// Image0 is the small pre-load splash screen. This image will appear in the
// lower left corner of the screen. Image1 is the large loading screen, and
// will appear in the center of the screen.
//---------------------------------------------------------------------------
bool RoomSplashScreen::DetermineImagePosition(int iImage, 
    NiTexture* pkTexture, unsigned int uiBackBuffW, unsigned int uiBackBuffH, 
    unsigned int& uiWidth, unsigned int& uiHeight,
    unsigned int& uiLeft, unsigned int& uiTop)
{
    if (!pkTexture)
        return false;

    uiWidth = pkTexture->GetWidth();
    uiHeight = pkTexture->GetHeight();
    uiLeft = (uiBackBuffW - uiWidth) / 2;
    uiTop = (uiBackBuffH - uiHeight) / 2;

    if (iImage == 0)
    {
        // Image 0 (notify screen) is in the lower left, and is
        // smaller than the Loading screen...
        uiLeft = 32;
        uiTop = uiHeight - uiWidth - 32;
    }
    else
    {
        // Image 1 (loading screen) is in the center.
        uiLeft = (uiBackBuffW - uiWidth) / 2;
        uiTop = (uiBackBuffH - uiHeight) / 2;
    }

    return true;
}
//---------------------------------------------------------------------------
