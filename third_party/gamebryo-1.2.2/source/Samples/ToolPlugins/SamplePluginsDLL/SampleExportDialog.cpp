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

#include "stdafx.h"
#include "SampleExportDialog.h"
#include "SampleExportPluginDefines.h"
#include "resource.h"

//---------------------------------------------------------------------------
SampleExportDialog::SampleExportDialog(NiModuleRef hInstance,
    NiWindowRef hWndParent, NiPluginInfo* pkPluginInfo) :
    NiDialog(IDD_EXPORT_DIALOG, hInstance, hWndParent)
{
    // Since this is a cancelable dialog, we need to keep around the original
    // untouched copy of the plug-in info. Therefore, we clone the original
    // and store it in the results.
    assert(pkPluginInfo);
    m_spPluginInfoInitial = pkPluginInfo;
    m_spPluginInfoResults = pkPluginInfo->Clone();
}
//---------------------------------------------------------------------------
SampleExportDialog::~SampleExportDialog()
{
    m_spPluginInfoResults = NULL;
    m_spPluginInfoInitial = NULL;
}
//---------------------------------------------------------------------------
void SampleExportDialog::InitDialog()
{
    // Here is where the original plug-in info's values are read in and
    // the original state of the UI is set up.
    float fSampleFloat = m_spPluginInfoInitial->GetFloat(SAMPLE_KEY_FLOAT);
    bool bSampleBool = m_spPluginInfoInitial->GetBool(SAMPLE_KEY_BOOL);
    NiString strSampleString = m_spPluginInfoInitial->GetValue(
        SAMPLE_KEY_STRING);

    // IDC_SAMPLE_BOOL is a checkbox, so we use the boolean value to
    // determine what the check state is.
    if (bSampleBool)
    {
        CheckDlgButton(m_hWnd, IDC_SAMPLE_BOOL, BST_CHECKED);
    }
    else
    {
        CheckDlgButton(m_hWnd, IDC_SAMPLE_BOOL, BST_UNCHECKED);
    }

    // IDC_EDIT_SAMPLE_FLOAT is a text field. You may wish to format it
    // appropriately for your float value.
    NiString strSampleFloat = NiString::FromFloat(fSampleFloat);
    SetWindowText(GetDlgItem(m_hWnd, IDC_EDIT_SAMPLE_FLOAT),
        strSampleFloat);

    // IDC_EDIT_SAMPLE_STRING is a text field. You may wish to format it
    // appropriately for your string value.
    SetWindowText(GetDlgItem(m_hWnd, IDC_EDIT_SAMPLE_STRING),
        strSampleString);
}
//---------------------------------------------------------------------------
BOOL SampleExportDialog::OnCommand(int iWParamLow, int iWParamHigh,
    long lParam)
{
    switch (iWParamLow)
    {
    case IDOK:
        // Handle the OK button.
        HandleOK();
        EndDialog(m_hWnd, IDOK);
        return TRUE;
    case IDCANCEL:
        // Handle the cancel button.
        EndDialog(m_hWnd, IDCANCEL);
        return TRUE;
    // If you have any logic for updating any of the GUI, add the handlers
    // here. Return true for anything that you handle.
    }

    return FALSE;
}
//---------------------------------------------------------------------------
NiPluginInfoPtr SampleExportDialog::GetResults()
{
    // This is called after the dialog has exited and returns the values that
    // were set in HandleOK.
    return m_spPluginInfoResults;
}
//---------------------------------------------------------------------------
void SampleExportDialog::HandleOK()
{
    // Now that the user has accepted the changes that were made, we must set
    // the resulting plug-in info.

    // Set the sample bool value.
    m_spPluginInfoResults->SetBool(SAMPLE_KEY_BOOL, IsDlgButtonChecked(m_hWnd,
        IDC_SAMPLE_BOOL) == BST_CHECKED);

    // Set the sample float value.
    char acSampleFloat[256];
    GetWindowText(GetDlgItem(m_hWnd, IDC_EDIT_SAMPLE_FLOAT),
        acSampleFloat, 256);
    float fSampleFloat = (float) atof(acSampleFloat);
    m_spPluginInfoResults->SetFloat(SAMPLE_KEY_FLOAT, fSampleFloat);

    // Set the sample string value.
    GetWindowText(GetDlgItem(m_hWnd, IDC_EDIT_SAMPLE_STRING),
        acSampleFloat, 256);
    NiString strSampleString = acSampleFloat;
    m_spPluginInfoResults->SetValue(SAMPLE_KEY_STRING, strSampleString);
}
//---------------------------------------------------------------------------
