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
inline float Eturnum::GetAppTime()
{
    return m_kClock.GetTime();
}
//---------------------------------------------------------------------------
inline float Eturnum::GetSystemTime()
{
    return m_kClock.GetSystem();
}
//---------------------------------------------------------------------------
inline void Eturnum::RunTime()
{
    m_kClock.Run();
}
//---------------------------------------------------------------------------
inline void Eturnum::StopTime()
{
    m_kClock.Stop();
}
//---------------------------------------------------------------------------
inline void Eturnum::ToggleTime()
{
    if (m_kClock.IsRunning())
    {
        m_kClock.Stop();
        m_fStopTime = m_kClock.GetSystem();
    }
    else
    {
        m_kClock.Run();
    }
}
//---------------------------------------------------------------------------
inline NiNode* Eturnum::GetScene()
{
    return m_spScene;
}
//---------------------------------------------------------------------------
inline NiRenderer* Eturnum::GetRenderer()
{
    return m_spRenderer;
}
//---------------------------------------------------------------------------