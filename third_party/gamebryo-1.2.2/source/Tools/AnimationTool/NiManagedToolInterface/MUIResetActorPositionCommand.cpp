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
#include "MUIResetActorPositionCommand.h"
#include "MFramework.h"
#include "MSharedData.h"
#include "MUIState.h"
using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MUIResetActorPositionCommand::MUIResetActorPositionCommand()
{

}
//---------------------------------------------------------------------------
String* MUIResetActorPositionCommand::GetName()
{
    return "Reset Actor Position";
}
//---------------------------------------------------------------------------
bool MUIResetActorPositionCommand::Execute(MUIState* pkState)
{
    MSharedData* pkSharedData = MSharedData::Instance;
    pkSharedData->Lock();

    NiActorManager* pkActor = pkSharedData->GetActorManager();
    if (!pkActor)
    {
        pkSharedData->Unlock();
        return false;
    }

    if (!pkActor->GetControllerManager())
    {
        pkSharedData->Unlock();
        return false;
    }
    
    pkActor->GetControllerManager()->ClearCumulativeAnimations();

    pkSharedData->Unlock();
    OnCommandExecuted(this);
    return true;
}
//---------------------------------------------------------------------------
void MUIResetActorPositionCommand::DeleteContents()
{
}
//---------------------------------------------------------------------------
void MUIResetActorPositionCommand::RefreshData()
{
    DeleteContents();
}
//---------------------------------------------------------------------------
bool MUIResetActorPositionCommand::GetEnabled()
{
    MSharedData* pkSharedData = MSharedData::Instance;
    pkSharedData->Lock();

    NiActorManager* pkActor = pkSharedData->GetActorManager();
    if (!pkActor)
    {
        pkSharedData->Unlock();
        return false;
    }

    if (!pkActor->GetControllerManager())
    {
        pkSharedData->Unlock();
        return false;
    }
    
    pkSharedData->Unlock();
    return true;
}
//---------------------------------------------------------------------------
MUICommand::CommandType MUIResetActorPositionCommand::GetCommandType()
{
    return MUICommand::RESET_ACTOR_POSITION;
}
//---------------------------------------------------------------------------
