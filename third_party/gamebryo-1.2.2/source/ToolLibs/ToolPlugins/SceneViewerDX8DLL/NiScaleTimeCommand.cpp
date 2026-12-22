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
#include "NiScaleTimeCommand.h"
#include "NiMain.h"

NiCommandID NiScaleTimeCommand::ms_kID = 0;
//---------------------------------------------------------------------------
NiScaleTimeCommand::NiScaleTimeCommand(float fScale)
{
    m_fScale = 1.0f;
}
//---------------------------------------------------------------------------
bool NiScaleTimeCommand::Apply(NiSceneViewer* pkViewer)
{
    pkViewer->SetAnimationSpeed(pkViewer->GetAnimationSpeed() + m_fScale);
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiScaleTimeCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiScaleTimeCommand::~NiScaleTimeCommand()
{

}
//---------------------------------------------------------------------------
NiSceneCommand* NiScaleTimeCommand::Create(NiSceneCommandInfo* pkInfo)
{
    if (pkInfo == NULL)
        return new NiScaleTimeCommand(0.0f);
    if (pkInfo->m_kParamList.GetSize() == 1)
        return new NiScaleTimeCommand(pkInfo->m_kParamList.GetAt(0));
    else
        return NULL;
}
//---------------------------------------------------------------------------
unsigned int NiScaleTimeCommand::GetParameterCount()
{
    return 1;
}
//---------------------------------------------------------------------------
char* NiScaleTimeCommand::GetParameterName(unsigned int uiWhichParam) 
{
    char* pcString = new char[256];
    switch(uiWhichParam)
    {
        case 0:
            strcpy(pcString, "Time Scale Factor");
            break;
        default:
            delete[] pcString;
            return NULL;
            break;
    }
    return pcString;       
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiScaleTimeCommand::GetDefaultCommandParamaterizations()
{
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Unit Increase Time");
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Unit Decrease Time");
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkArray->Add(pkCommandInfo);
    
    return pkArray;
}
//---------------------------------------------------------------------------
void NiScaleTimeCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("SCALE_TIME",
        NiScaleTimeCommand::Create);
}
//---------------------------------------------------------------------------

