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
#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include <NiSmartPointer.h>
#include <NiTArray.h>
#include <NiSourceTexture.h>
#include <NiScreenTexture.h>
#include <NiRenderer.h>
#include <NiRefObject.h>

// 
class SplashScreen : public NiRefObject
{
protected:
    SplashScreen();
public:
    virtual ~SplashScreen();

    static SplashScreen* Create(NiRenderer* pkRenderer);

    virtual bool Initialize(NiRenderer* pkRenderer);
    virtual bool Shutdown(void);

    virtual int AddImage(char* pszImage);
    virtual bool SetImage(int iImage, char* pszImage);
    virtual void RemoveImage(int iImage);

    virtual bool SetCurrentImage(int iImage);
    virtual bool DetermineImagePosition(int iImage, NiTexture* pkTexture,
        unsigned int uiBackBuffW, unsigned int uiBackBuffH, 
        unsigned int& uiWidth, unsigned int& uiHeight,
        unsigned int& uiLeft, unsigned int& uiTop);

    bool IsInitialized(void);
    int GetCurrentImage(void);
    NiScreenTexture* GetScreenTexture(void);

    virtual bool Draw(void);

protected:
    int GetImage(const char* pszImage);

    NiRendererPtr m_spRenderer;
    bool m_bInitialized;
    NiScreenTexturePtr m_spScreenTexture;
    int m_iCurrImage;
    NiTArray<NiSourceTexturePtr> m_aspImages;
};

NiSmartPointer(SplashScreen);

#include "SplashScreen.inl"

#endif  //SPLASHSCREEN_H
