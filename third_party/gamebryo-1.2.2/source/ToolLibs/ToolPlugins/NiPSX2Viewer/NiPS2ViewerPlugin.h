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

#ifndef NIPS2VIEWRPLUGIN_H
#define NIPS2VIEWRPLUGIN_H

#include <NiViewerPlugin.h>

#define TARGET_PARAM    "Target"
#define IPADDRESS_PARAM "IP Address"
#define VIEWER_TYPE     "Viewer Type"
#define FIELD_MODE      "Field Mode"
#define VIDEO_MODE      "Video Mode"
#define ZBUFFER_MODE    "ZBuffer Mode"
#define NTSC_VIDEO      "NTSC"
#define PAL_VIDEO       "PAL"
#define ZBUFFER24       "Z24"
#define ZBUFFER16       "Z16"
#define TARGET_MANAGER  "TM"
#define DEBUG_STATION   "DEBUG"
#define COMPRESS_MODE   "Compress"

class NiPS2ViewerPlugin : public NiViewerPlugin
{
public:
    NiDeclareRTTI;

    /// Default constructor.
    NiPS2ViewerPlugin();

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
    
};

#endif  // #ifndef NIPS2VIEWRPLUGIN_H
