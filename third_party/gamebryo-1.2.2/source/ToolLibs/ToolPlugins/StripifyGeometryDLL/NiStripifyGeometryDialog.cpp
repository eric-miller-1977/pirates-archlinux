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
#include "NiStripifyGeometryDialog.h"
#include "NiStripifyGeometry_resource.h"
#include "NiStripifyDLLDefines.h"

//---------------------------------------------------------------------------
NiStripifyGeometryDialog::NiStripifyGeometryDialog(NiModuleRef hInstance, 
    NiWindowRef hWndParent, NiPluginInfo* pkPluginInfo) :
    NiDialog(IDD_OPT_STRIPIFY_OPTIONS, hInstance, hWndParent)
{
    m_spPluginInfoInitial = pkPluginInfo;
    m_spPluginInfoResults = pkPluginInfo->Clone();

}
//---------------------------------------------------------------------------
NiStripifyGeometryDialog::~NiStripifyGeometryDialog()
{
    m_spPluginInfoResults = NULL;
    m_spPluginInfoInitial = NULL;
}
//---------------------------------------------------------------------------
int NiStripifyGeometryDialog::DoModal()
{
    int iResult = NiDialog::DoModal();

    return iResult;
}
//---------------------------------------------------------------------------
void NiStripifyGeometryDialog::InitDialog()
{
    NiString strPCValue = m_spPluginInfoInitial->GetValue(STRIP_PC_SETTINGS);
    NiString strXboxValue = 
        m_spPluginInfoInitial->GetValue(STRIP_XBOX_SETTINGS);

    if (strPCValue == NULL)
        strPCValue = STRIP_PC_NEXTGEN_VALUE;
    
    if (strXboxValue == NULL)
        strXboxValue = STRIP_XBOX_VALUE;

    int idValue = IDC_PC_NEXTGEN;

    if (strPCValue == STRIP_PC_FIRSTGEN_VALUE)
        idValue = IDC_PC_FIRST_GEN;
    else if (strPCValue == STRIP_PC_UNACCELERATED_VALUE)
        idValue = IDC_PC_UNACCELERATED;
    else if (strPCValue == STRIP_DO_NOT_STRIPIFY_VALUE)
        idValue = IDC_PC_NOSTRIP;

    CheckRadioButton(m_hWnd, IDC_PC_NOSTRIP, IDC_PC_NEXTGEN, idValue);

    idValue = IDC_XBOX_STRIP;
    if (strPCValue == STRIP_DO_NOT_STRIPIFY_VALUE)
        idValue = IDC_XBOX_NOSTRIP;

    CheckRadioButton(m_hWnd, IDC_XBOX_NOSTRIP, IDC_XBOX_STRIP, idValue);

}
//---------------------------------------------------------------------------
BOOL NiStripifyGeometryDialog::OnCommand(int iWParamLow, int iWParamHigh, 
                                         long lParam)
{
    switch(iWParamLow)
    {
    case IDOK:
    {
            // Save options.
        HandleOK();
        EndDialog(m_hWnd, IDOK);
        return TRUE;
    }
    case IDCANCEL:
    {
        EndDialog(m_hWnd, IDCANCEL);
        return TRUE;
    }
    }
    return FALSE;
}
//---------------------------------------------------------------------------
NiPluginInfoPtr NiStripifyGeometryDialog::GetResults()
{
    return m_spPluginInfoResults;
}
//---------------------------------------------------------------------------
void NiStripifyGeometryDialog::HandleOK()
{
    NiString strPCValue = STRIP_PC_NEXTGEN_VALUE;

    if (IsDlgButtonChecked(m_hWnd, IDC_PC_NOSTRIP) == BST_CHECKED)
        strPCValue = STRIP_DO_NOT_STRIPIFY_VALUE;
    else if (IsDlgButtonChecked(m_hWnd, IDC_PC_UNACCELERATED) == BST_CHECKED)
        strPCValue = STRIP_PC_UNACCELERATED_VALUE;
    else if (IsDlgButtonChecked(m_hWnd, IDC_PC_FIRST_GEN) == BST_CHECKED)
        strPCValue = STRIP_PC_FIRSTGEN_VALUE;
    else if (IsDlgButtonChecked(m_hWnd, IDC_PC_NEXTGEN) == BST_CHECKED)
        strPCValue = STRIP_PC_NEXTGEN_VALUE;

    NiString strXboxValue = STRIP_XBOX_VALUE;
    if (IsDlgButtonChecked(m_hWnd, IDC_XBOX_NOSTRIP) == BST_CHECKED)
        strXboxValue = STRIP_DO_NOT_STRIPIFY_VALUE;


    m_spPluginInfoResults->SetValue(STRIP_PC_SETTINGS, strPCValue);
    m_spPluginInfoResults->SetValue(STRIP_XBOX_SETTINGS, strXboxValue);
}
//---------------------------------------------------------------------------
