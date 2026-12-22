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
#include "SceneViewerDll.h"
#include "NifColorDialog.h"

COLORREF NifColorDialog::ms_akCustColors[NUM_CUST_COLORS];

//---------------------------------------------------------------------------
bool NifColorDialog::GetColor(NiWindowRef hWnd, NiColor& kColor)
{
    CHOOSECOLOR kCol;
    static bool bFirst = true;

    if (bFirst)
    {
        for (int i = 0; i < NUM_CUST_COLORS; i++)
        {
            ms_akCustColors[i] = RGB(0,0,0);
        }
        bFirst = false;
    }

    kCol.lStructSize = sizeof(CHOOSECOLOR);
    kCol.hwndOwner = hWnd;
    kCol.rgbResult = 
        RGB(kColor.r * 255.0f, kColor.g * 255.0f, kColor.b * 255.0f);
    kCol.lpCustColors = ms_akCustColors;
    kCol.Flags = CC_RGBINIT | CC_FULLOPEN;

    BOOL b = ChooseColor(&kCol);
    if (b)
    {
        kColor.r = GetRValue(kCol.rgbResult) / 255.0f;
        kColor.g = GetGValue(kCol.rgbResult) / 255.0f;
        kColor.b = GetBValue(kCol.rgbResult) / 255.0f;
    }

    return b == TRUE ? true : false;
}
//---------------------------------------------------------------------------
