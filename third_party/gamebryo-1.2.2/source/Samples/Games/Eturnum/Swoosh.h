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

#ifndef SWOOSH_H
#define SWOOSH_H

class NiTriShape;
class NiAVObject;
class NiNode;
class NiGeometryGroup;

#include <NiPoint3.h>
#include <NiPoint2.h>

#define NUM_QUADS 75

class Swoosh
{
public:
    Swoosh(NiNode* pkScene, NiAVObject* pkTop, float fInitialTime);

    //Sample points for the next quad.
    void TakeSample(float fTime);

    //These methods are needed by the app to allow alt-tab to work correctly.
    NiGeometryGroup* GetGeometryGroup(){return m_pkGeomGroup;};
    NiGeometryData* GetSwooshData(){return m_pkTriShape->GetModelData();};
    
protected:
    //Circular arrays to hold the data for repacking each frame.
    NiPoint3 m_kVertices[NUM_QUADS * 2];
    float m_afVelocityScales[NUM_QUADS * 2];
    NiPoint2 m_kTexCoords[NUM_QUADS * 2];
    int m_iStartingIndex;
    int m_iNumberOfQuads;

    NiTriShape* m_pkTriShape;
    NiAVObject* m_pkTopObject;

    //Values needed to calculate the velocity/opacity scaling.
    float m_fLastTime;
    NiPoint3 m_kLastPoint;
    float m_fVelocityMinimum;
    float m_fVelocityMaximum;

    NiGeometryGroup* m_pkGeomGroup;
};

#endif