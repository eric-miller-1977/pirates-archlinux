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

#ifndef MAXIMMERSE422CONVERSION_H
#define MAXIMMERSE422CONVERSION_H
#include "MaxImmerse.h"

class MaxImmerse422Conversion
{
public:
    static bool NeedsINIConversion(Interface* pkInterface);
    static bool NeedsNodeConversion(Interface* pkInterface);
    static void ConvertINIOptions(Interface* pkInterface);
    static void ConvertNodeOptions(Interface* pkInterface);
};
#endif
