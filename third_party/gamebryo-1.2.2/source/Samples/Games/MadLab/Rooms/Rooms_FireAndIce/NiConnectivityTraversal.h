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

#ifndef NICONNECTIVITYTRAVERSAL_H
#define NICONNECTIVITYTRAVERSAL_H

#include "NiTriBasedGeomConnectivity.h"

class NiConnectivityTraversal
{
public:
    class FrontierVert
    {
    public:
        FrontierVert() { m_pkVert = 0; m_pkParentVert = 0; m_pkNext = 0; }
        const NiTriBasedGeomConnectivity::AdjacencyHeader* m_pkVert;
        const NiTriBasedGeomConnectivity::AdjacencyHeader* m_pkParentVert;
        FrontierVert* m_pkNext;
    };

    NiConnectivityTraversal(NiTriBasedGeomConnectivity* pkConn);
    ~NiConnectivityTraversal();

    const FrontierVert* GetFrontier() { return m_pkFrontier; }

    void Reset();
    FrontierVert* AddSeedPoint(int iIndex = -1);
    void AdvanceFrontier();
    void AdvanceFrontierNoSplit();

    bool Completed() { return m_pkFrontier ? false : true; }

    bool GetReverse() { return m_bReverse; }
    void SetReverse(bool bReverse) { m_bReverse = bReverse; }

    float FractionComplete() { return ((float)m_uiCompleted) / ((float)m_uiVerts); }

    NiTriBasedGeomConnectivity* GetConnectivity() { return m_pkConn; }
protected:

    NiTriBasedGeomConnectivity* m_pkConn;

    class VertexInfo
    {
    public:
        VertexInfo() { m_bCompleted = false; m_bDiscovered = false; }
        bool m_bCompleted;
        bool m_bDiscovered;
    };

    unsigned int m_uiVerts;
    unsigned int m_uiCompleted;
    VertexInfo* m_pkVertData;

    FrontierVert* m_pkFrontier;
    FrontierVert* m_pkFrontierFree;

    bool m_bReverse;
};

#endif

