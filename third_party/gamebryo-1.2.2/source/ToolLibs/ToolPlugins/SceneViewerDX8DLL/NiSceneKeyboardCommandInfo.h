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

#ifndef NISCENEKEYBOARDCOMMANDINFO_H
#define NISCENEKEYBOARDCOMMANDINFO_H
#include "NiSceneCommandInfo.h"
#include "NiSceneKeyboard.h"

class NiSceneKeyboardCommandInfo : 
    public NiSceneCommandInfo
{
public:
    NiSceneKeyboardCommandInfo();
    NiSceneKeyboardCommandInfo(NiSceneCommandInfo* pkOldInfo);
    NiSceneCommandInfo* Clone();
    
    NiSceneKeyboard::KeyCode m_eKey;          
};

NiSmartPointer(NiSceneKeyboardCommandInfo);

#endif