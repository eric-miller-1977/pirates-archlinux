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

#ifndef NISCENEVIEWERDX9PLUGIN_H
#define NISCENEVIEWERDX9PLUGIN_H

#include <NiViewerPlugin.h>
#include "SceneViewerDLL.h"
#define SHOWTREEVIEW "TREEVIEW"
#define UIM_FILE "UIMFile"

class NiSceneViewerDX9Plugin : public NiViewerPlugin
{
public:
    NiDeclareRTTI;

    /// Default constructor.
    NiSceneViewerDX9Plugin();

    /// Required virtual function overrides from NiPlugin.
    virtual NiPluginInfo* GetDefaultPluginInfo(); 
    virtual bool HasManagementDialog();
    virtual bool DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent);

    /// Determines whether or not this plug-in can handle this Viewer plug-in
    /// info object. This function should be overridden by Viewer plug-ins.
    /// @return Whether or not this plug-in can handle the NiViewerPluginInfo
    ///         object.
    virtual bool CanView(NiViewerPluginInfo* pkInfo);

    /// Execute the NiViewerPluginInfo script.
    /// @return The results of this execution.
    virtual NiExecutionResultPtr View(const NiViewerPluginInfo* pkInfo);

    virtual bool SupportsRenderer(NiPluginToolkitRenderer eRenderer);

protected:
    CSceneViewerDll m_kSceneViewerDll;
    static bool ms_bDX9Loaded;
    static bool ms_bDX9Checked;
};

#endif  // #ifndef NISCENEVIEWRPLUGIN_H
