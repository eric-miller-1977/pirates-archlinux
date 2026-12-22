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
#include "SampleImportPlugin.h"
#include "SampleProcessPlugin.h"
#include "SampleExportPlugin.h"
#include "SampleViewerPlugin.h"

//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY void GetPlugins(NiTPtrSet<NiPluginPtr>& kPluginArray)
{
    // This method is the entry point for the plug-in DLL system. We add the
    // plug-ins that this DLL supports to the global list of plug-ins through
    // the NiPtrSet. If this method is not implemented, the plug-in DLL will
    // fail to load.

    kPluginArray.Add(new SampleImportPlugin);
    kPluginArray.Add(new SampleProcessPlugin);
    kPluginArray.Add(new SampleExportPlugin);
    kPluginArray.Add(new SampleViewerPlugin);
}
//---------------------------------------------------------------------------
