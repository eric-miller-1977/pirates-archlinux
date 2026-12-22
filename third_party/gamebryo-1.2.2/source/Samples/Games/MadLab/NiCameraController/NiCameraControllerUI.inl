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
inline NiPoint3& NiCameraControllerUI::GetTranslateSpeed()
{
    return m_kTranslateSpeed;
}
//---------------------------------------------------------------------------
inline float NiCameraControllerUI::GetYawSpeed()
{
    return m_fYawSpeed;
}
//---------------------------------------------------------------------------
inline float NiCameraControllerUI::GetPitchSpeed()
{
    return m_fPitchSpeed;
}
//---------------------------------------------------------------------------
inline NiCameraController* NiCameraControllerUI::GetCameraController()
{
    return m_pkCameraController;
}
//---------------------------------------------------------------------------
inline bool NiCameraControllerUI::GetEnabled()
{
    return m_bEnabled;
}
//---------------------------------------------------------------------------
inline void NiCameraControllerUI::SetEnabled(bool bNew)
{
    m_bEnabled = bNew;
}
//---------------------------------------------------------------------------
inline void NiCameraControllerUI::ResetTime()
{
    m_iPauseInput = 10;
}
//---------------------------------------------------------------------------
inline NiCameraControllerUI::InitStruct& NiCameraControllerUI::GetInitStruct()
{
    return m_kInitStruct;
}
//---------------------------------------------------------------------------
