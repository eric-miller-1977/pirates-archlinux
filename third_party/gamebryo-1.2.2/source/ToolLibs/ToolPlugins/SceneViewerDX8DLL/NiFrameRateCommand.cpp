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
#include "NiFrameRateCommand.h"
#include "NiMain.h"

NiCommandID NiFrameRateCommand::ms_kID = 0;
                         

//---------------------------------------------------------------------------
NiFrameRateCommand::NiFrameRateCommand()
{
}
//---------------------------------------------------------------------------
bool NiFrameRateCommand::Apply(NiSceneViewer* pkViewer)
{
    pkViewer->EnableFrameRateStats(!pkViewer->IsFrameRateStatsEnabled());
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiFrameRateCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiFrameRateCommand::~NiFrameRateCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiFrameRateCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiFrameRateCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiFrameRateCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Frame Rate Indicator");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiFrameRateCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("FRAMERATE",
        NiFrameRateCommand::Create);
}
//---------------------------------------------------------------------------
