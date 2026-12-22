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

// PreferencesDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "PreferencesDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CPreferencesDlg dialog
//---------------------------------------------------------------------------
CPreferencesDlg::CPreferencesDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CPreferencesDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CPreferencesDlg)
    m_bDefaultLights = FALSE;
    m_bPromptOnDiscard = FALSE;
    m_uiYawSpeed = 0;
    m_uiPitchSpeed = 0;
    m_uiTranslateSpeedX = 0;
    m_uiTranslateSpeedY = 0;
    m_uiTranslateSpeedZ = 0;
    m_bHighlightSelected = FALSE;
    m_bShowABVs = FALSE;
    //}}AFX_DATA_INIT
    m_bZAxisUp = true;
}
//---------------------------------------------------------------------------
void CPreferencesDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CPreferencesDlg)
    DDX_Check(pDX, IDC_CHECK_DEFAULT_LIGHTS, m_bDefaultLights);
    DDX_Check(pDX, IDC_CHECK_PROMPT_ON_DISCARD, m_bPromptOnDiscard);
    DDX_Text(pDX, IDC_EDIT_YAW, m_uiYawSpeed);
    DDX_Text(pDX, IDC_EDIT_PITCH, m_uiPitchSpeed);
    DDX_Text(pDX, IDC_EDIT_TRANSLATE_X, m_uiTranslateSpeedX);
    DDX_Text(pDX, IDC_EDIT_TRANSLATE_Y, m_uiTranslateSpeedY);
    DDX_Text(pDX, IDC_EDIT_TRANSLATE_Z, m_uiTranslateSpeedZ);
    DDX_Check(pDX, IDC_CHECK_HIGHLIGHT_SELECTED, m_bHighlightSelected);
    DDX_Check(pDX, IDC_CHECK_SHOW_ABVS, m_bShowABVs);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CPreferencesDlg, CDialog)
    //{{AFX_MSG_MAP(CPreferencesDlg)
    ON_BN_CLICKED(IDC_BUTTON_CHOOSE_COLOR, OnButtonChooseColor)
    ON_BN_CLICKED(IDC_BUTTON_KEYBOARD_SHORTCUTS, OnButtonKeyboardShortcuts)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CPreferencesDlg message handlers
//---------------------------------------------------------------------------
BOOL CPreferencesDlg::OnInitDialog() 
{
    CDialog::OnInitDialog();

    m_rbYAxisUp.Attach(GetDlgItem(IDC_RADIO_YAXIS)->m_hWnd);
    m_rbZAxisUp.Attach(GetDlgItem(IDC_RADIO_ZAXIS)->m_hWnd);
    if (m_bZAxisUp)
    {
        m_rbYAxisUp.SetCheck(BST_UNCHECKED);
        m_rbZAxisUp.SetCheck(BST_CHECKED);
    }
    else
    {
        m_rbYAxisUp.SetCheck(BST_CHECKED);
        m_rbZAxisUp.SetCheck(BST_UNCHECKED);
    }

    m_wndBackgroundColor.Attach(GetDlgItem(IDC_STATIC_BACKGROUND_COLOR)
        ->m_hWnd);
    m_wndBackgroundColor.SetBackgroundColor(m_kBackgroundColor);

    return TRUE;
}
//---------------------------------------------------------------------------
void CPreferencesDlg::OnOK() 
{
    if (m_rbZAxisUp.GetCheck() == BST_CHECKED)
    {
        m_bZAxisUp = true;
    }
    else
    {
        m_bZAxisUp = false;
    }

    CDialog::OnOK();
}
//---------------------------------------------------------------------------
void CPreferencesDlg::PostNcDestroy() 
{
    m_rbYAxisUp.Detach();
    m_rbZAxisUp.Detach();
    m_wndBackgroundColor.Detach();

    CDialog::PostNcDestroy();
}
//---------------------------------------------------------------------------
void CPreferencesDlg::OnButtonChooseColor() 
{
    COLORREF color = RGB(
        (int) (m_kBackgroundColor.r * 255),
        (int) (m_kBackgroundColor.g * 255),
        (int) (m_kBackgroundColor.b * 255));

    CColorDialog dlg(color, CC_ANYCOLOR | CC_FULLOPEN);
    if (dlg.DoModal() == IDOK)
    {
        color = dlg.GetColor();
        m_kBackgroundColor = NiColor(
            (float) GetRValue(color) / 255,
            (float) GetGValue(color) / 255,
            (float) GetBValue(color) / 255);
    }

    m_wndBackgroundColor.SetBackgroundColor(m_kBackgroundColor);
}
//---------------------------------------------------------------------------
void CPreferencesDlg::OnButtonKeyboardShortcuts() 
{
    // TODO: Add code for changing keyboard shortcuts.
}
//---------------------------------------------------------------------------
