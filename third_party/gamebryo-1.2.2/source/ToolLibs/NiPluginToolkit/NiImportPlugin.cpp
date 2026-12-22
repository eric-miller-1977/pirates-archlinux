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

#include "NiImportPlugin.h"
#include "NiImportPluginInfo.h"

NiImplementRTTI(NiImportPlugin, NiPlugin);

//---------------------------------------------------------------------------
NiImportPlugin::NiImportPlugin(const char* pcName, const char* pcVersion,
    const char* pcShortDescription, const char* pcLongDescription) :
    NiPlugin(pcName, pcVersion, pcShortDescription, pcLongDescription)
{
}
//---------------------------------------------------------------------------
bool NiImportPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    if (NiIsKindOf(NiImportPluginInfo, pkInfo))
    {
        return CanImport((NiImportPluginInfo*) pkInfo);
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiImportPlugin::Execute(const NiPluginInfo* pkInfo)
{
    if (NiIsKindOf(NiImportPluginInfo, pkInfo))
    {
        return Import((NiImportPluginInfo*) pkInfo);
    }
    else
    {
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
    }
}
//---------------------------------------------------------------------------
