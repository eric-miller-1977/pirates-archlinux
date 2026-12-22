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

// NiBoundDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiBoundDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CNiBoundDlg dialog
//---------------------------------------------------------------------------
CNiBoundDlg::CNiBoundDlg(CWnd* pParent /*=NULL*/)
    : CNiObjectDlg(CNiBoundDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CNiBoundDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CNiBoundDlg::DoDataExchange(CDataExchange* pDX)
{
    CNiObjectDlg::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CNiBoundDlg)
    DDX_Control(pDX, IDC_BOUND_RADIUS_EDIT, m_wndRadiusEdit);
    DDX_Control(pDX, IDC_BOUND_CENTER_Z_EDIT_WORLD, m_wndCenterZEdit);
    DDX_Control(pDX, IDC_BOUND_CENTER_Y_EDIT_WORLD, m_wndCenterYEdit);
    DDX_Control(pDX, IDC_BOUND_CENTER_X_EDIT_WORLD, m_wndCenterXEdit);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CNiBoundDlg, CNiObjectDlg)
    //{{AFX_MSG_MAP(CNiBoundDlg)
        // NOTE: the ClassWizard will add message map macros here
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CNiBoundDlg message handlers
//---------------------------------------------------------------------------
void CNiBoundDlg::DoUpdate()
{
    if(!NiIsKindOf(NiAVObject, m_pkObj))
        return;

    NiAVObject* pkObj = (NiAVObject*) m_pkObj;
    
    NiBound kBound = pkObj->GetWorldBound();
    char acString[256];
    NiPoint3 kPoint = kBound.GetCenter();

    sprintf(acString, "%.4f", kBound.GetRadius());
    m_wndRadiusEdit.SetWindowText(acString);

    sprintf(acString, "%.4f", kPoint.z);
    m_wndCenterZEdit.SetWindowText(acString);
    
    sprintf(acString, "%.4f", kPoint.y);
    m_wndCenterYEdit.SetWindowText(acString);
    
    sprintf(acString, "%.4f", kPoint.x);
    m_wndCenterXEdit.SetWindowText(acString);

}
//---------------------------------------------------------------------------
