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

#ifndef REMOVETAGGEDOBJECTSPLUGIN_H
#define REMOVETAGGEDOBJECTSPLUGIN_H

class RemoveTaggedObjectsPlugin : public NiPlugin
{
public:
    /// RTTI declaration macro.
    NiDeclareRTTI;

    /// Default constructor.
    RemoveTaggedObjectsPlugin();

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

    /// Determines whether or not this plug-in can handle this plug-in info
    /// object.
    virtual bool CanExecute(NiPluginInfo* pkInfo);
    
    /// Execute the NiPluginInfo script.
    virtual NiExecutionResultPtr Execute(const NiPluginInfo* pkInfo);

protected:
    void RemoveTaggedObjects(NiAVObject* pkObject);
    bool RemoveTaggedObjects(NiNode* pkSceneRoot, NiTPointerList<NiAVObject*>& kList);
    void BuildHashTable(NiAVObject* pkObject,
        NiTPointerMap<NiAVObject*, bool>& kMap);
    void BuildRemoveTaggedObjectsList(NiAVObject* pkObject,
        NiTPointerList<NiAVObject*>& kList, 
        const NiTPointerMap<NiAVObject*, bool>& kMap);

    void BakeKeys(NiNode* pkSceneRoot, NiNode* pkCurrentParent, 
        NiNode* pkNewParent, NiAVObject* pkChild);

    // Checks for extra data strings that indicate an object should not
    // be removed.
    static bool CheckForExtraDataTags(NiAVObject* pkObject);
    
    // Checks for the string extra data tags in ppcTags
    static bool CheckForExtraDataTags(NiAVObject* pkObject, 
        const char* ppcTags[], unsigned int uiNumTags);

};

#endif  // #ifndef REMOVEOBJECTSPLUGIN_H
