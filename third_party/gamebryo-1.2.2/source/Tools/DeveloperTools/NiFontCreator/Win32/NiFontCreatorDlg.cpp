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

// NiFontCreatorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "NiFontCreator.h"
#include "NiFontCreatorDlg.h"
#include <NiDevImageQuantizer.h>
#include <NiTextureSwizzle.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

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
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
    //{{AFX_DATA_INIT(CAboutDlg)
    //}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CAboutDlg)
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
    //{{AFX_MSG_MAP(CAboutDlg)
        // No message handlers
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NiFontCreatorDlg dialog

NiFontCreatorDlg::NiFontCreatorDlg(CWnd* pParent /*=NULL*/)
    : CDialog(NiFontCreatorDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(NiFontCreatorDlg)
    m_bBold = FALSE;
    m_bItalic = FALSE;
    m_bStrikeOut = FALSE;
    m_bUnderline = FALSE;
    m_szFontName = _T("");
    m_szFontSize = _T("");
    m_bAntiAlias = FALSE;
    m_bPS2 = false;
    //}}AFX_DATA_INIT
    // Note that LoadIcon does not require a subsequent DestroyIcon in Win32
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_spFont = 0;
}

void NiFontCreatorDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(NiFontCreatorDlg)
    DDX_Control(pDX, IDC_CHECK_PS2, m_CtrlCheck_PS2);
    DDX_Control(pDX, IDC_CHECK_ANTIALIAS, m_CtrlCheck_AntiAlias);
    DDX_Control(pDX, IDC_SAVE, m_CtrlBtn_Save);
    DDX_Control(pDX, IDC_EDIT_FONTSIZE, m_CtrlEdit_FontSize);
    DDX_Control(pDX, IDC_EDIT_FONTNAME, m_CtrlEdit_FontName);
    DDX_Control(pDX, IDC_CHECK_UNDERLINE, m_CtrlCheck_Underline);
    DDX_Control(pDX, IDC_CHECK_STRIKEOUT, m_CtrlCheck_StrikeOut);
    DDX_Control(pDX, IDC_CHECK_ITALIC, m_CtrlCheck_Italic);
    DDX_Control(pDX, IDC_CHECK_BOLD, m_CtrlCheck_Bold);
    DDX_Check(pDX, IDC_CHECK_BOLD, m_bBold);
    DDX_Check(pDX, IDC_CHECK_ITALIC, m_bItalic);
    DDX_Check(pDX, IDC_CHECK_STRIKEOUT, m_bStrikeOut);
    DDX_Check(pDX, IDC_CHECK_UNDERLINE, m_bUnderline);
    DDX_Text(pDX, IDC_EDIT_FONTNAME, m_szFontName);
    DDX_Text(pDX, IDC_EDIT_FONTSIZE, m_szFontSize);
    DDX_Check(pDX, IDC_CHECK_ANTIALIAS, m_bAntiAlias);
    DDX_Check(pDX, IDC_CHECK_PS2, m_bPS2);
    //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(NiFontCreatorDlg, CDialog)
    //{{AFX_MSG_MAP(NiFontCreatorDlg)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_SAVE, OnSave)
    ON_BN_CLICKED(IDC_SELECT, OnSelect)
    //}}AFX_MSG_MAP
    ON_BN_CLICKED(IDC_BUTTON_TEST, OnBnClickedButtonTest)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NiFontCreatorDlg message handlers

BOOL NiFontCreatorDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // Add "About..." menu item to system menu.

    // IDM_ABOUTBOX must be in the system command range.
    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        CString strAboutMenu;
        strAboutMenu.LoadString(IDS_ABOUTBOX);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    // Set the icon for this dialog.  The framework does this automatically
    //  when the application's main window is not a dialog
    SetIcon(m_hIcon, TRUE);         // Set big icon
    SetIcon(m_hIcon, FALSE);        // Set small icon
    
    // TODO: Add extra initialization here
    NiInit();

    m_bFontSelected = false;

    return TRUE;  // return TRUE  unless you set the focus to a control
}

void NiFontCreatorDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialog::OnSysCommand(nID, lParam);
    }
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void NiFontCreatorDlg::OnPaint() 
{
    if (IsIconic())
    {
        CPaintDC dc(this); // device context for painting

        SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

        // Center icon in client rectangle
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        // Draw the icon
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialog::OnPaint();
    }
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR NiFontCreatorDlg::OnQueryDragIcon()
{
    return (HCURSOR) m_hIcon;
}

static void RemoveSpaces(char* pcString)
{
    for (char* pc0 = pcString; *pc0 != 0; pc0++)
    {
        if (*pc0 == ' ')
        {
            for (char* pc1 = pc0; pc1[0] != 0; pc1++)
            {
                pc1[0] = pc1[1];
            }
        }
    }
}

void NiFontCreatorDlg::MakeFileName(char* pcName)
{
    sprintf(pcName, "%s%s", m_szFontName, m_szFontSize);
    RemoveSpaces(pcName);
    if (m_bBold || m_bItalic || m_bStrikeOut || m_bUnderline ||
        m_bAntiAlias || m_bPS2)
    {
        strcat(pcName, "_");

        if (m_bBold)
            strcat(pcName, "B");
        if (m_bItalic)
            strcat(pcName, "I");
        if (m_bUnderline)
            strcat(pcName, "U");
        if (m_bStrikeOut)
            strcat(pcName, "S");
        if (m_bAntiAlias)
            strcat(pcName, "A");
        if (m_bPS2)
            strcat(pcName, "P");
    }

    strcat(pcName, ".NFF");
}

void NiFontCreatorDlg::OnSave() 
{
    UpdateData(true);

    // TODO: Add your control notification handler code here
    if (!m_bFontSelected)
    {
        AfxMessageBox("You must select a font");
        return;
    }

    if (m_iFontSize > 32)
    {
        AfxMessageBox("Font size must be 32 or less");
        return;
    }

    if (m_bItalic)
    {
        AfxMessageBox("Italics not supported");
        return;
    }

    LPTSTR pStr = m_szFontName.LockBuffer();
    assert(pStr);

    m_spFont = new NiFont(0, m_iFontSize, m_bAntiAlias != 0, m_bPS2 != 0, 0,
        pStr, 0, 0, &m_kLogFont);
    m_szFontName.UnlockBuffer();

    if (m_spFont->GetLastError() != NiFont::ERR_OK)
    {
        AfxMessageBox("Failed to create font");
        return;
    }

    if (m_bPS2)
    {
        const NiPixelData* pkOldPixels = m_spFont->GetPixelData();
        NiDevImageQuantizer* pkQuant = NiDevImageQuantizer::Create();

        pkQuant->SetNumberOfColorBits(4);
        assert(pkQuant->CanConvertPixelData(NiPixelFormat::RGBA32,
            NiPixelFormat::PALA4));

        NiPixelData* pkNewPixels = new NiPixelData(
            pkOldPixels->GetWidth(), pkOldPixels->GetHeight(),
            NiPixelFormat::PALA4, pkOldPixels->GetNumMipmapLevels());

        bool bQuant = pkQuant->ConvertPixelDataFormat(*pkNewPixels,
            *pkOldPixels, -1);
        assert(bQuant);

        NiTextureSwizzle::SwizzlePS2(pkNewPixels);

        m_spFont->SetPixelData(pkNewPixels);

        delete pkQuant;
    }

    char acName[NI_MAX_PATH];
    MakeFileName(acName);

    m_spFont->Save(acName);

    if (m_spFont->GetLastError() != NiFont::ERR_OK)
    {
        AfxMessageBox("Failed to save font");
        return;
    }

    m_spFont = NULL;
}

void NiFontCreatorDlg::OnSelect() 
{
    m_kFontDlg.m_cf.Flags = CF_INITTOLOGFONTSTRUCT | 
        CF_ENABLEHOOK | CF_EFFECTS | CF_FORCEFONTEXIST | CF_SCREENFONTS;
    
    if (m_kFontDlg.DoModal() == IDOK)
    {
        LPTSTR  pStr;

        m_kFontDlg.GetCurrentFont(&m_kLogFont);
        m_szFontName = m_kFontDlg.GetFaceName();
        m_iFontSize = m_kFontDlg.GetSize() / 10;
        pStr = m_szFontSize.GetBuffer(10);
        if (pStr)
        {
            sprintf(pStr, "%d", m_iFontSize);
            m_szFontSize.ReleaseBuffer();
        }

        m_bBold = m_kFontDlg.IsBold();
        if (m_bBold)
            m_CtrlCheck_Bold.SetCheck(1);
        else
            m_CtrlCheck_Bold.SetCheck(0);

        m_bItalic = m_kFontDlg.IsItalic();
        if (m_bItalic)
            m_CtrlCheck_Italic.SetCheck(1);
        else
            m_CtrlCheck_Italic.SetCheck(0);

        m_bUnderline = m_kFontDlg.IsUnderline();
        if (m_bUnderline)
            m_CtrlCheck_Underline.SetCheck(1);
        else
            m_CtrlCheck_Underline.SetCheck(0);

        m_bStrikeOut = m_kFontDlg.IsStrikeOut();
        if (m_bStrikeOut)
            m_CtrlCheck_StrikeOut.SetCheck(1);
        else
            m_CtrlCheck_StrikeOut.SetCheck(0);

        m_bFontSelected = true;

        UpdateData(false);
    }    
}

void NiFontCreatorDlg::OnOK() 
{
    // TODO: Add extra validation here
    NiShutdown();

    CDialog::OnOK();
}


void NiFontCreatorDlg::OnBnClickedButtonTest()
{
    // NOTE: Do not enable the test button in this release!
#if 0

    // TODO: Add your control notification handler code here
    if (m_spFont == 0)
    {
        AfxMessageBox("You must create and save a font first");
        return;
    }

    if (m_spFont && !m_bFontSaved)
    {
        AfxMessageBox("You must save the font first");
        return;
    }

    // Form the command line
    char acOldDir[_MAX_PATH];
    CString strNewDir;
    CString strCommand;

    GetCurrentDirectory(_MAX_PATH, acOldDir);

    strNewDir = m_szSaveDir + "\\..\\Win32\\";
    SetCurrentDirectory(strNewDir);

    strCommand = "RunTest ";
    strCommand += "\"";
    strCommand += m_szFontName;
    if (m_bBold || m_bItalic || m_bStrikeOut || m_bUnderline || m_bAntiAlias || m_bPS2)
        strCommand += "_";
    if (m_bBold)
        strCommand += "B";
    if (m_bItalic)
        strCommand += "I";
    if (m_bUnderline)
        strCommand += "U";
    if (m_bStrikeOut)
        strCommand += "S";
    if (m_bAntiAlias)
        strCommand += "A";
    if (m_bPS2)
        strCommand += "P";
    strCommand += "\" ";
    strCommand += m_szFontSize;

    system(strCommand);

    SetCurrentDirectory(acOldDir);
#endif
}
