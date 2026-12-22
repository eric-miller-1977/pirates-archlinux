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

#include "NiPS2ConfigDialog.h"
#include "NiPSX2ViewerRes.h"
#include "NiPS2ViewerPlugin.h"
#include "NiPSX2Viewer_Interface.h"

//---------------------------------------------------------------------------
void SetCheck(HWND hwnd, int iControlID, bool bChecked)
{
    SendDlgItemMessage(hwnd, iControlID, BM_SETCHECK,
        bChecked ? BST_CHECKED : BST_UNCHECKED, 0);
}
//---------------------------------------------------------------------------
NiPS2ConfigDialog::NiPS2ConfigDialog(NiModuleRef hInstance, 
    NiWindowRef hWndParent, NiPluginInfo* pkPluginInfo) :
    NiDialog(IDD_PSX2_PANEL, hInstance, hWndParent)
{
    m_spPluginInfoInitial = pkPluginInfo;
    m_spPluginInfoResults = pkPluginInfo->Clone();
}

//---------------------------------------------------------------------------
NiPS2ConfigDialog::~NiPS2ConfigDialog()
{
    m_spPluginInfoResults = NULL;
    m_spPluginInfoInitial = NULL;
}
        
//---------------------------------------------------------------------------
int NiPS2ConfigDialog::DoModal()
{
    int iResult = NiDialog::DoModal();

    return iResult;
}
//---------------------------------------------------------------------------
void NiPS2ConfigDialog::InitDialog()
{
    // Load options.
    
    NiString kTarget = m_spPluginInfoResults->GetValue(TARGET_PARAM);
    SendDlgItemMessage(m_hWnd, IDC_TARGETNAME, WM_SETTEXT, 0,
        (LPARAM)((const char*) kTarget));

    NiString kIP = m_spPluginInfoResults->GetValue(IPADDRESS_PARAM);
    SendDlgItemMessage(m_hWnd, IDC_DEBUG_IPADDRESS, WM_SETTEXT, 0,
        (LPARAM)((const char*) kIP));

    bool bZ24 = m_spPluginInfoResults->GetValue(ZBUFFER_MODE).Equals(
        ZBUFFER24);
    SetCheck(m_hWnd, IDC_Z24, bZ24);    
    SetCheck(m_hWnd, IDC_Z16, !bZ24);
    
    bool bPAL = m_spPluginInfoResults->GetValue(VIDEO_MODE).Equals(PAL_VIDEO);
    SetCheck(m_hWnd, IDC_PAL, bPAL);
    SetCheck(m_hWnd, IDC_NTSC, !bPAL);
    
    bool bField;
    m_spPluginInfoResults->GetValue(FIELD_MODE).ToBool(bField);
    SetCheck(m_hWnd, IDC_FIELD_MODE, bField);
    SetCheck(m_hWnd, IDC_FRAME_MODE, !bField);
    
    bool bAtwinmon = m_spPluginInfoResults->GetValue(VIEWER_TYPE).Equals(
        DEBUG_STATION);
    SetCheck(m_hWnd, IDC_ATWINMON, bAtwinmon);
    SetCheck(m_hWnd, IDC_TARGET_MANAGER_SEL, !bAtwinmon);
    
    EnableWindow(GetDlgItem(m_hWnd, IDC_DEBUG_IPADDRESS), bAtwinmon);
    EnableWindow(GetDlgItem(m_hWnd, IDC_CHOOSETARGET), !bAtwinmon);

    bool bCompress;
    m_spPluginInfoResults->GetValue(COMPRESS_MODE).ToBool(bCompress);
    SetCheck(m_hWnd, IDC_COMPRESS, bCompress);
}

//---------------------------------------------------------------------------
BOOL NiPS2ConfigDialog::OnCommand(int iWParamLow, int iWParamHigh, long lParam)
{
    const char* pcHelp =
        "Framebuffer: Field mode looks better than frame mode, especially when"
        " an application falls below 60 fps (NTSC) or 50 fps (PAL), but field"
        " mode requires more VRAM for the framebuffers and Z Buffer, leaving"
        " less VRAM for use as texture memory.\n\n"

        "Z Buffer: Using a 16-bit Z Buffer leaves more VRAM to be used for"
        " texture memory, but sometimes a 16-bit Z Buffer does not provide"
        " enough precision to avoid Z fighting artifacts.\n\n"

        "Compress vertices: If this option is selected, vertex parameters are"
        " compressed before being sent from main memory to VU1. Compressing"
        " vertex parameters saves memory and bus cycles, but it increases the"
        " cost of the VU1 code, since the compressed vertex parameters have to"
        " be uncompressed by VU1 code. This is a good tradeoff for"
        " applications that are bottlenecked by the EE Core  rather than by"
        " VU1, and for applications that are pressed for memory\n\n";

    switch(iWParamLow)
    {
        case IDOK:
            // Save options.
            HandleOK();
            EndDialog(m_hWnd, IDOK);
            return TRUE;

        case IDCANCEL:
            EndDialog(m_hWnd, IDCANCEL);
            return TRUE;
        
        case IDHELP:
            MessageBox(NULL, pcHelp, "PS2 Options Help", MB_OK);
            return true;
        
        case IDC_CHOOSETARGET:
            {
                const char* pcTargetName = NiPS2TMViewer_PickTarget();
                if (pcTargetName != NULL && strcmp(pcTargetName, "") != 0)
                {
                    SendDlgItemMessage(m_hWnd, IDC_TARGETNAME, WM_SETTEXT, 0,
                        (LPARAM) pcTargetName);
                }
                break;
            }
        
        case IDC_ATWINMON:
            EnableWindow(GetDlgItem(m_hWnd, IDC_DEBUG_IPADDRESS), true);
            EnableWindow(GetDlgItem(m_hWnd, IDC_CHOOSETARGET), false);
            break;

        case IDC_TARGET_MANAGER_SEL:
            EnableWindow(GetDlgItem(m_hWnd, IDC_DEBUG_IPADDRESS), false);
            EnableWindow(GetDlgItem(m_hWnd, IDC_CHOOSETARGET), true);
            break;
    }

    return FALSE;
}
//---------------------------------------------------------------------------
NiPluginInfoPtr NiPS2ConfigDialog::GetResults()
{
    return m_spPluginInfoResults;
}
//---------------------------------------------------------------------------
void NiPS2ConfigDialog::HandleOK()
{
    char acString[257];
    SendDlgItemMessage(m_hWnd, IDC_TARGETNAME, WM_GETTEXT, 256,
         (LPARAM) acString);

    m_spPluginInfoResults->SetValue(TARGET_PARAM, acString);

    SendDlgItemMessage(m_hWnd, IDC_DEBUG_IPADDRESS, WM_GETTEXT, 256,
         (LPARAM) acString);

    m_spPluginInfoResults->SetValue(IPADDRESS_PARAM, acString);

    bool bZ24 = (SendDlgItemMessage(m_hWnd, IDC_Z24, BM_GETCHECK, 0, 0) ==
        BST_CHECKED);
    bool bPAL = (SendDlgItemMessage(m_hWnd, IDC_PAL, BM_GETCHECK, 0, 0) ==
        BST_CHECKED);
    bool bField = (SendDlgItemMessage(m_hWnd, IDC_FIELD_MODE, BM_GETCHECK , 0,
        0) == BST_CHECKED);
    bool bAtwinmon = (SendDlgItemMessage(m_hWnd, IDC_ATWINMON, BM_GETCHECK, 0,
        0) == BST_CHECKED);
    bool bCompress = (SendDlgItemMessage(m_hWnd, IDC_COMPRESS, BM_GETCHECK, 0,
        0) == BST_CHECKED);

    m_spPluginInfoResults->SetValue(ZBUFFER_MODE,
        bZ24 ? ZBUFFER24 : ZBUFFER16);
    m_spPluginInfoResults->SetValue(VIDEO_MODE,
        bPAL ? PAL_VIDEO : NTSC_VIDEO);
    m_spPluginInfoResults->SetValue(FIELD_MODE, NiString::FromBool(bField));
    m_spPluginInfoResults->SetValue(VIEWER_TYPE,
        bAtwinmon ? DEBUG_STATION : TARGET_MANAGER);
    m_spPluginInfoResults->SetValue(COMPRESS_MODE,
        NiString::FromBool(bCompress));
}
//---------------------------------------------------------------------------
