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

// NiObjectBasicInfoDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiObjectBasicInfoDlg.h"
#include "NifPropertyWindowManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CNiObjectBasicInfoDlg dialog
//---------------------------------------------------------------------------
CNiObjectBasicInfoDlg::CNiObjectBasicInfoDlg(CWnd* pParent /*=NULL*/)
    : CNiObjectDlg(CNiObjectBasicInfoDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CNiObjectBasicInfoDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CNiObjectBasicInfoDlg::DoDataExchange(CDataExchange* pDX)
{
    CNiObjectDlg::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CNiObjectBasicInfoDlg)
    DDX_Control(pDX, IDC_PARENT_BUTTON, m_wndParentButton);
    DDX_Control(pDX, IDC_NIOBJECT_REFCOUNT_EDIT, m_wndRefCountEdit);
    DDX_Control(pDX, IDC_NIOBJECT_POINTER_EDIT, m_wndPointerEdit);
    DDX_Control(pDX, IDC_NIOBJECT_NAME_EDIT, m_wndNameEdit);
    DDX_Control(pDX, IDC_NIOBJECT_CLASS_EDIT, m_wndClassEdit);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CNiObjectBasicInfoDlg, CNiObjectDlg)
    //{{AFX_MSG_MAP(CNiObjectBasicInfoDlg)
    ON_BN_CLICKED(IDC_PARENT_BUTTON, OnParentButton)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CNiObjectBasicInfoDlg message handlers
//---------------------------------------------------------------------------
BOOL CNiObjectBasicInfoDlg::OnInitDialog() 
{
    CNiObjectDlg::OnInitDialog();
    
    if(NiIsKindOf(NiAVObject,m_pkObj) && ((NiAVObject*)m_pkObj)->GetParent())
        m_wndParentButton.EnableWindow();
    DoUpdate();

    return TRUE;
}
//---------------------------------------------------------------------------
void CNiObjectBasicInfoDlg::DoUpdate()
{
    if(m_pkObj == NULL)
        return;

    char acString[256];

    sprintf(acString, "%d", m_pkObj->GetRefCount());
    m_wndRefCountEdit.SetWindowText(acString);

    sprintf(acString, "0x%.8x", (long) m_pkObj);
    m_wndPointerEdit.SetWindowText(acString);

    if(NiIsKindOf(NiObjectNET, m_pkObj))
        sprintf(acString, "%s", ((NiObjectNET*)m_pkObj)->GetName());
    else
        sprintf(acString, "");

    m_wndNameEdit.SetWindowText(acString);

    sprintf(acString, "%s", m_pkObj->GetRTTI()->GetName());
    m_wndClassEdit.SetWindowText(acString);

    if(NiIsKindOf(NiAVObject,m_pkObj))
    {
        NiAVObject* pkObj = ((NiAVObject*) m_pkObj)->GetParent();
        
        if(pkObj)
        {
            const char* pcName = pkObj->GetName();
            if(pcName)
                sprintf(acString, "%s", pcName);
            else
            {
                sprintf(acString, "%s(0x%.8x)", pkObj->GetRTTI()->GetName(),
                    (long) pkObj->GetParent());
            }
        }
        else
        {
            sprintf(acString, "No Parent");
        }
        

        m_wndParentButton.SetWindowText(acString);
    }

}
//---------------------------------------------------------------------------
void CNiObjectBasicInfoDlg::OnParentButton() 
{
    if(NiIsKindOf(NiAVObject,m_pkObj))
    {
        NiAVObject* pkObj = ((NiAVObject*) m_pkObj)->GetParent();
        
        if(pkObj)
        {
            CNifPropertyWindowManager* pkManager = 
                CNifPropertyWindowManager::GetPropertyWindowManager();
            if(pkManager)
                pkManager->CreatePropertyWindow(pkObj);
        }
    }
}
//---------------------------------------------------------------------------
