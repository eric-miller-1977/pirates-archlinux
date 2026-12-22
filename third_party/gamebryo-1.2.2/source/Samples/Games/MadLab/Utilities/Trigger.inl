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
// Trigger inline functions
//---------------------------------------------------------------------------
inline bool Trigger::PointInTrigger(NiPoint3& kPoint)
{
    if ((kPoint.x >= m_pkCheckPoints[0].x) &&
        (kPoint.y >= m_pkCheckPoints[0].y) &&
        (kPoint.z >= m_pkCheckPoints[0].z) &&
        (kPoint.x <= m_pkCheckPoints[1].x) &&
        (kPoint.y <= m_pkCheckPoints[1].y) &&
        (kPoint.z <= m_pkCheckPoints[1].z))
    {
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
inline void Trigger::SetGeometry(NiGeometry* pkGeometry)
{
    m_spTriggerGeom = pkGeometry;
}
//---------------------------------------------------------------------------
