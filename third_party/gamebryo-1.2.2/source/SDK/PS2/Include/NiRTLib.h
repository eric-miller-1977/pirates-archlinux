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

#ifndef NIRTLIB_H
#define NIRTLIB_H

#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <sys/stat.h>
#include <sifdev.h>
#include <malloc.h>

#include <eetypes.h>

#include "NiMemManager.h"
#include "NiPS2Allocator.h"

#define NI_DATA_ALIGMENT(size)      __attribute__((aligned(size)))

#ifdef __GNUC__
#define NI_UNUSED __attribute__((unused))
#else
#define NI_UNUSED
#endif

#endif // NIRTLIB_H
