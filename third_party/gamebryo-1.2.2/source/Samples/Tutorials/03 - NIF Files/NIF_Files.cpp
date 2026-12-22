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

#include "NIF_Files.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new NIF_Files;
}
//---------------------------------------------------------------------------
NIF_Files::NIF_Files() : NiApplication(
    "Tutorial: Loading And Rendering a NIF File", 640, 480)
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
bool NIF_Files::CreateScene()
{
    // Because our scene will have some billboards with alpha, we use 
    // a NiAlphaAccumulator in order that our alpha gets sorted and drawn
    // correctly.
    NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
    m_spRenderer->SetSorter(pkAccum);

    // NiStreams are used to load a NIF file from disk. Once a stream is 
    // loaded, it will contain one or more "top-level" objects. These objects
    // could be NiNodes, NiTextures, or any other Gamebryo class. The Max and 
    // Maya exporters both place the scene graph as the first element in the
    // NIF file.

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
    // In order to render the scene graph, we need a camera. We're now going
    // to recurse the scene graph looking for a camera.
    if (!FindSceneCamera())
    {
        NiMessageBox("The NIF file has no camera!", "Camera Error");
        return false;
    }

    return bSuccess;
}
//---------------------------------------------------------------------------
bool NIF_Files::FindSceneCamera()
{
    if (m_spScene)
    {
        m_spCamera = FindCamera(m_spScene);

        // Once we find our camera, we ensure that it's renderer is set.
        if (m_spCamera)
            m_spCamera->SetRenderer(m_spRenderer);
    }

    return (m_spCamera != NULL);
}
//---------------------------------------------------------------------------
NiCamera* NIF_Files::FindCamera(NiAVObject* pkObject)
{
    // This function recursively walks the scenegraph until a camera
    // is found.

    if (NiIsKindOf(NiCamera, pkObject))
    {
        return (NiCamera*) pkObject;
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        // NiNodes are the primary structural objects in Gamebryo. They 
        // group other Gamebryo scene objects together under a common parent
        // and coordinate system. NiNodes can have as many children as 
        // necessary, but those children are not guaranteed to be contiguous.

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
