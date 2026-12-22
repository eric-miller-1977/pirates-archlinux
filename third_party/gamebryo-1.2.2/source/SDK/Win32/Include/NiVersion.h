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

#ifndef NIVERSION_H
#define NIVERSION_H

// GAMEBRYO VERSION NUMBERS (to be changed by NDL Developers only)
#define GAMEBRYO_MAJOR_VERSION 1
#define GAMEBRYO_MINOR_VERSION 2
#define GAMEBRYO_PATCH_VERSION 2
#define GAMEBRYO_BUILD_VERSION 0

#define GAMEBRYO_SDK_VERSION \
    (GAMEBRYO_MAJOR_VERSION << 24) | (GAMEBRYO_MINOR_VERSION << 16) | \
    (GAMEBRYO_PATCH_VERSION << 8) | (GAMEBRYO_BUILD_VERSION << 0) | 

// This value represents the date of the current NDL-provided build
#define GAMEBRYO_BUILD_DATE_DAY 08
#define GAMEBRYO_BUILD_DATE_MONTH 06
#define GAMEBRYO_BUILD_DATE_YEAR 2005
#define GAMEBRYO_BUILD_DATE \
    (GAMEBRYO_BUILD_YEAR << 16) + (GAMEBRYO_BUILD_MONTH << 8) + \
    (GAMEBRYO_BUILD_DAY)

// Need the extra level of indirection so the values of the macros are
// concatenated, not the names.
#define VERSIONCONCAT(A, B) A##B
#define CONCAT(A, B) VERSIONCONCAT(A, B)

// NIF VERSION NUMBERS (also to be changed by NDL Developers only)
#define NIF_MAJOR_VERSION CONCAT(GAMEBRYO_MAJOR_VERSION, 0)
#define NIF_MINOR_VERSION GAMEBRYO_MINOR_VERSION
#define NIF_PATCH_VERSION 0
#define NIF_INTERNAL_VERSION 0

// Without the extra level of macro indirection, GAMEBRYO_*_VERSION_STRING 
// would end up containing the names of the *_VERSION macros instead of their
// values.
#define NI_STR2(A) #A
#define NI_STR(B) NI_STR2(B)

#define GAMEBRYO_SDK_VERSION_STRING \
    NI_STR(GAMEBRYO_MAJOR_VERSION) "." NI_STR(GAMEBRYO_MINOR_VERSION) "." \
    NI_STR(GAMEBRYO_PATCH_VERSION) "." NI_STR(GAMEBRYO_BUILD_VERSION)

#define GAMEBRYO_NIF_VERSION_STRING \
    NI_STR(NIF_MAJOR_VERSION) "." NI_STR(NIF_MINOR_VERSION) "." \
    NI_STR(NIF_PATCH_VERSION) "." NI_STR(NIF_INTERNAL_VERSION)

#define GAMEBRYO_MODULE_VERSION_STRING(module) \
    #module" Gamebryo Version "GAMEBRYO_SDK_VERSION_STRING

#define GAMEBRYO_BUILD_DATE_STRING \
    NI_STR(GAMEBRYO_BUILD_DATE_MONTH) "-" \
    NI_STR(GAMEBRYO_BUILD_DATE_DAY) "-" \
    NI_STR(GAMEBRYO_BUILD_DATE_YEAR)
#endif

