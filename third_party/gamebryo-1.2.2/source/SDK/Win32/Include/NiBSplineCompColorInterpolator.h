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

#ifndef NIBSPLINECOMPCOLORINTERPOLATOR_H
#define NIBSPLINECOMPCOLORINTERPOLATOR_H

#include "NiBSplineColorInterpolator.h"
#include "NiColor.h"
#include "NiBSplineData.h"

class NIANIMATION_ENTRY NiBSplineCompColorInterpolator :
    public NiBSplineColorInterpolator
{
    NiDeclareRTTI;
    NiDeclareClone(NiBSplineCompColorInterpolator);
    NiDeclareStream;
    NiDeclareViewerStrings;

public:
    NiBSplineCompColorInterpolator(NiBSplineData* pkData = NULL,
        NiBSplineData::Handle kColorACPHandle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* pkBasisData = NULL);
    NiBSplineCompColorInterpolator(const NiColorA& kPoseValue);

    // Virtual function overrides from base class.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiColorA& kValue);
    
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);

    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
    
    virtual bool UsesCompressedControlPoints() const;

protected:
    enum
    {
        COLORA_OFFSET = 0,
        COLORA_RANGE,
        NUM_SCALARS  
    };
    float m_afCompScalars[NUM_SCALARS];
};

NiSmartPointer(NiBSplineCompColorInterpolator);

//#include "NiBSplineCompColorInterpolator.inl"

#endif  // #ifndef NIBSPLINECOLORINTERPOLATOR_H
