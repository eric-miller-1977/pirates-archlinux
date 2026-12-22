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


#ifndef INTERACT_H
#define INTERACT_H

#include "NiCollision.h"
#include <NiApplication.h>

#if defined(_XBOX)
__declspec(align(16)) 
#endif  //#if defined(_XBOX)
class BulletRecord
{
public:
    NiMatrix3 kAngVel;
    bool bCollided;
    float fIntersectTime;
    NiPoint3 kIntersectPoint;
    NiPoint3 kBulletNormal;
    NiPoint3 kWallNormal;
    NiPoint3 kLocPos;
    NiPoint3 kLocVel;
    NiPoint3 kLocAcc;
    float fMaxAngSpeed;
    float fDissipate;
    int iType;  // 0 = bullet, 1 = floor, 2 = grate, 3 = wall or ceiling
};

class Interact
{
public:
    Interact();
    ~Interact();

    void AddWall(NiNode* pkWall);

    NiNode* ShootBullet(const char* acName, NiPoint3 &kLocPos,
        NiPoint3 &kLocVel, NiPoint3 &kLocAcc);

    void UpdateCollisions(float fCurrentTime = -1.0f);

protected:
    NiNode* MakeBullet(const char* acName);

    // The collision prediction system handles constant linear velocity but
    // not angular velocity.  Even though a collision is not predicted, the
    // physical response might cause an unexpected collision.  The bullets
    // are moved according to the physics, but then interpenetration through
    // the room boundaries must be detected and corrected.
    bool AdjustForPenetration(NiNode* pkBullet, NiPoint3& kPosition,
        const NiPoint3*& pkNormal);

    void UpdateBullet(float fCurrentTime, float fDeltaTime, 
        NiNode* pkBullet, BulletRecord& kRecord);

    static int Callback(NiCollisionGroup::Intersect& kIntersect);

    static const char* ms_pcFilename;

    float m_fLastTime;
    NiCollisionGroup* m_pkCollisionGroup;
    NiTArray<NiNode*> m_kWalls;
    NiTMap<NiNode*,BulletRecord*> m_kBullets;

    NiTriShapePtr m_spkTriShape;    // Bullets are cloned from this original.

    // Normal vectors used by the penetration function.
    NiPoint3 m_kLeftNormal, m_kRightNormal, m_kFrontNormal, m_kBackNormal;
    NiPoint3 m_kCeilingNormal, m_kFloorNormal, m_kGrateFrontNormal;
    NiPoint3 m_kGrateBackNormal;

    // Penetration values for use after a call to AdjustForPenetration.
    float m_fLeftPenetration, m_fRightPenetration, m_fFrontPenetration;
    float m_fBackPenetration, m_fCeilingPenetration, m_fFloorPenetration;
    float m_fGrateFrontPenetration, m_fGrateBackPenetration;
};

#endif
