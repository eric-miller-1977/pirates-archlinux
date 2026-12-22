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

// KeystrokeBindingsDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "KeystrokeBindingsDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CKeystrokeBindingsDlg dialog
//---------------------------------------------------------------------------
CKeystrokeBindingsDlg::CKeystrokeBindingsDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CKeystrokeBindingsDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CKeystrokeBindingsDlg)
        // NOTE: the ClassWizard will add member initialization here
    //}}AFX_DATA_INIT

    m_pkKFM = NULL;
    m_pkEventMap = NULL;
    m_pkFont = new CFont;
    m_pkFont->CreatePointFont(85, "Courier New");
}
//---------------------------------------------------------------------------
CKeystrokeBindingsDlg::~CKeystrokeBindingsDlg()
{
    delete m_pkFont;
}
//---------------------------------------------------------------------------
void CKeystrokeBindingsDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CKeystrokeBindingsDlg)
    DDX_Control(pDX, IDC_LIST_KEYSTROKES, m_kKeystrokesList);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CKeystrokeBindingsDlg, CDialog)
    //{{AFX_MSG_MAP(CKeystrokeBindingsDlg)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CKeystrokeBindingsDlg message handlers
//---------------------------------------------------------------------------
BOOL CKeystrokeBindingsDlg::OnInitDialog() 
{
    CDialog::OnInitDialog();

    assert(m_pkKFM && m_pkEventMap);

    // Change to a fixed-width font.
    m_kKeystrokesList.SetFont(m_pkFont);

    // Populate list box.
    unsigned int* puiSequenceIDs;
    unsigned int uiNumIDs;
    m_pkKFM->GetSequenceIDs(puiSequenceIDs, uiNumIDs);
    for (unsigned int ui = 0; ui < uiNumIDs; ui++)
    {
        NiKFMTool::Sequence* pkSequence = m_pkKFM->GetSequence(
            puiSequenceIDs[ui]);
        assert(pkSequence);
        const char* pcName = pkSequence->GetName();

        unsigned int uiKeystroke, uiModifier;
        bool bRC = m_pkEventMap->GetInputCodes(puiSequenceIDs[ui], uiKeystroke,
            uiModifier);

        CString strName = MakeListString(pcName);
        CString strKeystroke, strModifier;
        if (bRC)
        {
            strKeystroke = MakeListString(::TranslateInputCode(uiKeystroke));
            strModifier = MakeListString(::TranslateInputCode(uiModifier));
        }
        else
        {
            strKeystroke = MakeListString("Not assigned");
            strModifier = strKeystroke;
        }

        CString strListBoxEntry = strName + strKeystroke + strModifier;
        m_kKeystrokesList.AddString(strListBoxEntry);
    }
    delete[] puiSequenceIDs;

    return TRUE;
}
//---------------------------------------------------------------------------
#define DIVIDER_LENGTH 18
CString CKeystrokeBindingsDlg::MakeListString(CString strString)
{
    char acNewString[512];
    strcpy(acNewString, strString);

    int iLength = strlen(acNewString);
    if(iLength > DIVIDER_LENGTH)
    {
        acNewString[DIVIDER_LENGTH-3] = '.';
        acNewString[DIVIDER_LENGTH-2] = '.';
        acNewString[DIVIDER_LENGTH-1] = '.';
        acNewString[DIVIDER_LENGTH] = ' ';
    }
    else
    {
        for(int i = iLength; i < DIVIDER_LENGTH; i++)
        {
            acNewString[i] = ' ';
        }
        acNewString[DIVIDER_LENGTH] = ' ';
    }

    acNewString[DIVIDER_LENGTH+1] = '\0';

    return CString(acNewString);
}
//---------------------------------------------------------------------------
