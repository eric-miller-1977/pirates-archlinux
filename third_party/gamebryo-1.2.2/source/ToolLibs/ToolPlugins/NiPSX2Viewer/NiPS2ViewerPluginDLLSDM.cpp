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
#include "NiPS2ViewerPluginDLLSDM.h"

bool NiPS2ViewerPluginDLLSDM::ms_bInitialized = false; 
extern void ThreadShutdown();
extern unsigned int guiThreadID;
//---------------------------------------------------------------------------
void NiPS2ViewerPluginDLLSDM::Init()
{
    // Only one instance of DLL should ever be loaded at once
    ms_bInitialized = true;
}
//---------------------------------------------------------------------------
void NiPS2ViewerPluginDLLSDM::Shutdown()
{
    ThreadShutdown();
    
    // Wait for INFINITE should be OK...?
    WaitForSingleObject((HANDLE)guiThreadID,1000);

    guiThreadID = 0;

    ms_bInitialized = false;
}
//---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ulReason, LPVOID lpReserved) 
{ 
    switch (ulReason) 
    { 
        case DLL_PROCESS_ATTACH: 
            NiPS2ViewerPluginDLLSDM::Init();
            break; 
        case DLL_PROCESS_DETACH: 
            NiPS2ViewerPluginDLLSDM::Shutdown(); 
            break; 
    } 
    return TRUE; 
}
//---------------------------------------------------------------------------
