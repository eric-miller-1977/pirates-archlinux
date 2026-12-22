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

#ifndef NICGHEADERS_H
#define NICGHEADERS_H

#include <cg/cg.h>
#if defined(_DX8)
#include <cg/cgD3D8.h>
#elif defined(_DX9)
#include <cg/cgD3D9.h>
#else
#error _DX8 or _DX9 must be defined
#endif

#endif //NICGHEADERS_H
