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
//---------------------------------------------------------------------------
#include "Trigger.h"
#include <NiCollisionData.h>
#include <NiGeometry.h>
#include <NiPlane.h>

//---------------------------------------------------------------------------
Trigger::Trigger()
{
    m_spTriggerGeom = 0;
    m_pkCheckPoints = 0;
}
//---------------------------------------------------------------------------
Trigger::~Trigger()
{
    m_spTriggerGeom = 0;
    delete [] m_pkCheckPoints;
    m_pkCheckPoints = 0;
}
//---------------------------------------------------------------------------
Trigger* Trigger::Create(NiGeometry* pkGeometry)
{
    Trigger* pkTrigger = new Trigger();
    if (pkTrigger)
    {
        bool bResult;

        bResult = pkTrigger->CreateCheckPoints();
        if (bResult)
            bResult = pkTrigger->Initialize(pkGeometry);
        
        if (!bResult)
        {
            delete pkTrigger;
            pkTrigger = 0;
        }

    }

    return pkTrigger;
}
//---------------------------------------------------------------------------
bool Trigger::Initialize(NiGeometry* pkGeometry)
{
    SetGeometry(pkGeometry);
    if (!SetCheckPoints())
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool Trigger::Shutdown()
{
    m_spTriggerGeom = 0;

    return true;
}
//---------------------------------------------------------------------------
bool Trigger::CreateCheckPoints(void)
{
    m_pkCheckPoints = new NiPoint3[2];
    assert(m_pkCheckPoints);

    return true;
}
//---------------------------------------------------------------------------
bool Trigger::SetCheckPoints(void)
{
    if (m_spTriggerGeom == 0)
        return false;

    // Just run through all the points, and determine the max and min
    // x,y, and z values. THIS ASSUMES THAT THE GEOMETRY IS A BOX!!!!
    float fMaxX = -100000.0f;
    float fMaxY = -100000.0f;
    float fMaxZ = -100000.0f;
    float fMinX =  100000.0f;
    float fMinY =  100000.0f;
    float fMinZ =  100000.0f;
   
    unsigned short usVertCount = m_spTriggerGeom->GetVertexCount();
    NiCollisionData* pkCollisionData = NiGetCollisionData(m_spTriggerGeom);

    if(!pkCollisionData)
    {
        pkCollisionData = new NiCollisionData(m_spTriggerGeom);
        m_spTriggerGeom->SetCollisionObject(pkCollisionData);
        pkCollisionData->CreateWorldVertices();
        pkCollisionData->UpdateWorldVertices();
    }

    const NiPoint3* pkGeomPts =  pkCollisionData->GetWorldVertices();
    
    for (unsigned int ui = 0; ui < usVertCount; ui++)
    {
        if (pkGeomPts[ui].x > fMaxX)
            fMaxX = pkGeomPts[ui].x;
        if (pkGeomPts[ui].x < fMinX)
            fMinX = pkGeomPts[ui].x;
        if (pkGeomPts[ui].y > fMaxY)
            fMaxY = pkGeomPts[ui].y;
        if (pkGeomPts[ui].y < fMinY)
            fMinY = pkGeomPts[ui].y;
        if (pkGeomPts[ui].z > fMaxZ)
            fMaxZ = pkGeomPts[ui].z;
        if (pkGeomPts[ui].z < fMinZ)
            fMinZ = pkGeomPts[ui].z;
    }

    m_pkCheckPoints[0].x = fMinX;
    m_pkCheckPoints[0].y = fMinY;
    m_pkCheckPoints[0].z = fMinZ;
    m_pkCheckPoints[1].x = fMaxX;
    m_pkCheckPoints[1].y = fMaxY;
    m_pkCheckPoints[1].z = fMaxZ;

    return true;
}
//---------------------------------------------------------------------------
