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

#ifndef NIMATRIX4_H
#define NIMATRIX4_H

#include "NiMath.h"
#include "NiPoint4_PS2.h"
#include "NiMatrix3.h"

#if !defined(_WIN32)

class NiMatrix4
{
public:
    NiPoint4 operator*(NiPoint4 kPt) const;
    NiMatrix4 operator*(const NiMatrix4 &kMat) const;
    void Transpose(NiMatrix4& kDst) const;

    // public for quick access
    NiPoint4 m_akCols[4];
};

//---------------------------------------------------------------------------
inline NiPoint4 NiMatrix4::operator*(NiPoint4 kPt) const
{
    NiPoint4 kRes;
#ifdef USEQUAD

#ifdef JCONSTRAINT
    asm("
        VMULAx.xyzw  ACC, %1, %5
        VMADDAy.xyzw ACC, %2, %5
        VMADDAz.xyzw ACC, %3, %5
        VMADDw.xyzw   %0, %4, %5
    ": "=j" (kRes)
     : "j" (m_akCols[0]), "j" (m_akCols[1]),
       "j" (m_akCols[2]), "j" (m_akCols[3]), "j" (kPt)
    );
#else
    asm("
        QMTC2 %1, vf4
        QMTC2 %2, vf5
        QMTC2 %3, vf6
        QMTC2 %4, vf7
        QMTC2 %5, vf8
        VMULAx.xyzw  ACC,  vf4, vf8
        VMADDAy.xyzw ACC,  vf5, vf8
        VMADDAz.xyzw ACC,  vf6, vf8
        VMADDw.xyzw  vf12, vf7, vf8
        QMFC2 %0, vf12
    ": "=r" (kRes.m_u)
     : "r" (m_akCols[0].m_u), "r" (m_akCols[1].m_u), "r" (m_akCols[2].m_u),
       "r" (m_akCols[3].m_u), "r" (kPt.m_u)
    );
#endif
#else
    asm("
        LQC2 vf4, 0(%1)
        LQC2 vf5, 16(%1)
        LQC2 vf6, 32(%1)
        LQC2 vf7, 48(%1)
        LQC2 vf8, 0(%2)
        VMULAx.xyzw  ACC,  vf4, vf8
        VMADDAy.xyzw ACC,  vf5, vf8
        VMADDAz.xyzw ACC,  vf6, vf8
        VMADDw.xyzw  vf12, vf7, vf8
        SQC2 vf12, 0(%0)
    ":
     : "r" (&kRes), "r" (this), "r" (&kPt)
     : "memory"
    );
#endif
    return kRes;
}

//---------------------------------------------------------------------------
inline NiMatrix4 NiMatrix4::operator*(const NiMatrix4 &kMat) const
{
    NiMatrix4 kRes;

#ifdef USEQUAD
#ifdef JCONSTRAINT
    kRes.m_akCols[0] = *this * kMat.m_akCols[0];
    kRes.m_akCols[1] = *this * kMat.m_akCols[1];
    kRes.m_akCols[2] = *this * kMat.m_akCols[2];
    kRes.m_akCols[3] = *this * kMat.m_akCols[3];
#else
    // Load 'this'

    asm __volatile__("
        QMTC2 %0, vf4
        QMTC2 %1, vf5
        QMTC2 %2, vf6
        QMTC2 %3, vf7
    ":
     : "r" (m_akCols[0].m_u), "r" (m_akCols[1].m_u), 
       "r" (m_akCols[2].m_u), "r" (m_akCols[3].m_u)
    );

    // Load kMat

    asm __volatile__("
        QMTC2 %0, vf8
        QMTC2 %1, vf9
        QMTC2 %2, vf10
        QMTC2 %3, vf11
    ":
     : "r" (kMat.m_akCols[0].m_u), "r" (kMat.m_akCols[1].m_u), 
       "r" (kMat.m_akCols[2].m_u), "r" (kMat.m_akCols[3].m_u)
    );

    asm __volatile__("
        VMULAx.xyzw  ACC,  vf4, vf8
        VMADDAy.xyzw ACC,  vf5, vf8
        VMADDAz.xyzw ACC,  vf6, vf8
        VMADDw.xyzw  vf12, vf7, vf8
        VMULAx.xyzw  ACC,  vf4, vf9
        VMADDAy.xyzw ACC,  vf5, vf9
        VMADDAz.xyzw ACC,  vf6, vf9
        VMADDw.xyzw  vf13, vf7, vf9
        VMULAx.xyzw  ACC,  vf4, vf10
        VMADDAy.xyzw ACC,  vf5, vf10
        VMADDAz.xyzw ACC,  vf6, vf10
        VMADDw.xyzw  vf14, vf7, vf10
        VMULAx.xyzw  ACC,  vf4, vf11
        VMADDAy.xyzw ACC,  vf5, vf11
        VMADDAz.xyzw ACC,  vf6, vf11
        VMADDw.xyzw  vf15, vf7, vf11

        QMFC2 %0, vf12
        QMFC2 %1, vf13
        QMFC2 %2, vf14
        QMFC2 %3, vf15
    ": "=r" (kRes.m_akCols[0].m_u), "=r" (kRes.m_akCols[1].m_u), 
       "=r" (kRes.m_akCols[2].m_u), "=r" (kRes.m_akCols[3].m_u)
    );
#endif
#else
    asm __volatile__("
        LQC2 vf4,  0(%1)
        LQC2 vf5, 16(%1)
        LQC2 vf6, 32(%1)
        LQC2 vf7, 48(%1)

        LQC2  vf8,  0(%2)
        LQC2  vf9, 16(%2)
        LQC2 vf10, 32(%2)
        LQC2 vf11, 48(%2)

        VMULAx.xyzw  ACC,  vf4, vf8
        VMADDAy.xyzw ACC,  vf5, vf8
        VMADDAz.xyzw ACC,  vf6, vf8
        VMADDw.xyzw  vf12, vf7, vf8
        VMULAx.xyzw  ACC,  vf4, vf9
        VMADDAy.xyzw ACC,  vf5, vf9
        VMADDAz.xyzw ACC,  vf6, vf9
        VMADDw.xyzw  vf13, vf7, vf9
        VMULAx.xyzw  ACC,  vf4, vf10
        VMADDAy.xyzw ACC,  vf5, vf10
        VMADDAz.xyzw ACC,  vf6, vf10
        VMADDw.xyzw  vf14, vf7, vf10
        VMULAx.xyzw  ACC,  vf4, vf11
        VMADDAy.xyzw ACC,  vf5, vf11
        VMADDAz.xyzw ACC,  vf6, vf11
        VMADDw.xyzw  vf15, vf7, vf11

        # Store them
        SQC2 vf12,  0(%0)
        SQC2 vf13, 16(%0)
        SQC2 vf14, 32(%0)
        SQC2 vf15, 48(%0)
    ":
     : "r" (&kRes), "r" (this), "r" (&kMat)
     : "memory"
    );
#endif

    return kRes;
}

//---------------------------------------------------------------------------
inline void NiMatrix4::Transpose(NiMatrix4& kDst) const
{
#ifdef USEQUAD
    // "this" and kDst cannot be the same matrix.
    assert(&kDst != this);

    u_long128 uqClobber0, uqClobber1;
    asm("
        pextlw %2, %5, %4
        pextlw %3, %7, %6
        pcpyld %0, %3, %2
        pcpyud %1, %2, %3
    ": "=r" (kDst.m_akCols[0].m_u),
       "=r" (kDst.m_akCols[1].m_u),
       "=&r" (uqClobber0),
       "=r" (uqClobber1)
     : "r" (m_akCols[0].m_u),
       "r" (m_akCols[1].m_u),
       "r" (m_akCols[2].m_u),
       "r" (m_akCols[3].m_u)
    );

    asm("
        pextuw %2, %5, %4
        pextuw %3, %7, %6
        pcpyld %0, %3, %2
        pcpyud %1, %2, %3
    ": "=r" (kDst.m_akCols[2].m_u),
       "=r" (kDst.m_akCols[3].m_u),
       "=&r" (uqClobber0),
       "=r" (uqClobber1)
     : "r" (m_akCols[0].m_u),
       "r" (m_akCols[1].m_u),
       "r" (m_akCols[2].m_u),
       "r" (m_akCols[3].m_u)
    );
#else
    kDst.m_akCols[0].m_afPt[0] = m_akCols[0].m_afPt[0];
    kDst.m_akCols[0].m_afPt[1] = m_akCols[1].m_afPt[0];
    kDst.m_akCols[0].m_afPt[2] = m_akCols[2].m_afPt[0];
    kDst.m_akCols[0].m_afPt[3] = m_akCols[3].m_afPt[0];

    kDst.m_akCols[1].m_afPt[0] = m_akCols[0].m_afPt[1];
    kDst.m_akCols[1].m_afPt[1] = m_akCols[1].m_afPt[1];
    kDst.m_akCols[1].m_afPt[2] = m_akCols[2].m_afPt[1];
    kDst.m_akCols[1].m_afPt[3] = m_akCols[3].m_afPt[1];

    kDst.m_akCols[2].m_afPt[0] = m_akCols[0].m_afPt[2];
    kDst.m_akCols[2].m_afPt[1] = m_akCols[1].m_afPt[2];
    kDst.m_akCols[2].m_afPt[2] = m_akCols[2].m_afPt[2];
    kDst.m_akCols[2].m_afPt[3] = m_akCols[3].m_afPt[2];

    kDst.m_akCols[3].m_afPt[0] = m_akCols[0].m_afPt[3];
    kDst.m_akCols[3].m_afPt[1] = m_akCols[1].m_afPt[3];
    kDst.m_akCols[3].m_afPt[2] = m_akCols[2].m_afPt[3];
    kDst.m_akCols[3].m_afPt[3] = m_akCols[3].m_afPt[3];
#endif
}

#endif // !defined(_WIN32)
#endif // NIMATRIX4_H
