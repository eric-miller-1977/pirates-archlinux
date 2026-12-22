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

#ifndef NITRIBASEDGEOMCOLORIZER
#define NITRIBASEDGEOMCOLORIZER

#include "NiConnectivityTraversal.h"

#include "NiTriBasedGeom.h"

class NiTriBasedGeomColorizer
{
public:
    NiTriBasedGeomColorizer(NiTriBasedGeomConnectivity* pkConn);
    ~NiTriBasedGeomColorizer();

    void Reset() { m_kTrav.Reset(); }
    void AddSeedPoint(int iIndex = -1) { m_kTrav.AddSeedPoint(iIndex); }
    void Update(float fStep);

    bool Completed() { return m_kTrav.Completed(); }

    bool GetReverse() { return m_bReverse; }
    void SetReverse(bool bReverse) { m_bReverse = bReverse; }

    float FractionComplete() { return m_kTrav.FractionComplete(); }
protected:

    NiConnectivityTraversal m_kTrav;

    bool m_bReverse;
};

#endif

