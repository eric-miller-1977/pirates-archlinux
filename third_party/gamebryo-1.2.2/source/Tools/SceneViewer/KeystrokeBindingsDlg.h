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

// KeystrokeBindingsDlg.h

#ifndef KEYSTROKEBINDINGSDLG_H
#define KEYSTROKEBINDINGSDLG_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CKeystrokeBindingsDlg : public CDialog
{
// Construction
public:
    EventMap* m_pkEventMap;
    NiKFMTool* m_pkKFM;
    CKeystrokeBindingsDlg(CWnd* pParent = NULL);   // standard constructor
    virtual ~CKeystrokeBindingsDlg();

// Dialog Data
    //{{AFX_DATA(CKeystrokeBindingsDlg)
    enum { IDD = IDD_KEYSTROKE_BINDINGS };
    CListBox    m_kKeystrokesList;
    //}}AFX_DATA


// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CKeystrokeBindingsDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:
    CString MakeListString(CString strString);
    CFont* m_pkFont;

    // Generated message map functions
    //{{AFX_MSG(CKeystrokeBindingsDlg)
    virtual BOOL OnInitDialog();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately
// before the previous line.

#endif  // #ifndef KEYSTROKEBINDINGSDLG_H
