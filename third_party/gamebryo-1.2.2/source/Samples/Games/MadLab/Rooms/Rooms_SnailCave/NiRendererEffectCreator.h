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

#ifndef NIRENDEREREFFECTCREATOR_H
#define NIRENDEREREFFECTCREATOR_H

#include <NiRenderer.h>
#include <NiNode.h>
#include <NiGeometry.h>
#include <NiRendererSpecificProperty.h>

#define UNINITIALIZED_INDEX (unsigned int) -1

class NiRendererEffectCreator
{
public:
    NiRendererEffectCreator(NiRenderer* pkRenderer);
    virtual ~NiRendererEffectCreator();

    enum CreationResult
    {
        SUCCEEDED = 0,
        FAILED
    };

    virtual CreationResult Attach(NiAVObject* pkObject, 
        bool bRecurse = true, bool bCreateUnique = false);
    
    virtual char* GetName();

    unsigned int GetIndex();
    void SetIndex(unsigned int uiIndex);

protected:
    virtual bool IsValidTarget(NiAVObject* pkObject);
    virtual NiRendererSpecificProperty* CreateRendererSpecificProperty(
        NiAVObject* pkObject, bool bCreateUnique);
    virtual NiRendererSpecificProperty::RendererData* CreateRendererData(
        NiAVObject* pkObject, bool bCreateUnique);
    virtual CreationResult PerformAttachment(NiAVObject* pkObject, 
        bool bCreateUnique);

    char* m_pcName;
    NiRendererPtr m_spRenderer;
    unsigned int m_uiIndex;
};

#endif
