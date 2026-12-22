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
#ifdef __MWERKS__
#include <mwutils.h>
#endif

#if defined(SN_TARGET_PS2) && (defined(_DEBUG) || defined(SNPROFILE))
#include <libsn.h>
#endif

#include "NiApplication.h"
#include <NiFile.h>

#include <eekernel.h>
#include <sifcmd.h>

//---------------------------------------------------------------------------
int main (int argc, char* argv[])
{
#ifdef __MWERKS__
    //  Metrowerks builds will not function without this call.
    mwInit();
#endif

#if defined(NIPROFILE) || defined(NI_USE_MEMORY_MANAGEMENT)
    // Disable logging if "-nolog" argument specified. This flag is specified
    // by the PS2 on-target viewer plugin, because attempting to dump to a log
    // file after the host PC has disconnected prevents the ProView monitor
    // from restarting when the NifViewer exits on the PS2.

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-nolog") == 0)
        {
            NiLogBehavior::Set(NULL);
        }
    }
#endif

    if (argc > 0)
    {
        NiApplication::SetArgV0(argv[0]);
        if (strncmp(argv[0], "atfile", 6) == 0)
        {
            // We are running on DebugStation with ATWINMON. Set file loading
            // prefix to appropriate value (everything up to and including
            // the comma).

            char *pcComma = strchr(argv[0], ',');
            assert(pcComma != NULL);
            char cSave = pcComma[1];
            pcComma[1] = 0;
            NiFile::SetFileLoadingPrefix(argv[0]);
            pcComma[1] = cSave;
        }

        // Check for command line arguments.
        if (argc > 1)
        {
            NiApplication::SetCommandLine(argc, argv);
        }
    }

#ifdef _DEBUG
    unsigned int uiInitialCount = NiRefObject::GetTotalObjectCount();
#endif

    // create the application
    NiApplication* pkApp = NiApplication::Create();
    if (pkApp == NULL)
    {
        return 0;
    }

    // create the application window
    NiWindowRef pWnd;
    pWnd = pkApp->CreateMainWindow(0);

    // allow the application to initialize before starting the message pump
    if (pkApp->Initialize())
    {
#ifdef SNPROFILE
        static u_long128 auqProfData[2048];

        if (sceSifLoadModule("host0:c:/usr/local/sce/iop/modules/SNProfil.irx",
            0, NULL) < 0)
        {
            printf("Can't load SNProfil.irx\n");
            return 1;
        }

        if (snProfInit(_4KHZ, auqProfData, sizeof(auqProfData)) != 0)
        {
            printf("Profiler init failed.\n");
            return 1;
        }
#endif
        pkApp->MainLoop();
    }

    pkApp->Terminate();

    delete pkApp;

#ifdef _DEBUG
    // for determining if there are 'object leaks'
    unsigned int uiFinalCount = NiRefObject::GetTotalObjectCount();
    char acMsg[256];
    sprintf(acMsg,
        "\nGamebryo NiRefObject counts:  initial = %u, final = %u.\n",
        uiInitialCount, uiFinalCount);
    NiOutputDebugString(acMsg);
    if ( uiFinalCount > uiInitialCount )
    {
        unsigned int uiDiff = uiFinalCount - uiInitialCount;
        sprintf(acMsg,"Application is leaking %u objects\n\n",uiDiff);
        NiOutputDebugString(acMsg);
    }
    else
    {
        NiOutputDebugString("Application has no object leaks.\n\n");
    }
#endif

#ifdef __MWERKS__
    mwExit();
#endif

    if (strncmp(argv[0], "atfile", 6) == 0)
    {
        // Restart ATWINMON monitor.
        sceSifExitCmd();
        LoadExecPS2("cdrom0:\\ATWINMON.ELF;1", 0, NULL);
    }

    return 0;
}