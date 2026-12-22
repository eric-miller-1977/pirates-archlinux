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

#ifndef NORMALUNIFIERPLUGIN_H
#define NORMALUNIFIERPLUGIN_H

#include "NiTPointerList.h"

//-----------------------------------------------------------------------
class NiUnifySet : public NiRefObject
{
public:
    NiTArray<NiGeometryPtr> m_kGeoms;
};
NiSmartPointer(NiUnifySet);

//-----------------------------------------------------------------------
class NiUnifyVerts : public NiRefObject
{
public:
    NiUnifyVerts()
    {
        //m_ausIndices.SetSize(10);
    };

    // all indices here are off by one so that 
    // they register as actual valid values with
    // NiTArray's
    NiTArray<unsigned short> m_ausIndices;
};
NiSmartPointer(NiUnifyVerts);

//-----------------------------------------------------------------------
    /// This is our Remove Hidden Objects process plug-in. It is used to examine art 
/// during export and remove any objects which are app culled.
class NormalUnifierPlugin : public NiPlugin
{
public:
    /// RTTI declaration macro.
    NiDeclareRTTI;

    /// Default constructor.
    NormalUnifierPlugin();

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
    void CollectGeometry(NiAVObject* pkObject, bool bAutoAdd = false);
    void CollectSets();
    void HandleSets();
    void Unify(NiUnifySet* pkSet);
    bool AlreadyHitThisVertex(NiUnifyVerts* pkVertexArray, unsigned short uiIndex);


    bool CheckForExtraDataTags(NiAVObject* pkObject);
    bool CheckForExtraDataTags(NiAVObject* pkObject, const char* ppcTags[], 
        unsigned int uiNumTags);

    NiTArray<NiGeometryPtr> m_kGeoms;
    NiTArray<NiUnifySetPtr> m_kSets;
    NiTMap<NiGeometry*, NiUnifyVertsPtr> m_kAlreadyHitVerts;

    float m_fTolerance;
};

#endif  // #ifndef NORMALUNIFIERPLUGIN_H
