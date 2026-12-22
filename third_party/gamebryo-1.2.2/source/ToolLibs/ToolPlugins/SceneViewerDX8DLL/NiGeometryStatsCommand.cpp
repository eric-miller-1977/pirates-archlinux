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
#include "NiGeometryStatsCommand.h"
#include "NiMain.h"

NiCommandID NiGeometryStatsCommand::ms_kID = 0;

//---------------------------------------------------------------------------
NiGeometryStatsCommand::NiGeometryStatsCommand()
{
}
//---------------------------------------------------------------------------
bool NiGeometryStatsCommand::Apply(NiSceneViewer* pkViewer)
{
   pkViewer->EnableGeometryStats(!pkViewer->IsGeometryStatsEnabled());
   return true;
}
//---------------------------------------------------------------------------
NiCommandID NiGeometryStatsCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiGeometryStatsCommand::~NiGeometryStatsCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiGeometryStatsCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiGeometryStatsCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiGeometryStatsCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Geometry Stats Indicator");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiGeometryStatsCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("GEOMETRY_STATS",
        NiGeometryStatsCommand::Create);
}
//---------------------------------------------------------------------------
