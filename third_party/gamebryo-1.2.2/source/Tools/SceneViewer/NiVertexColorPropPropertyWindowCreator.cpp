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

// NiVertexColorPropPropertyWindowCreator.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiVertexColorPropPropertyWindowCreator.h"
#include "NifPropertyWindow.h"
#include "ExtraDataDlg.h"
#include "NiVertexColorPropertyDlg.h"

//---------------------------------------------------------------------------
void CNiVertexColorPropertyPropertyWindowCreator::AddPages(NiObject* pkObj,
    CNifPropertyWindow* pkWindow)
{
    ASSERT(pkObj != NULL && pkWindow != NULL);
    AddBasicInfoDialog(pkObj, pkWindow, true);
    AddVertexColorPropertyDialog(pkObj, pkWindow,true);
    AddTimeControllerDialog(pkObj, pkWindow,true);
    AddExtraDataDialog(pkObj, pkWindow,false);
    AddViewerStringsDialog(pkObj, pkWindow,false);
    pkWindow->ScrollToPage(0);
}
//---------------------------------------------------------------------------
NiRTTI* CNiVertexColorPropertyPropertyWindowCreator::GetTargetRTTI()
{
    return (NiRTTI*) (&NiVertexColorProperty::m_RTTI);
}
//---------------------------------------------------------------------------
int CNiVertexColorPropertyPropertyWindowCreator::AddVertexColorPropertyDialog(
    NiObject* pkObj, CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CNiVertexColorPropertyDlg* pwndDlg = new CNiVertexColorPropertyDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("VertexColor Properties", pwndDlg, bExpanded,
        iIndex);
}
//---------------------------------------------------------------------------
