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

#ifndef NIANIMATIONLOOPCOMMAND_H
#define NIANIMATIONLOOPCOMMAND_H

//#include "NiSceneCommand.h"
//#include "NiSceneViewer.h"

// Command Class:   AnimationLoop
// Command Purpose: To loop the animation of the world using sceneviewer start and end times
// Command String Syntax: ANIMATION_LOOP_TOGGLE() SINGLE

class NiAnimationLoopCommand : public NiSceneCommand
{
public:
    NiAnimationLoopCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    ~NiAnimationLoopCommand();
    bool Apply(NiSceneViewer* pkViewer);
    static NiCommandID GetClassID();
    static unsigned int GetParameterCount();
    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();
    static void Register();
protected:
    static NiCommandID ms_kID;
};

#endif