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

#ifndef SAMPLEVIEWERPLUGIN_H
#define SAMPLEVIEWERPLUGIN_H

#include <NiViewerPlugin.h>

class SampleViewerPlugin : public NiViewerPlugin
{
public:
    /// RTTI declaration macro.
    NiDeclareRTTI;

    /// Default constructor.
    SampleViewerPlugin();

    //-----------------------------------------------------------------------
    // Required virtual function overrides from NiPlugin.
    //-----------------------------------------------------------------------
    /// Returns a plug-in script with default parameters.
    virtual NiPluginInfo* GetDefaultPluginInfo(); 

    /// Does this plug-in have editable options?
    virtual bool HasManagementDialog();

    /// Bring up the options dialog and handle user interaction.
    virtual bool DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent);

    //-----------------------------------------------------------------------
    // Required virtual function overrides from NiViewerPlugin.
    //-----------------------------------------------------------------------
    /// Determines whether or not this plug-in can handle this viewer plug-in
    /// info object. This function should be overridden by viewer plug-ins.
    virtual bool CanView(NiViewerPluginInfo* pkInfo);

    /// Execute the NiViewerPluginInfo script.
    virtual NiExecutionResultPtr View(const NiViewerPluginInfo* pkInfo);

    /// Does this plug-in support the specified renderer?
    virtual bool SupportsRenderer(NiPluginToolkitRenderer eRenderer);

protected:
    static bool ms_bDX8Loaded;
    static bool ms_bDX8Checked;
};

#endif  // #ifndef SAMPLEVIEWERPLUGIN_H
