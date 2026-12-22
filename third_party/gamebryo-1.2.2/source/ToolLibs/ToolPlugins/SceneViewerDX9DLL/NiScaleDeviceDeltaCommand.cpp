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

#include "NiScaleDeviceDeltaCommand.h"
#include "NiSceneGamePadCommandInfo.h"
#include "NiSceneMouseCommandInfo.h"
#include "NiSceneKeyboardCommandInfo.h"

NiCommandID NiScaleDeviceDeltaCommand::ms_kID = 0;

//---------------------------------------------------------------------------
NiScaleDeviceDeltaCommand::NiScaleDeviceDeltaCommand()
{
}
//---------------------------------------------------------------------------
NiSceneCommand* NiScaleDeviceDeltaCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiScaleDeviceDeltaCommand();
}
//---------------------------------------------------------------------------
bool NiScaleDeviceDeltaCommand::Apply(NiSceneViewer* pkViewer)
{
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiScaleDeviceDeltaCommand::GetClassID() 
{
    return ms_kID;
}

//---------------------------------------------------------------------------
unsigned int NiScaleDeviceDeltaCommand::GetParameterCount()
{
    return 1;
}
//---------------------------------------------------------------------------
char* NiScaleDeviceDeltaCommand::GetParameterName(unsigned int uiWhichParam) 
{
    char* pcString = new char[256];
    switch(uiWhichParam)
    {
        case 0:
            strcpy(pcString, "Device Scale Factor");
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
    NiScaleDeviceDeltaCommand::GetDefaultCommandParamaterizations()
{
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    
    NiSceneCommandInfo* pkCommandInfo = new NiSceneGamePadCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Increase GamePad Input Rate");
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneGamePadCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Decrease GamePad Input Rate");
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneMouseCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Increase Mouse Input Rate");
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneMouseCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Decrease Mouse Input Rate");
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkArray->Add(pkCommandInfo);

    pkCommandInfo = new NiSceneKeyboardCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Increase Keyboard Input Rate");
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneKeyboardCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Decrease Keyboard Input Rate");
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkArray->Add(pkCommandInfo);

    return pkArray;
}
//---------------------------------------------------------------------------
void NiScaleDeviceDeltaCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("SCALE_DEVICE_DELTA",
        NiScaleDeviceDeltaCommand::Create);
}
//---------------------------------------------------------------------------
