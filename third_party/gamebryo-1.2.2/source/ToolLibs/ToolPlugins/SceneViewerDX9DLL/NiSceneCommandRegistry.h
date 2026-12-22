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

#ifndef NISCENECOMMANDREGISTRY_H
#define NISCENECOMMANDREGISTRY_H

#include "NiTArray.h"

class NiSceneCommand;
class NiSceneCommandInfo;

typedef unsigned int NiCommandID;
typedef NiSceneCommand* (*CommandCreationFunction) (NiSceneCommandInfo*); 
//typedef void (*CreateFunction)(NiStream&,NiObject*&);

#define NI_NOCOMMAND 0

class NiSceneCommandRegistry
{ 
public:
    static NiCommandID RegisterCommand(char* pcCommandName, 
        CommandCreationFunction pfnFunc);

    static NiSceneCommand* CreateCommand(NiCommandID kId, 
        NiSceneCommandInfo* pkInfo);
    static char* GetCommandName(NiCommandID kId);
    static NiCommandID GetStartCommandID();
    static NiCommandID GetEndCommandID();
    static NiCommandID GetCommandID(char* pcName);
    static bool IsInitialized();

protected:
    static NiTArray<char*> ms_acCommandIDStrings;
    static NiTArray<CommandCreationFunction> ms_afnCreateFunctions;

};
#endif