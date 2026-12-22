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

#ifndef CTSCENE_H
#define CTSCENE_H

#include <NiNode.h>
#include <NiCollisionGroup.h>
#include "CTWireframe.h"

class CTScene
{
public:
    CTScene();
    ~CTScene();

    // accessors
    NiNode* GetRoot();
    CTWireframe* GetWireframe();

    // functions
    void Update(float fTime, float fCollisionFreq);
    void SaveScene(const char* pcName);
    NiNodePtr LoadScene(const char* pcFileName);

    void AddCollisionObject(NiNode* pkNode);
    void SetAnimationsToLoop(NiAVObject* pkObject);

protected:
    NiNodePtr m_spRootNode;
    CTWireframe m_kWireframe;
    NiNode* m_pSoldier1;
    NiNode* m_pSoldier2;

    // collision data
    NiCollisionGroup* m_pkCollisionGroup;
    static int Callback(NiCollisionGroup::Intersect& kIntersect);
};

#include "CTScene.inl"

#endif
