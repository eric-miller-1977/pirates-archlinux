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
#ifndef TRIGGER_H
#define TRIGGER_H

#include <NiSmartPointer.h>
#include <NiPoint3.h>
#include <NiGeometry.h>


// Triggers assume that the geometric object that they are based on is a box.
class Trigger
{
protected:
    Trigger();
public:
    virtual ~Trigger();

    static Trigger* Create(NiGeometry* pkGeometry);

    bool Initialize(NiGeometry* pkGeometry);
    bool Shutdown();

    bool PointInTrigger(NiPoint3& kPoint);

protected:
    void SetGeometry(NiGeometry* pkGeometry);
    bool CreateCheckPoints(void);
    bool SetCheckPoints(void);

    NiGeometryPtr m_spTriggerGeom;
    NiPoint3* m_pkCheckPoints;
};

#include "Trigger.inl"

#endif  //TRIGGER_H
