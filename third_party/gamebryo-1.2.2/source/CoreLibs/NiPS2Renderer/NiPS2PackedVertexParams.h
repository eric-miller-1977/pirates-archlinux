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

#ifndef NIPS2PACKEDVERTEXPARAMS_H
#define NIPS2PACKEDVERTEXPARAMS_H

#include "NiPS2VertexFormat.h"
#include "NiPS2Macros.h"

class NiColorA;
class NiPoint2;
class NiPoint3;
class NiPoint4;

class NiPS2PackedVertexParams
{
public:
    NiPoint4* m_pkVert;
    union
    {
        NiPoint2* m_pkTex;
        unsigned int* m_puiTex;
    };

    union
    {
        NiPoint3* m_pkNorm;
        unsigned int* m_puiNorm;
    };

    union
    {
        NiColorA* m_pkColor;
        unsigned int* m_puiColor;
    };

    union
    {
        float* m_pfWeight;
        unsigned int* m_puiWeight;
    };

    NiPS2VertexFormat m_kFormat;

    void SetUncached();
    void BumpPackedArrays(unsigned int uiVerts);
};

#include "NiPS2PackedVertexParams.inl"

#endif // NIPS2PACKEDVERTEXPARAMS_H
