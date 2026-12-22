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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiD3DController.h"
#include <NiNode.h>

NiTPointerList<NiObjectNETPtr>* NiD3DController::ms_pkObjectsList = NULL;
NiTPointerList<NiD3DControllerPtr>* NiD3DController::ms_pkControllersList = NULL;

NiImplementRTTI(NiD3DController, NiTimeController);
//---------------------------------------------------------------------------
NiD3DController::NiD3DController()
{
    m_fLoKeyTime = -NI_INFINITY;
    m_fHiKeyTime = NI_INFINITY;
}
//---------------------------------------------------------------------------
NiD3DController::~NiD3DController()
{
}
//---------------------------------------------------------------------------
void NiD3DController::RemoveBeforeStreaming(NiObjectNET* pkRoot)
{
    if (pkRoot == NULL)
        return;
    
    NiTimeController* pkController = pkRoot->GetControllers();
    unsigned int uiNumControllersQueued = 0;
    while (pkController)
    {
        if (NiIsKindOf(NiD3DController, pkController))
        {
            if (ms_pkObjectsList == NULL)
                ms_pkObjectsList = new NiTPointerList<NiObjectNETPtr>;
            if (ms_pkControllersList == NULL)
                ms_pkControllersList = new NiTPointerList<NiD3DControllerPtr>;

            ms_pkObjectsList->AddHead(pkRoot);
            NiD3DControllerPtr spCont = (NiD3DController*) pkController;
            ms_pkControllersList->AddHead(spCont);
            uiNumControllersQueued++;
        }
        pkController = pkController->GetNext();
    }    

    NiTListIterator kIter = ms_pkControllersList->GetHeadPos();
    while (uiNumControllersQueued != 0)
    {
        assert(kIter != NULL);
        NiD3DControllerPtr spController = ms_pkControllersList->GetNext(kIter);
        assert(spController != NULL);
        spController->SetTarget(NULL);
        uiNumControllersQueued--;
    }

    if (NiIsKindOf(NiAVObject, pkRoot))
    {
        NiAVObject* pkObj = (NiAVObject*) pkRoot;
        const NiPropertyList& kPropList = pkObj->GetPropertyList();

        NiTListIterator kIter = kPropList.GetHeadPos();
        while (kIter != NULL)
        {
            NiProperty* pkProp = kPropList.GetNext(kIter);
            RemoveBeforeStreaming(pkProp);
        }
    }

    if (NiIsKindOf(NiNode, pkRoot))
    {
        NiNode* pkNode = (NiNode*) pkRoot;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            RemoveBeforeStreaming(pkNode->GetAt(ui));
        }

        const NiDynamicEffectList& kEffectList = pkNode->GetEffectList();
        
        NiTListIterator kIter = kEffectList.GetHeadPos();
        while (kIter != NULL)
        {
            NiDynamicEffect* pkEffect = kEffectList.GetNext(kIter);
            RemoveBeforeStreaming(pkEffect);
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DController::AddAfterStreaming()
{
    if (ms_pkObjectsList != NULL && ms_pkControllersList != NULL)
        return;

    NiTListIterator kContIter = ms_pkControllersList->GetHeadPos();
    NiTListIterator kObjIter = ms_pkObjectsList->GetHeadPos();

    while (kContIter != NULL && kObjIter != NULL)
    {
        NiD3DControllerPtr spController = ms_pkControllersList->GetNext(kContIter);
        NiObjectNETPtr spObject = ms_pkObjectsList->GetNext(kObjIter);

        assert(spController != NULL);
        assert(spObject != NULL);

        spController->SetTarget(spObject);
    }

    ms_pkObjectsList->RemoveAll();
    ms_pkControllersList->RemoveAll();
}
//---------------------------------------------------------------------------
