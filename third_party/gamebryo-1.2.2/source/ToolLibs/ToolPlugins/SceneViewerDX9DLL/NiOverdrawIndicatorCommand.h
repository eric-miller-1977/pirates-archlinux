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

#ifndef NIOVERDRAWINDICATORCOMMAND_H
#define NIOVERDRAWINDICATORCOMMAND_H

//#include "NiSceneCommand.h"
//#include "NiSceneViewer.h"
//#include <NiUniversalTypes.h>

// Command Class:   OverdrawIndicator
// Command ClassID: 15
// Command Purpose: To toggle the OverdrawIndicator mode on or off
// Command String Syntax: OVERDRAW() SINGLE

class NiOverdrawIndicatorCommand : public NiSceneCommand
{
public:
    NiOverdrawIndicatorCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    ~NiOverdrawIndicatorCommand();
    bool Apply(NiSceneViewer* pkViewer);
    NiCommandID GetClassID();
    static void Register();

    static void RegisterListener(NiWindowRef kWnd, int iMsgID);

    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();

    static void CleanUp();

protected:
    void CreateOverdrawIndicator();
    void SetOverdraw(bool bEnable, NiSceneViewer* pkViewer);
    static NiWindowRef m_kWnd;
    static int m_iMsgID;

    NiStencilProperty* GetStencilProperty(NiNode* pkScene);
    
    // support for overdraw metering
    static NiScreenPolygonPtr ms_spBlueLevel;
    static NiScreenPolygonPtr ms_spGreenLevel;
    static NiScreenPolygonPtr ms_spYellowLevel;
    static NiScreenPolygonPtr ms_spRedLevel;
    static NiScreenPolygonPtr ms_spWarning;
    static NiStencilPropertyPtr ms_spStencil;
    static NiCommandID ms_kID;
};

#endif