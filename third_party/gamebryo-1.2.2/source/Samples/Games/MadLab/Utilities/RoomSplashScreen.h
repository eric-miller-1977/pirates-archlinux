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
#ifndef ROOMSPLASHSCREEN_H
#define ROOMSPLASHSCREEN_H

#include "SplashScreen.h"

// 
class RoomSplashScreen : public SplashScreen
{
protected:
    RoomSplashScreen();
public:
    virtual ~RoomSplashScreen();

    static SplashScreen* Create(NiRenderer* pkRenderer);

    virtual bool DetermineImagePosition(int iImage, NiTexture* pkTexture,
        unsigned int uiBackBuffW, unsigned int uiBackBuffH, 
        unsigned int& uiWidth, unsigned int& uiHeight,
        unsigned int& uiLeft, unsigned int& uiTop);

protected:
};

#include "RoomSplashScreen.inl"

#endif  //ROOMSPLASHSCREEN_H
