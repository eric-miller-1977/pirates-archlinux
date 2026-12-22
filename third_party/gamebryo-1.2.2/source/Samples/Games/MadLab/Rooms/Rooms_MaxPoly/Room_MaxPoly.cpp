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
#include "Room_MaxPoly.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "MadLabUtils.h"
#include "Utilities/Trigger.h"

#include "DemoModel.h"

#include <NiCameraController.h>

//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
Room_MaxPoly::Room_MaxPoly(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_MAXPOLY)
{
    m_spMeshContainer = 0;
    m_pkPerfOpt = 0;
}
//---------------------------------------------------------------------------
Room_MaxPoly::~Room_MaxPoly()
{
    m_spNode = 0;

    delete m_pkPerfOpt;
    m_pkPerfOpt = 0;

    PerformanceOptimizing::ClearStaticModelFiles();
    PerformanceOptimizing::ClearAnimatedModelFiles();

    m_spMeshContainer = 0;
}
//---------------------------------------------------------------------------
Room* Room_MaxPoly::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_MAXPOLY);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_MaxPoly* pkRoom_MaxPoly = new Room_MaxPoly(Room::ROOM_TYPE_MAXPOLY);
    if (!pkRoom_MaxPoly)
        return 0;

    pkRoom_MaxPoly->SetName(pszName);

    pkRoom = (Room*)pkRoom_MaxPoly;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_MaxPoly::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);

    if (bResult)
    {
        // Find the mesh container node
        NiNode* pkNode = (NiNode*)m_spNode_Root->GetObjectByName(
            "MeshContainer");
        if (!pkNode)
        {
            bResult = false;
        }
        else
        {
            m_spMeshContainer = (NiTriShape*)pkNode->GetAt(0);
            if (m_spMeshContainer == 0)
                bResult = false;
        }
    }

    if (bResult)
    {
        // Remove the omni light (point light)
        NiNode* pkNode = (NiNode*)m_spNode_Root->GetObjectByName(
            "Omni01");
        if (pkNode)
        {
            NiNode* pkParent = pkNode->GetParent();
            pkParent->DetachChild(pkNode);
            pkParent->Update(0.0f);
        }
    }

    return bResult;
}
//---------------------------------------------------------------------------
int Room_MaxPoly::UpdateRoom(float fTime)
{
    Room_SingleDoor::UpdateRoom(fTime);
    
    if (m_pkPerfOpt)
        m_pkPerfOpt->Update(fTime);

    return 0;
}
//---------------------------------------------------------------------------
int Room_MaxPoly::RenderRoom(float fTime)
{
    if (m_pkPerfOpt)
        m_pkPerfOpt->Render();

    return 0;
}
//---------------------------------------------------------------------------
bool Room_MaxPoly::PrePrecacheProcess(void)
{
    Room_SingleDoor::PrePrecacheProcess();

    m_spNode = new NiNode;
    assert(m_spNode);
    NiTransform kTrans = m_spNode_Center->GetWorldTransform();
    m_spNode->SetWorldTranslate(kTrans.m_Translate);
    m_spNode->SetWorldRotate(kTrans.m_Rotate);
    m_spNode->SetWorldScale(kTrans.m_fScale);

    m_spNode_Root->GetAt(0)->SetAppCulled(true);

    // Create an instance of the performance optimizer
    MadLab* pkMadLab = MadLab::GetMadLab();

    PerformanceOptimizing::SetRecursivePrecacheGeometryFunction(
        MadLabUtils::PrecacheGeometryRecursive);
    PerformanceOptimizing::SetFrameRate(
        MadLab::GetMadLab()->GetFrameRateInstance());
    PerformanceOptimizing::SetPathPrefix("MAXPOLY\\");

    PerformanceOptimizing::ClearStaticModelFiles();
    PerformanceOptimizing::ClearAnimatedModelFiles();

    // Only file needed - each platform-specific directory
    // will contain the correct version!
    PerformanceOptimizing::AddStaticModelFile("MAXPOLY\\EYE.NIF");

    m_pkPerfOpt = PerformanceOptimizing::Create(pkMadLab->GetCamera(), 
        pkMadLab->GetScreenSpaceCamera(), m_spNode, m_spMeshContainer);
    if (!m_pkPerfOpt)
        NiOutputDebugString("Failed to create PerfOpt instance!\n");
    else
    {
        m_pkPerfOpt->EnableScreenConsole(true);
    }

    m_spMeshContainer->GetParent()->DetachChild(m_spMeshContainer);

    return true;
}
//---------------------------------------------------------------------------
// Input-handling overrides
//---------------------------------------------------------------------------
void Room_MaxPoly::ProcessInput()
{
    if (m_pkPerfOpt)
    {
        m_pkPerfOpt->ProcessInput();
    }

    Room_SingleDoor::ProcessInput();
}
//---------------------------------------------------------------------------
void Room_MaxPoly::OnEnterRoom(void)
{
    MadLab::GetMadLab()->SetProcessCameraController(false);

    Room_SingleDoor::OnEnterRoom();
}
//---------------------------------------------------------------------------
