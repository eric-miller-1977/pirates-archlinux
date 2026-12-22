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

// NiTimeControllerPropertyWindowCreator.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiTimeControllerPropertyWindowCreator.h"
#include "NifPropertyWindow.h"
#include "NiTimeControllerDlg.h"
 
//---------------------------------------------------------------------------
void CNiTimeControllerPropertyWindowCreator::AddPages(NiObject* pkObj,
    CNifPropertyWindow* pkWindow)
{
    ASSERT(pkObj != NULL && pkWindow != NULL);
    AddBasicInfoDialog(pkObj, pkWindow, true);
    AddTimeControllerDialog(pkObj, pkWindow, true);
    AddViewerStringsDialog(pkObj, pkWindow, true);
    pkWindow->ScrollToPage(0);
}
//---------------------------------------------------------------------------
NiRTTI* CNiTimeControllerPropertyWindowCreator::GetTargetRTTI()
{
    return (NiRTTI*) (&NiTimeController::m_RTTI);
}
//---------------------------------------------------------------------------
int CNiTimeControllerPropertyWindowCreator::AddTimeControllerDialog(
    NiObject* pkObj, CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CNiTimeControllerDlg* pwndDlg = new CNiTimeControllerDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("Basic Info", pwndDlg, bExpanded, iIndex);
}
//---------------------------------------------------------------------------
