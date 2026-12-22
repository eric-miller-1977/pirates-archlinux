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

#include "NiPSX2DbgStViewer.h"
#include "NiPSX2ViewerRes.h"
#include "NiPSX2DbgSt_MCP.h"
#include "DCP_MCP.h"
#include "stdafx.h"

#include <process.h>

extern unsigned int ThreadRFSV(LPVOID lpvContext);

HANDLE ghThreadEvent = 0;
unsigned int guiThreadID = 0;

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::NiPSX2DbgStViewer(HINSTANCE hInst, const char* pcDebugIP,
    int argc, const char** argv)
{
    m_iPings = 0;
    m_bConnected = 0;
    m_iAttempts = 0;
    m_bTimeOutEnabled = false;
    m_ulTimeStart = 0;
    m_ulTimeOutValue = 0;

    m_hInst = hInst;
    m_iArgc = argc;
    m_ppArgv = argv;

    CreateDialogWindow();
    AddMessageString("NifViewer for DebugStation Started.");
    GetLocalIP();

    strcpy(m_acDebugIP, pcDebugIP);

    m_eCurrCommState = DBS_PRESTARTUP;
    m_eRequestedCommState = UNDETERMINED;
    if (RunStateMachine())
    {
        Shutdown();
    }
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::~NiPSX2DbgStViewer()
{
    Shutdown();
}

//---------------------------------------------------------------------------
void NiPSX2DbgStViewer::GetLocalIP()
{
    // Find Local Address.
    WSADATA wsaData;
    int err = WSAStartup(MAKEWORD(2, 2), &wsaData);
    assert(err == 0);

    char acHostName[256];
    if (gethostname(acHostName, 256) == 0)
    {
        // Get host adresses
        struct hostent* pHost;
 
        pHost = gethostbyname(acHostName);
 
        for (int i = 0; pHost != NULL && pHost->h_addr_list[i] != NULL; i++)
        {
            m_acLocalIP[0] = 0;

            for (int j = 0; j < pHost->h_length; j++)
            {
                char addr[32];
 
                if (j > 0)
                {
                    strcat(m_acLocalIP, ".");
                }
 
                sprintf(addr, "%u",
                    (unsigned int)((unsigned char*) pHost->h_addr_list[i])[j]);
                
                strcat(m_acLocalIP, addr);
            }
        }
    }
    WSACleanup();
}

//---------------------------------------------------------------------------
void NiPSX2DbgStViewer::CreateDialogWindow()
{
    m_hWndDlg = CreateDialogParam(m_hInst, MAKEINTRESOURCE(IDD_VIEWER),
        NULL, DialogProcedure, (LPARAM) this);

    assert(m_hWndDlg);

    ShowWindow(m_hWndDlg, SW_SHOW);
    UpdateStateWindow();
}

//---------------------------------------------------------------------------
void NiPSX2DbgStViewer::Shutdown()
{
#if 0
    // Reset on Shutdown so we won't have to wait later.

    if (m_bConnected)
    {
      int iResult = DbgStCmd(m_acLocalIP, m_acDebugIP, MCP_CODE_RESET, false);
    }
#endif
}

//---------------------------------------------------------------------------
BOOL CALLBACK NiPSX2DbgStViewer::DialogProcedure(HWND hwndDlg, UINT uMsg, 
    WPARAM wParam, LPARAM lParam)
{
    bool bResult = false;
    static NiPSX2DbgStViewer* spPSX2Viewer = NULL;

    switch (uMsg)
    {
    case WM_INITDIALOG:
        {
            spPSX2Viewer = (NiPSX2DbgStViewer*) lParam;

            HWND hWndCtrl = GetDlgItem(hwndDlg, IDC_SHUTDOWN);
            if (hWndCtrl)
            {
                EnableWindow(hWndCtrl, FALSE);
            }

            bResult = true;
        }
        break;
    case WM_COMMAND:
        {
            switch (LOWORD(wParam))
            {
            case IDC_SHUTDOWN:
                {
                    spPSX2Viewer->m_eCurrCommState = SHUTDOWN;
                    spPSX2Viewer->UpdateStateWindow();
                    bResult = true;
                }
                break;
            }
        }
    }

    return bResult;
}
//---------------------------------------------------------------------------
bool NiPSX2DbgStViewer::UpdateStateWindow()
{
    if (m_hWndDlg == 0)
        return false;

    HWND hWndEdit = GetDlgItem(m_hWndDlg, IDC_COMM_CURRSTATE);
    if (hWndEdit == 0)
        return false;

    SetWindowText(hWndEdit, GetStateString(m_eCurrCommState));

    return true;
}

//---------------------------------------------------------------------------
bool NiPSX2DbgStViewer::AddMessageString(const char* pcMessage)
{
    assert(m_hWndDlg != 0);

    SendDlgItemMessage(m_hWndDlg, IDC_TOOL_MESSAGES, LB_INSERTSTRING, -1,
        (LPARAM) pcMessage);

    return true;
}

//---------------------------------------------------------------------------
int NiPSX2DbgStViewer::RunStateMachine()
{
    bool bExit = false;
    int iRet = 0;
    unsigned long ulTime;

    //  Process the message loop here
    while (!bExit)
    {
        MSG msg;
        if (PeekMessage(&msg, m_hWndDlg, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        State eNextState = m_eCurrCommState;

        if (m_eRequestedCommState != UNDETERMINED)
        {
            m_eCurrCommState = m_eRequestedCommState;
            m_eRequestedCommState = UNDETERMINED;

            UpdateStateWindow();
        }

        if (eNextState & VIEWER_ERROR_MASK)
        {
            UpdateStateWindow();
        }

        switch (m_eCurrCommState)
        {
        case DBS_PRESTARTUP:
            eNextState = HandleState_DBSPreStartup();
            break;
        case DBS_LAUNCH_RFSV_THREAD:
            eNextState = HandleState_DBSLaunchRFSVThread();
            break;
        case DBS_REQUEST_EXEC:
            eNextState = HandleState_DBSRequestExec();
            break;
        case DBS_WAITING_EXEC:
            eNextState = HandleState_DBSWaitingExec();
            break;
        case DBS_REQUEST_RESET:
            eNextState = HandleState_DBSRequestReset();
            break;
        case DBS_TEST_ATWINMON:
            eNextState = HandleState_DBSTestATWINMON();
            break;
        case DBS_LIMBO:
            eNextState = HandleState_DBSLimbo();
            break;
        case SHUTDOWN:
            eNextState = HandleState_Shutdown();
            break;
        case EXIT:
            eNextState = HandleState_Exit();
            break;
        case UNDETERMINED:
        default:
            eNextState = HandleState_Undetermined();
            break;
        }

        ulTime = timeGetTime();

        if (eNextState != m_eCurrCommState)
        {
            m_eCurrCommState = eNextState;
            UpdateStateWindow();
        }

        if (m_eCurrCommState == EXIT)
        {
            bExit = true;
        }
    }

    DestroyWindow(m_hWndDlg);

    if (!bExit)
        iRet = -1;

    return iRet;
}

//---------------------------------------------------------------------------
bool NiPSX2DbgStViewer::StartTimer(unsigned long ulTimeOutLength)
{
    if (m_bTimeOutEnabled)
        return false;
    m_bTimeOutEnabled = true;
    m_ulTimeOutValue = ulTimeOutLength;
    m_ulTimeStart = timeGetTime();

    return true;
}

//---------------------------------------------------------------------------
bool NiPSX2DbgStViewer::TimerExpired()
{
    if (!m_bTimeOutEnabled)
        return false;

    if ((timeGetTime() - m_ulTimeStart) > m_ulTimeOutValue)
        return true;

    return false;
}

//---------------------------------------------------------------------------
bool NiPSX2DbgStViewer::StopTimer()
{
    if (!m_bTimeOutEnabled)
        return false;

    m_bTimeOutEnabled = false;
    m_ulTimeOutValue = 0;
    m_ulTimeStart = 0;

    return true;
}

//---------------------------------------------------------------------------
const char* NiPSX2DbgStViewer::GetStateString(State eState)
{
    switch (eState & ~VIEWER_ERROR_MASK)
    {
    case UNDETERMINED:
        return "UNDETERMINED";
    case PRESTARTUP:
        return "PRESTARTUP";
    
    case DBS_PRESTARTUP:
        return "DBS_PRESTARTUP";
    case DBS_LAUNCH_RFSV_THREAD:
        return "DBS_LAUNCH_RFSV_THREAD";
    case DBS_REQUEST_EXEC:
        return "DBS_REQUEST_EXEC";
    case DBS_WAITING_EXEC:
        return "DBS_WAITING_EXEC";

    case DBS_REQUEST_RESET:
        return "DBS_REQUEST_RESET";
    case DBS_TEST_ATWINMON:
        return "DBS_TEST_ATWINMON";

    case SHUTDOWN:
        return "SHUTDOWN";
    case EXIT:
        return "EXIT";
    case REQUEST_DELAY:
        return "REQUEST_DELAY";
    case WAITING_DELAY:
        return "WAITING_DELAY";
    case DELAYED:
        return "DELAYED";
    default:
        return "UNKNOWN";
    }
}

//---------------------------------------------------------------------------
const char* NiPSX2DbgStViewer::GetErrorString(State eState)
{
    switch (eState & VIEWER_ERROR_MASK)
    {
    case 0:
        return "OK";
    case VIEWER_ERR_NOSOCKET:
        return "NOSOCKET";
    case VIEWER_ERR_NOCONNECT:
        return "NOCONNECT";
    case VIEWER_ERR_FAILED:
        return "FAILED";
    case VIEWER_ERR_TIMEDOUT:
        return "TIMEDOUT";
    case VIEWER_ERR_FAILEDSEND:
        return "FAILEDSEND";
    default:
        return "UNKNOWN";
    }
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_Undetermined()
{
    //  This is a severe error state.
    return m_eCurrCommState;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSPreStartup()
{
    // If there is any Pre-startup initialization, then it will go here.

    if (guiThreadID == 0)
    {
        AddMessageString("Creating RFSV thread...");
        return DBS_LAUNCH_RFSV_THREAD;
    }

    AddMessageString("RFSV Thread has already been created.");
    AddMessageString("Request to Start NifViewer...");
    return DBS_REQUEST_EXEC;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSLaunchRFSVThread()
{
    State eNextState = m_eCurrCommState;

    // Manual, initially blocking
    ghThreadEvent = CreateEvent(NULL, TRUE, FALSE, NULL);  

    guiThreadID = _beginthreadex(NULL, 0,
        (unsigned int (__stdcall *)(void *)) ThreadRFSV, NULL, 0,
        &guiThreadID);

    // Wait for the thread to get started and initialized
    // before starting the process of sending communciations.
    WaitForSingleObject(ghThreadEvent, INFINITE);

    CloseHandle(ghThreadEvent);
    ghThreadEvent = 0;
    
    AddMessageString("Request to Start NifViewer...");
    eNextState = DBS_REQUEST_EXEC; 

    return eNextState;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSRequestExec()
{
    State eNextState = m_eCurrCommState;

    int iResult = DbgStCmd(m_acLocalIP, m_acDebugIP, MCP_CODE_EXEC, true,
        m_iArgc, m_ppArgv);

    if (iResult == 0)
    {
        // success
        m_bConnected = true;
        AddMessageString("Request Success.");
        eNextState = DBS_WAITING_EXEC;
        
        HWND hWndCtrl = GetDlgItem(m_hWndDlg, IDC_SHUTDOWN);
        if (hWndCtrl)
        {
            EnableWindow(hWndCtrl, TRUE);
        }
    }
    else if (iResult > 0)
    {
        // Error, but connected
        m_bConnected = true;

        if (m_iAttempts > 0)
        {
            AddMessageString("Request Failed.");
            AddMessageString("SHUTDOWN...");
            eNextState = SHUTDOWN;
        }
        else
        {
            AddMessageString("Request Failed.");
            AddMessageString("Request to Reset ATWINMON...");
            eNextState = DBS_REQUEST_RESET;
        }
        m_iAttempts++;
    }
    else
    {
        HWND hWndCtrl = GetDlgItem(m_hWndDlg, IDC_SHUTDOWN);
        if (hWndCtrl)
        {
            EnableWindow(hWndCtrl, TRUE);
        }

        // More serious error.
        AddMessageString("Request Failed - No Connection.");
        AddMessageString("*** Please Shutdown ***");
        eNextState = DBS_LIMBO;
    }


    return eNextState;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSRequestReset()
{
    int iResult = DbgStCmd(m_acLocalIP, m_acDebugIP, MCP_CODE_RESET);

    if (iResult != 0)
    {
        AddMessageString("Reset Request Failed.");
        AddMessageString("SHUTDOWN...");

        return SHUTDOWN;
    }

    AddMessageString("Testing ATWINMON...");
    StartTimer(200);
    return DBS_TEST_ATWINMON;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSTestATWINMON()
{
   if (m_iPings > 1)
   {
       HWND hWndCtrl = GetDlgItem(m_hWndDlg, IDC_SHUTDOWN);
       if (hWndCtrl)
       {
           EnableWindow(hWndCtrl, TRUE);
       }

       // More serious error.
       AddMessageString("Request Failed - No Connection.");
       AddMessageString("*** Please Shutdown ***");

       return DBS_LIMBO;
   }

   if (TimerExpired())
   {
        int iResult = DbgStCmd(m_acLocalIP, m_acDebugIP, MCP_CODE_HELLO); 

        if (iResult == 0)
        {
            // Success
            AddMessageString("Request to Start NifViewer...");
            return DBS_REQUEST_EXEC;
        }
        else
        {
            m_iPings++;
            AddMessageString("...PING DebugStation...Listening...");
            StartTimer(200);
            return DBS_TEST_ATWINMON;
        }
   }
   return DBS_TEST_ATWINMON;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSLimbo()
{
    return DBS_LIMBO;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_DBSWaitingExec()
{
    return m_eCurrCommState;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_Shutdown()
{
    State eNextState = m_eCurrCommState;

    HWND hWndCtrl = GetDlgItem(m_hWndDlg, IDC_SHUTDOWN);
    if (hWndCtrl)
    {
        EnableWindow(hWndCtrl, TRUE);
    }

    eNextState = EXIT;

    return eNextState;
}

//---------------------------------------------------------------------------
NiPSX2DbgStViewer::State NiPSX2DbgStViewer::HandleState_Exit()
{
    return m_eCurrCommState;
}