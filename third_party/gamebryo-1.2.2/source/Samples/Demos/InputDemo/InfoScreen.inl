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
// InfoScreen inline functions
//---------------------------------------------------------------------------
inline InfoScreen::InfoScreen() :
    m_uiWidth(640), 
    m_uiHeight(480)
{
}
//---------------------------------------------------------------------------
inline InfoScreen::~InfoScreen()
{
    for (unsigned int ui = 0; ui < 4; ui++)
        m_aspInfoScreens[ui] = 0;
    m_spLabel = 0;
    m_spFont = 0;
    m_spScreenSpaceCamera = 0;
    m_spInputSystem = 0;
}
//---------------------------------------------------------------------------
inline NiInputSystem* InfoScreen::GetInputSystem() const
{
    return m_spInputSystem;
}
//---------------------------------------------------------------------------
inline NiScreenSpaceCamera* InfoScreen::GetCamera() const
{
    return m_spScreenSpaceCamera;
}
//---------------------------------------------------------------------------
inline NiFont* InfoScreen::GetFont() const
{
    return m_spFont;
}
//---------------------------------------------------------------------------
