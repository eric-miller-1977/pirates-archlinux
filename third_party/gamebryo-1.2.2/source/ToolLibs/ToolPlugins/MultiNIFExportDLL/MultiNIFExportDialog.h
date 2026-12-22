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

#ifndef MULTINIFEXPORTDIALOG_H
#define MULTINIFEXPORTDIALOG_H

/// This class implements the options dialog for the MultiNIFExportPlugin.
class MultiNIFExportDialog : public NiDialog
{
public:
    /// Construction for the dialog box.
    MultiNIFExportDialog(NiModuleRef hInstance, NiWindowRef hWndParent,
        NiPluginInfo* pkPluginInfo);
    virtual ~MultiNIFExportDialog();

    /// Required virtual function overrides from NiDialog.
    virtual void InitDialog();
    virtual BOOL OnCommand(int iWParamLow, int iWParamHigh, long lParam);

    /// Read out the options from the dialog into the results.
    NiPluginInfoPtr GetResults();

protected:
    /// For processing the OK button.
    void HandleOK();

    /// Initial values this dialog was started with.
    NiPluginInfoPtr m_spPluginInfoInitial;

    /// Final options settings from the dialog.
    NiPluginInfoPtr m_spPluginInfoResults;
};

#endif  // #ifndef MULTINIFEXPORTDIALOG_H
