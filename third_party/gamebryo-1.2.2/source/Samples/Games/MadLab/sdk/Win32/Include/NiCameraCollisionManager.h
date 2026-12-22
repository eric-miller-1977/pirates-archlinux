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

#ifndef NICAMERACOLLISIONMANAGER_H
#define NICAMERACOLLISIONMANAGER_H

#include <NiCollisionGroup.h>
#include <NiPoint3.h>
#include <NiTArray.h>

class NiAVObject;

class NiCameraCollisionManager
{
public:
    NiCameraCollisionManager();
    ~NiCameraCollisionManager();

    void SetCollider(NiAVObject* pkCollider);
    void AddCollidee(NiAVObject* pkCollidee);
    void ClearAll();
    void ClearCollidees();

    void UpdateCollisions(const NiPoint3& kDelta, NiNode* pkTransNode);

protected:
    class ColliderRecord
    {
    public:
        bool bCollided;
        NiPoint3 collideeNormal;
        unsigned int uiNumCollisions;
    };

    void ResetCollisionState();

    NiCollisionGroup* m_pkCollisionGroup;
    NiAVObject* m_pkCollider;
    ColliderRecord m_ColliderRec;

    static int Callback(NiCollisionGroup::Intersect& intersect);
    const static char* ms_pcColliderName;
};
//---------------------------------------------------------------------------

#endif
