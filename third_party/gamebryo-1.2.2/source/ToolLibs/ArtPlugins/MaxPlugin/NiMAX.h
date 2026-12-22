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

#ifndef NIMAX_H
#define NIMAX_H

// Temporarily disable "for" scope conformance option
#if _MSC_VER >= 1300 //VC7.0
    #pragma conform(forScope, push, f, off)
#endif //#if _MSC_VER >= 1300 

#include "max.h"
#include "shaders.h"
#include "macrorec.h"
#include "gport.h"
#include "utilapi.h"
#include "simpobj.h"
#include "modstack.h"
#include "stdmat.h"
#include "spline3d.h"
#include "splshape.h"
#include "decomp.h"
#include "bmmlib.h"
#include "ikctrl.h"
#include "strclass.h"
#include "interpik.h"
#include "notetrck.h"

#include "iparamb2.h"
#include "iparamm2.h"
#include "simpspl.h"
#if MAX_RELEASE == 3000
#include "NiMAX30ExtraTypes.h"
#elif MAX_RELEASE == 3100
#include "NiMAX31ExtraTypes.h"
#elif MAX_RELEASE == 4000
#include "ISkin.h"
#include "NiMAX40ExtraTypes.h"
#elif MAX_RELEASE == 4200
#include "ISkin.h"
#include "NiMAX40ExtraTypes.h"
#elif MAX_RELEASE == 5100
#include "ISkin.h"
#include "NiMAX50ExtraTypes.h"
#elif MAX_RELEASE == 6000
#include "ISkin.h"
#include "NiMAX60ExtraTypes.h"
#elif MAX_RELEASE == 6900 || MAX_RELEASE == 7000
#include "ISkin.h"
#include "NiMAX70ExtraTypes.h"
#elif MAX_RELEASE == 8000
#include "ISkin.h"
#include "NiMAX80ExtraTypes.h"
#else
#error "Unknown MAX Version!!!"
#endif

#ifndef NO_CSTUDIO
#include "phyexp.h"
#endif

// Re-enable "for" scope conformance option
#if _MSC_VER >= 1300 //VC7.0
    #pragma conform(forScope, pop, f)
#endif //#if _MSC_VER >= 1300 

// Reinclude assert header to override assert definition from MAX headers
// (which asserts even in Release mode).
#ifdef NI_OLD_STYLE_HEADERS
#include "assert.h"
#else
#include "cassert"
#endif

#endif

