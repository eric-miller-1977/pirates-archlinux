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

#ifndef NIUNIVERSALTYPES_H
#define NIUNIVERSALTYPES_H

#include <NiOS.h>
#include <NiRTLib.h>

typedef void* NiWindowRef;
typedef void* NiStatusWindowRef;
typedef void* NiContextRef;
typedef void* NiInstanceRef;
typedef void* NiAcceleratorRef;
typedef struct 
{
    NiWindowRef    hWnd;
    unsigned int   uiMsg;
    unsigned short wParam;
    long   lParam;
} NiEventRecord, *NiEventRef;
typedef void* NiCreateStructRef;

#endif // NIUNIVERSALTYPES_H
