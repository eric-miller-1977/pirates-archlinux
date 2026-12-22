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

#ifndef NIGEOMETRYSTATSCOMMAND_H
#define NIGEOMETRYSTATSCOMMAND_H

//#include "NiSceneCommand.h"
//#include "NiSceneViewer.h"

// Command Class:   GeometryStats
// Command ClassID: 12
// Command Purpose: To toggle the GeometryStats mode on or off
// Command String Syntax: GeometryStats() SINGLE

class NiGeometryStatsCommand : public NiSceneCommand
{
public:
    NiGeometryStatsCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    ~NiGeometryStatsCommand();
    bool Apply(NiSceneViewer* pkViewer);
    NiCommandID GetClassID();
    static void Register();
    
    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();

protected:
    static NiCommandID ms_kID;
};

#endif