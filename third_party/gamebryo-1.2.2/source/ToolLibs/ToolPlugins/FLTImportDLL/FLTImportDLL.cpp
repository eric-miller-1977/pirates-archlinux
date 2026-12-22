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

#include "FLTImportPlugin.h"

#include <NiOpenFlight.h>

//---------------------------------------------------------------------------
NIPLUGINDLL_ENTRY void GetPlugins(NiTPtrSet<NiPluginPtr>& kPluginArray)
{
    kPluginArray.Add(new FLTImportPlugin);
}
//---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ulReason, LPVOID lpReserved) 
{ 
    switch (ulReason) 
    { 
        case DLL_PROCESS_ATTACH: 
            NiOpenFlight::Init();
            break; 
        case DLL_PROCESS_DETACH: 
            NiOpenFlight::Shutdown(); 
            break; 
    } 
    return TRUE; 
}
//---------------------------------------------------------------------------
