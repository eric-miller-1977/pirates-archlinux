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

#ifndef NISCENECOMMANDFACTORY_H
#define NISCENECOMMANDFACTORY_H

#include "NiSceneCommandClasses.h"
#include "NiUIMap.h"
#include <NiRefObject.h>
#include "NiSceneMouseCommandInfo.h"
#include "NiSceneKeyboardCommandInfo.h"
#include "NiSceneGamePadCommandInfo.h"

class NiSceneCommandFactory: public NiRefObject
{
public:
    NiSceneCommandFactory(NiUIMap* pkParent);
    void SetParent(NiUIMap* pkParent);

    NiSceneCommand* CreateSceneKeyboardCommand(
        NiSceneKeyboardCommandInfo* pkInfo);      
    NiSceneCommand* CreateSceneMouseCommand(
        NiSceneMouseCommandInfo* pkInfo, int iDX, int iDY, int iX, int iY, 
        short sWheelDelta = 0);      
    NiSceneCommand* CreateSceneGamePadCommand(
        NiSceneGamePadCommandInfo* pkInfo, int iDx, int iDy, int iX, int iY, 
        float fDeadzonePercentage);   
    NiSceneCommand* CreateSceneCommand(NiSceneCommandInfo* pkInfo);
protected:
    NiUIMap* m_pkParent;

    void AddToScaleFactor(NiSceneCommandInfo::UserInterfaceType m_eType, 
        float fScale);
    float m_fScaleFactorGamePad;
    float m_fScaleFactorMouse;
    float m_fScaleFactorKeyboard;
    NiCommandID m_kSpecialCaseClassID;
};

NiSmartPointer(NiSceneCommandFactory);
#endif