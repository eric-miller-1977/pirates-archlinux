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

#include "stdafx.h"
#include "MUIZoomExtentsCommand.h"
#include "MFramework.h"
#include "MSharedData.h"
using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MUIZoomExtentsCommand::MUIZoomExtentsCommand()
{
    m_pkOrbitPt = NULL;
}
//---------------------------------------------------------------------------
String* MUIZoomExtentsCommand::GetName()
{
    return "Zoom Extents";
}
//---------------------------------------------------------------------------
void MUIZoomExtentsCommand::SetOrbitPoint(MOrbitPoint* pkOrbitPt)
{
    m_pkOrbitPt = pkOrbitPt;
}
//---------------------------------------------------------------------------
bool MUIZoomExtentsCommand::Execute(MUIState* pkState)
{
    MCamera* pkMCamera = MFramework::Instance->Renderer->ActiveCamera;
    assert(pkMCamera);

    NiCamera* pkCamera = pkMCamera->GetCamera();
    if (!pkCamera)
        return false;

    MSharedData* pkSharedData = MSharedData::Instance;
    pkSharedData->Lock();

    NiAVObject* pkScene = pkSharedData->GetScene(MSharedData::CHARACTER_INDEX);
    bool bZoomExtents = true;
    
    if (!pkScene)
    {
        pkScene = pkSharedData->GetScene(MSharedData::BACKGROUND_INDEX);
        bZoomExtents = false;
    }

    if (!pkScene)
    {
        pkSharedData->Unlock();
        return false;
    }

    if (m_pkOrbitPt)
    {
        m_pkOrbitPt->ResetOrbitPoint();
        m_pkOrbitPt->Update(0.0f);
    }

    pkMCamera->CalcCameraFrustum(pkScene);
    if (bZoomExtents)
        pkMCamera->ZoomExtents();
    else
        pkMCamera->CenterToScene(pkScene);

    pkMCamera->Update(0.0f);

    
    pkSharedData->Unlock();
    OnCommandExecuted(this);
    return true;
}
//---------------------------------------------------------------------------
void MUIZoomExtentsCommand::DeleteContents()
{
}
//---------------------------------------------------------------------------
void MUIZoomExtentsCommand::RefreshData()
{
    DeleteContents();
}
//---------------------------------------------------------------------------
bool MUIZoomExtentsCommand::GetEnabled()
{
    return m_pkOrbitPt != NULL;
}
//---------------------------------------------------------------------------
MUICommand::CommandType MUIZoomExtentsCommand::GetCommandType()
{
    return MUICommand::ZOOM_EXTENTS;
}
//---------------------------------------------------------------------------
