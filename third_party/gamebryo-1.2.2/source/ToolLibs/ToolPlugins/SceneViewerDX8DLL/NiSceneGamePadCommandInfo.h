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

#ifndef NISCENEGAMEPADCOMMANDINFO_H
#define NISCENEGAMEPADCOMMANDINFO_H
#include "NiSceneCommandInfo.h"
#include "NiSceneGamePad.h"

class NiSceneGamePadCommandInfo : 
    public NiSceneCommandInfo
{
public:
    NiSceneGamePadCommandInfo();
    NiSceneGamePadCommandInfo(NiSceneCommandInfo* pkOldInfo);

    NiSceneCommandInfo* Clone();

    int m_iDxAffectedParameterIndex;
    int m_iDyAffectedParameterIndex;
    int m_iXAffectedParameterIndex;
    int m_iYAffectedParameterIndex;

    NiSceneGamePad::AnalogStick m_eStick;
    NiSceneGamePad::AnalogDirection m_eDirection;
};
NiSmartPointer(NiSceneGamePadCommandInfo);
#endif