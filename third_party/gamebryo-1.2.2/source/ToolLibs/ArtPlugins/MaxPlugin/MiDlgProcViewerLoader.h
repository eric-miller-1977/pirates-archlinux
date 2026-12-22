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

#ifndef NIDLGPROCVIEWERLOADER_H
#define NIDLGPROCVIEWERLOADER_H


//---------------------------------------------------------------------------
static BOOL CALLBACK ExportOptionsDlgProc(HWND hDlg, UINT message,
    WPARAM wParam, LPARAM lParam) 
{
    switch(message) 
    {
        case WM_INITDIALOG:
        {
            return FALSE;
        }
        case WM_COMMAND:
            return TRUE;
    }
    return FALSE;
}
#endif

