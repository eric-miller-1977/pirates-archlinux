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

#ifndef NIPROCESSOR_H
#define NIPROCESSOR_H

class NiTransform;
class NiMatrix3;

class NiProcessorSpecificCode
{
public:
    static void TransformPoints (unsigned short uiVerts, const float* pModel,
        float* pWorld, const NiTransform* pXform);

    static void TransformVectors (unsigned short uiVerts, const float* pModel,
        float* pWorld, NiMatrix3* pMatrix);
};

#endif // NIPROCESSOR_H
