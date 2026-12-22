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

// NiFontCreatorDlg.h : header file
//

#if !defined(AFX_NIFONTCREATORDLG_H__E7DDF327_C2F1_4B09_B118_663AB4E957A7__INCLUDED_)
#define AFX_NIFONTCREATORDLG_H__E7DDF327_C2F1_4B09_B118_663AB4E957A7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// NiFontCreatorDlg dialog

class NiFontCreatorDlg : public CDialog
{
// Construction
public:
    NiFontCreatorDlg(CWnd* pParent = NULL); // standard constructor

// Dialog Data
    //{{AFX_DATA(NiFontCreatorDlg)
    enum { IDD = IDD_NIFONTCREATOR_DIALOG };
    CButton m_CtrlCheck_PS2;
    CButton m_CtrlCheck_AntiAlias;
    CButton m_CtrlBtn_Select;
    CButton m_CtrlBtn_Save;
    CEdit   m_CtrlEdit_FontSize;
    CEdit   m_CtrlEdit_FontName;
    CButton m_CtrlCheck_Underline;
    CButton m_CtrlCheck_StrikeOut;
    CButton m_CtrlCheck_Italic;
    CButton m_CtrlCheck_Bold;
    BOOL    m_bBold;
    BOOL    m_bItalic;
    BOOL    m_bStrikeOut;
    BOOL    m_bUnderline;
    CString m_szFontName;
    CString m_szFontSize;
    BOOL    m_bAntiAlias;
    BOOL    m_bPS2;
    //}}AFX_DATA

    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(NiFontCreatorDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:
    void MakeFileName(char* pcName);

    HICON m_hIcon;

    CFontDialog m_kFontDlg;

    bool m_bFontSelected;

    int m_iFontSize;
    LOGFONT m_kLogFont;
    NiFontPtr m_spFont;

    // Generated message map functions
    //{{AFX_MSG(NiFontCreatorDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnSave();
    afx_msg void OnSelect();
    virtual void OnOK();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedButtonTest();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NIFONTCREATORDLG_H__E7DDF327_C2F1_4B09_B118_663AB4E957A7__INCLUDED_)
