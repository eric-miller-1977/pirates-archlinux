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

#ifndef NISCALEDEVICEDELTACOMMAND_H
#define NISCALEDEVICEDELTACOMMAND_H

#include "NiSceneCommand.h"

class NiScaleDeviceDeltaCommand : public NiSceneCommand
{
public:
    NiScaleDeviceDeltaCommand();
    static NiSceneCommand* Create(NiSceneCommandInfo* pkInfo);
    bool Apply(NiSceneViewer* pkViewer);

    static void Register();
    NiCommandID GetClassID();

    unsigned int GetParameterCount();
    char* GetParameterName(unsigned int uiWhichParam) ;
    NiTArray<NiSceneCommandInfo*>* GetDefaultCommandParamaterizations();

protected:
    static NiCommandID ms_kID;
};

#endif