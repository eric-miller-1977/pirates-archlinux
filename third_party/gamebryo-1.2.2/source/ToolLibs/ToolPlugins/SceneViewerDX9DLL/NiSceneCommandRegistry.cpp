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

#include "stdafx.h"  
#include "NiSceneCommandRegistry.h"
#include <NiSystem.h>
#include "NiSceneCommand.h"

NiTArray<char*> NiSceneCommandRegistry::ms_acCommandIDStrings;
NiTArray<CommandCreationFunction> 
    NiSceneCommandRegistry::ms_afnCreateFunctions;

//---------------------------------------------------------------------------
NiCommandID NiSceneCommandRegistry::RegisterCommand(char* pcCommandName, 
    CommandCreationFunction pfnFunc)
{
    if (pcCommandName == NULL || pfnFunc == NULL)
        return NI_NOCOMMAND;

    if (ms_acCommandIDStrings.GetSize() == 0)
    {
        ms_acCommandIDStrings.Add("NO_COMMAND");
        ms_afnCreateFunctions.Add(&NiSceneCommand::Create);
    }

    for (unsigned int ui = 0; ui < ms_acCommandIDStrings.GetSize(); ui++)
    {
        if (NiStricmp(ms_acCommandIDStrings.GetAt(ui), pcCommandName) == 0)
        {
            assert(pfnFunc == ms_afnCreateFunctions.GetAt(ui));
            return (NiCommandID) ui;
        }
    }
    NiCommandID kReturnID = ms_acCommandIDStrings.GetSize();
    ms_acCommandIDStrings.Add(pcCommandName);
    ms_afnCreateFunctions.Add(pfnFunc);
    return kReturnID;
}
//---------------------------------------------------------------------------
NiSceneCommand* NiSceneCommandRegistry::CreateCommand(NiCommandID kId,
    NiSceneCommandInfo* pkInfo)
{  
    CommandCreationFunction pkFunction = 
        (CommandCreationFunction)ms_afnCreateFunctions.GetAt(kId);
    if (pkFunction != NULL)
    {
        return pkFunction(pkInfo);
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------
char* NiSceneCommandRegistry::GetCommandName(NiCommandID kId)
{
    if (kId >= ms_acCommandIDStrings.GetSize())
        return NULL;

    char* pcName = ms_acCommandIDStrings.GetAt(kId);
    return pcName;
}
//---------------------------------------------------------------------------
NiCommandID NiSceneCommandRegistry::GetCommandID(char* pcName)
{
    if (pcName == NULL)
        return NI_NOCOMMAND;

    for (unsigned int ui = 0; ui < ms_acCommandIDStrings.GetSize(); ui++)
    {
        if (NiStricmp(ms_acCommandIDStrings.GetAt(ui), pcName) == 0)
        {
            return (NiCommandID) ui;
        }
    }

    return NI_NOCOMMAND;
}
//---------------------------------------------------------------------------
bool NiSceneCommandRegistry::IsInitialized()
{
    if (ms_acCommandIDStrings.GetSize() < 1 || 
        ms_afnCreateFunctions.GetSize() < 1)
    {
        return false;
    }
    else
    {
        return true;
    }
}
//---------------------------------------------------------------------------
NiCommandID NiSceneCommandRegistry::GetStartCommandID()
{
    if (IsInitialized())
        return (NiCommandID)1;
    else
        return NI_NOCOMMAND;
}

//---------------------------------------------------------------------------
NiCommandID NiSceneCommandRegistry::GetEndCommandID()
{
    if (IsInitialized())
        return ms_acCommandIDStrings.GetSize();
    else
        return NI_NOCOMMAND;
}
//---------------------------------------------------------------------------

