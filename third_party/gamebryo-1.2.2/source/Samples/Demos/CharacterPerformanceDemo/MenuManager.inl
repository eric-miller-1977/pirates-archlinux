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

#include "NiMenu.h"
//---------------------------------------------------------------------------
inline MenuManager* MenuManager::Get()
{
    return ms_pkTheMenuManager;
}
//---------------------------------------------------------------------------
inline bool MenuManager::GetVisible() const
{
    return m_pkMenu->GetVisible();
}
//---------------------------------------------------------------------------
inline PerformanceOptimizing* MenuManager::GetApp()
{
    return ((CharacterPerformanceDemo*)NiApplication::ms_pkApplication)->
        GetPerfOpt();
}
//---------------------------------------------------------------------------
inline void MenuManager::SetMinUpdateDelta(float fDelta)
{
    m_fMinUpdateDelta = fDelta;
}
//---------------------------------------------------------------------------
inline float MenuManager::GetMinUpdateDelta() const
{
    return m_fMinUpdateDelta;
}
//---------------------------------------------------------------------------
