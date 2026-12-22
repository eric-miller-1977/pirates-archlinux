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


#ifndef COLLISIONTESTDYNAMIC_H
#define COLLISIONTESTDYNAMIC_H


#include "Interact.h"


NiSmartPointer(NiFont);
NiSmartPointer(NiString2D);

class CollisionTestDynamic : public NiApplication
{
public:
    CollisionTestDynamic();

    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();
    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();

    void ShootBullet();
    void QuitCollideDemo();

    bool CreateMessage();

    Interact* m_pkInteract;
    float m_fBulletAdjust;
    float m_fLastBulletTime;
    unsigned int m_uiBulletCount;
    bool m_bEnableBullet;

    NiFontPtr m_spFont;
    NiString2DPtr m_spText;

    static NiPoint3 ms_kGravity;
    
    char* m_pcOutOfAmmoMsg;

    // Keyboard handling (attached to camera)
    NiTurret m_kTurret;
    NiNodePtr m_spTrnNode;
    NiNodePtr m_spRotNode;
};

#endif
