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

#ifndef NID3DRENDEREREFFECTUTIL_H
#define NID3DRENDEREREFFECTUTIL_H

// For D3D version
#include <NiApplication.h>

#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderDeclaration.h>

class NiD3DRendererEffectUtil
{
public:
    static bool PreCacheGeom(NiRenderer* pkRenderer, 
        NiGeometry* pkGeom, NiRendererSpecificProperty* pkProperty);
};

#endif