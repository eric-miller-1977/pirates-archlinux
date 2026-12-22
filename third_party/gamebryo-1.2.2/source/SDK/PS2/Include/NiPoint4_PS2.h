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

#ifndef NIPOINT4_H
#define NIPOINT4_H

#include "NiPoint3.h"

#ifdef SN_TARGET_PS2
#define JCONSTRAINT
#endif

#ifndef __MWERKS__
// CodeWarrior does not work if u_long128 is used rather than an
// array of 4 floats.
#define USEQUAD
#endif

class NiPoint4
{
public:
    NiPoint4 () { /* */ }
    NiPoint4 (float fX, float fY, float fZ, float fW);
    NiPoint4 (const NiPoint3& kPt, float fW);
    bool operator== (const NiPoint4 kPt) const;
    void MakeZero();
    void Set(float fX, float fY, float fZ, float fW);
    void Set(const NiPoint3& kPt, float fW);

    // SetVector functions set w to 0.
    void SetVector(const NiPoint3& kPt);
    void SetVector(float fX, float fY, float fZ);

    void SetX(float fX);
    void SetY(float fY);
    void SetZ(float fZ);
    void SetW(float fW);
    float X() const;
    float Y() const;
    float Z() const;
    float W() const;

    NiPoint4 operator+ (const NiPoint4 kPt) const;
    NiPoint4 operator- (const NiPoint4 kPt) const;
    NiPoint4 operator*= (float fScalar);
    NiPoint4 operator-= (NiPoint4 kPt);
    NiPoint4 operator* (float fScalar);
    operator u_long128() const;

    static void UnitizeVectors(NiPoint4 *p4In, unsigned int uiCount,
        NiPoint3* p3Out);

#ifdef USEQUAD
    u_long128 m_u;
#else
    union
    {
        float m_afPt[4];
        u_long128 m_u;
    };
#endif
};

#if !defined(_WIN32)

//---------------------------------------------------------------------------
inline NiPoint4::NiPoint4(float fX, float fY, float fZ, float fW)
{
    Set(fX, fY, fZ, fW);
}

//---------------------------------------------------------------------------
inline NiPoint4::NiPoint4(const NiPoint3& kPt, float fW)
{
    Set(kPt.x, kPt.y, kPt.z, fW);
}

//---------------------------------------------------------------------------
inline void NiPoint4::MakeZero()
{
#ifdef USEQUAD
    m_u = 0;
#else
    m_afPt[0] = m_afPt[1] = m_afPt[2] = m_afPt[3] = 0.0f;
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::Set(float fX, float fY, float fZ, float fW)
{
#ifdef USEQUAD
    u_long128 uqClobber;

    asm("
        pextlw %0, %3, %2   # %0 = (?, ?, fY, fX)
        pextlw %1, %5, %4   # %1 = (?, ?, fW, fZ)
        pcpyld %0, %1, %0   # %0 = (fW, fZ, fY, fX)
    ": "=&r" (m_u), "=r" (uqClobber)
     : "r" (fX), "r" (fY), "r" (fZ), "r" (fW)
    );
#else
    m_afPt[0] = fX;
    m_afPt[1] = fY;
    m_afPt[2] = fZ;
    m_afPt[3] = fW;
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::Set(const NiPoint3& kPt, float fW)
{
    Set(kPt.x, kPt.y, kPt.z, fW);
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetVector(const NiPoint3& kPt)
{
    SetVector(kPt.x, kPt.y, kPt.z);
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetVector(float fX, float fY, float fZ)
{
#ifdef USEQUAD
    u_long128 uqClobber;

    asm("
        pextlw %0, %3, %2   # %0 = (?, ?, fY, fX)
        pextlw %1, $0, %4   # %1 = (?, ?, 0, fZ)
        pcpyld %0, %1, %0   # %0 = (0, fZ, fY, fX)
    ": "=&r" (m_u), "=r" (uqClobber)
     : "r" (fX), "r" (fY), "r" (fZ)
    );
#else
    m_afPt[0] = fX;
    m_afPt[1] = fY;
    m_afPt[2] = fZ;
    m_afPt[3] = 0.0f;
#endif
}

//---------------------------------------------------------------------------
inline bool NiPoint4::operator== (const NiPoint4 kPt) const
{
#ifdef USEQUAD
    unsigned long ulClobber;
    u_long128 uqClobber0, uqClobber1;

    asm("
        pxor %1, %3, %4
        pcpyud %2, %1, $0
        or %0, %1, %2
    ": "=r" (ulClobber), "=r" (uqClobber0), "=r" (uqClobber1)
     : "r" (m_u), "r" (kPt.m_u)
    );

    return ulClobber == 0;
#else
    return
        m_afPt[0] == kPt.m_afPt[0] &&
        m_afPt[1] == kPt.m_afPt[1] &&
        m_afPt[2] == kPt.m_afPt[2] &&
        m_afPt[3] == kPt.m_afPt[3];
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetX(float fX)
{
#ifdef USEQUAD
#if __GNUC__ == 2 && __GNUC_MINOR__ == 9
    // Version 2.9 of ee-gcc did not support "+" constraint modifier.
    u_long128 uqClobber;

    asm("
        dsrl32 %1, %0, 0
        pextlw %1, %1, %2
        or %0, %1, $0
    ": "=r" (m_u), "=&r" (uqClobber)
     : "r" (fX), "0" (m_u)
    );
#else
    u_long128 uqClobber;

    asm("
        dsrl32 %1, %0, 0
        pextlw %1, %1, %2
        or %0, %1, $0
    ": "+r" (m_u), "=&r" (uqClobber)
     : "r" (fX)
    );
#endif
#else
    m_afPt[0] = fX;
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetY(float fY)
{
#ifdef USEQUAD
#if __GNUC__ == 2 && __GNUC_MINOR__ == 9
    u_long128 uqClobber;
    asm("
        pextlw %1, %2, %0
        or %0, %1, $0
    ": "=r" (m_u), "=r" (uqClobber)
     : "r" (fY), "0" (m_u)
    );
#else
    u_long128 uqClobber;
    asm("
        pextlw %1, %2, %0
        or %0, %1, $0
    ": "+r" (m_u), "=r" (uqClobber)
     : "r" (fY)
    );
#endif
#else
    m_afPt[1] = fY;
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetZ(float fZ)
{
#ifdef USEQUAD
#if __GNUC__ == 2 && __GNUC_MINOR__ == 9
    u_long128 uqClobber;

    asm("
        pcpyud %1, %0, $0
        dsrl32 %1, %1, 0
        pextlw %1, %1, %2
        pcpyld %0, %1, %0
    ": "=r" (m_u), "=&r" (uqClobber)
     : "r" (fZ), "0" (m_u)
    );
#else
    u_long128 uqClobber;

    asm("
        pcpyud %1, %0, $0
        dsrl32 %1, %1, 0
        pextlw %1, %1, %2
        pcpyld %0, %1, %0
    ": "+r" (m_u), "=&r" (uqClobber)
     : "r" (fZ)
    );
#endif
#else
    m_afPt[2] = fZ;
#endif
}

//---------------------------------------------------------------------------
inline void NiPoint4::SetW(float fW)
{
#ifdef USEQUAD
#if __GNUC__ == 2 && __GNUC_MINOR__ == 9
    u_long128 uqClobber;

    asm("
        pcpyud %1, %0, $0
        pextlw %1, %2, %1
        pcpyld %0, %1, %0
    ": "=r" (m_u), "=&r" (uqClobber)
     : "r" (fW), "0" (m_u)
    );
#else
    u_long128 uqClobber;

    asm("
        pcpyud %1, %0, $0
        pextlw %1, %2, %1
        pcpyld %0, %1, %0
    ": "+r" (m_u), "=&r" (uqClobber)
     : "r" (fW)
    );
#endif
#else
    m_afPt[3] = fW;
#endif
}

//---------------------------------------------------------------------------
inline float NiPoint4::X() const
{
#ifdef USEQUAD
    float fX;

    asm("
        mtc1 %1, %0
    ": "=f" (fX)
     : "r" (m_u)
    );

    return fX;
#else
    return m_afPt[0];
#endif
}

//---------------------------------------------------------------------------
inline float NiPoint4::Y() const
{
#ifdef USEQUAD
    float fY;

    asm("
        dsrl32 %0, %1, 0
    ": "=r" (fY)
     : "r" (m_u)
    );

    return fY;
#else
    return m_afPt[1];
#endif
}

//---------------------------------------------------------------------------
inline float NiPoint4::Z() const
{
#ifdef USEQUAD
    float fZ;

    asm("
        pcpyud %0, %1, $0
    ": "=r" (fZ)
     : "r" (m_u)
    );

    return fZ;
#else
    return m_afPt[2];
#endif
}

//---------------------------------------------------------------------------
inline float NiPoint4::W() const
{
#ifdef USEQUAD
    float fW;
    u_long128 uqClobber;

    asm("
        pcpyud %1, %2, $0
        dsrl32 %0, %1, 0
    ": "=r" (fW), "=r" (uqClobber)
     : "r" (m_u)
    );

    return fW;
#else
    return m_afPt[3];
#endif
}

//---------------------------------------------------------------------------
inline NiPoint4 NiPoint4::operator+(const NiPoint4 kPt) const
{
#ifdef USEQUAD
    NiPoint4 kRes;

#ifdef JCONSTRAINT
    asm("
        VADD.xyzw %0, %1, %2
    ": "=j" (kRes)
     : "j" (m_u), "j" (kPt)
    );
#else
    asm("
        QMTC2 %1, vf01
        QMTC2 %2, vf02
        VADD.xyzw vf01, vf01, vf02
        QMFC2 %0, vf01
    ": "=r" (kRes.m_u)
     : "r" (m_u), "r" (kPt.m_u)
    );
#endif
    return kRes;
#else
    return NiPoint4(
        m_afPt[0] + kPt.m_afPt[0],
        m_afPt[1] + kPt.m_afPt[1],
        m_afPt[2] + kPt.m_afPt[2],
        m_afPt[3] + kPt.m_afPt[3]);
#endif
}

//---------------------------------------------------------------------------
inline NiPoint4 NiPoint4::operator-(const NiPoint4 kPt) const
{
#ifdef USEQUAD
    NiPoint4 kRes;

#ifdef JCONSTRAINT
    asm("
        VSUB.xyzw %0, %1, %2
    ": "=j" (kRes)
     : "j" (m_u), "j" (kPt)
    );
#else
    asm("
        QMTC2 %1, vf01
        QMTC2 %2, vf02
        VSUB.xyzw vf01, vf01, vf02
        QMFC2 %0, vf01
    ": "=r" (kRes.m_u)
     : "r" (m_u), "r" (kPt.m_u)
    );
#endif

    return kRes;
#else
    return NiPoint4(
        m_afPt[0] - kPt.m_afPt[0],
        m_afPt[1] - kPt.m_afPt[1],
        m_afPt[2] - kPt.m_afPt[2],
        m_afPt[3] - kPt.m_afPt[3]);
#endif
}

//---------------------------------------------------------------------------
inline NiPoint4 NiPoint4::operator*=(float fScalar)
{
#ifdef USEQUAD
#ifdef JCONSTRAINT
    u_long128 uqClobber;

    asm("
        QMTC2 %2, %1
        VMULx.xyzw %0, %0, %1
    ": "+j" (m_u), "=&j" (uqClobber)
     : "r" (fScalar)
    );
#else
    asm("
        QMTC2 %0, vf01
        QMTC2 %1, vf02
        VMULx.xyzw vf01, vf01, vf02x
        QMFC2 %0, vf01
    ": "=r" (m_u)
     : "r" (fScalar), "0" (m_u)
    );
#endif
#else
    m_afPt[0] *= fScalar;
    m_afPt[1] *= fScalar;
    m_afPt[2] *= fScalar;
    m_afPt[3] *= fScalar;
#endif
    return *this;
}

//---------------------------------------------------------------------------
inline NiPoint4 NiPoint4::operator-=(NiPoint4 kPt)
{
#ifdef USEQUAD
#ifdef JCONSTRAINT
    asm("
        VSUB.xyzw %0, %0, %1
    ": "+j" (m_u)
     : "j" (kPt.m_u)
    );
#else
    asm("
        QMTC2 %0, vf01
        QMTC2 %1, vf02
        VSUB.xyzw vf01, vf01, vf02
        QMFC2 %0, vf01
    ": "=r" (m_u)
     : "r" (kPt.m_u), "0" (m_u)
    );
#endif
#else
    m_afPt[0] -= kPt.m_afPt[0];
    m_afPt[1] -= kPt.m_afPt[1];
    m_afPt[2] -= kPt.m_afPt[2];
    m_afPt[3] -= kPt.m_afPt[3];
#endif
    return *this;
}

//---------------------------------------------------------------------------
inline NiPoint4 NiPoint4::operator*(float fScalar)
{
#ifdef USEQUAD
    NiPoint4 kRes;

#ifdef JCONSTRAINT
    u_long128 uqClobber;

    asm("
        QMTC2 %3, %1
        VMULx.xyzw %0, %2, %1
    ": "=j" (kRes), "=&j" (uqClobber)
     : "j" (m_u), "r" (fScalar)
    );
#else
    asm("
        QMTC2 %1, vf01
        QMTC2 %2, vf02
        VMULx.xyzw vf01, vf01, vf02x
        QMFC2 %0, vf01
    ": "=r" (kRes.m_u)
     : "r" (m_u), "r" (fScalar)
    );
#endif

    return kRes;
#else
    return NiPoint4(
        m_afPt[0] * fScalar,
        m_afPt[1] * fScalar,
        m_afPt[2] * fScalar,
        m_afPt[3] * fScalar);
#endif
}

//---------------------------------------------------------------------------
inline NiPoint4::operator u_long128() const
{
    return m_u;
}

#endif // !defined(_WIN32)

#endif // NIPOINT4_H
