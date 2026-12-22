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

#ifndef NIHULLTRIANGLE3_H
#define NIHULLTRIANGLE3_H

#include <NiPoint3.h>

class NiHullTriangle3
{
public:
    NiHullTriangle3(int iV0, int iV1, int iV2);

    int GetSign(int i, const NiPoint3* akVertex);

    void AttachTo(NiHullTriangle3* pkAdj0, NiHullTriangle3* pkAdj1,
        NiHullTriangle3* pkAdj2);

    int DetachFrom(int iAdj, NiHullTriangle3* pkAdj);

    NiHullTriangle3* Remove();

    int V[3];
    NiHullTriangle3* A[3];
    int Sign;
    int Time;
    bool OnStack;
};

#endif
