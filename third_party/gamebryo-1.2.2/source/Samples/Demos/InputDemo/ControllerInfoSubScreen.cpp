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
#include "ControllerInfoSubScreen.h"

//---------------------------------------------------------------------------
ControllerInfoSubScreen::~ControllerInfoSubScreen()
{
    unsigned int ui;
    if (m_pspStaticStrings)
    {
        for (ui = 0; ui < m_uiStaticStringCount; ui++)
            m_pspStaticStrings[ui] = 0;
    }
    delete [] m_pspStaticStrings;

    if (m_pspDynamicStrings)
    {
        for (ui = 0; ui < m_uiDynamicStringCount; ui++)
            m_pspDynamicStrings[ui] = 0;
    }
    delete [] m_pspDynamicStrings;

    m_spFont = 0;
    m_spScreenSpaceCamera = 0;
}
//---------------------------------------------------------------------------
bool ControllerInfoSubScreen::Initialize(int iPosX, int iPosY, 
    NiFont* pkFont, NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    if (!pkFont || !pkScreenSpaceCamera)
        return false;

    m_iPosX = iPosX;
    m_iPosY = iPosY;

    m_spScreenSpaceCamera = pkScreenSpaceCamera;
    m_spFont = pkFont;

    if (!CreateStaticStrings())
        return false;

    if (!CreateDynamicStrings())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void ControllerInfoSubScreen::SetActive(bool bActive)
{
    //** **//
}
//---------------------------------------------------------------------------
void ControllerInfoSubScreen::Render(NiRenderer* pkRenderer)
{
    unsigned int ui;

    for (ui = 0; ui < m_uiStaticStringCount; ui++)
    {
        if (m_pspStaticStrings[ui])
            m_pspStaticStrings[ui]->Draw(pkRenderer);
    }

    for (ui = 0; ui < m_uiDynamicStringCount; ui++)
    {
        if (m_pspDynamicStrings[ui])
            m_pspDynamicStrings[ui]->Draw(pkRenderer);
    }
}
//---------------------------------------------------------------------------
void ControllerInfoSubScreen::Update(float fTime)
{
    UpdateDynamicStrings(fTime);
}
//---------------------------------------------------------------------------
