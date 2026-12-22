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
#include "NiScreenConsoleCommand.h"
#include "NiMain.h"

NiCommandID NiScreenConsoleCommand::ms_kID = 0;

//---------------------------------------------------------------------------
NiScreenConsoleCommand::NiScreenConsoleCommand()
{
}
//---------------------------------------------------------------------------
bool NiScreenConsoleCommand::Apply(NiSceneViewer* pkViewer)
{
    pkViewer->EnableScreenConsole(!pkViewer->IsScreenConsoleEnabled()); 
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiScreenConsoleCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiScreenConsoleCommand::~NiScreenConsoleCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiScreenConsoleCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiScreenConsoleCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiScreenConsoleCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Screen Console");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiScreenConsoleCommand::Register()
{

    ms_kID = NiSceneCommandRegistry::RegisterCommand("SCREEN_CONSOLE",
        NiScreenConsoleCommand::Create);
}
//---------------------------------------------------------------------------
