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

#ifndef FLIGHTCONTROLLER_H
#define FLIGHTCONTROLLER_H

#include <NiTimeController.h>

class NiApplication;

class FlightController : public NiTimeController 
{
    NiDeclareRTTI;

public:
    FlightController(float fVelocity);

    virtual void Update(float fTime);

    void SetApplication(NiApplication *pkApp);

protected:
    virtual bool TargetIsRequiredType () const;

    void UpdatePositionAndOrientation(NiAVObject* pkObject, 
        NiMatrix3& kRotation, NiPoint3& kTrans, float fDeltaTime);
    
    float m_fVelocity;
    float m_fLastUpdateTime;
    float m_fRotationIncrement;
    float m_fInnerBoundSqr;
    float m_fOuterBoundSqr;

    NiApplication* m_pkGameApp;
};


NiSmartPointer(FlightController);

#endif
