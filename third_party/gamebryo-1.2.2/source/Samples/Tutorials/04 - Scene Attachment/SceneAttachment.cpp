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

#include <NiMain.h>
#include <NiAnimation.h>

#include "SceneAttachment.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new SceneAttachment;
}
//---------------------------------------------------------------------------
SceneAttachment::SceneAttachment() : 
    NiApplication("Tutorial: Merging Scene Graphs", 640, 480)
{
#if defined (WIN32) && !defined(_XBOX)
    SetMediaPath("../../../DATA/WIN32/");   
#elif defined(_XBOX)
    SetMediaPath("D:/DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("..\\..\\DATA\\PS2\\");
#endif
}
//---------------------------------------------------------------------------
bool SceneAttachment::CreateScene()
{
    // Because our scene will have some billboards with alpha, we use 
    // a NiAlphaAccumulator in order that our alpha gets sorted and drawn
    // correctly.
    NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
    m_spRenderer->SetSorter(pkAccum);

    NiStream kStream;

    // Load in the scenegraph for our world...
    bool bSuccess = kStream.Load(
        NiApplication::ConvertMediaFilename("WORLD.NIF"));
    
    if (!bSuccess)
    {
        NiMessageBox("WORLD.NIF file could not be loaded!", "NIF Error");
        return false;
    }

    m_spScene = (NiNode*) kStream.GetObjectAt(0);
    assert(NiIsKindOf(NiNode, m_spScene));

    // We expect the world to have been exported with a camera, so we 
    // look for it here.
    if (!FindSceneCamera())
    {
        NiMessageBox("The NIF file has no camera!", "Camera Error");
        return false;
    }

    // The world is also expected to have a node named "AttachmentBox".
    // This is the location that we will attach the helicopter to.
    NiNode* pkAttachPt = (NiNode*) m_spScene->GetObjectByName(
        "AttachmentBox");
    assert(NiIsKindOf(NiNode, pkAttachPt));

    if (!pkAttachPt)
    {
        NiMessageBox("There needs to be an object in the WORLD.NIF named"
            " \"AttachmentBox\".", "NIF Error");
        return false;
    }

    // Now we load our object (helicopter) and attach it within the world.
    bSuccess = kStream.Load(
        NiApplication::ConvertMediaFilename("OBJECT.NIF"));
    
    if (!bSuccess)
    {
        NiMessageBox("OBJECT.NIF file cannot be loaded!", "NIF Error");
        return false;
    }

    NiNode* pkHeli = (NiNode*) kStream.GetObjectAt(0);
    assert(NiIsKindOf(NiNode, pkHeli));
    pkAttachPt->AttachChild(pkHeli);

    return bSuccess;
}
//---------------------------------------------------------------------------
bool SceneAttachment::FindSceneCamera()
{
    // This is code from Tutorial03
    if (m_spScene)
    {
        m_spCamera = FindCamera(m_spScene);
        if (m_spCamera)
            m_spCamera->SetRenderer(m_spRenderer);
    }

    return (m_spCamera != NULL);
}
//---------------------------------------------------------------------------
NiCamera* SceneAttachment::FindCamera(NiAVObject* pkObject)
{
    // This is code from Tutorial03
    if (NiIsKindOf(NiCamera, pkObject))
    {
        return (NiCamera*) pkObject;
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiCamera* pkFoundCamera = FindCamera(pkNode->GetAt(ui));
            if (pkFoundCamera)
                return pkFoundCamera;
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
