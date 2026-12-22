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

#include "NiShaderHelpers.h"
#include "NiShaderToolkit.h"
#include <NiGeometry.h>
#include <NiNode.h>
#include <NiShader.h>
#include <NiShaderFactory.h>

// Disable the "identifier was truncated" Warning
#pragma warning( disable : 4786 )

//---------------------------------------------------------------------------
void NiShaderHelpers::RecursivelyRegisterShadersHelper(NiRenderer* pkRenderer, 
    NiAVObject* pkObj, NiTList<const char*>& kErrList)
{
    if (pkRenderer == NULL)
        return;

    if (pkObj == NULL)
        return;

    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*) pkObj;
        for (unsigned int ui =0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild != NULL)
            {
                RecursivelyRegisterShadersHelper(pkRenderer, pkChild, kErrList);
            }
        }
    }
    else if (NiIsKindOf(NiGeometry, pkObj))
    {
        NiGeometry* pkGeom = (NiGeometry*) pkObj;
        NiShader* pkShader = pkGeom->GetShader();
        if (pkShader != NULL)
        {
            const char* pcName = pkShader->GetName();
            unsigned int uiImplement =  pkShader->GetImplementation();
            bool bSuccess = NiShaderFactory::AttachShader(pkGeom, pcName, 
                uiImplement);

            if (!bSuccess)
            {
                NiTListIterator kIter;              
                kIter = kErrList.GetHeadPos();
                bool bAlreadyAdded = false;
                while (kIter != NULL)
                {
                    const char* pcListName = kErrList.GetNext(kIter);
                    if (strcmp(pcListName, pcName) == 0)
                        bAlreadyAdded = true;
                }
                if (!bAlreadyAdded)
                    kErrList.AddHead(pcName);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiShaderHelpers::RecursivelyReleaseShadersHelper(NiRenderer* pkRenderer, 
    NiAVObject* pkObj, bool bReplace)
{
    if (pkRenderer == NULL)
        return;
    if (pkObj == NULL)
        return;

    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*) pkObj;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild != NULL)
                RecursivelyReleaseShadersHelper(pkRenderer, pkChild, bReplace);
        }
    }
    else if (NiIsKindOf(NiGeometry, pkObj))
    {
        NiGeometry* pkGeom = (NiGeometry*) pkObj;
        NiShader* pkShader = pkGeom->GetShader();
        if (pkShader != NULL)
        {
            NiShader* pkNewShader = NULL;
            if (bReplace)
            {
                pkNewShader = new NiShader;
                pkNewShader->SetName(pkShader->GetName());
                pkNewShader->SetImplementation(pkShader->GetImplementation());
            }

            bool bSuccess = NiShaderFactory::DetachShader(pkGeom);
            if (!bSuccess)
            {
            }

            if (pkNewShader)
                pkGeom->SetShader(pkNewShader);
        }
    }
}
//---------------------------------------------------------------------------
bool NiShaderHelpers::RegisterShaders(NiAVObject* pkScene, 
    NiRenderer* pkRenderer)
{
    if (pkScene == NULL || pkRenderer == NULL)
    {
        return false;
    }

    NiShaderToolkit::UpdateShaderDirectory();

    NiTList<const char*> kErrorShaders;
    RecursivelyRegisterShadersHelper(pkRenderer, pkScene, kErrorShaders);

    if (kErrorShaders.GetSize() > 0)
    {
        NiTListIterator kIter;
        char acString[1024];
        sprintf(acString, "The following shaders failed to load:\n");
            
        kIter = kErrorShaders.GetHeadPos();
        while (kIter != NULL)
        {
            const char* pcName = kErrorShaders.GetNext(kIter);
            sprintf(acString, "%s%s\n", acString, pcName);
        }
        sprintf(acString, "%s\nPossible Problems:\nPlease verify that these"
            " shaders can be found in the directory specified by your "
            "NDL_SHADER_ENVIRONMENT_PATH\n"
            "This shader potentially uses Pixel/Vertex shaders that "
            "your video card cannot run.\n"
            "\nFixed function pipeline will be used instead!\n", 
            acString);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderHelpers::UnRegisterShaders(NiAVObject* pkScene, 
    NiRenderer* pkRenderer, bool bReplace)
{
    if (pkScene == NULL || pkRenderer == NULL)
        return false;

    RecursivelyReleaseShadersHelper(pkRenderer, pkScene, bReplace);
    return true;
}
//---------------------------------------------------------------------------
