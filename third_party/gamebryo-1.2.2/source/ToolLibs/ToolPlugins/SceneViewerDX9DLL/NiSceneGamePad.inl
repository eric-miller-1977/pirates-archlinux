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
inline NiSceneGamePad::PadButton::PadButton(unsigned int uiNiButtonMask, 
    PressType ePress)
{
    m_ePressType = ePress;
    m_uiNiButtonMask = uiNiButtonMask;
    m_bPressed = false;
    m_lModifiers = 0L;
}
//---------------------------------------------------------------------------
inline NiSceneGamePad::PressType NiSceneGamePad::PadButton::GetPressType()
{
    return m_ePressType;
}
//---------------------------------------------------------------------------
inline void NiSceneGamePad::PadButton::SetPressType(PressType ePress)
{
    m_ePressType = ePress;
}
//---------------------------------------------------------------------------
inline long NiSceneGamePad::PadButton::GetModifiers()
{
    return m_lModifiers;
}
//---------------------------------------------------------------------------
inline bool NiSceneGamePad::PadButton::RemoveModifiers(long m_lModifiers)
{
    bool bResult = false;
    if ((m_lModifiers & m_lModifiers) != 0)
        bResult = true;

    m_lModifiers &= ~(m_lModifiers);
    return bResult;
}
//---------------------------------------------------------------------------
inline bool NiSceneGamePad::PadButton::IsPressed(long& m_lModifiers)
{
    if (m_lModifiers == 0 || (m_lModifiers & m_lModifiers))
        return m_bPressed;
     
    return false;
}
//---------------------------------------------------------------------------
inline NiSceneGamePad::PressType NiSceneGamePad::PadButton::SetButtonPressed(
    long m_lModifiers)
{
    m_bPressed = true;
    m_lModifiers = m_lModifiers;
            
    return m_ePressType;
}
//---------------------------------------------------------------------------
inline void NiSceneGamePad::PadButton::SetButtonRelease()
{
    m_bPressed = false;
    m_lModifiers = 0;
}
//---------------------------------------------------------------------------
inline NiSceneGamePad::PadAnalog::PadAnalog()
{
    m_ucHorValue = ANALOG_VALUE_NONE;
    m_ucVerValue = ANALOG_VALUE_NONE;
}
//---------------------------------------------------------------------------
inline unsigned char NiSceneGamePad::PadAnalog::GetHorValue()
{
    return m_ucHorValue;
}
//---------------------------------------------------------------------------
inline void NiSceneGamePad::PadAnalog::SetHorValue(unsigned char ucVal)
{
    m_ucHorValue = ucVal;
}
//---------------------------------------------------------------------------
inline unsigned char NiSceneGamePad::PadAnalog::GetVerValue()
{
    return m_ucVerValue;
}
//---------------------------------------------------------------------------
inline void NiSceneGamePad::PadAnalog::SetVerValue(unsigned char ucVal)
{
    m_ucVerValue = ucVal;
}
//---------------------------------------------------------------------------
