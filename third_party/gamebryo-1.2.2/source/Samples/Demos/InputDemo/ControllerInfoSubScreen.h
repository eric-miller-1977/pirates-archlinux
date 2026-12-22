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

#ifndef CONTROLLERINFOSUBSCREEN_H
#define CONTROLLERINFOSUBSCREEN_H

#include <NiMain.h>
#include <NiInput.h>
#include <NiFont.h>
#include <NiString2D.h>

class ControllerInfoSubScreen : public NiRefObject
{
protected:
    ControllerInfoSubScreen();

public:
    virtual ~ControllerInfoSubScreen();

    virtual bool Initialize(int iPosX, int iPosY, NiFont* pkFont, 
        NiScreenSpaceCamera* pkScreenSpaceCamera);

    virtual NiInputDevice* GetInputDevice() = 0;

    virtual void SetActive(bool bActive);

    virtual void Render(NiRenderer* pkRenderer);
    virtual void Update(float fTime);

protected:
    virtual bool CreateStaticStrings() = 0;
    virtual bool CreateDynamicStrings() = 0;
    virtual bool UpdateDynamicStrings(float fTime) = 0;

    // Position of the info screen on the 'whole' screen
    int m_iPosX;
    int m_iPosY;
    // Screen space camera used to render the screen
    NiScreenSpaceCameraPtr m_spScreenSpaceCamera;
    // Font to render strings in
    NiFontPtr m_spFont;
    // String arrays
    unsigned int m_uiStaticStringCount;
    NiString2DPtr* m_pspStaticStrings;
    unsigned int m_uiDynamicStringCount;
    NiString2DPtr* m_pspDynamicStrings;
};

NiSmartPointer(ControllerInfoSubScreen);

#include "ControllerInfoSubScreen.inl"

#endif  //#ifndef CONTROLLERINFOSUBSCREEN_H
