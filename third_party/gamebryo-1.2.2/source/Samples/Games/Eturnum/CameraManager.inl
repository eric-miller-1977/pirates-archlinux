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
inline void CameraManager::RemoveAllCameras()
{
    m_kCameras.RemoveAll();
    m_iCurrentCameraID = -1;
}
//---------------------------------------------------------------------------
inline NiCamera* CameraManager::GetCameraAt(int iCameraID)
{
    m_iCurrentCameraID = iCameraID;
    return m_kCameras.GetAt(iCameraID);
}
//---------------------------------------------------------------------------
inline NiCamera* CameraManager::GetCurrentCamera()
{
    return m_kCameras.GetAt(m_iCurrentCameraID);
}
//---------------------------------------------------------------------------
inline NiScreenSpaceCamera* CameraManager::GetScreenSpaceCamera() const
{
    return m_spSSCamera;
}
//---------------------------------------------------------------------------
inline void CameraManager::SetParentApp(Eturnum* pkParent)
{
    m_pkParentApp = pkParent;
}
//---------------------------------------------------------------------------
inline void CameraManager::ChangeTranslateSpeed(float fChange)
{
    m_fTranslateSpeed += fChange;
    m_fTranslateSpeed = NiMax(0.0f, m_fTranslateSpeed);
}
//---------------------------------------------------------------------------
inline bool CameraManager::IsCloned()
{
    return (m_spClonedCamera != 0);
}
//---------------------------------------------------------------------------
inline float CameraManager::GetPitch()
{
    return m_fPitch;
}
//---------------------------------------------------------------------------
inline float CameraManager::GetYaw()
{
    return m_fYaw;
}
//---------------------------------------------------------------------------
inline void CameraManager::SetCameraResetDelay(float fDelay)
{
    m_fCameraResetDelay = fDelay;
}
//---------------------------------------------------------------------------
