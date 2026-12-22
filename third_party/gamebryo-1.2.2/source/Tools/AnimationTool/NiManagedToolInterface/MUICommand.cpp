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
#include "MUICommand.h"


using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MUICommand::MUICommand()
{
}
//---------------------------------------------------------------------------
String* MUICommand::GetName()
{
    return NULL;
}
//---------------------------------------------------------------------------
bool MUICommand::Execute(MUIState* pkState)
{
    return false;
}
//---------------------------------------------------------------------------
void MUICommand::DeleteContents()
{
}
//---------------------------------------------------------------------------
void MUICommand::RefreshData()
{
    DeleteContents();
}
//---------------------------------------------------------------------------
bool MUICommand::IsToggle()
{
    return false;
}
//---------------------------------------------------------------------------
bool MUICommand::GetEnabled()
{
    return false;
}
//---------------------------------------------------------------------------
bool MUICommand::GetActive()
{
    return true;
}
//---------------------------------------------------------------------------
void MUICommand::Update(float fTime)
{
}
//---------------------------------------------------------------------------
