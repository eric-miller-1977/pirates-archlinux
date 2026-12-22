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

#include "NiRendererEffectCreator.h"

//---------------------------------------------------------------------------
NiRendererEffectCreator::NiRendererEffectCreator(NiRenderer* pkRenderer)
{
    m_pcName = NULL;
    m_uiIndex = UNINITIALIZED_INDEX;
    m_spRenderer = pkRenderer;
}
//---------------------------------------------------------------------------
NiRendererEffectCreator::~NiRendererEffectCreator()
{
    delete m_pcName;
}
//---------------------------------------------------------------------------
NiRendererEffectCreator::CreationResult NiRendererEffectCreator::Attach(
    NiAVObject* pkObject, bool bRecurse, bool bCreateUnique)
{
    NiRendererEffectCreator::CreationResult kRes = SUCCEEDED;

    if(IsValidTarget(pkObject))
    {
        kRes = PerformAttachment(pkObject, bCreateUnique);
        if(kRes != SUCCEEDED)
            return kRes; 
    }

    if(NiIsKindOf(NiNode, pkObject) && bRecurse)
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for(unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkObj = pkNode->GetAt(ui);
            if(pkObj)
            {
                kRes = Attach(pkObj, bRecurse);
                if(kRes != SUCCEEDED)
                    return kRes; 
            }
        }
    }
    
    return kRes;
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty* 
NiRendererEffectCreator::CreateRendererSpecificProperty(NiAVObject* pkObject,
                                                        bool bCreateUnique)
{
    return new NiRendererSpecificProperty();
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::RendererData* 
NiRendererEffectCreator::CreateRendererData(NiAVObject* pkObject,
                                            bool bCreateUnique)
{
    return NULL;
}
//---------------------------------------------------------------------------
NiRendererEffectCreator::CreationResult 
NiRendererEffectCreator::PerformAttachment(NiAVObject* pkObject,
                                           bool bCreateUnique)
{
    NiRendererSpecificProperty* pkRendererSpecProp = 
        CreateRendererSpecificProperty(pkObject, bCreateUnique);

    if(!pkRendererSpecProp)
    {
        assert(pkRendererSpecProp);
        return FAILED;
    }

    NiRendererSpecificProperty::RendererData* pPropData = 
        CreateRendererData(pkObject, bCreateUnique);

    if(pPropData)
        pkRendererSpecProp->SetRendererData(pPropData);
    
    pkObject->AttachProperty(pkRendererSpecProp);
    return SUCCEEDED;
}
//---------------------------------------------------------------------------
char* NiRendererEffectCreator::GetName()
{
    return m_pcName;
}
//---------------------------------------------------------------------------
bool NiRendererEffectCreator::IsValidTarget(NiAVObject* pkObject)
{
    if(pkObject != NULL)
        return true;
    else
        return false;
}

//---------------------------------------------------------------------------
unsigned int NiRendererEffectCreator::GetIndex()
{
    return m_uiIndex;
}
//---------------------------------------------------------------------------

void NiRendererEffectCreator::SetIndex(unsigned int uiIndex)
{
    m_uiIndex = uiIndex;
}
//---------------------------------------------------------------------------
