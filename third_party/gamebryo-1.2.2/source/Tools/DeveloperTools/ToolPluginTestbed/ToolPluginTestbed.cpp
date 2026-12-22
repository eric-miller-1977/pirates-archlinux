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
#include "ToolPluginTestbed.h"
#include "ToolPluginTestbedDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CToolPluginTestbedApp
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CToolPluginTestbedApp, CWinApp)
    //{{AFX_MSG_MAP(CToolPluginTestbedApp)
        // NOTE - the ClassWizard will add and remove mapping macros here.
        //    DO NOT EDIT what you see in these blocks of generated code!
    //}}AFX_MSG
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CToolPluginTestbedApp construction
//---------------------------------------------------------------------------
CToolPluginTestbedApp::CToolPluginTestbedApp()
{
}
//---------------------------------------------------------------------------
CToolPluginTestbedApp::~CToolPluginTestbedApp()
{

}
//---------------------------------------------------------------------------
// The one and only CToolPluginTestbedApp object
//---------------------------------------------------------------------------
CToolPluginTestbedApp theApp;
//---------------------------------------------------------------------------
// CToolPluginTestbedApp initialization
//---------------------------------------------------------------------------
BOOL CToolPluginTestbedApp::InitInstance()
{
    // Get plug-in directory.
    const char* pcPluginPath = getenv("NDL_TOOL_PLUGIN_PATH");
    if (!pcPluginPath)
    {
        MessageBox(NULL, "The environment variable NDL_TOOL_PLUGIN_PATH "
            "must\nbe defined for this application to properly execute.",
            "Missing Environment Variable", MB_OK | MB_ICONERROR);
        return FALSE;
    }

    // Standard initialization
    // If you are not using these features and wish to reduce the size
    // of your final executable, you should remove from the following
    // the specific initialization routines you do not need.

#if _MSC_VER < 1300

#if defined(_AFXDLL)
    Enable3dControls();         // Call this when using MFC in a shared DLL
#else //#if defined(_AFXDLL)
    Enable3dControlsStatic();   // Call this when linking to MFC statically
#endif //#if defined(_AFXDLL)

#endif //#if _MSC_VER < 1300

    // Set the registry key.
    SetRegistryKey("Numerical Design Ltd");

    // Get the current application directory.
    char acAppPath[_MAX_PATH];
    strcpy(acAppPath, __targv[0]);
    char* pcPtr = strrchr(acAppPath, '\\');
    assert(pcPtr);
    pcPtr += 1;
    *pcPtr = '\0';

    NiFramework::InitFramework(acAppPath, "NiPluginToolkit Testbed",
        GAMEBRYO_SDK_VERSION_STRING);

    NiStringTokenizer strTok(pcPluginPath);
    while (!strTok.IsEmpty())
    {
        NiString strPath = strTok.GetNextToken(";");
        int iPtr = strPath.FindReverse('\\');
        assert(iPtr >= 0);
        if ((unsigned int) iPtr < strPath.Length() - 1)
        {
            strPath += '\\';
        }

#if _MSC_VER == 1200 //VC6.0
        strPath += "Lib\\VC6\\";
#elif _MSC_VER == 1300 //VC7.0
        strPath += "Lib\\VC7\\";
#elif _MSC_VER == 1310 //VC7.1
        strPath += "Lib\\VC71\\";
#endif

        NiPluginManager::GetInstance()->AddPluginDirectory(strPath);
    }

    CToolPluginTestbedDlg dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();

    NiFramework::ShutdownFramework();

    // Since the dialog has been closed, return FALSE so that we exit the
    // application, rather than start the application's message pump.
    return FALSE;
}
//---------------------------------------------------------------------------
