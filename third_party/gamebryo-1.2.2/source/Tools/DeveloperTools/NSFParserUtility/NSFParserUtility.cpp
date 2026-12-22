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

// NSFParserUtility.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "NSFParserUtility.h"
#include "NSFParserUtilityDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NSFParserUtilityApp

BEGIN_MESSAGE_MAP(NSFParserUtilityApp, CWinApp)
    //{{AFX_MSG_MAP(NSFParserUtilityApp)
        // NOTE - the ClassWizard will add and remove mapping macros here.
        //    DO NOT EDIT what you see in these blocks of generated code!
    //}}AFX_MSG
    ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NSFParserUtilityApp construction

NSFParserUtilityApp::NSFParserUtilityApp()
{
    // TODO: add construction code here,
    // Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only NSFParserUtilityApp object

NSFParserUtilityApp theApp;

/////////////////////////////////////////////////////////////////////////////
// NSFParserUtilityApp initialization

//---------------------------------------------------------------------------
BOOL NSFParserUtilityApp::InitInstance()
{
    AfxEnableControlContainer();

    // Standard initialization
    // If you are not using these features and wish to reduce the size
    //  of your final executable, you should remove from the following
    //  the specific initialization routines you do not need.

    NiInit();

    NSFParserUtilityDlg dlg;
    m_pMainWnd = &dlg;
    int nResponse = dlg.DoModal();
    if (nResponse == IDOK)
    {
        // TODO: Place code here to handle when the dialog is
        //  dismissed with OK
    }
    else if (nResponse == IDCANCEL)
    {
        // TODO: Place code here to handle when the dialog is
        //  dismissed with Cancel
    }

    // Since the dialog has been closed, return FALSE so that we exit the
    //  application, rather than start the application's message pump.
    return FALSE;
}
//---------------------------------------------------------------------------
int NSFParserUtilityApp::ExitInstance() 
{
    NiShutdown();

    return CWinApp::ExitInstance();
}
//---------------------------------------------------------------------------

