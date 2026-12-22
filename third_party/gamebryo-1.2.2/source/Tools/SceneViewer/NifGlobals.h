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

// NifGlobals.h

#ifndef NIFGLOBALS_H
#define NIFGLOBALS_H

enum
{
    NIF_DESTROYSCENE = 0x36,
    NIF_CREATESCENE,
    NIF_ADDNIF,
    NIF_REMOVENIF,
    NIF_UPDATEDEFAULTNODE,
    NIF_SCENECHANGED,
    NIF_CAMERALISTCHANGED,
    NIF_BACKGROUNDCOLORCHANGED,
    NIF_USERPREFERENCESCHANGED,
    NIF_CURRENTCAMERACHANGED,
    NIF_TIMECHANGED,
    NIF_TIMINGINFOCHANGED,
    NIF_BROADCASTUPDATE,
    NIF_UPDATECAMERASMENU,
    NIF_SELECTEDOBJECTCHANGED
};

void MainThreadUpdateAllViews(LPARAM params);
extern const int g_iParamNotFound;
extern const float g_fParamNotFound;
extern const CString g_strParamNotFound;
extern const CString g_strBoundShapePath;
extern const CString g_strBoundShapeRootName;

extern bool g_bNeedPromptOnDiscard;
extern unsigned int g_uiMaxFrameRate;
extern float g_fMinFrameTime;

#define PROPERTY_PANEL_TIMER_ID 1
#define PROPERTY_PANEL_TIMER_INCREMENT 333
#define STATISTICS_TIMER_ID 2
#define STATISTICS_TIMER_INCREMENT 1000

CString TranslateInputCode(unsigned int uiInputCode);

#endif  // #ifndef NIFGLOBALS_H
