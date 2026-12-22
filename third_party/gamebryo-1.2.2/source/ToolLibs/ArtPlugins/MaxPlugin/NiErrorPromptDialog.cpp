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
#include "MaxImmerse.h"
#include "NiErrorPromptDialog.h"
#include <commctrl.h> 

#define MAX_TEXT_LENGTH 32
//---------------------------------------------------------------------------
NiErrorPromptDialog::NiErrorPromptDialog() :
    NiDialog(IDD_PROMPTFORERRORSDLG, 0, 0) 
{
    m_hInstance = hInstance;
    m_bAskAgain = true;
}

//---------------------------------------------------------------------------
int NiErrorPromptDialog::DoModal()
{
    if (NiMAXOptions::GetBool(NI_LOG_ERRORS_PROMPT) == false)
    {
        bool bLastReturn = NiMAXOptions::GetBool(NI_LAST_ERROR_PROMPT_RETURN);
        if (bLastReturn == true)
            return IDYES;
        else
            return IDNO;
    }

    int iResult = NiDialog::DoModal();
    if (m_bAskAgain == false)
    {
        NiMAXOptions::SetBool(NI_LOG_ERRORS_PROMPT, false);
        if (iResult == IDYES)
            NiMAXOptions::SetBool(NI_LAST_ERROR_PROMPT_RETURN, true);
        else 
            NiMAXOptions::SetBool(NI_LAST_ERROR_PROMPT_RETURN, false);
        NiMAXOptions::WriteOptions(GetCOREInterface());
    }
    return iResult;
}


//---------------------------------------------------------------------------

void NiErrorPromptDialog::InitDialog()
{

    InvalidateRect(m_hWnd, NULL, true);
    CenterWindow(m_hWnd, GetWindow(m_hWnd, GW_OWNER));
    UpdateWindow(m_hWnd);

}

//---------------------------------------------------------------------------

BOOL NiErrorPromptDialog::OnCommand(int iWParamLow, int iWParamHigh, long lParam)
{
    if (iWParamLow == IDYES)
    {
        EndDialog(m_hWnd, IDYES);
        return FALSE;
    }

    if (iWParamLow == IDNO)
    {
        EndDialog(m_hWnd, IDNO);
        return FALSE;
    }

    if (iWParamLow == IDC_ASK_AGAIN)
    {
        int iState = IsDlgButtonChecked(m_hWnd, IDC_ASK_AGAIN);
        switch (iState)
        {
            case BST_CHECKED:
                m_bAskAgain = false;
                break;
            case BST_INDETERMINATE:
                assert(iState != BST_INDETERMINATE);
                return false;
            case BST_UNCHECKED:
                m_bAskAgain = true;
                break;
        }
    }
    return FALSE;
    
}
//---------------------------------------------------------------------------

BOOL NiErrorPromptDialog::OnMessage(unsigned int uiMessage, int iWParamLow, 
                                 int iWParamHigh, long lParam)
{
   // UpdateWindow(m_hWnd);
    return FALSE;
}
//---------------------------------------------------------------------------

void NiErrorPromptDialog::OnClose()
{
    m_hWnd = 0;
}
//---------------------------------------------------------------------------

void NiErrorPromptDialog::OnDestroy()
{
    m_hWnd = 0;
}

//---------------------------------------------------------------------------
