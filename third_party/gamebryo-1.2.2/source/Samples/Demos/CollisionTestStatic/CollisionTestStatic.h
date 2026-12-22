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

#ifndef COLLISIONTESTSTATIC_H
#define COLLISIONTESTSTATIC_H

#include "NiApplication.h"

class CTScene;
class CTWireframe;

class CTColPerSec : public NiFrameRate
{
public:
    void SetValue(unsigned int uiValue); 
};

class CollisionTestStatic : public NiApplication
{
public:
    CollisionTestStatic();

protected:
    // NiApplication functions
    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

    virtual bool CreateScene();
    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();

private:
    CTScene* m_pkCTScene;
    CTWireframe* m_pkCTWireframe;

    NiNodePtr m_spTrnNode;
    float m_fSecsPerRateDisplay;
    float m_fTrnBaseSpeed;
    float m_fRotBaseSpeed;
    float m_fRotSpeed;
    float m_fTrnSpeed;

    CTColPerSec* m_pkColPerSecRate;

    int m_iCollisionLevel;
    float m_fCollisionFreq;

    void PollAnalog();
    void Translate(NiAVObject* pkObject, const NiPoint3& kAxis, 
        float fSpeed);
    void RotateX(NiAVObject* pkObject, NiMatrix3& kMatrix, 
        float fSpeed);
    void RotateY(NiAVObject* pkObject, NiMatrix3& kMatrix, 
        float fSpeed);
    void RotateZ(NiAVObject* pkObject, NiMatrix3& kMatrix, 
        float fSpeed);
};

#include "CollisionTestStatic.inl"

#endif
