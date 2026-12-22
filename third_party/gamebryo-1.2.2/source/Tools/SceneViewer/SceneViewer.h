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

// SceneViewer.h

#ifndef SCENEVIEWER_H
#define SCENEVIEWER_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

class CSceneViewerApp : public CWinApp
{
public:
    CSceneViewerApp();

    // Functions for setting registry values.
    void SetSettingsParamFloat(CString strParam, float fValue);
    float GetSettingsParamFloat(CString strParam);
    void SetSettingsParamString(CString strParam, CString strValue);
    CString GetSettingsParamString(CString strParam);
    void SetSettingsParamInt(CString strParam, int iValue);
    int GetSettingsParamInt(CString strParam);

    CString GetApplicationDirectory();
protected:
    CString m_kApplicationDirectory;

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CSceneViewerApp)
    public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    //}}AFX_VIRTUAL

// Implementation
    //{{AFX_MSG(CSceneViewerApp)
    afx_msg void OnAppAbout();
    afx_msg void OnFileNew();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

extern CSceneViewerApp theApp;

#include "SceneViewer.inl"

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately
// before the previous line.

#endif  // #ifndef SCENEVIEWER_H
