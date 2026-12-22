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
// RoomManager Inline Functions
//---------------------------------------------------------------------------
inline Room::RoomType RoomManager::GetCurrentRoomType(void)
{
    return m_eCurrentRoomType;
}
//---------------------------------------------------------------------------
inline RoomManager* RoomManager::Create(NiRenderer* pkRenderer)
{
    RoomManager* pkRoomManager = new RoomManager(pkRenderer);
    if (pkRoomManager)
    {
        // Initialize if needed
    }

    return pkRoomManager;
}
//---------------------------------------------------------------------------
inline RoomManager::RoomInfo::RoomInfo()
{
}
//---------------------------------------------------------------------------
inline RoomManager::RoomInfo::RoomInfo(Room::RoomType eType, 
    char* pszDirectory, char* pszNifFile, Room_Hub::Levels eLevel, 
    Room_Hub::Doors eDoor, float fRotation, char* pszRoomName, 
    RoomCreationFunction pfnCreate)
{
    m_eType = eType;
    m_pszDirectory = pszDirectory;
    m_pszNifFile = pszNifFile;
    m_eLevel = eLevel;
    m_eDoor = eDoor;
    m_fRotation = fRotation;
    m_pszRoomName = pszRoomName;
    m_pfnCreate = pfnCreate;
}
//---------------------------------------------------------------------------
inline void RoomManager::SetCameraController(
    NiCameraController* pkCameraController)
{
    ms_pkCameraController = pkCameraController;
}
//---------------------------------------------------------------------------
