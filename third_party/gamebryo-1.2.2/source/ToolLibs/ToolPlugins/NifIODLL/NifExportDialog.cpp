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
#include "NifExportDialog.h"
#include "resource.h"

//---------------------------------------------------------------------------
NifExportDialog::NifExportDialog(NiModuleRef hInstance, NiWindowRef hWndParent,
    NiPluginInfo* pkPluginInfo)
    : NiDialog(IDD_EXPORT, hInstance, hWndParent)
{
    assert(pkPluginInfo);
    m_spPluginInfoInitial = pkPluginInfo;
    m_spPluginInfoResults = pkPluginInfo->Clone();
}

//---------------------------------------------------------------------------
NifExportDialog::~NifExportDialog()
{
}

//---------------------------------------------------------------------------
static UINT GetCheck(bool bCheck)
{
    return bCheck ? BST_CHECKED : BST_UNCHECKED;
}

//---------------------------------------------------------------------------
void NifExportDialog::InitDialog()
{
    bool bPlatformGeometry = m_spPluginInfoInitial->
        GetBool("PlatformGeometry");
    CheckDlgButton(m_hWnd, IDC_PLATFORM_GEOMETRY, GetCheck(bPlatformGeometry));

    bool bCompressUV = m_spPluginInfoInitial->GetBool("CompressUV");
    CheckDlgButton(m_hWnd, IDC_COMPRESS_UV, GetCheck(bCompressUV));

    bool bCompressNorm = m_spPluginInfoInitial->GetBool("CompressNorm");
    CheckDlgButton(m_hWnd, IDC_COMPRESS_NORM, GetCheck(bCompressNorm));
    
    bool bCompressColor = m_spPluginInfoInitial->GetBool("CompressColor");
    CheckDlgButton(m_hWnd, IDC_COMPRESS_COLOR, GetCheck(bCompressColor));
    
    bool bCompressWeight = m_spPluginInfoInitial->GetBool("CompressWeight");
    CheckDlgButton(m_hWnd, IDC_COMPRESS_WEIGHT, GetCheck(bCompressWeight));

    EnablePlatformGeometry(bPlatformGeometry);
}

//---------------------------------------------------------------------------
BOOL NifExportDialog::OnCommand(int iWParamLow, int iWParamHigh, long lParam)
{
    const char* pcHelp =
        "Platform-specific geometry export is only supported for PS2 exports."
        " For other platforms, the settings on this dialog are ignored.\n\n"

        "If a particular compression option is checked, the per-object"
        " settings in the MAX/Maya file are overridden, and that particular"
        " parameter is always compressed.\n\n";

    bool bEnable;

    switch (iWParamLow)
    {
    case IDC_PLATFORM_GEOMETRY:
        bEnable = IsDlgButtonChecked(m_hWnd, IDC_PLATFORM_GEOMETRY) ==
            BST_CHECKED;
        EnablePlatformGeometry(bEnable);
        return TRUE;

    case IDC_EXPORT_HELP:
        case IDHELP:
            MessageBox(NULL, pcHelp, "Export Options Help", MB_OK);
            return TRUE;
    case IDOK:
        HandleOK();
        // fall thru
    case IDCANCEL:
        EndDialog(m_hWnd, iWParamLow);
        return TRUE;
    }

    return FALSE;
}

//---------------------------------------------------------------------------
void NifExportDialog::EnablePlatformGeometry(bool bEnable)
{
    EnableWindow(GetDlgItem(m_hWnd, IDC_COMPRESS_UV), bEnable);
    EnableWindow(GetDlgItem(m_hWnd, IDC_COMPRESS_NORM), bEnable);
    EnableWindow(GetDlgItem(m_hWnd, IDC_COMPRESS_COLOR), bEnable);
    EnableWindow(GetDlgItem(m_hWnd, IDC_COMPRESS_WEIGHT), bEnable);
}

//---------------------------------------------------------------------------
NiPluginInfoPtr NifExportDialog::GetResults()
{
    return m_spPluginInfoResults;
}

//---------------------------------------------------------------------------
void NifExportDialog::HandleOK()
{
    bool bPlatformGeometry = IsDlgButtonChecked(m_hWnd,
        IDC_PLATFORM_GEOMETRY) == BST_CHECKED;
    m_spPluginInfoResults->SetBool("PlatformGeometry", bPlatformGeometry);

    bool bCompressUV = IsDlgButtonChecked(m_hWnd, IDC_COMPRESS_UV) ==
        BST_CHECKED;
    m_spPluginInfoResults->SetBool("CompressUV", bCompressUV);

    bool bCompressNorm = IsDlgButtonChecked(m_hWnd, IDC_COMPRESS_NORM) ==
        BST_CHECKED;
    m_spPluginInfoResults->SetBool("CompressNorm", bCompressNorm);

    bool bCompressColor = IsDlgButtonChecked(m_hWnd, IDC_COMPRESS_COLOR) ==
        BST_CHECKED;
    m_spPluginInfoResults->SetBool("CompressColor", bCompressColor);

    bool bCompressWeight = IsDlgButtonChecked(m_hWnd, IDC_COMPRESS_WEIGHT) ==
        BST_CHECKED;
    m_spPluginInfoResults->SetBool("CompressWeight", bCompressWeight);
}

