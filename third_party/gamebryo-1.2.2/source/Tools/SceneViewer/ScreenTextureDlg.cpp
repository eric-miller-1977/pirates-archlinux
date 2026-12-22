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

// ScreenTextureDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "ScreenTextureDlg.h"
#include "NifPropertyWindowManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CScreenTextureDlg dialog
//---------------------------------------------------------------------------
CScreenTextureDlg::CScreenTextureDlg(CWnd* pParent /*=NULL*/)
    : CNiObjectDlg(CScreenTextureDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CScreenTextureDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CScreenTextureDlg::DoDataExchange(CDataExchange* pDX)
{
    CNiObjectDlg::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CScreenTextureDlg)
    DDX_Control(pDX, IDC_SCREEN_TEXTURE_LIST, m_wndScreenTextureList);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CScreenTextureDlg, CNiObjectDlg)
    //{{AFX_MSG_MAP(CScreenTextureDlg)
    ON_LBN_DBLCLK(IDC_SCREEN_TEXTURE_LIST, OnDblclkScreenTextureList)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CScreenTextureDlg message handlers
//---------------------------------------------------------------------------
void CScreenTextureDlg::OnDblclkScreenTextureList() 
{
    int iSel = m_wndScreenTextureList.GetCurSel();
    if(iSel < 0)
        return;

    int nItem = 0;
    NiCamera* pkObj = (NiCamera*) m_pkObj;
    const NiScreenTextureArray* pkList = &pkObj->GetScreenTextureArray();
    
    if(!pkList)
        return;

    for(unsigned int ui = 0; ui < pkList->GetSize(); ui++ )
    {
        NiScreenTexture* pkScreenTexture = pkList->GetAt(ui);
        if(pkScreenTexture)
        {
            if(nItem == iSel)
            {
                CNifPropertyWindowManager* pkManager = 
                    CNifPropertyWindowManager::GetPropertyWindowManager();

                if(pkManager)
                    pkManager->CreatePropertyWindow(pkScreenTexture);
                return;
            }
            nItem++;
        }
    }
}
//---------------------------------------------------------------------------
void CScreenTextureDlg::DoUpdate()
{
    if(!NiIsKindOf(NiCamera, m_pkObj))
        return;

    int nItem = 0;
    char acString[256];
    NiCamera* pkObj = (NiCamera*) m_pkObj;
    const NiScreenTextureArray* pkList = &pkObj->GetScreenTextureArray();
    
    if(!pkList)
        return;

    m_wndScreenTextureList.ResetContent();
    for(unsigned int ui = 0; ui < pkList->GetSize(); ui++ )
    {
        NiScreenTexture* pkScreenTexture = pkList->GetAt(ui);
        if(pkScreenTexture)
        {
            sprintf(acString, "Screen Texture (0x%.8x)", (long) 
                pkScreenTexture);
            m_wndScreenTextureList.InsertString( nItem++, acString );           
        }
    }
}
//---------------------------------------------------------------------------
