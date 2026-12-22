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

#ifndef NIPSX2DBGSTVIEWER_H
#define NIPSX2DBGSTVIEWER_H

#define NIPSX2VIEWER_VERSION 0x0100L
#define NIPSX2VIEWER_DEFAULT_TIMEOUT 10000

#include <windows.h>

class NiPSX2DbgStViewer
{
public:
    NiPSX2DbgStViewer(HINSTANCE hInst, const char* pcDebugIP, int argc,
        const char** argv);
    ~NiPSX2DbgStViewer();

    void Shutdown();

protected:
    enum State
    {
        UNDETERMINED                = 0xFFFFFFFF,
        PRESTARTUP                  = 0x00000000, 
  
        // DebugStation
        DBS_PRESTARTUP              = 0x00000053,
        DBS_REQUEST_EXEC            = 0x00000041,
        DBS_WAITING_EXEC            = 0x00000042,
        DBS_LAUNCH_RFSV_THREAD      = 0x00000049,
        DBS_TEST_ATWINMON           = 0x00000054,
        DBS_REQUEST_RESET           = 0x00000055,
        DBS_LIMBO                   = 0x00000056,

        SHUTDOWN                    = 0x00000A00, 
        EXIT                        = 0x00000B00, 

        // Delay state
        REQUEST_DELAY               = 0x00001000,
        WAITING_DELAY               = 0x00002000,
        DELAYED                     = 0x00003000,

        // Errors
        VIEWER_ERR_NOSOCKET         = 0x01000000, 
        VIEWER_ERR_NOCONNECT        = 0x02000000, 
        VIEWER_ERR_FAILED           = 0x04000000, 
        VIEWER_ERR_TIMEDOUT         = 0x08000000, 
        VIEWER_ERR_FAILEDSEND       = 0x10000000,
        VIEWER_ERROR_MASK           = 0xFF000000
    };

    static BOOL CALLBACK DialogProcedure(HWND hwndDlg, UINT uMsg,
        WPARAM wParam, LPARAM lParam);
    void GetLocalIP();
    void CreateDialogWindow();
    bool UpdateStateWindow();
    bool FillConfigInfo();
    bool AddMessageString(const char* pcMessage);
    int RunStateMachine();

    bool StartTimer(unsigned long ulTimeOutLength =
        NIPSX2VIEWER_DEFAULT_TIMEOUT);
    bool TimerExpired();
    bool StopTimer();
    static const char* GetStateString(State eState);
    static const char* GetErrorString(State eState);
    State HandleState_Undetermined();
    
    State HandleState_DBSPreStartup();
    State HandleState_DBSLaunchRFSVThread();
    State HandleState_DBSRequestExec();
    State HandleState_DBSWaitingExec();

    State HandleState_DBSRequestReset();
    State HandleState_DBSTestATWINMON();
    State HandleState_DBSLimbo();

    State HandleState_Shutdown();
    State HandleState_Exit();
    State HandleState_RequestDelay();
    State HandleState_WaitingDelay();
    State HandleState_Delayed();

    HWND m_hWndDlg;
    HINSTANCE m_hInst;
    int m_iTimeout;
    int m_iPort;
    int m_iArgc;
    const char** m_ppArgv;
    int m_iAttempts;
    int m_iPings;

    State m_eCommCompleteState;
    State m_eCurrCommState;
    State m_eRequestedCommState;
    unsigned long m_ulDelayStart;
    unsigned long m_ulDelayLength;

    bool m_bConnected;
    bool m_bTimeOutEnabled;
    unsigned long m_ulTimeStart;
    unsigned long m_ulTimeOutValue;

    unsigned int m_uiThreadID;
    char m_acLocalIP[20];
    char m_acDebugIP[20];
};

#endif  //#ifndef NIPSX2VIEWER_H
