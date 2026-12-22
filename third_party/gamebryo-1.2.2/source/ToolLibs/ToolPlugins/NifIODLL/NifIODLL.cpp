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
#include "NifImportPlugin.h"
#include "NifExportPlugin.h"

//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY void GetPlugins(NiTPtrSet<NiPluginPtr>& kPluginArray)
{
    kPluginArray.Add(new NifImportPlugin);
    kPluginArray.Add(new NifExportPlugin);
}
//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
//---------------------------------------------------------------------------
