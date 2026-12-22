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
// Soldier inline functions
//---------------------------------------------------------------------------
inline CollisionManager::IntersectionRecord& Soldier::GetIntersectionRecord()
{
    return m_kIntersectionRecord;
}
//---------------------------------------------------------------------------
inline void Soldier::ResetIntersectionRecord()
{
    // Reset collision record 
    m_kIntersectionRecord.m_bInCollision = false;
    m_kIntersectionRecord.m_fTime = FLT_MAX;
}
//---------------------------------------------------------------------------
inline float Soldier::GetSpawnHeadingZ()
{
    // Know that spawn node has z-up rotation
    float fAngle, fX, fY, fZ;
    m_kSpawnRotate.ExtractAngleAndAxis(fAngle, fX, fY, fZ);

    if (fZ < 0)
        fAngle = -fAngle;

    if (fAngle < 0)
        fAngle += NI_TWO_PI;

    return fAngle; 
}
//---------------------------------------------------------------------------
inline NiNode* Soldier::GetABVRoot()
{
    return m_spABVRoot;
}
//---------------------------------------------------------------------------
