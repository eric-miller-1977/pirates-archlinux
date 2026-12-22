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
#ifndef FAKEPERLIN_H
#define FAKEPERLIN_H

class FakePerlin
{
public:
    FakePerlin();

    float PerlinNoise2D(float fX, float fY, float fSlide, 
        float fPersistence, unsigned int uiOctaves);

protected:
    float Interpolate(float fA, float fB, float fX);
    float Noise(int iX, int iY);
    float SmoothNoise(int iX, int iY);
    float InterpolatedNoise(float fX, float fY);

    float m_aafTable[513][513];
};
//---------------------------------------------------------------------------
inline float FakePerlin::Interpolate(float fA, float fB, float fX)
{
    return  fA * (1 - fX) + fB * fX;
}
//---------------------------------------------------------------------------
inline float FakePerlin::Noise(int iX, int iY)
{
    int iN = iX + iY * 57;
    iN = (iN << 13) ^ iN;
    
    return 1.0f - ( (iN * (iN * iN * 15731 + 789221) 
        + 1376312589) & 0x7fffffff) / 1073741824.0f;    
}
//---------------------------------------------------------------------------
#endif
