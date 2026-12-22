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

#ifndef NIBEZROTKEY_H
#define NIBEZROTKEY_H

#include "NiRotKey.h"

class NIANIMATION_ENTRY NiBezRotKey : public NiRotKey
{
    NiDeclareAnimationStream;
public:
    // construction
    NiBezRotKey ();
    NiBezRotKey (float fTime, float fAngle, const NiPoint3& axis);
    NiBezRotKey (float fTime, const NiQuaternion& quat);
    
protected: 
    // intermediate quaternion values used for interpolation
    NiQuaternion m_IntQuat;
};

NiRegisterAnimationStream(NiBezRotKey);

#include "NiBezRotKey.inl"

#endif

