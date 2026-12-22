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
#ifdef QUICKSAVE

#include "MiDlgProcRegister.h"
#include "MiExportPlugin.h"

void GamebryoQuickSave()
{
    CHECK_MEMORY();
    GetCOREInterface()->FileSave();

    TSTR pFullName, pPath, pName, pExt, pCurName;
    pFullName = GetCOREInterface()->GetCurFilePath();

    SplitFilename(pFullName, &pPath, &pName, &pExt);
    
    pCurName = pPath + _T("\\") + pName + _T(".nif");
    
    MiExportPlugin export;
    export.DoExport(pCurName, NULL, GetCOREInterface(), FALSE);
    GetCOREInterface()->FileSave();
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
BOOL MiDlgProcQuickSave::DlgProc(TimeValue t, IParamMap* pMap,
    HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) 
{
    switch (msg) 
    {
    case WM_COMMAND:
        switch (LOWORD(wParam)) 
        {
        case ID_QUICKSAVE:
            {
                GamebryoQuickSave();
            }

            break;              
        }   
        break;
    default:
        return FALSE;
    }
    return FALSE; 
}
//---------------------------------------------------------------------------
Value* DoGamebryoQuickSave_cf(Value** arg_list, int count) 
{
    // check we have 1 arg and that it's a string
    check_arg_count(openFile, 0, count);
    GamebryoQuickSave();
    return &ok;
}

def_visible_primitive( DoGamebryoQuickSave,
                      "GamebryoQuickSave");
//---------------------------------------------------------------------------


#endif