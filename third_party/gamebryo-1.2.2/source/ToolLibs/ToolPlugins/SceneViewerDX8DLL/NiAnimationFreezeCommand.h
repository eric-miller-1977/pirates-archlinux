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

#ifndef NIANIMATIONFREEZECOMMAND_H
#define NIANIMATIONFREEZECOMMAND_H

//#include "NiSceneCommand.h"
//#include "NiSceneViewer.h"

// Command Class:   AnimationFreeze
// Command ClassID: 7
// Command Purpose: To pause the animation of the world
// Command String Syntax: ANIMATION_FREEZE_TOGGLE() SINGLE

class NiAnimationFreezeCommand : public NiSceneCommand
{
public:
    NiAnimationFreezeCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    ~NiAnimationFreezeCommand();
    bool Apply(NiSceneViewer* pkViewer);
    static NiCommandID GetClassID();
    static unsigned int GetParameterCount();
    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();
    static void Register();
protected:
    static NiCommandID ms_kID;
};

#endif