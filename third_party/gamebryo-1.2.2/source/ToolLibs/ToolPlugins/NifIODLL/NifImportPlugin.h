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

#ifndef NIFIMPORTPLUGIN_H
#define NIFIMPORTPLUGIN_H

class NifImportPlugin : public NiImportPlugin
{
public:
    NiDeclareRTTI;

    /// Default constructor.
    NifImportPlugin();

    /// Required virtual function overrides from NiPlugin.
    virtual NiPluginInfo* GetDefaultPluginInfo(); 
    virtual bool HasManagementDialog();
    virtual bool DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent);

    // Required virtual function overrides from NiImportPlugin.
    virtual bool CanImport(NiImportPluginInfo* pkInfo);
    virtual NiExecutionResultPtr Import(const NiImportPluginInfo* pkInfo);
    virtual const char* GetFileDescriptorString();
    virtual const char* GetFileTypeString();
};

#endif  // #ifndef NIFIMPORTPLUGIN_H
