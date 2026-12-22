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
// KeyboardImmediateInfoSubScreen inline functions
//---------------------------------------------------------------------------
inline KeyboardImmediateInfoSubScreen::KeyboardImmediateInfoSubScreen() :
    ControllerInfoSubScreen()
{
}
//---------------------------------------------------------------------------
inline KeyboardImmediateInfoSubScreen::~KeyboardImmediateInfoSubScreen()
{
    m_spKeyboard = 0;
}
//---------------------------------------------------------------------------
inline ControllerInfoSubScreen* KeyboardImmediateInfoSubScreen::Create(
    int iPosX, int iPosY, NiInputKeyboard* pkKeyboard, NiFont* pkFont, 
    NiScreenSpaceCamera* pkScreenSpaceCamera)
{
    KeyboardImmediateInfoSubScreen* pkSubScreen = 
        new KeyboardImmediateInfoSubScreen();
    if (pkSubScreen)
    {
        if (!pkSubScreen->Initialize(iPosX, iPosY, pkKeyboard, pkFont, 
            pkScreenSpaceCamera))
        {
            delete pkSubScreen;
            pkSubScreen = 0;
        }
    }

    return pkSubScreen;
}
//---------------------------------------------------------------------------
inline NiInputDevice* KeyboardImmediateInfoSubScreen::GetInputDevice()
{
    return m_spKeyboard;
}
//---------------------------------------------------------------------------
