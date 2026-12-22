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

#ifndef SHADERFORMATCOMPATIBILITY_H
#define SHADERFORMATCOMPATIBILITY_H

#if defined(WIN32) && !defined(_XBOX)
#include <NiDirectXVersion.h>
#endif //#if defined(WIN32) && !defined(_XBOX)

#if defined(_DX8)
    #define _NI_ASM_SHADER_PROGRAM_FORMAT
    #define _NI_CG_SHADER_PROGRAM_FORMAT
#elif defined(_DX9)
    #define _NI_ASM_SHADER_PROGRAM_FORMAT
    #define _NI_CG_SHADER_PROGRAM_FORMAT
    #define _NI_HLSL_SHADER_PROGRAM_FORMAT
    #define _NI_FX_SHADER_FORMAT
#elif defined(_XBOX)
    #define _NI_ASM_SHADER_PROGRAM_FORMAT
#endif

// Comment this line to compile with Cg support
#undef _NI_CG_SHADER_PROGRAM_FORMAT

#endif  //#ifndef SHADERFORMATCOMPATIBILITY_H
