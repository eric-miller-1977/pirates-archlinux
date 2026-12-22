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

#define NiPointPlusPoint(result,pt0,pt1) { result = pt0 + p1; }
#define NiPointMinusPoint(result,pt0,pt1) { result = pt0 - pt1; }
#define NiPointDotPoint(result,pt0,pt1) { result = pt0 * pt1; }
#define NiScalarTimesPoint(result,s,pt) { result = s * pt; }
#define NiScalarTimesPointPlusPoint(result,s,pt0,pt1) \
    { result = s * pt0 + pt1; }
#define NiScalarTimesPointPlusScalarTimesPoint(result,s0,pt0,s1,pt1) \
    { result = s0 * pt0 + s1 * pt1; }

// ProDG's VSI uses the Win32 compiler for dependency building.
// Skip this whole file since it has lots of asm statements that will cause
// errors with the Win32 compiler:
#if !defined(_WIN32)

//---------------------------------------------------------------------------
inline NiPoint3::NiPoint3 (float fX, float fY, float fZ)
{
    x = fX;
    y = fY;
    z = fZ;
}
//---------------------------------------------------------------------------
inline bool NiPoint3::operator== (const NiPoint3& pt) const
{
    return (x == pt.x && y == pt.y && z == pt.z);
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::operator+ (const NiPoint3& pt) const
{
    return NiPoint3(x+pt.x,y+pt.y,z+pt.z);
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::operator- (const NiPoint3& pt) const
{
    return NiPoint3(x-pt.x,y-pt.y,z-pt.z);
}
//---------------------------------------------------------------------------
inline float NiPoint3::operator* (const NiPoint3& pt) const
{
    float ret;
    
    asm("                                                      
        MULA.s          %1, %4             # ACC  = pt0.x*pt1.x        
        MADDA.s         %2, %5             # ACC += pt0.y*pt1.y        
        MADD.s          %0, %3, %6         # ret  = ACC+pt0.z*pt1.z    
    ": "=f" (ret)                                                           
     : "f" (x), "f" (y), "f" (z), "f" (pt.x), "f" (pt.y), "f" (pt.z)
    );                                                                      
    
    return ret;
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::operator* (float fScalar) const
{
    return NiPoint3(fScalar*x,fScalar*y,fScalar*z);
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::operator/ (float fScalar) const
{
    float fInvScalar = 1.0f/fScalar;
    return NiPoint3(fInvScalar*x,fInvScalar*y,fInvScalar*z);
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::operator- () const
{
    return NiPoint3(-x,-y,-z);
}
//---------------------------------------------------------------------------
inline NiPoint3 operator* (float fScalar, const NiPoint3& pt)
{
    return NiPoint3(fScalar*pt.x,fScalar*pt.y,fScalar*pt.z);
}
//---------------------------------------------------------------------------
inline NiPoint3& NiPoint3::operator+= (const NiPoint3& pt)
{
    x += pt.x;
    y += pt.y;
    z += pt.z;
    return *this;
}
//---------------------------------------------------------------------------
inline NiPoint3& NiPoint3::operator-= (const NiPoint3& pt)
{
    x -= pt.x;
    y -= pt.y;
    z -= pt.z;
    return *this;
}
//---------------------------------------------------------------------------
inline NiPoint3& NiPoint3::operator*= (float fScalar)
{
    x *= fScalar;
    y *= fScalar;
    z *= fScalar;
    return *this;
}
//---------------------------------------------------------------------------
inline NiPoint3& NiPoint3::operator/= (float fScalar)
{
    float fInvScalar = 1.0f/fScalar;
    x *= fInvScalar;
    y *= fInvScalar;
    z *= fInvScalar;
    return *this;
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::ComponentProduct (const NiPoint3& p0,
                                            const NiPoint3& p1)
{
    return NiPoint3(p0.x*p1.x,p0.y*p1.y,p0.z*p1.z);
}
//---------------------------------------------------------------------------
inline float NiPoint3::Length () const
{
    float ret;
    
    asm("
        MULA.s          %1,    %1             # ACC  = x*x
        MADDA.s         %2,    %2             # ACC += y*y
        MADD.s          %0,    %3,    %3      # %0   = ACC + z*z
        SQRT.s          %0,    %0             # %0   = Sqrt(x^2+y^2+z^2)
    ": "=f" (ret)
     : "f" (x), "f" (y), "f" (z)
    );

    return ret;
}
//---------------------------------------------------------------------------
inline float NiPoint3::SqrLength () const
{
    float ret;
    
    asm("
        MULA.s          %1,    %1             # ACC  = x*x
        MADDA.s         %2,    %2             # ACC += y*y
        MADD.s          %0,    %3,    %3      # ret  = ACC + z*z
    ": "=f" (ret)
     : "f" (x), "f" (y), "f" (z)
    );

    return ret;
}
//---------------------------------------------------------------------------
//  NOTE: Dot Products do not appear to be improved by writing Vu0 code.
//  Aligned (4-element) points would likely receive a benefit, but not for 3.
inline float NiPoint3::Dot (const NiPoint3& pt) const
{
    float   ret;
    
    asm("
        MULA.s          %1,    %4             # ACC  = this->x*pt.x
        MADDA.s         %2,    %5             # ACC += this->y*pt.y
        MADD.s          %0,    %3,    %6      # ret  = ACC + this->z*pt.z
    ": "=f" (ret)
     : "f" (x), "f" (y), "f" (z), "f" (pt.x), "f" (pt.y), "f" (pt.z)
    );
     
    return ret;
}
//---------------------------------------------------------------------------
inline float NiPoint3::Unitize()
{
    float fRet;

    asm("
        MULA.s  %1, %1          # ACC  = x*x
        MADDA.s %2, %2          # ACC += y*y
        MADD.s  %0, %3, %3      # fRet  = ACC + z*z
        RSQRT.s %0, %4, %0      # fRet  = 1/(Sqrt(fRet))
    ": "=&f" (fRet)
     : "f" (x), "f" (y), "f" (z), "f" (1.0f)
    );

    x *= fRet;
    y *= fRet;
    z *= fRet;

    return 1.0f / fRet;
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::Cross (const NiPoint3& pt) const
{
    NiPoint3 vResult;
#ifdef __GNUC__
    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (vResult.x)
     : "f" (y), "f" (pt.z), "f" (z), "f" (pt.y)
    );

    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (vResult.y)
     : "f" (z), "f" (pt.x), "f" (x), "f" (pt.z)
    );

    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (vResult.z)
     : "f" (x), "f" (pt.y), "f" (y), "f" (pt.x)
    );
#else
    // TODO: CodeWarrior cannot compile the code in the GNU block. If it ever
    // can, get rid of this block.

    float fX, fY, fZ;
    
    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (fX)
     : "f" (y), "f" (pt.z), "f" (z), "f" (pt.y)
    );
    
    vResult.x = fX;

    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (fY)
     : "f" (z), "f" (pt.x), "f" (x), "f" (pt.z)
    );
    
    vResult.y = fY;

    asm("
        MULA.s %1, %2
        MSUB.s %0, %3, %4
    ": "=f" (fZ)
     : "f" (x), "f" (pt.y), "f" (y), "f" (pt.x)
    );
    
    vResult.z = fZ;
#endif

    return vResult;
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::UnitCross (const NiPoint3& pt) const
{
    NiPoint3 vResult;

    vResult = this->Cross(pt);
    vResult.Unitize();

    return vResult;
}
//---------------------------------------------------------------------------
inline void NiPoint3::UnitizeVector (NiPoint3& v)
{
    v.Unitize();
}
//---------------------------------------------------------------------------
inline float NiPoint3::VectorLength (const NiPoint3& v)
{
    return v.Length();
}
//---------------------------------------------------------------------------
inline NiPoint3 NiPoint3::Perpendicular () const
{
    if(NiAbs(x) < NiAbs(y))
    {
        if(NiAbs(z) < NiAbs(x))
            return UnitCross(NiPoint3::UNIT_Z);
        else
            return UnitCross(NiPoint3::UNIT_X);
    }
    else
    {
        if(NiAbs(z) < NiAbs(y))
            return UnitCross(NiPoint3::UNIT_Z);
        else
            return UnitCross(NiPoint3::UNIT_Y);
    }
}
#endif // !defined(_WIN32)
