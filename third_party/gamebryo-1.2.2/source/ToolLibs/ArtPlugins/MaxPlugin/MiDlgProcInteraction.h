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

#ifndef NIDLGPROCINTERACTION_H
#define NIDLGPROCINTERACTION_H

#include "MiViewerPlugin.h"

//---------------------------------------------------------------------------
class MiDlgProcInteraction : public ParamMapUserDlgProc 
{
    public:
        MiDlgProcInteraction(MiViewerPlugin *pUtil) {m_pUtil = pUtil;}
        BOOL DlgProc(TimeValue t,IParamMap *map,
            HWND hWnd,UINT msg,WPARAM wParam,LPARAM lParam);
        void DeleteThis() { delete this; }
    private:
        void InitDialog(HWND handle);
        bool IsChecked(HWND hWnd, int iResource);

        MiViewerPlugin *m_pUtil;
};

#endif

