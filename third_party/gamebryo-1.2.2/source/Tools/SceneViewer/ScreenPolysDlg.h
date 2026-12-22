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

// ScreenPolysDlg.h

#ifndef SCREENPOLYSDLG_H
#define SCREENPOLYSDLG_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "NiObjectDlg.h"

class CScreenPolysDlg : public CNiObjectDlg
{
// Construction
public:
    CScreenPolysDlg(CWnd* pParent = NULL);   // standard constructor
    void DoUpdate();
// Dialog Data
    //{{AFX_DATA(CScreenPolysDlg)
    enum { IDD = IDD_CAMERA_SCREENPOLYS };
    CListBox    m_wndScreenPolyList;
    //}}AFX_DATA


// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CScreenPolysDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    //}}AFX_VIRTUAL

// Implementation
protected:

    // Generated message map functions
    //{{AFX_MSG(CScreenPolysDlg)
    afx_msg void OnDblclkScreenPolyList();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately
// before the previous line.

#endif  // #ifndef SCREENPOLYSDLG_H
