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
// MouseImmediateInfoSubScreen inline functions
//---------------------------------------------------------------------------
inline MouseImmediateInfoSubScreen::MouseImmediateInfoSubScreen() :
    ControllerInfoSubScreen()
{
}
//---------------------------------------------------------------------------
inline MouseImmediateInfoSubScreen::~MouseImmediateInfoSubScreen()
{
    m_spMouse = 0;
}
//---------------------------------------------------------------------------
inline ControllerInfoSubScreen* MouseImmediateInfoSubScreen::Create(
    int iPosX, int iPosY, NiInputMouse* pkMouse, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    MouseImmediateInfoSubScreen* pkSubScreen = 
        new MouseImmediateInfoSubScreen();
    if (pkSubScreen)
    {
        if (!pkSubScreen->Initialize(iPosX, iPosY, pkMouse, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkSubScreen;
            pkSubScreen = 0;
        }
    }

    return pkSubScreen;
}
//---------------------------------------------------------------------------
inline NiInputDevice* MouseImmediateInfoSubScreen::GetInputDevice()
{
    return m_spMouse;
}
//---------------------------------------------------------------------------
