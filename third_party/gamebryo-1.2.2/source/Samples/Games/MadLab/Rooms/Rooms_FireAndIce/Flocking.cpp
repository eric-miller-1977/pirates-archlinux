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

#include "Flocking.h"

//---------------------------------------------------------------------------
Flocking::Flocking(NiPoint3* pkPoints, unsigned int uiPoints)
{
    m_spParticles = new NiParticles(uiPoints, pkPoints, NULL, NULL);

    NiBound kBound;
    kBound.SetCenter(NiPoint3::ZERO);
    kBound.SetRadius(100.0f);
    m_spParticles->SetModelBound(kBound);

    m_pkVel = new NiPoint3[uiPoints];
    memset(m_pkVel, 0, uiPoints * sizeof(NiPoint3));
}
//---------------------------------------------------------------------------
Flocking::~Flocking()
{
    m_spParticles = 0;
    delete[] m_pkVel;
}
//---------------------------------------------------------------------------
void Flocking::Update(float fTime, const NiPoint3* pkGoals, 
    unsigned int uiGoalStride, float fGoalLevel, float fScale, 
    float fDeltaTime)
{
    const float MIN_DIST_SQ = 2.0f / fScale;
    const float MAX_VEL_SQ = 40000.0f / (fScale * fScale);
    const float MAX_VEL = 200.0f / fScale;

    fGoalLevel *= fScale;

    const float fGoalScale = 0.1f / fScale;

    // enforce each of the rules

    // stay near the goal points
    NiPoint3* pkVels = m_pkVel;
    NiPoint3* pkVerts = m_spParticles->GetVertices();
    const unsigned int uiVerts = m_spParticles->GetVertexCount();
    unsigned int i;
    for (i = 0; i < uiVerts; i++)
    {
        NiPoint3& kPos = *pkVerts;

        *pkVels -=  (kPos - *pkGoals) * fGoalLevel;

        pkVels++;
        pkVerts++;
        pkGoals += uiGoalStride;
    }

    // collision avoidance
    // Ugh - N^2 for now
    pkVels = m_pkVel;
    pkVerts = m_spParticles->GetVertices();
    for (i = 0; i < uiVerts; i++)
    {
        NiPoint3& kPos = *pkVerts;

        NiPoint3 kRepulse(0.0f, 0.0f, 0.0f);

        NiPoint3* pkVerts2 = m_spParticles->GetVertices();
        unsigned int j;
        for (j = 0; j < uiVerts; j++)
        {
            if (j == i)
                continue;

            if ((*pkVerts2 - kPos).SqrLength() < MIN_DIST_SQ)
                kRepulse += (kPos - *pkVerts2) * fGoalScale;

            pkVerts2++;
        }

        *pkVels += kRepulse;

        pkVels++;
        pkVerts++;
    }

    // damping, max speed, random offsets, final motion
    pkVerts = m_spParticles->GetVertices();
    pkVels = m_pkVel;
    for (i = 0; i < uiVerts; i++)
    {
        *pkVels *= 0.7f;

        *pkVels += NiPoint3(((NiRand()%128) - 64) * fGoalScale, 
            ((NiRand()%128) - 64) * fGoalScale, 
            ((NiRand()%128) - 64) * fGoalScale); 

        if (pkVels->SqrLength() > MAX_VEL_SQ)
        {
            pkVels->Unitize();
            (*pkVels) *= MAX_VEL;
        }

        *(pkVerts++) += (*(pkVels++)) * fDeltaTime;
    }

    m_spParticles->GetModelData()->MarkAsChanged(
        NiGeometryData::COLOR_MASK |
        NiGeometryData::VERTEX_MASK);
         
    m_spParticles->Update(fTime);
}
//---------------------------------------------------------------------------

