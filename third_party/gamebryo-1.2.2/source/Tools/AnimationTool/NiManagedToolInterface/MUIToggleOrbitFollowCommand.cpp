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
#include "MUIToggleOrbitFollowCommand.h"
using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MUIToggleOrbitFollowCommand::MUIToggleOrbitFollowCommand()
{
    m_pkOrbitPt = NULL;
}
//---------------------------------------------------------------------------
String* MUIToggleOrbitFollowCommand::GetName()
{
    return "Toggle Orbit Follow";
}
//---------------------------------------------------------------------------
bool MUIToggleOrbitFollowCommand::Execute(MUIState* pkState)
{
    if (m_pkOrbitPt != NULL)
        m_pkOrbitPt->Follow = !m_pkOrbitPt->Follow;
    OnCommandExecuted(this);
    OnCommandStateChanged(this);
    return true;
}
//---------------------------------------------------------------------------
void MUIToggleOrbitFollowCommand::DeleteContents()
{
}
//---------------------------------------------------------------------------
void MUIToggleOrbitFollowCommand::RefreshData()
{
    DeleteContents();
    OnCommandStateChanged(this);
}
//---------------------------------------------------------------------------
bool MUIToggleOrbitFollowCommand::IsToggle()
{
    return true;
}
//---------------------------------------------------------------------------
bool MUIToggleOrbitFollowCommand::GetActive()
{
    if (m_pkOrbitPt != NULL)
        return m_pkOrbitPt->Follow;
    else
        return false;
}
//---------------------------------------------------------------------------
bool MUIToggleOrbitFollowCommand::GetEnabled()
{
    return true;
}
//---------------------------------------------------------------------------
MUICommand::CommandType MUIToggleOrbitFollowCommand::GetCommandType()
{
    return MUICommand::TOGGLE_ORBIT_FOLLOW;
}
//---------------------------------------------------------------------------
void MUIToggleOrbitFollowCommand::SetOrbitPoint(MOrbitPoint* pkOrbitPt)
{
    m_pkOrbitPt = pkOrbitPt;
}
//---------------------------------------------------------------------------
