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
#include "RoomManager.h"
#include "MadLab.h"
#include "MadLab_StateMachine.h"
#include <NiCameraController.h>
#include <NiCameraControllerUI.h>

#if defined(_XBOX)
#include <NiXBoxRenderer.h>
#endif  //#if defined(_XBOX)

//---------------------------------------------------------------------------
NiCameraController* RoomManager::ms_pkCameraController = 0;
MadLab_StateMachinePtr RoomManager::ms_spMadLab_StateMachine = 0;
Room_Hub::Levels RoomManager::ms_eStartingLevel = Room_Hub::HUB_LEVEL_TWO;
char* RoomManager::ms_pszSkyDome = "MAIN\\SKYDOME.NIF";
//---------------------------------------------------------------------------
RoomManager::RoomInfo RoomManager::ms_akRoomInfo[Room::ROOM_TYPE_COUNT] = 
{
    // RoomType, Directory, 
    //  NifFile, Level, Door, Rotation,
    //  Room Name
    RoomManager::RoomInfo(Room::ROOM_TYPE_HUB, "MAIN\\",
        "MAIN.NIF", Room_Hub::HUB_LEVEL_NONE, Room_Hub::HUB_DOOR_INVALID,
        0.0f, "Hub", Room_Hub::Create),
#if (defined(WIN32) || defined(_XBOX))
    RoomManager::RoomInfo(Room::ROOM_TYPE_SNAILCAVE, "SNAILCAVE\\", 
        "SNAILCAVE.NIF", Room_Hub::HUB_LEVEL_ONE, Room_Hub::HUB_DOOR_1,
        0.0f, "Hub", Room_SnailCave::Create),
#endif  //#if (defined(WIN32) || defined(_XBOX))
    RoomManager::RoomInfo(Room::ROOM_TYPE_CEMETERY, "CEMETERY\\",
        "CEMETERY.NIF", Room_Hub::HUB_LEVEL_TWO, Room_Hub::HUB_DOOR_1, 
        45.0f, "Cemetery", Room_Cemetery::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_PARTICLES, "PTROOM\\",
        "PTROOM.NIF", Room_Hub::HUB_LEVEL_TWO, Room_Hub::HUB_DOOR_2, 
        135.0f, "Particles", Room_Particles::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_MAXPOLY, "MAXPOLY\\",
        "TALLROOM.NIF", Room_Hub::HUB_LEVEL_TWO, Room_Hub::HUB_DOOR_3,
        225.0f, "MaxPolygons", Room_MaxPoly::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_SOUND, "SOUND\\",
        "SOUND.NIF", Room_Hub::HUB_LEVEL_TWO, Room_Hub::HUB_DOOR_4,
        315.0f, "3D Sound", Room_Sound::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_MIRROR, "MIRROR\\",
        "MIRROR.NIF", Room_Hub::HUB_LEVEL_THREE, Room_Hub::HUB_DOOR_1,
        0.0f, "Mirror", Room_Mirror::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_BALCONY, "BALCONY\\",
        "BALCONY.NIF", Room_Hub::HUB_LEVEL_THREE, Room_Hub::HUB_DOOR_2,
        90.0f, "Balcony", Room_Balcony::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_FIREICE, "FIREICE\\",
        "FIREICE.NIF", Room_Hub::HUB_LEVEL_THREE, Room_Hub::HUB_DOOR_3,
        180.0f, "Fire & Ice", Room_FireAndIce::Create),
    RoomManager::RoomInfo(Room::ROOM_TYPE_CLONE, "CLONE\\",
        "CLONE.NIF", Room_Hub::HUB_LEVEL_THREE, Room_Hub::HUB_DOOR_4,
        270.0f, "Clone", Room_Clone::Create)
};
//---------------------------------------------------------------------------
RoomManager::RoomManager(NiRenderer* pkRenderer)
{
    m_spRenderer = pkRenderer;
    m_eCurrentRoomType = Room::ROOM_TYPE_INVALID;
    m_spCurrentRoom = 0;
    m_eSplashScreenLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eSplashScreenDoor = Room_Hub::HUB_DOOR_INVALID;
    m_spSplashScreen = 0;

    m_eCurrentLevel = ms_eStartingLevel;
    m_ePreviousRoom = Room::ROOM_TYPE_INVALID;

    m_bHubDoorTransformsLoaded = false;
}
//---------------------------------------------------------------------------
RoomManager::~RoomManager(void)
{
    m_spSplashScreen = 0;
    m_spNode_SkyDome = 0;
    m_spCurrentRoom = 0;
    m_eCurrentRoomType = Room::ROOM_TYPE_INVALID;
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
bool RoomManager::GetRoomNifFileName(Room::RoomType eType, char* pszName)
{
    assert(pszName);

    if ((eType <= Room::ROOM_TYPE_INVALID) || 
        (eType >= Room::ROOM_TYPE_COUNT))
    {
        return false;
    }

    RoomInfo* pkRoomInfo = GetRoomInfo(eType);
    if (!pkRoomInfo)
        return false;

    sprintf(pszName, "%s%s", pkRoomInfo->m_pszDirectory, 
        pkRoomInfo->m_pszNifFile);
    
    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::SetCurrentRoom(Room::RoomType eType)
{
    if (m_eCurrentRoomType == eType)
        return true;

    m_ePreviousRoom = m_eCurrentRoomType;

    // If we are in a room, then we can assume we are leaving it
    if (m_spCurrentRoom)
    {
        if (m_spCurrentRoom->GetType() == Room::ROOM_TYPE_HUB)
        {
            Room_Hub* pkRoomHub = NiSmartPointerCast(Room_Hub, 
                m_spCurrentRoom);
            m_eCurrentLevel = pkRoomHub->GetCurrentLevel();
        }
        m_spCurrentRoom->OnExitRoom();
    }

#if defined(_XBOX)
    NiRenderer* pkRenderer = MadLab::GetMadLab()->GetRenderer();
    assert(pkRenderer != NULL);
    NiXBoxRenderer* pkXBoxRenderer = (NiXBoxRenderer*)pkRenderer;
    pkXBoxRenderer->WaitForGPU();
#endif  //#if defined(_XBOX)

    // Clear the current room - this is done to allow the camera controller
    // attachment to work correctly!
    m_spCurrentRoom = 0;
    ms_pkCameraController->AttachToNode(0);

#if defined(PS2)
    NiRenderer* pkRenderer = MadLab::GetMadLab()->GetRenderer();
    assert(pkRenderer != NULL);
    pkRenderer->PurgeAllTextures(true);
#endif  //#if defined(PS2)

    if ((eType <= Room::ROOM_TYPE_INVALID) || 
        (eType >= Room::ROOM_TYPE_COUNT))
    {
        // Should we set the room to none?
        m_eCurrentRoomType = Room::ROOM_TYPE_INVALID;
        return false;
    }

    RoomInfo* pkRoomInfo = GetRoomInfo(eType);
    assert(pkRoomInfo);

    Room* pkRoom = pkRoomInfo->m_pfnCreate(eType, pkRoomInfo->m_pszRoomName);
    if (pkRoom)
    {
        if (!pkRoom->Initialize(m_spRenderer))
        {
            delete pkRoom;
        }
        else
        {
            MadLab::GetMadLab()->GetCameraControllerUI()->ResetTime();

            NiPoint3 kJumpPoint;
            NiPoint3 kTurnPoint;

            kJumpPoint = NiPoint3(0.0f, 0.0f, 0.0f);
            kTurnPoint = NiPoint3(0.0f, 0.0f, 0.0f);
            // If it's the hub room, load the transforms
            if (eType == Room::ROOM_TYPE_HUB)
            {
                Room_Hub* pkRoomHub = (Room_Hub*)pkRoom;

                if (!pkRoomHub->PrePrecacheProcess())
                    return false;
                if (!pkRoomHub->PrecacheRoom())
                    return false;
                if (!pkRoomHub->PostPrecacheProcess())
                    return false;

                if (m_ePreviousRoom != Room::ROOM_TYPE_INVALID)
                {
                    RoomInfo* pkLastRoomInfo = 
                        GetRoomInfo(m_ePreviousRoom);
                    assert(pkLastRoomInfo);

                    pkRoomHub->GetEntryPoint(pkLastRoomInfo->m_eDoor, 
                        pkLastRoomInfo->m_eLevel, kJumpPoint);
                    kTurnPoint.z = 
                        m_akFloorPoints[pkLastRoomInfo->m_eLevel].z + 120.0f;

                    m_eCurrentLevel = pkLastRoomInfo->m_eLevel;
                }
                else
                {
                    LoadHubDoorTransforms(pkRoomHub);

                    kTurnPoint.z = 
                        m_akFloorPoints[1].z + 120.0f;
                }

                kTurnPoint.x = 0.0f;
                kTurnPoint.y = 0.0f;

                ms_pkCameraController->AttachToNode(
                    pkRoomHub->GetFloorRiseNode());

                pkRoomHub->OnEnterRoom();
            }
            else
            {
                Room_SingleDoor* pkRoomSD = (Room_SingleDoor*)pkRoom;

                pkRoomSD->SetRoomIndex(pkRoomInfo->m_eDoor);
                pkRoomSD->SetLevel(pkRoomInfo->m_eLevel);

                if (!PositionRoom(pkRoomSD))
                    return false;
                
                pkRoomSD->FindDoorNodes();

                if (!pkRoomSD->PrePrecacheProcess())
                    return false;
                if (!pkRoomSD->PrecacheRoom())
                    return false;
                if (!pkRoomSD->PostPrecacheProcess())
                    return false;

                pkRoomSD->GetEntryPoint(kJumpPoint);
                pkRoomSD->GetLookAtPoint(kTurnPoint);

                pkRoom->GetCenterNode()->Update(0.0f);
                ms_pkCameraController->AttachToNode(pkRoom->GetCenterNode());
            }
        
            if (eType == Room::ROOM_TYPE_HUB)
            {
                Room_Hub* pkRoomHub = (Room_Hub*)pkRoom;

                pkRoomHub->JumpToLevel(m_eCurrentLevel);
            }

            NiCameraController::Command kCommand;
            kCommand.m_bReset = true;
            ms_pkCameraController->SetCommand(kCommand);
            ms_pkCameraController->Update(
                MadLab::GetMadLab()->GetAccumTime());
            ms_pkCameraController->MoveTo(kJumpPoint);
            ms_pkCameraController->TurnTo(kTurnPoint);

            ms_pkCameraController->Update(
                MadLab::GetMadLab()->GetAccumTime());
            m_spCurrentRoom = pkRoom;
            m_eCurrentRoomType = eType;

            MadLab::GetMadLab()->SetProcessCameraController(true);
            MadLab::GetMadLab()->GetCameraControllerUI()->ResetTime();
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::SetCurrentRoom(Room_Hub::Levels eLevel, 
    Room_Hub::Doors eDoor)
{
    RoomInfo* pkRoomInfo = GetRoomInfo(eLevel, eDoor);
    if (!pkRoomInfo)
        return false;

    return SetCurrentRoom(pkRoomInfo->m_eType);
}
//---------------------------------------------------------------------------
bool RoomManager::GetRoomLevelAndDoor(Room::RoomType eType, 
    Room_Hub::Levels& eLevel, Room_Hub::Doors& eDoor)
{
    if ((eType <= Room::ROOM_TYPE_INVALID) || 
        (eType >= Room::ROOM_TYPE_COUNT))
    {
        return false;
    }

    RoomInfo* pkRoomInfo = GetRoomInfo(eType);
    if (!pkRoomInfo)
        return false;

    eLevel = pkRoomInfo->m_eLevel;
    eDoor = pkRoomInfo->m_eDoor;

    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::OnEnterRoom(void)
{
    if (!m_spCurrentRoom)
        return false;

    m_spCurrentRoom->OnEnterRoom();
    return true;
}
//---------------------------------------------------------------------------
void RoomManager::SetPendingLevel(Room_Hub::Levels eLevel, float fTime)
{
    if (!m_spCurrentRoom)
        return;

    if (m_spCurrentRoom->GetType() != Room::ROOM_TYPE_HUB)
        return;

    Room_Hub* pkRoomHub = NiSmartPointerCast(Room_Hub, m_spCurrentRoom);
    pkRoomHub->SetPendingLevel(eLevel, fTime);
}
//---------------------------------------------------------------------------
void RoomManager::EnableSkyDome(bool bEnable)
{
    if (bEnable == m_bSkyDomeEnabled)
        return;

    if (bEnable)
    {
        if (!m_spNode_SkyDome)
        {
            if (!CreateSkyDome())
            {
                assert(!"Failed to create sky dome!");
                return;
            }
        }
        m_spNode_SkyDome->SetAppCulled(false);
        m_bSkyDomeEnabled = true;
        m_spNode_SkyDome->Update(MadLab::GetMadLab()->GetAccumTime());
    }
    else
    {
        m_bSkyDomeEnabled = false;
        m_spNode_SkyDome = 0;
    }
}
//---------------------------------------------------------------------------
NiNodePtr RoomManager::GetSkyDome(void)
{
    return m_spNode_SkyDome;
}
//---------------------------------------------------------------------------
bool RoomManager::SetRoomSplashScreen(Room::RoomType eType)
{
    if ((eType <= Room::ROOM_TYPE_INVALID) || 
        (eType >= Room::ROOM_TYPE_COUNT))
    {
        return false;
    }

    RoomInfo* pkRoomInfo = GetRoomInfo(eType);
    assert(pkRoomInfo);

    if ((pkRoomInfo->m_eLevel == m_eSplashScreenLevel) &&
        (pkRoomInfo->m_eDoor == m_eSplashScreenDoor))
    {
        return true;
    }

    if (CreateRoomSplashScreen(pkRoomInfo->m_pszDirectory))
    {
        m_eSplashScreenLevel = pkRoomInfo->m_eLevel;
        m_eSplashScreenDoor = pkRoomInfo->m_eDoor;
        return true;
    }
    
    return false;
}
//---------------------------------------------------------------------------
bool RoomManager::SetRoomSplashScreen(Room_Hub::Levels eLevel, 
    Room_Hub::Doors eDoor)
{
    if ((eLevel == m_eSplashScreenLevel) && (eDoor == m_eSplashScreenDoor))
        return true;

    RoomInfo* pkRoomInfo = GetRoomInfo(eLevel, eDoor);
    if (!pkRoomInfo)
        return false;

    if (CreateRoomSplashScreen(pkRoomInfo->m_pszDirectory))
    {
        m_eSplashScreenLevel = eLevel;
        m_eSplashScreenDoor = eDoor;
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool RoomManager::SetSplashScreenState(bool bLoading)
{
    if (m_spSplashScreen == 0)
        return false;

    if (bLoading)
        m_spSplashScreen->SetCurrentImage(1);
    else
        m_spSplashScreen->SetCurrentImage(0);

    return true;
}
//---------------------------------------------------------------------------
void RoomManager::KillRoomSplashScreen(void)
{
    m_eSplashScreenLevel = Room_Hub::HUB_LEVEL_INVALID;
    m_eSplashScreenDoor = Room_Hub::HUB_DOOR_INVALID;
    m_spSplashScreen = 0;
}
//---------------------------------------------------------------------------
int RoomManager::PreUpdate(float fTime)
{
    if (m_spCurrentRoom)
        return m_spCurrentRoom->PreUpdateRoom(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int RoomManager::Update(float fTime)
{
    if (m_bSkyDomeEnabled && m_spNode_SkyDome)
        m_spNode_SkyDome->Update(fTime);

    if (m_spCurrentRoom)
        return m_spCurrentRoom->UpdateRoom(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int RoomManager::PreRender(float fTime)
{
    if (m_bSkyDomeEnabled &&  m_spNode_SkyDome)
    {
        NiCamera* pkCamera = MadLab::GetMadLab()->GetCamera();
        NiRenderer* pkRenderer = MadLab::GetMadLab()->GetRenderer();
        
        NiAccumulatorPtr spOriginalSorter = pkRenderer->GetSorter();
        
        // Start the sorter if it exists
        if (spOriginalSorter)
        {
            // If the sorter fails to start, the set the sorter on the
            // renderer to NULL for the duration fo the Click pass
            if (!spOriginalSorter->StartAccumulating(pkCamera))
                m_spRenderer->SetSorter(NULL);
        }

        m_spNode_SkyDome->CullShow(pkCamera);

        if (spOriginalSorter)
            spOriginalSorter->FinishAccumulating();
    }

    if (m_spCurrentRoom)
        return m_spCurrentRoom->PreRenderRoom(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int RoomManager::Render(float fTime)
{
    if (m_spCurrentRoom)
        return m_spCurrentRoom->RenderRoom(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int RoomManager::RenderSplashScreen(float fTime)
{
    if (m_spSplashScreen)
    {
        m_spSplashScreen->Draw();
        return 0;
    }

    return -1;
}
//---------------------------------------------------------------------------
void RoomManager::ProcessInput()
{
    if (m_spCurrentRoom)
        m_spCurrentRoom->ProcessInput();
}
//---------------------------------------------------------------------------
void RoomManager::SetStateMachine(MadLab_StateMachine* pkStateMachine)
{
    ms_spMadLab_StateMachine = pkStateMachine;
}
//---------------------------------------------------------------------------
RoomManager::RoomInfo* RoomManager::GetRoomInfo(Room::RoomType eType)
{
    if ((eType <= Room::ROOM_TYPE_INVALID) || 
        (eType >= Room::ROOM_TYPE_COUNT))
    {
        return 0;
    }

    for (unsigned int ui = 0; ui < Room::ROOM_TYPE_COUNT; ui++)
    {
        if (ms_akRoomInfo[ui].m_eType == eType)
            return &ms_akRoomInfo[ui];
    }

    return 0;
}
//---------------------------------------------------------------------------
RoomManager::RoomInfo* RoomManager::GetRoomInfo(Room_Hub::Levels eLevel, 
    Room_Hub::Doors eDoor)
{
    if ((eLevel <= Room_Hub::HUB_LEVEL_INVALID) || 
        (eLevel >= Room_Hub::HUB_LEVEL_COUNT) ||
        (eDoor <= Room_Hub::HUB_DOOR_INVALID) ||
        (eDoor >= Room_Hub::HUB_DOOR_COUNT))
    {
        return 0;
    }

    for (unsigned int ui = 0; ui < Room::ROOM_TYPE_COUNT; ui++)
    {
        if ((ms_akRoomInfo[ui].m_eLevel == eLevel) &&
            (ms_akRoomInfo[ui].m_eDoor == eDoor))
        {
            return &ms_akRoomInfo[ui];
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
bool RoomManager::PositionRoom(Room_SingleDoor* pkRoom)
{
    if (!pkRoom)
        return false;

#if defined(_LOG_ROOM_POSITIONS_)
    MadLabUtils::LogMessage("Position Room:\n\t%32s\n", pkRoom->GetName());
#endif  //#if defined(_LOG_ROOM_POSITIONS_)

    RoomInfo* pkRoomInfo = GetRoomInfo(pkRoom->GetType());
    if (!pkRoomInfo)
    {
        assert(!"Failed to find room info!");
        return false;
    }

    NiTransform* pkDoorTrans = &m_akDoorTransforms[
        (unsigned int)pkRoomInfo->m_eLevel * Room_Hub::HUB_DOOR_COUNT + 
        (unsigned int)pkRoomInfo->m_eDoor];
    assert(pkDoorTrans);

    NiNodePtr spRoomRootNode = pkRoom->GetRootNode();
    spRoomRootNode->Update(0.0f);

    // Rotate and offset the room so that it connects correctly.
    NiNodePtr spRoomCenterNode = pkRoom->GetCenterNode();
    NiNodePtr spRoomDoorNode = pkRoom->GetDoorNode();

    // We know we have to rotate it 'x' degrees for door uiDoor
    // Now, we need to determine the offset
    NiTransform trxRoomLocalCenter = spRoomCenterNode->GetLocalTransform();
    NiTransform trxRoomLocalDoor = spRoomDoorNode->GetLocalTransform();

    NiTransform trxMainLocalCenter;
    trxMainLocalCenter.m_Rotate = NiMatrix3::IDENTITY;
    trxMainLocalCenter.m_Translate = NiPoint3::ZERO;
    trxMainLocalCenter.m_fScale = 1.0f;

    NiTransform trxMainLocalDoor = *pkDoorTrans;

#if defined(_LOG_ROOM_POSITIONS_)
    MadLabUtils::LogMessage("    Main Local Center:\t%8.3f,%8.3f,%8.3f\n",
        trxMainLocalCenter.m_Translate.x, trxMainLocalCenter.m_Translate.y, 
        trxMainLocalCenter.m_Translate.z);
    MadLabUtils::LogMessage("    Main Local Door  :\t%8.3f,%8.3f,%8.3f\n",
        trxMainLocalDoor.m_Translate.x, trxMainLocalDoor.m_Translate.y, 
        trxMainLocalDoor.m_Translate.z);
    MadLabUtils::LogMessage("    Room Local Center:\t%8.3f,%8.3f,%8.3f\n",
        trxRoomLocalCenter.m_Translate.x, trxRoomLocalCenter.m_Translate.y, 
        trxRoomLocalCenter.m_Translate.z);
    MadLabUtils::LogMessage("    Room Local Door  :\t%8.3f,%8.3f,%8.3f\n",
        trxRoomLocalDoor.m_Translate.x, trxRoomLocalDoor.m_Translate.y, 
        trxRoomLocalDoor.m_Translate.z);
#endif  //#if defined(_LOG_ROOM_POSITIONS_)

    NiPoint3 ptRoomOffset = trxRoomLocalCenter.m_Translate -
        trxRoomLocalDoor.m_Translate;
    NiPoint3 ptMainOffset = trxMainLocalDoor.m_Translate - 
        trxMainLocalCenter.m_Translate;

    NiPoint3 ptNewRoomOffset = ptMainOffset;

    NiMatrix3 matRot;

    matRot.MakeZRotation(MadLabUtils::DegToRad(pkRoomInfo->m_fRotation));
    NiPoint3 ptTemp = matRot * ptRoomOffset;

    ptNewRoomOffset += ptTemp;

    spRoomCenterNode->SetTranslate(ptNewRoomOffset);

    spRoomCenterNode->SetRotate(
        MadLabUtils::DegToRad(pkRoomInfo->m_fRotation), 0.0f, 0.0f, 1.0f);

    spRoomCenterNode->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::LoadHubDoorTransforms(Room_Hub* pkRoom_Hub)
{
    if (!pkRoom_Hub)
        return false;

    if (m_bHubDoorTransformsLoaded)
        return true;

    unsigned int uiLevel;
    unsigned int uiRoom;
    unsigned int uiIndex;

    for (uiLevel = 0; uiLevel < Room_Hub::HUB_LEVEL_COUNT; uiLevel++)
    {
        for (uiRoom = 0; uiRoom < Room_Hub::HUB_DOOR_COUNT; uiRoom++)
        {
            uiIndex = uiLevel * Room_Hub::HUB_DOOR_COUNT + uiRoom;

            NiTransform* pkTrans = pkRoom_Hub->GetDoorTransform(uiLevel, 
                uiRoom);
            if (pkTrans)
                m_akDoorTransforms[uiIndex] = *pkTrans;
        }
        m_akFloorPoints[uiLevel] = *(pkRoom_Hub->GetFloorPoint(uiLevel));
    }

    m_bHubDoorTransformsLoaded = true;
    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::CreateRoomSplashScreen(char* pszDirectory)
{
    float fStart = NiGetCurrentTimeInSec();

    // Create a splash screen instance
    m_spSplashScreen = RoomSplashScreen::Create(m_spRenderer);
    if (!m_spSplashScreen)
        return false;

    // Set up the image names and add them to the splash screen
    char szImage[_MAX_PATH];

    // Add the images
    for (int ii = 0; ii < 2; ii++)
    {
        sprintf(szImage, "%sSPLASH%d.BMP", pszDirectory, ii);
        m_spSplashScreen->SetImage(ii, szImage);
    }

    // Set the current image to the first one by default.
    m_spSplashScreen->SetCurrentImage(0);

    float fDiff = NiGetCurrentTimeInSec() - fStart;

    MadLab* pkMadLab = MadLab::GetMadLab();
    // We adjust the accum time so that when the user runs at doors, he
    // doesn't 'jump' to the other side of the collision volume due to
    // the delay caused by loading the splash screen textures.
    pkMadLab->AdjustAccumTime(-fDiff);

    return true;
}
//---------------------------------------------------------------------------
bool RoomManager::CreateSkyDome(void)
{
    if (m_spNode_SkyDome)
        return true;
    
    NiNodePtr spNode = 0;
    NiNodePtr spNodeCenter = 0;
    
    NiStream kStream;
    
    kStream.Load(NiApplication::ConvertMediaFilename(ms_pszSkyDome));
    
    int iCount = kStream.GetObjectCount();
    for (int i = 0; i < iCount; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);
        
        if (NiIsKindOf(NiNode, pkObject))
        {
            // Set first node as root
            spNode = (NiNode*)pkObject;
        }
    }
    
    if (spNode == 0)
        return false;
    
    m_spNode_SkyDome = (NiNode*)(spNode->GetObjectByName("Scene Root"));
    if (m_spNode_SkyDome == 0)
        return false;
    
    // Create a ZBuffer property and attach it!
    NiZBufferProperty* pkZBuffer = (NiZBufferProperty*)m_spNode_SkyDome->
        GetProperty(NiProperty::ZBUFFER);
    if (pkZBuffer)
    {
        pkZBuffer->SetZBufferTest(true);
        pkZBuffer->SetZBufferWrite(false);
    }
    else
    {
        pkZBuffer = new NiZBufferProperty;
        pkZBuffer->SetZBufferTest(true);
        pkZBuffer->SetZBufferWrite(false);
        m_spNode_SkyDome->AttachProperty(pkZBuffer);
    }
    
    float fTime = MadLab::GetMadLab()->GetAccumTime();
    MadLabUtils::ResetAnimation(m_spNode_SkyDome, false, false);
    NiTimeController::StartAnimations(m_spNode_SkyDome, fTime);
    
    m_spNode_SkyDome->Update(fTime);
    m_spNode_SkyDome->UpdateProperties();
    m_spNode_SkyDome->UpdateEffects();
    MadLabUtils::PrecacheGeometryRecursive(m_spNode_SkyDome);
    
    return true;
}
//---------------------------------------------------------------------------
