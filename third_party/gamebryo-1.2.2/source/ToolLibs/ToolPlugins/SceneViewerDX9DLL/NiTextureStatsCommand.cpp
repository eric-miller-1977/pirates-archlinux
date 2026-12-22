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
#include "NiTextureStatsCommand.h"
#include "NiMain.h"

NiCommandID NiTextureStatsCommand::ms_kID = 0;
//---------------------------------------------------------------------------
NiTextureStatsCommand::NiTextureStatsCommand()
{
}
//---------------------------------------------------------------------------
bool NiTextureStatsCommand::Apply(NiSceneViewer* pkViewer)
{
    pkViewer->EnableTextureStats(!pkViewer->IsTextureStatsEnabled());
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiTextureStatsCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiTextureStatsCommand::~NiTextureStatsCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiTextureStatsCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiTextureStatsCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiTextureStatsCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Texture Stats Indicator");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiTextureStatsCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("TEXTURE_STATS",
        NiTextureStatsCommand::Create);
}
//---------------------------------------------------------------------------
