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

#ifndef FLOCKING
#define FLOCKING

#include <NiParticles.h>

class Flocking
{
public:
    Flocking(NiPoint3* pkPoints, unsigned int uiPoints);
    ~Flocking();

    void Update(float fTime, const NiPoint3* pkGoals, 
        unsigned int uiGoalStride, float fGoalLevel, float fScale,
        float fDeltaTime);

    NiParticles* GetParticlesObject() { return m_spParticles; }

protected:
    NiParticlesPtr m_spParticles;
    NiPoint3* m_pkVel;
};

#endif


