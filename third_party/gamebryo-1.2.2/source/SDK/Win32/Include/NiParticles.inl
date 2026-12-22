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
//  NiParticles inline functions

//---------------------------------------------------------------------------
inline float* NiParticles::GetRadii()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetRadii();
}
//---------------------------------------------------------------------------
inline float* NiParticles::GetSizes()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetSizes();
}
//---------------------------------------------------------------------------
inline NiQuaternion* NiParticles::GetRotations()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetRotations();
}
//---------------------------------------------------------------------------
