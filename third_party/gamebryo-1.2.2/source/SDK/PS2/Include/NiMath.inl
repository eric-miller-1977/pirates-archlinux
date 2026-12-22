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
//  NiMath inline functions

//---------------------------------------------------------------------------
inline float NiAbs(float fValue)
{
    float fAbs;

    asm("abs.s %0, %1": "=f" (fAbs) : "f" (fValue));

    return fAbs;
}
//---------------------------------------------------------------------------
inline float NiACos(float fValue)
{
    return acosf(fValue);
}
//---------------------------------------------------------------------------
inline float NiASin(float fValue)
{
    return asinf(fValue);
}
//---------------------------------------------------------------------------
inline float NiATan(float fValue)
{
    return atanf(fValue);
}
//---------------------------------------------------------------------------
inline float NiATan2(float fY, float fX)
{
    return atan2f(fY, fX);
}
//---------------------------------------------------------------------------
inline float NiCos(float fRadians)
{
    return cosf(fRadians);
}
//---------------------------------------------------------------------------
inline float NiSin(float fRadians)
{
    return sinf(fRadians);
}
//---------------------------------------------------------------------------
inline void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = NiSin(fRadians);
    fCos = NiCos(fRadians);
}
//---------------------------------------------------------------------------
inline float NiExp(float fValue)
{
    return expf(fValue);
}
//---------------------------------------------------------------------------
inline float NiFmod(float fX, float fY)
{
    return fmodf(fX, fY);
}
//---------------------------------------------------------------------------
inline float NiLog(float fValue)
{
    return logf(fValue);
}
//---------------------------------------------------------------------------
inline float NiPow(float fBase, float fExponent)
{
    return powf(fBase, fExponent);
}
//---------------------------------------------------------------------------
inline float NiSign(float fValue)
{
    return (fValue > 0.0f ? 1.0f : (fValue < 0.0f ? -1.0f : 0.0f));
}
//---------------------------------------------------------------------------
inline float NiSqr(float fValue)
{
    return fValue * fValue;
}
//---------------------------------------------------------------------------
inline float NiSqrt(float fValue)
{
    float fSqrt;

    asm("sqrt.s %0, %1" : "=f" (fSqrt) : "f" (fValue));

    return fSqrt;
}
//---------------------------------------------------------------------------
inline float NiMin(float fA, float fB)
{
    float fRet;

    asm("min.s %0, %1, %2" : "=f" (fRet) : "f" (fA), "f" (fB));

    return fRet;
}
//---------------------------------------------------------------------------
inline float NiMax(float fA, float fB)
{
    float fRet;

    asm("max.s %0, %1, %2" : "=f" (fRet) : "f" (fA), "f" (fB));

    return fRet;
}
//---------------------------------------------------------------------------
inline int NiMin(int iA, int iB)
{
    int iMin;

    asm("pminw %0, %1, %2" : "=r" (iMin) : "r" (iA), "r" (iB));

    return iMin;
}
//---------------------------------------------------------------------------
inline int NiMax(int iA, int iB)
{
    int iMax;

    asm("pmaxw %0, %1, %2" : "=r" (iMax) : "r" (iA), "r" (iB));

    return iMax;
}
//---------------------------------------------------------------------------
inline bool NiIsPowerOf2(unsigned int uiNum)
{
    return uiNum != 0 && (uiNum & (uiNum - 1)) == 0;
}
//---------------------------------------------------------------------------
inline unsigned int NiFastLog(unsigned int uiNum)
{
    unsigned int uiVal;

    asm("plzcw %0, %1": "=r" (uiVal) : "r" (uiNum));

    return 30 - uiVal;
}
//---------------------------------------------------------------------------
