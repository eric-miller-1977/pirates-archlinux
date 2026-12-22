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

#ifndef NIWIREFRAMECOMMAND_H
#define NIWIREFRAMECOMMAND_H

//#include "NiSceneCommand.h"
//#include "NiSceneViewer.h"
//#include <NiUniversalTypes.h>
// Command Class:   Wireframe
// Command ClassID: 6
// Command Purpose: To toggle the wireframe mode on or off
// Command String Syntax: WIREFRAME() SINGLE

class NiWireframeCommand : public NiSceneCommand
{
public:
    NiWireframeCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    ~NiWireframeCommand();
    bool Apply(NiSceneViewer* pkViewer);
    NiCommandID GetClassID();
    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();
    static void Register();

    static void RegisterListener(NiWindowRef kWnd, int iMsgID);

protected:
    NiWireframeProperty* GetWireframeProperty(NiNode* pkScene);
    static NiCommandID ms_kID;
    static NiWindowRef ms_kWnd;
    static int ms_iMsgID;

};

#endif