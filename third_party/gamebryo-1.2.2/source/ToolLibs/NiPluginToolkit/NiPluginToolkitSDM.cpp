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

#include "NiPluginToolkitSDM.h"
#include <NiSDMMacros.h>
#include "NiPluginHelpers.h"

NiImplementSDMConstructor(NiPluginToolkit);
NiImplementDllMain(NiPluginToolkit);

//---------------------------------------------------------------------------
void NiPluginToolkitSDM::Init()
{
    NiImplementSDMInitCheck();
}
//---------------------------------------------------------------------------
void NiPluginToolkitSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiPluginHelpers::_SDMShutdown();
}
//---------------------------------------------------------------------------
