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
#ifndef NISCENEVIEWERCONFIGDIALOG_H
#define NISCENEVIEWERCONFIGDIALOG_H

#include <NiPluginToolkit.h>
#include <NiDialog.h>
#include <NiScriptInfo.h>
#include <NiScriptInfoSet.h>
#include "SceneViewerDLL.h"

/// This class implements the options dialog for scene graph optimization.
class NiSceneViewerConfigDialog : public NiDialog
{
public:

    /// Construction for the dialog box.
    NiSceneViewerConfigDialog(NiModuleRef hInstance, 
        NiWindowRef hWndParent, NiPluginInfo* pkPluginInfo,
        NiString strPluginDataPath, CSceneViewerDll* pkSceneViewerDLL);

    ~NiSceneViewerConfigDialog();

    /// Required virtual function overrides from NiDialog.
    virtual void InitDialog();
    virtual BOOL OnCommand(int iWParamLow, int iWParamHigh, long lParam);
    virtual int DoModal();

    NiPluginInfoPtr GetResults();

protected:
    void AddFile(HWND handle, char* pcFilename);

    /// Read out the options from the dialog into the Results
    void HandleOK();

    bool m_bInit;
    int m_iUISelection;
    NiString m_strPluginDataPath;

    /// Initial values this dialog was started with.
    NiPluginInfoPtr m_spPluginInfoInitial;

    /// Final options settings from the dialog.
    NiPluginInfoPtr m_spPluginInfoResults;

    NiTArray<NiString> m_kUIMArray;
    NiString m_strCustomUIMapFilename;
    CSceneViewerDll* m_pkSceneViewerDLL;


};

#endif //NISCENEVIEWERCONFIGDIALOG_H