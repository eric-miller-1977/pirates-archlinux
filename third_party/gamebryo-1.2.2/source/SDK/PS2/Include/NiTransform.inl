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

#if !defined(_WIN32)
//---------------------------------------------------------------------------
inline NiTransform NiTransform::operator*(const NiTransform &xform) const
{
    NiTransform res;

#ifdef __GNUC__
    asm("
        # Load the Translate, which also loads the scales in the w component.
        LQC2            vf11,   0x30 + %1      # VF11 = thisTrn/Scale
        LQC2            vf12,   0x30 + %2      # VF12 = xformTrn/Scale

        # Load this' rotate
        LQC2            vf1,    0x00 + %1      # VF1  = pntRot col0
        LQC2            vf2,    0x10 + %1      # VF2  = pntRot col1
        LQC2            vf3,    0x20 + %1      # VF3  = pntRot col2

        # Load xforms rotate
        LQC2            vf4,    0x00 + %2      # VF1  = locRot col0
        LQC2            vf5,    0x10 + %2      # VF2  = locRot col1
        LQC2            vf6,    0x20 + %2      # VF3  = locRot col2

        # res.m_fScale (VF13) = m_fScale * xform.m_fScale;
        VMUL.w          vf13,   vf11,   vf12  # VF13.w = world scale

        # res.m_Rotate (VF14,VF15,VF16) = m_Rotate * xform.m_Rotate;
        VMULAx.xyzw     ACC,    vf1,    vf4     # ACC  = A20B00,A10B00,A00B00
        VMADDAy.xyzw    ACC,    vf2,    vf4     # ACC += A21B10,A11B10,A01B10
        VMADDz.xyzw     vf14,   vf3,    vf4     # VF14+= A22B20,A12B20,A02B20
        
        VMULAx.xyzw     ACC,    vf1,    vf5     # ACC  = A20B01,A10B01,A00B01
        VMADDAy.xyzw    ACC,    vf2,    vf5     # ACC += A21B11,A11B11,A01B11
        VMADDz.xyzw     vf15,   vf3,    vf5     # VF15+= A22B21,A12B21,A02B21
        
        VMULAx.xyzw     ACC,    vf1,    vf6     # ACC  = A20B02,A10B02,A00B02
        VMADDAy.xyzw    ACC,    vf2,    vf6     # ACC += A21B12,A11B12,A01B12
        VMADDz.xyzw     vf16,   vf3,    vf6     # VF16+= A22B22,A12B22,A02B22
        
        # res.m_Translate (VF13) = m_Translate + 
        #       m_fScale * (m_Rotate * xform.m_Translate);
        VMULAx.xyz      ACC,    vf1,    vf12    # ACC  = A20x,A10x,A00x
        VMADDAy.xyz     ACC,    vf2,    vf12    # ACC += A21y,A11y,A01y
        VMADDz.xyz      vf13,   vf3,    vf12    # VF13+= A22z,A12z,A02z
        VMULw.xyz       vf13,   vf13,   vf11    # VF13*= m_fScale
        VADD.xyz        vf13,   vf13,   vf11    # VF13+= m_Translate
        
        # Store result in res
        SQC2            vf14,   0x00 + %0
        SQC2            vf15,   0x10 + %0
        SQC2            vf16,   0x20 + %0
        SQC2            vf13,   0x30 + %0
    ": "=m" (res)
     : "m" (*this), "m" (xform)
    );
#else
    asm __volatile__("
        # Load the Translate, which also loads the scales in the w component.
        LQC2            vf11,   0x30(%0)      # VF11 = thisTrn/Scale
        LQC2            vf12,   0x30(%1)      # VF12 = xformTrn/Scale

        # Load this' rotate
        LQC2            vf1,    0x00(%0)      # VF1  = pntRot col0
        LQC2            vf2,    0x10(%0)      # VF2  = pntRot col1
        LQC2            vf3,    0x20(%0)      # VF3  = pntRot col2

        # Load xforms rotate
        LQC2            vf4,    0x00(%1)      # VF1  = locRot col0
        LQC2            vf5,    0x10(%1)      # VF2  = locRot col1
        LQC2            vf6,    0x20(%1)      # VF3  = locRot col2

        # res.m_fScale (VF13) = m_fScale * xform.m_fScale;
        VMUL.w          vf13,   vf11,   vf12  # VF13.w = world scale

        # res.m_Rotate (VF14,VF15,VF16) = m_Rotate * xform.m_Rotate;
        VMULAx.xyzw     ACC,    vf1,    vf4     # ACC  = A20B00,A10B00,A00B00
        VMADDAy.xyzw    ACC,    vf2,    vf4     # ACC += A21B10,A11B10,A01B10
        VMADDz.xyzw     vf14,   vf3,    vf4     # VF14+= A22B20,A12B20,A02B20
        
        VMULAx.xyzw     ACC,    vf1,    vf5     # ACC  = A20B01,A10B01,A00B01
        VMADDAy.xyzw    ACC,    vf2,    vf5     # ACC += A21B11,A11B11,A01B11
        VMADDz.xyzw     vf15,   vf3,    vf5     # VF15+= A22B21,A12B21,A02B21
        
        VMULAx.xyzw     ACC,    vf1,    vf6     # ACC  = A20B02,A10B02,A00B02
        VMADDAy.xyzw    ACC,    vf2,    vf6     # ACC += A21B12,A11B12,A01B12
        VMADDz.xyzw     vf16,   vf3,    vf6     # VF16+= A22B22,A12B22,A02B22
        
        # res.m_Translate (VF13) = m_Translate + 
        #       m_fScale * (m_Rotate * xform.m_Translate);
        VMULAx.xyz      ACC,    vf1,    vf12    # ACC  = A20x,A10x,A00x
        VMADDAy.xyz     ACC,    vf2,    vf12    # ACC += A21y,A11y,A01y
        VMADDz.xyz      vf13,   vf3,    vf12    # VF13+= A22z,A12z,A02z
        VMULw.xyz       vf13,   vf13,   vf11    # VF13*= m_fScale
        VADD.xyz        vf13,   vf13,   vf11    # VF13+= m_Translate
        
        # Store result in res
        SQC2            vf14,   0x00(%2)
        SQC2            vf15,   0x10(%2)
        SQC2            vf16,   0x20(%2)
        SQC2            vf13,   0x30(%2)
    ":
     : "r" (this), "r" (&xform), "r" (&res)
    );
#endif

    return res;
}

//---------------------------------------------------------------------------
inline NiPoint3 NiTransform::operator*(const NiPoint3 &kPoint) const
{
    return (((m_Rotate * kPoint) * m_fScale) + m_Translate);
}

#endif // !defined(_WIN32)
