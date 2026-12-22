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
// MadLabUtils Inline Functions
//---------------------------------------------------------------------------
inline float MadLabUtils::DegToRad(float fDeg)
{
    // Pi/180.
    return fDeg *  0.0174532925199433f;
}
//---------------------------------------------------------------------------
inline float MadLabUtils::RadToDeg(float fRad)
{
    // 180/Pi
    return fRad * 57.2957795130823209f;
}
//---------------------------------------------------------------------------
