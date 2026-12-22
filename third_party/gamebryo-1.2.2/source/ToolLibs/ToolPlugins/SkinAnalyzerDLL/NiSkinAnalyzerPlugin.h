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

#ifndef NISKINANALYZERPLUGIN_H
#define NISKINANALYZERPLUGIN_H

class NiSkinAnalyzerPlugin : public NiPlugin
{
public:
    NiDeclareRTTI;

    /// Default constructor.
    NiSkinAnalyzerPlugin();

    /// Required virtual function overrides from NiPlugin.
    virtual bool CanExecute(NiPluginInfo* pkInfo);
    virtual NiExecutionResultPtr Execute(const NiPluginInfo* pkInfo);
    virtual NiPluginInfo* GetDefaultPluginInfo(); 
    virtual bool HasManagementDialog();
    virtual bool DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent);

protected:
    static void FindSkinnedGeometry(NiAVObject* pkRoot, 
        NiTList<NiTriBasedGeom*>& kSkins);
    static BOOL CALLBACK Callback(NiWindowRef pDialog, 
        unsigned int uiMsg, WPARAM wParam, LPARAM lParam);

    static NiString ms_kMessage;
};

#endif  // #ifndef NISKINANALYZERPLUGIN_H
