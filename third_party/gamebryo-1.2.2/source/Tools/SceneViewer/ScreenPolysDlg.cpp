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

// ScreenPolysDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "ScreenPolysDlg.h"
#include "NifPropertyWindowManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CScreenPolysDlg dialog
//---------------------------------------------------------------------------
CScreenPolysDlg::CScreenPolysDlg(CWnd* pParent /*=NULL*/)
    : CNiObjectDlg(CScreenPolysDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CScreenPolysDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CScreenPolysDlg::DoDataExchange(CDataExchange* pDX)
{
    CNiObjectDlg::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CScreenPolysDlg)
    DDX_Control(pDX, IDC_SCREEN_POLY_LIST, m_wndScreenPolyList);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CScreenPolysDlg, CNiObjectDlg)
    //{{AFX_MSG_MAP(CScreenPolysDlg)
    ON_LBN_DBLCLK(IDC_SCREEN_POLY_LIST, OnDblclkScreenPolyList)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CScreenPolysDlg message handlers
//---------------------------------------------------------------------------
void CScreenPolysDlg::OnDblclkScreenPolyList() 
{
    int iSel = m_wndScreenPolyList.GetCurSel();
    if(iSel < 0)
        return;

    int nItem = 0;
    NiCamera* pkObj = (NiCamera*) m_pkObj;
    NiScreenPolygonArray* pkList = &pkObj->GetScreenPolyArray();

    for(unsigned int ui = 0; ui < pkList->GetSize(); ui++ )
    {
        NiScreenPolygon* pkScreenPoly = pkList->GetAt(ui);
        if(pkScreenPoly)
        {
            if(nItem == iSel)
            {
                CNifPropertyWindowManager* pkManager = 
                    CNifPropertyWindowManager::GetPropertyWindowManager();

                if(pkManager)
                    pkManager->CreatePropertyWindow(pkScreenPoly);
                return;
            }
            nItem++;
        }
    }   
    
}
//---------------------------------------------------------------------------
void CScreenPolysDlg::DoUpdate()
{
    if(!NiIsKindOf(NiCamera, m_pkObj))
        return;

    int nItem = 0;
    char acString[256];
    NiCamera* pkObj = (NiCamera*) m_pkObj;
    NiScreenPolygonArray* pkList = &pkObj->GetScreenPolyArray();
   
    m_wndScreenPolyList.ResetContent();
    for(unsigned int ui = 0; ui < pkList->GetSize(); ui++ )
    {
        NiScreenPolygon* pkScreenPoly = pkList->GetAt(ui);
        if(pkScreenPoly)
        {
            sprintf(acString, "Screen Polygon (0x%.8x)", (long) pkScreenPoly);
            m_wndScreenPolyList.InsertString( nItem++, acString );          
        }
    }
}
//---------------------------------------------------------------------------
