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

#include "CallbackStream.h"

#include <NiMain.h>
#include <NiAnimation.h>

#if defined(PS2)
#include <NiPS2Renderer.h>
#endif

void CallbackStream::BackgroundLoadOnExit()
{
    assert(BackgroundLoadGetExitStatus());

    unsigned int uiObjects = GetObjectCount();

    for (unsigned int i = 0; i < uiObjects; i++)
    {    
        NiObject* pkObject = GetObjectAt(i);

        if (NiIsKindOf(NiNode, pkObject))
        {
            NiNode* pkNode = (NiNode*) pkObject;
            pkNode->UpdateProperties();
            pkNode->UpdateEffects();
#ifndef NGC
    // On GameCube because the OS (and some other libraries like GX) are 
    // not thread-safe, can't Precache geometry in a background thread.    
    // As a shared resouce, the GX functions can stomp on critical data.
    // In fact, if this Precache call is enabled, this sample indeed
    // crashes inside a GX function call.
            Precache(pkNode, 0);
#endif
        }
    }
}

//---------------------------------------------------------------------------
void CallbackStream::Precache(NiAVObject* pkObject,
    unsigned int uiPrecacheFlags)
{
#if defined(PS2)
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*)
        pkObject->GetProperty(NiProperty::TEXTURING);

    if (pkTexProp != NULL)
    {
        uiPrecacheFlags = NiPS2Renderer::GetPrecacheFlags(pkTexProp);
    }
#endif

    NiTimeController* pkCon;
    
    for (pkCon = pkObject->GetControllers(); pkCon != NULL;
    pkCon = pkCon->GetNext())
    {
        // This should be done in the art assets instead of in code.
        pkCon->SetCycleType(NiTimeController::LOOP);
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                Precache(pkChild, uiPrecacheFlags);
            }
        }
    }
    else if (NiIsKindOf(NiTriBasedGeom, pkObject))
    {
        // Precache static geometry data and free unneeded data.

        NiTriBasedGeom* pkGeom = (NiTriBasedGeom*) pkObject;

        // Don't precache software skinned object:

        NiSkinInstance* pkSkinInstance = pkGeom->GetSkinInstance();
        if (pkSkinInstance == NULL || pkSkinInstance->GetSkinPartition() != NULL)
        {
            for (pkCon = pkGeom->GetControllers(); pkCon != NULL;
            pkCon = pkCon->GetNext())
            {
                // Dont't precache object with a controller that changes
                // vertex data:
                
                if (NiIsKindOf(NiUVController, pkCon) ||
                    NiIsKindOf(NiGeomMorpherController, pkCon))
                {
                    break;
                }
            }

            if (pkCon == NULL)
            {
                NiRenderer* pkRenderer = NiRenderer::GetRenderer();
                assert(pkRenderer != NULL);

                pkGeom->GetModelData()->SetConsistency(NiGeometryData::STATIC);

                pkRenderer->PrecacheGeometry(pkGeom, uiPrecacheFlags, NULL);
            }
        }
    }
}
