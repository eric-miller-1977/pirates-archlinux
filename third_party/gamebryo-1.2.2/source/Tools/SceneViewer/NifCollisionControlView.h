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

// NifCollisionControlView.h

#ifndef NIFCOLLISIONCONTROLLER
#define NIFCOLLISIONCONTROLLER

#if !defined(AFX_NIFCOLLISIONCONTROLLER_H__C2FA2CAB_3ED9_4CE6_BEEE_8803A2F0404A__INCLUDED_)
#define AFX_NIFCOLLISIONCONTROLLER_H__C2FA2CAB_3ED9_4CE6_BEEE_8803A2F0404A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "NifCollisionControls.h"

class CNifCollisionControlView : public CScrollView  
{
    DECLARE_DYNCREATE(CNifCollisionControlView)

protected:
    CNifCollisionControlView();
    //virtual ~CNifCollisionControlView();

// Operations
public:

// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CCNifCollisionControlView)
    public:
    virtual void OnInitialUpdate();
    protected:
    virtual void OnDraw(CDC* pDC);      // overridden to draw this view
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    //}}AFX_VIRTUAL

// Implementation
protected:
    virtual ~CNifCollisionControlView();
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

    // Generated message map functions
protected:
    CNifCollisionControls m_wndDialog;

    //{{AFX_MSG(CCNifCollisionControlView)
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_NIFCOLLISIONCONTROLLER_H__C2FA2CAB_3ED9_4CE6_BEEE_8803A2F0404A__INCLUDED_)

#endif