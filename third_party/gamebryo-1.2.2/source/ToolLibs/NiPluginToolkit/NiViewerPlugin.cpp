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

#include "NiViewerPlugin.h"
#include "NiViewerPluginInfo.h"

NiImplementRTTI(NiViewerPlugin, NiPlugin);

//---------------------------------------------------------------------------
NiViewerPlugin::NiViewerPlugin(const char* pcName, const char* pcVersion,
    const char* pcShortDescription, const char* pcLongDescription) :
    NiPlugin(pcName, pcVersion, pcShortDescription, pcLongDescription)
{
}
//---------------------------------------------------------------------------
bool NiViewerPlugin::CanExecute(NiPluginInfo* pkInfo)
{
    if (NiIsKindOf(NiViewerPluginInfo, pkInfo))
        return CanView((NiViewerPluginInfo*) pkInfo);
    else
        return false;
}
//---------------------------------------------------------------------------
NiExecutionResultPtr NiViewerPlugin::Execute(const NiPluginInfo* pkInfo)
{
    if (NiIsKindOf(NiViewerPluginInfo, pkInfo))
        return View((NiViewerPluginInfo*) pkInfo);
    else
        return new NiExecutionResult(NiExecutionResult::EXECUTE_FAILURE);
}
//---------------------------------------------------------------------------
