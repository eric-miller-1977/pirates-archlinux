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

#ifndef NIFEXPORTPLUGIN_H
#define NIFEXPORTPLUGIN_H

class NifExportPlugin : public NiExportPlugin
{
public:
    NiDeclareRTTI;

    /// Default constructor.
    NifExportPlugin();

    /// Required virtual function overrides from NiPlugin.
    virtual NiPluginInfo* GetDefaultPluginInfo(); 
    virtual bool HasManagementDialog();
    virtual bool DoManagementDialog(NiPluginInfo* pkInitialInfo,
        NiWindowRef hWndParent);

    // Required virtual function overrides from NiExportPlugin.
    virtual bool CanExport(NiExportPluginInfo* pkInfo);
    virtual NiExecutionResultPtr Export(const NiExportPluginInfo* pkInfo);
    virtual const char* GetFileDescriptorString();
    virtual const char* GetFileTypeString();

    void InsertCameras(NiAVObject* pkObj, NiStream* pkStream);

protected:
    void ConvertGeometryToPS2(NiStream& kStream, unsigned int uiCompressFlags);
    void GetExportOptions(const NiExportPluginInfo* pkInfo,
        bool& bPlatformGeometry, unsigned int& uiCompressFlags);
    void OrCompressFlags(NiAVObject* pkObject, unsigned int uiCompressFlags);
};

#endif  // #ifndef NIFEXPORTPLUGIN_H
