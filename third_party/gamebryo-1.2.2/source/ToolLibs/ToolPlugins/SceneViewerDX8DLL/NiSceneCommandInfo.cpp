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

#include "NiSceneCommandInfo.h"
//---------------------------------------------------------------------------
NiSceneCommandInfo::NiSceneCommandInfo()
{
    m_lModifiers = 0;
    m_eDeviceState = NiDevice::DEVICE_ERROR;
    m_eType = UI_TYPE_NONE;
    m_fSystemDependentScaleFactor = 1.0f;
    m_iPriority = -1;
    m_uiClassID = 0;
    m_pcName = NULL;
}
//---------------------------------------------------------------------------
NiSceneCommandInfo::~NiSceneCommandInfo()
{
    m_kParamList.RemoveAll();
    delete[] m_pcName;
}
//---------------------------------------------------------------------------
NiSceneCommandInfo* NiSceneCommandInfo::Clone()
{
    return NULL;
}
//---------------------------------------------------------------------------
void NiSceneCommandInfo::SetName(char* pcName)
{
    if (pcName == NULL)
        return;
    delete[] m_pcName;
    m_pcName = new char[256];
    strcpy(m_pcName, pcName);
}
//---------------------------------------------------------------------------

