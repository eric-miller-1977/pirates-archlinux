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

// SceneViewer.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "MainFrm.h"
#include "NifDoc.h"
#include "NifRenderView.h"
#include "NifUserPreferences.h"
#include "DiscardOpenFilesDlg.h"
#include <NiShaderToolkit.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CSceneViewerApp
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CSceneViewerApp, CWinApp)
    //{{AFX_MSG_MAP(CSceneViewerApp)
    ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
    ON_COMMAND(ID_FILE_NEW, OnFileNew)
    //}}AFX_MSG_MAP
    // Standard file based document commands
    ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CSceneViewerApp construction
//---------------------------------------------------------------------------
CSceneViewerApp::CSceneViewerApp()
{
    // TODO: add construction code here,
    // Place all significant initialization in InitInstance
}
//---------------------------------------------------------------------------
// The one and only CSceneViewerApp object
//---------------------------------------------------------------------------
CSceneViewerApp theApp;
//---------------------------------------------------------------------------
// CSceneViewerApp initialization
//---------------------------------------------------------------------------
BOOL CSceneViewerApp::InitInstance()
{
    NiInit();

    // Turn default mipmapping on
    NiTexture::SetMipmapByDefault(true);

    NiShaderToolkit* pkShaderKit = NiShaderToolkit::CreateToolkit();

    // Standard initialization
    // If you are not using these features and wish to reduce the size
    //  of your final executable, you should remove from the following
    //  the specific initialization routines you do not need.

    // Change the registry key under which our settings are stored.
    // TODO: You should modify this string to be something appropriate
    // such as the name of your company or organization.
    SetRegistryKey(_T("Numerical Design Ltd"));

    LoadStdProfileSettings(10); // Load standard INI file options
                                //(including MRU)

    // Register the application's document templates.  Document templates
    //  serve as the connection between documents, frame windows and views.

    CSingleDocTemplate* pDocTemplate;
    pDocTemplate = new CSingleDocTemplate(
        IDR_MAINFRAME,
        RUNTIME_CLASS(CNifDoc),
        RUNTIME_CLASS(CMainFrame),       // main SDI frame window
        RUNTIME_CLASS(CNifRenderView));
    AddDocTemplate(pDocTemplate);

    // Enable DDE Execute open
    EnableShellOpen();
    RegisterShellFileTypes(TRUE);

    // Parse command line for standard shell commands, DDE, file open
    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);
    char acString[256];
    sprintf(acString, "%s", __targv[0]);
    char* pcEnd = strrchr(acString, '\\');
    pcEnd++;
    pcEnd[0] = '\0';
    m_kApplicationDirectory = _T(acString);

    CString strShaderPath = getenv("NDL_SHADER_LIBRARY_PATH");

    if (strShaderPath.IsEmpty())
    {
        MessageBox(NULL, 
            "The environment variable NDL_SHADER_LIBRARY_PATH "
            "must\nbe defined for this application to properly execute.",
            "Missing Environment Variable", MB_OK | MB_ICONERROR);
    }
    else
    {
        pkShaderKit->LoadFromDLL(strShaderPath);

        CString strShaderDir = strShaderPath + "\\Data\\" +
#if defined(_DX9)
            "DX9\\";
#else   //#if defined(_DX9)
            "DX8\\";
#endif  //#if defined(_DX9)
        NiShaderToolkit::GetToolkit()->SetShaderDirectory(strShaderDir);

        pkShaderKit->ReIndex();
    }

    
    // Dispatch commands specified on the command line
    if (!ProcessShellCommand(cmdInfo))
        return FALSE;

    // The one and only window has been initialized, so show and update it.
    m_pMainWnd->ShowWindow(SW_SHOW);
    m_pMainWnd->UpdateWindow();

    // Enable drag/drop open
    m_pMainWnd->DragAcceptFiles();

    return TRUE;
}
//---------------------------------------------------------------------------
int CSceneViewerApp::ExitInstance() 
{
    NiShaderToolkit::DestroyToolkit();
    NiShutdown();
    return CWinApp::ExitInstance();
}
//---------------------------------------------------------------------------
// CAboutDlg dialog used for App About
//---------------------------------------------------------------------------
class CAboutDlg : public CDialog
{
public:
    CAboutDlg();

// Dialog Data
    //{{AFX_DATA(CAboutDlg)
    enum { IDD = IDD_ABOUTBOX };
    //}}AFX_DATA

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CAboutDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:
    //{{AFX_MSG(CAboutDlg)
        // No message handlers
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
};
//---------------------------------------------------------------------------
CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
    //{{AFX_DATA_INIT(CAboutDlg)
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CAboutDlg)
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
    //{{AFX_MSG_MAP(CAboutDlg)
        // No message handlers
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// App command to run the dialog
void CSceneViewerApp::OnAppAbout()
{
    CAboutDlg aboutDlg;
    aboutDlg.DoModal();
}
//---------------------------------------------------------------------------
void CSceneViewerApp::OnFileNew() 
{
    CNifUserPreferences::Lock();
    bool bPromptOnDiscard = CNifUserPreferences::AccessUserPreferences()
        ->GetPromptOnDiscard();
    CNifUserPreferences::UnLock();

    if (g_bNeedPromptOnDiscard && bPromptOnDiscard)
    {
        CDiscardOpenFilesDlg dlg;
        if (dlg.DoModal() == IDOK)
        {
            if (dlg.m_bDontPromptAgain)
            {
                CNifUserPreferences::Lock();
                CNifUserPreferences::AccessUserPreferences()
                    ->SetPromptOnDiscard(false);
                CNifUserPreferences::UnLock();
            }
        }
        else
        {
            return;
        }
    }

    CWinApp::OnFileNew();
}
//---------------------------------------------------------------------------
BOOL CAboutDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    CString strDXVersion;
#if defined(_DX8)
    strDXVersion = "DX8";
#elif defined(_DX9)
    strDXVersion = "DX9";
#else
    strDXVersion = "Unknown";
#endif
    GetDlgItem(IDC_DX_VERSION)->SetWindowText(strDXVersion);

    return TRUE;
}
//---------------------------------------------------------------------------
