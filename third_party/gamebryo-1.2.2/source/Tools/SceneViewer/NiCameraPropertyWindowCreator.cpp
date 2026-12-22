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

// NiCameraPropertyWindowCreator.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiCameraPropertyWindowCreator.h"
#include "NifPropertyWindow.h"
#include "CameraInfoDlg.h"
#include "ScreenTextureDlg.h"
#include "ScreenPolysDlg.h"

//---------------------------------------------------------------------------
void CNiCameraPropertyWindowCreator::AddPages(NiObject* pkObj, 
    CNifPropertyWindow* pkWindow)
{
    ASSERT(pkObj != NULL && pkWindow != NULL);
    ASSERT(NiIsKindOf(NiAVObject, pkObj));
    AddBasicInfoDialog(pkObj, pkWindow, true);
    AddCameraDialog(pkObj, pkWindow, true);
    AddLocalTransformsDialog(pkObj, pkWindow, true);
    AddWorldTransformsDialog(pkObj, pkWindow);
    AddNiBoundDialog(pkObj, pkWindow);
    AddScreenTexturesDialog(pkObj, pkWindow);
    AddScreenPolysDialog(pkObj, pkWindow);
    AddTimeControllerDialog(pkObj, pkWindow);
    AddPropertiesDialog(pkObj, pkWindow);
    AddSelectiveUpdateDialog(pkObj, pkWindow, true);
    AddCollisionDialog(pkObj, pkWindow);
    AddExtraDataDialog(pkObj, pkWindow);
    AddViewerStringsDialog(pkObj, pkWindow);
    pkWindow->ScrollToPage(0);
}
//---------------------------------------------------------------------------
NiRTTI* CNiCameraPropertyWindowCreator::GetTargetRTTI()
{
    return (NiRTTI*) (&NiCamera::m_RTTI);
}
//---------------------------------------------------------------------------
int CNiCameraPropertyWindowCreator::AddCameraDialog(NiObject* pkObj,
    CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CCameraInfoDlg* pwndDlg = new CCameraInfoDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("Camera", pwndDlg, bExpanded, iIndex);
}
//---------------------------------------------------------------------------
int CNiCameraPropertyWindowCreator::AddScreenTexturesDialog(NiObject* pkObj,
    CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CScreenTextureDlg* pwndDlg = new CScreenTextureDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("Screen Textures", pwndDlg, bExpanded,
        iIndex);
}
//---------------------------------------------------------------------------
int CNiCameraPropertyWindowCreator::AddScreenPolysDialog(NiObject* pkObj,
    CNifPropertyWindow* pkWindow, bool bExpanded, int iIndex)
{
    CScreenPolysDlg* pwndDlg = new CScreenPolysDlg;
    pwndDlg->SetNiObject(pkObj);
    
    pwndDlg->Create(MAKEINTRESOURCE(pwndDlg->IDD), 
        pkWindow->GetParentForPages());

    return pkWindow->InsertPage("Screen Polygons", pwndDlg, bExpanded,
        iIndex);
}
//---------------------------------------------------------------------------
