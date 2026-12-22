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
// NiPS2InputSystem inline functions
//---------------------------------------------------------------------------
inline NiPS2InputSystem::PS2CreateParams::PS2CreateParams() :
    NiInputSystem::CreateParams(0)
{
}
//---------------------------------------------------------------------------
inline NiPS2InputSystem::PS2CreateParams::PS2CreateParams(
    NiRenderer* pkRenderer, NiActionMap* pkActionMap, 
    unsigned int uiGamePads, int iRangeLow, int iRangeHigh) :
    NiInputSystem::CreateParams(pkRenderer, pkActionMap, 0, 0, uiGamePads, 
        iRangeLow, iRangeHigh)
{
}
//---------------------------------------------------------------------------
