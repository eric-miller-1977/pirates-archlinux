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
#include "NiAnimationFreezeCommand.h"

NiCommandID NiAnimationFreezeCommand::ms_kID = 0;
                  
//---------------------------------------------------------------------------
NiAnimationFreezeCommand::NiAnimationFreezeCommand()
{
}
//---------------------------------------------------------------------------
bool NiAnimationFreezeCommand::Apply(NiSceneViewer* pkViewer)
{
    pkViewer->SetAnimationMode(!pkViewer->GetAnimationMode());
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiAnimationFreezeCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiAnimationFreezeCommand::~NiAnimationFreezeCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiAnimationFreezeCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiAnimationFreezeCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiAnimationFreezeCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Animation Pause");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiAnimationFreezeCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("ANIMATION_FREEZE", 
        NiAnimationFreezeCommand::Create);

}
//---------------------------------------------------------------------------
