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
#include "FakePerlin.h"

// Based loosely on Hugo Elias' Perlin noise pseudo code
// found at freespace.virgin.net/hugo.elias

//---------------------------------------------------------------------------
FakePerlin::FakePerlin()
{
    for (int y = 0; y < 513; y++)
    {
        for (int x = 0; x < 513; x++)
            m_aafTable[y][x] = SmoothNoise(x, y);    
    }
}
//---------------------------------------------------------------------------
float FakePerlin::SmoothNoise(int iX, int iY)
{
    float fCorners = (Noise(iX - 1, iY - 1) + Noise(iX + 1, iY - 1) + 
        Noise(iX - 1, iY + 1) + Noise(iX + 1, iY + 1)) / 16;
    float fSides = (Noise(iX - 1, iY) + Noise(iX + 1, iY) + 
        Noise(iX, iY - 1) + Noise(iX, iY + 1)) /  8;
    float fCenter = Noise(iX, iY) / 4;

    return fCorners + fSides + fCenter;
}
//---------------------------------------------------------------------------
float FakePerlin::InterpolatedNoise(float fX, float fY)
{
    int iX = (int)fX;
    float fFracX = fX - iX;

    int iY = (int)fY;
    float fFracY = fY - iY;

    float fV1 = m_aafTable[(iY + 1) & 0xff][(iX + 1) & 0xff];
    float fV2 = m_aafTable[(iY + 1) & 0xff][(iX + 2) & 0xff];
    float fV3 = m_aafTable[(iY + 2) & 0xff][(iX + 1) & 0xff];
    float fV4 = m_aafTable[(iY + 2) & 0xff][(iX + 2) & 0xff];

    float f1 = Interpolate(fV1, fV2, fFracX);
    float f2 = Interpolate(fV3, fV4, fFracX);

    return Interpolate(f1, f2, fFracY);
}
//---------------------------------------------------------------------------
float FakePerlin::PerlinNoise2D(float fX, float fY, float fSlide, 
    float fPersistence, unsigned int uiOctaves)
{
    float fSum = 0.0f;

    float fAmplitude = 1.0f;
    float fFrequency = 1.0f; 

    for (unsigned int i = 0; i < uiOctaves; i++)
    {
        fSum += InterpolatedNoise(
            (fSlide * fFrequency + fX) * fFrequency, 
            (fSlide * fFrequency + fY) * fFrequency) * fAmplitude;

        fAmplitude *= fPersistence;
        fFrequency *= 2.0f;
        fSlide *= 1.5f;
    }

    fSum = 0.5f * (1.0f + fSum);

    fSum *= fSum;

    if(fSum > 1.0f)
        fSum = 1.0f;

    return fSum;
}
//---------------------------------------------------------------------------

