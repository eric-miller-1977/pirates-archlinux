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

// NiGeometryDataPropertyWindowCreator.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiGeometryDataPropertyWindowCreator.h"
#include "NifPropertyWindow.h"
#include "NiGeometryDataAttributesInfoDlg.h"

//---------------------------------------------------------------------------
void CNiGeometryDataPropertyWindowCreator::AddPages(NiObject* pkObj,
    CNifPropertyWindow* pkWindow)
{
    ASSERT(pkObj != NULL && pkWindow != NULL);
    ASSERT(NiIsKindOf(NiGeometryData, pkObj));
    AddBasicInfoDialog(pkObj, pkWindow, true);
    AddGeometryDataAttributesDialog(pkObj, pkWindow, true);
    AddViewerStringsDialog(pkObj, pkWindow, true);
    pkWindow->ScrollToPage(0);
}
//---------------------------------------------------------------------------
int CNiGeometryDataPropertyWindowCreator::AddGeometryDataAttributesDialog(
    NiObject* pkObj, CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CNiGeometryDataAttributesInfoDlg* pwndDlg = new CNiGeometryDataAttributesInfoDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("Geometry Data Attributes", pwndDlg, bExpanded, iIndex);
}
//---------------------------------------------------------------------------
NiRTTI* CNiGeometryDataPropertyWindowCreator::GetTargetRTTI()
{
    return (NiRTTI*) (&NiGeometryData::m_RTTI);
}
//---------------------------------------------------------------------------
