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
#include "MUIToggleBackgroundVisibilityCommand.h"
#include "MFramework.h"
#include "MSharedData.h"
using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MUIToggleBackgroundVisibilityCommand::MUIToggleBackgroundVisibilityCommand()
{
    m_bOn = true;
}
//---------------------------------------------------------------------------
String* MUIToggleBackgroundVisibilityCommand::GetName()
{
    return "Toggle Background Visibility";
}
//---------------------------------------------------------------------------
bool MUIToggleBackgroundVisibilityCommand::Execute(MUIState* pkState)
{
    MSharedData* pkSharedData = MSharedData::Instance;
    pkSharedData->Lock();

    NiAVObject* pkBackground = pkSharedData->GetScene(MSharedData::BACKGROUND_INDEX);
    if (pkBackground)
    {
        m_bOn = !m_bOn;
        pkBackground->SetAppCulled(!m_bOn);
    }

    pkSharedData->Unlock();
    OnCommandExecuted(this);
    OnCommandStateChanged(this);
    return true;
}
//---------------------------------------------------------------------------
void MUIToggleBackgroundVisibilityCommand::DeleteContents()
{
}
//---------------------------------------------------------------------------
void MUIToggleBackgroundVisibilityCommand::RefreshData()
{
    DeleteContents();
    MSharedData* pkSharedData = MSharedData::Instance;
    pkSharedData->Lock();

    NiAVObject* pkBackground = pkSharedData->GetScene(MSharedData::BACKGROUND_INDEX);
    
    if (pkBackground)
    {
        pkBackground->SetAppCulled(!m_bOn);
    }
    pkSharedData->Unlock();
    OnCommandStateChanged(this);
}
//---------------------------------------------------------------------------
bool MUIToggleBackgroundVisibilityCommand::GetActive()
{
    return m_bOn;
}
//---------------------------------------------------------------------------
bool MUIToggleBackgroundVisibilityCommand::GetEnabled()
{
    return true;
}
//---------------------------------------------------------------------------
MUICommand::CommandType MUIToggleBackgroundVisibilityCommand::GetCommandType()
{
    return MUICommand::TOGGLE_BACKGROUND_SCENE_VIS;
}
//---------------------------------------------------------------------------
