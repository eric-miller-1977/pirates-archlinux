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
#include "NiScriptNameChangeDialog.h"
#include "NiScriptInfoDialogs.h"
#include "NiScriptTemplateManager.h"
#include "NiScriptReader.h"
#include "NiScriptWriter.h"
#include "resource.h"
#include <NiSystem.h>
#include "NiStringTokenizer.h"
#include "NiPluginManager.h"
//---------------------------------------------------------------------------
NiScriptNameChangeDialog::NiScriptNameChangeDialog(NiModuleRef hInstance, 
    NiWindowRef m_hWnd,const char* pcName, const char* pcTitle) :
    NiDialog(IDD_RENAME_SCRIPT,hInstance,m_hWnd)
{
    assert(pcName);
    assert(pcTitle);
    unsigned int uiLength = strlen(pcName);
    m_pcName =  new char[uiLength+1];
    sprintf(m_pcName, "%s", pcName);
    uiLength = strlen(pcTitle);
    m_pcTitle =  new char[uiLength+1];
    sprintf(m_pcTitle, "%s", pcTitle);
}

//---------------------------------------------------------------------------
NiScriptNameChangeDialog::~NiScriptNameChangeDialog()
{
    delete [] m_pcName;
    delete [] m_pcTitle;
    m_pcName = 0;
    m_pcTitle = 0;
}
        
//---------------------------------------------------------------------------
int NiScriptNameChangeDialog::DoModal()
{
    int iResult = NiDialog::DoModal();

    return iResult;
}
//---------------------------------------------------------------------------
void NiScriptNameChangeDialog::InitDialog()
{
    SendMessage(m_hWnd, WM_SETTEXT, 0, (LPARAM) m_pcTitle);
    SendDlgItemMessage(m_hWnd, IDC_RENAME_SCRIPT_EDIT, WM_SETTEXT, 
        0, (LPARAM) m_pcName);
    SendDlgItemMessage(m_hWnd, IDC_RENAME_SCRIPT_EDIT, WM_SETFOCUS,
        0, (LPARAM) m_hWnd);
    SendDlgItemMessage(m_hWnd, IDC_RENAME_SCRIPT_EDIT, EM_SETSEL,
        0, -1);
}

//---------------------------------------------------------------------------
BOOL NiScriptNameChangeDialog::OnCommand(int iWParamLow, int iWParamHigh, 
                                         long lParam)
{
    switch(iWParamLow)
    {
        case IDOK:
            delete [] m_pcName;
            m_pcName = new char[MAX_PATH];
            SendDlgItemMessage(m_hWnd, IDC_RENAME_SCRIPT_EDIT, WM_GETTEXT, 
                MAX_PATH, (LPARAM)m_pcName);
            EndDialog(m_hWnd, IDOK);
            break;
        case IDCANCEL:
            EndDialog(m_hWnd, IDCANCEL);
            break;
        default:
            break;
    }

    return FALSE;
}
