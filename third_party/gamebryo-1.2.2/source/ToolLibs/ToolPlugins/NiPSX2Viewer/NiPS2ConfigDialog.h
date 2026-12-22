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
#ifndef NIPS2CONFIGDIALOG_H
#define NIPS2CONFIGDIALOG_H

#include <NiPluginToolkit.h>
#include <NiDialog.h>
#include <NiScriptInfo.h>
#include <NiScriptInfoSet.h>

/// This class implements the options dialog for scene graph optimization.
class NiPS2ConfigDialog : public NiDialog
{
public:

    /// Construction for the dialog box.
    NiPS2ConfigDialog(NiModuleRef hInstance, 
        NiWindowRef hWndParent, NiPluginInfo* pkPluginInfo);

    ~NiPS2ConfigDialog();

    /// Required virtual function overrides from NiDialog.
    virtual void InitDialog();
    virtual BOOL OnCommand(int iWParamLow, int iWParamHigh, long lParam);
    virtual int DoModal();

    NiPluginInfoPtr GetResults();

protected:

    /// Read out the options from the dialog into the Results
    void HandleOK();

    /// Initial values this dialog was started with.
    NiPluginInfoPtr m_spPluginInfoInitial;

    /// Final options settings from the dialog.
    NiPluginInfoPtr m_spPluginInfoResults;

};

#endif