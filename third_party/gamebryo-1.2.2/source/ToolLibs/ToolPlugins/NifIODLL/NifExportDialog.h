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

#ifndef NIFEXPORTDIALOG_H
#define NIFEXPORTDIALOG_H

#include "stdafx.h"

class NifExportDialog : public NiDialog
{
public:
    NifExportDialog(NiModuleRef hInstance, NiWindowRef hWndParent,
        NiPluginInfo* pkPluginInfo);
    virtual ~NifExportDialog();

    /// Required virtual function overrides from NiDialog.
    virtual void InitDialog();
    virtual BOOL OnCommand(int iWParamLow, int iWParamHigh, long lParam);

    NiPluginInfoPtr GetResults();

protected:
    void HandleOK();
    void EnablePlatformGeometry(bool bEnable);

    /// Initial values this dialog was started with.
    NiPluginInfoPtr m_spPluginInfoInitial;

    /// Final options settings from the dialog.
    NiPluginInfoPtr m_spPluginInfoResults;
};

#endif // NIFEXPORTDIALOG_H