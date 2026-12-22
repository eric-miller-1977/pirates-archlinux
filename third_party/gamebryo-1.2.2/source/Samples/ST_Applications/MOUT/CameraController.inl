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
inline NiScreenSpaceCamera* CameraController::GetScreenCamera() const
{
    return m_spScreenSpaceCamera;
}
//---------------------------------------------------------------------------
inline NiCamera* CameraController::GetCamera() const
{
    return m_kCamera.m_spCamera;
}
//---------------------------------------------------------------------------
inline float CameraController::GetCameraHeading() const
{
    return m_kCamera.m_fHeading;
}
//---------------------------------------------------------------------------
inline float CameraController::GetCameraFrameYaw() const
{
    return m_kCamera.m_fFrameYaw;
}
//---------------------------------------------------------------------------
inline float CameraController::GetCameraFramePitch() const
{
    return m_kCamera.m_fFramePitch;
}
//---------------------------------------------------------------------------
