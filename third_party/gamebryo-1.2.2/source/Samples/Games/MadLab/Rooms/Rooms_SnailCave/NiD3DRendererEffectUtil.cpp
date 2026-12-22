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

#include "NiD3DRendererEffectUtil.h"

#include <NiAnimation.h>

//---------------------------------------------------------------------------
bool NiD3DRendererEffectUtil::PreCacheGeom(NiRenderer* pkRenderer,
    NiGeometry* pkGeom, NiRendererSpecificProperty* pkProperty)
{
    if(!pkGeom)
        return false;

    // We do not want to precache particles
    if (NiIsKindOf(NiParticles, pkGeom))
        return true;
    
    NiD3DRenderer* pkD3DRenderer = NULL;
    if(NiIsKindOf(NiD3DRenderer, pkRenderer))
        pkD3DRenderer = (NiD3DRenderer*) pkRenderer;
    else
        return false;

    // Do not delete data if geom has controllers that touch vertex data
    NiGeometryData::Consistency eConsistency = NiGeometryData::STATIC;

    NiTimeController* pkController = pkGeom->GetControllers();
    while (pkController != 0)
    {
        if (pkController->IsVertexController())
        {
            eConsistency = NiGeometryData::VOLATILE;
            break;
        }
    }

    NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
    if (pkSkin && (pkSkin->GetSkinPartition() == 0 || 
        (NiRenderer::GetRenderer()->GetFlags() & 
        NiRenderer::CAPS_HARDWARESKINNING) == 0))
    {
        eConsistency = NiGeometryData::VOLATILE;
    }

    pkGeom->GetModelData()->SetConsistency(eConsistency);

    return pkD3DRenderer->PrecacheGeometry(pkGeom, 0, (void*) pkProperty);
}
//---------------------------------------------------------------------------
