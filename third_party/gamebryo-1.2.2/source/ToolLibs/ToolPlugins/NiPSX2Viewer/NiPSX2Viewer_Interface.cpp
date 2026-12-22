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
#include "NiPSX2ViewerRes.h"
#include "NiPSX2DbgStViewer.h"
#include "NiPSX2Viewer_Interface.h"
#include "ps2tmapi.h"

struct SNPS2TargetList
{
    SNPS2TargetInfo* m_pkTI;
    SNPS2TargetList* m_pkNext;
};

TCHAR g_szStringBuffer[_MAX_PATH];
SNPS2TargetList* g_pkTargets = 0;
bool g_bSNPS2TMInitialized = 0;

// SN Target Manager

//---------------------------------------------------------------------------
int EnumCallBack(SNPS2TargetInfo* pTargetInfo)
{
    SNPS2TargetInfo ti;
    SNPS2TargetInfo* pti = new SNPS2TargetInfo;

    if (pti)
    {
        ti.hTarget = pTargetInfo->hTarget;
        ti.nFlags = SNPS2_TI_TARGETID;

        if (SN_S_OK == SNPS2GetTargetInfo(&ti))
        {
            // STORE TARGET PARAMETERS
            pti->hTarget = pTargetInfo->hTarget;
            pti->pszName = strdup(ti.pszName);

            // STORE THIS TARGET
            SNPS2TargetList* pkNew = new SNPS2TargetList;
            pkNew->m_pkTI = pti;
            pkNew->m_pkNext = g_pkTargets;
            g_pkTargets = pkNew;
        }
        else
        {
            // TERMINATE ENUMERATION
            return 1;
        }
    }

    // CARRY ON WITH ENUMERATION
    return 0;
}
//---------------------------------------------------------------------------
void InitializePS2TMAPI()
{
    if (!g_bSNPS2TMInitialized)
    {        
        if (SN_SUCCEEDED(SNPS2Initialise()))
        {
            g_bSNPS2TMInitialized = true;
        }
    }
}
//---------------------------------------------------------------------------
void FailCommand(SNRESULT snResult)
{
    char* pcError = NULL;

    if (SN_FAILED(SNTranslateError(snResult, &pcError)))
    {
        return;
    }
    MessageBox(NULL, pcError, "Target Manager Error", MB_ICONINFORMATION);
}
//---------------------------------------------------------------------------
bool Connect(HTARGET pkTarget)
{
    SNRESULT snResult = SNPS2Connect(pkTarget, NULL);

    if (SN_FAILED(snResult))
    {
        FailCommand(snResult);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool Disconnect(HTARGET pkTarget)
{
    SNRESULT snResult = SNPS2Disconnect(pkTarget);

    if (SN_FAILED(snResult))
    {
        OutputDebugString("Failed!\n");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool ResetTarget(HTARGET pkTarget)
{
    if (SN_FAILED(SNPS2Reset(pkTarget, 0xffffffffffffffffui64,
        0xffffffffffffffffui64)))
    {
        OutputDebugString("Failed!\n");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void CleanupTargetList()
{
    while (g_pkTargets)
    {
        SNPS2TargetList* pkDelete = g_pkTargets;
        g_pkTargets = g_pkTargets->m_pkNext;

        free((void*) pkDelete->m_pkTI->pszName);
        delete pkDelete->m_pkTI;
        delete pkDelete;
    }
}
//---------------------------------------------------------------------------
int NiPS2TMViewer_Run(const char* pcTargetName, 
    const char* pcViewerDLLPath, int argc, const char** argv)
{
    InitializePS2TMAPI();
    if (!g_bSNPS2TMInitialized)
    {
        MessageBox(NULL, 
          "Failed to initialize Target Manager.",
          "Gamebryo PS2 Viewer", MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);
        return NULL;
    }
    
    UINT uiNumTargets;

    // Get number of targets
    if (SN_FAILED(SNPS2GetNumTargets(&uiNumTargets)))
    {
        MessageBox(NULL, 
          "Failed to get number of targets.",
          "Gamebryo PS2 Viewer", MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);
        return -1;
    }

    // CHECK THERE IS AT LEAST ONE TARGET
    if (uiNumTargets <= 0)
    {
        MessageBox(NULL, 
          "Couldn't find any targets. Have you added at least one target to "
          "the Target Manager?",
          "Gamebryo PS2 Viewer", MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);
        return -1;
    }

    if (SN_FAILED(SNPS2EnumTargets((SNPS2EnumTargetsCB)EnumCallBack)))
    {
        CleanupTargetList();
        return -1;
    }

    // find target named pcTargetName
    SNPS2TargetInfo* pkSelected = 0;
    SNPS2TargetList* pkIter = g_pkTargets;
    while (pkIter)
    {
        if (strcmp(pcTargetName, pkIter->m_pkTI->pszName) == 0)
        {
            pkSelected = pkIter->m_pkTI;
            break;
        }
        pkIter = pkIter->m_pkNext;
    }

    HTARGET pkTarget;
    if (pkSelected)
    {
        pkTarget = pkSelected->hTarget;
    }
    else if (SN_FAILED(SNPS2PickTarget(NULL, &pkTarget)))
    {
        CleanupTargetList();
        return -1;
    }
    CleanupTargetList();

    // check if user selected a Tool or a Debug station running ProView
    SNPS2TargetInfo kTI;
    kTI.hTarget = pkTarget;
    kTI.nFlags = SNPS2_TI_TARGETID;

    SNPS2GetTargetInfo(&kTI);
    bool bTool = (strncmp(kTI.pszIPAddress, "0x", 2) != 0);

    // connect
    if (!Connect(pkTarget))
        return -1;

    // reset Tool
    if (bTool && !ResetTarget(pkTarget))
        return -1;

    // Set file serving directory
    kTI.pszFSDir = pcViewerDLLPath;
    kTI.nFlags = SNPS2_TI_TARGETID | SNPS2_TI_FILESERVEDIR;
    if (SN_FAILED(SNPS2SetTargetInfo(&kTI)))
        return -1;

    // load
    UINT nStartAddr, nGPReg;

    // NB: This code assumes there is spare room in argv array for a few extra
    // args.
    argv[argc++] = "-fileprefix";
    argv[argc++] = "host:";

    if (!bTool)
    {
        argv[argc++] = "-proview";
    }

    if (SN_FAILED(SNPS2LoadElf(pkTarget, argv[0], &nStartAddr, &nGPReg)))
    {
        MessageBox(NULL, "Failed to Load NifViewer.elf.",
          "Gamebryo PS2 Viewer", MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);
        return -1;
    }

    // run
    if (SN_FAILED(SNPS2Run(pkTarget, 0, nStartAddr, nGPReg, argc, argv)))
    {
        MessageBox(NULL, "Failed to Run NifViewer.elf.", "Gamebryo PS2 Viewer",
            MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);
        return -1;
    }

    MessageBox(NULL, "PlayStation2 Viewer is running. Click OK to"
        " disconnect.\n"
        " L and K values cannot be saved back to MAX/Maya after"
        " disconnecting.",
      "Gamebryo PS2 Viewer", MB_OK | MB_ICONINFORMATION | MB_TASKMODAL);

    Disconnect(pkTarget);

    return 0;
}
//---------------------------------------------------------------------------
const char* NiPS2TMViewer_PickTarget()
{
    InitializePS2TMAPI();
    if (!g_bSNPS2TMInitialized)
        return NULL;

    HTARGET pkTarget;
    SNPS2PickTarget(NULL, &pkTarget);
    SNPS2TargetInfo kTI;
    kTI.hTarget = pkTarget;
    kTI.nFlags = SNPS2_TI_TARGETID;

    if (SN_S_OK == SNPS2GetTargetInfo(&kTI))
    {
        return kTI.pszName;
    }

    return NULL;
}
//---------------------------------------------------------------------------
int NiPS2TMViewer_Shutdown()
{
    SNPS2UnInitialise();
    g_bSNPS2TMInitialized = 0;
    return 0;
}
