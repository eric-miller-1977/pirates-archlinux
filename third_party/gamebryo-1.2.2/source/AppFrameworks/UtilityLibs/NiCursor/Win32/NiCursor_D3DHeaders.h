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

#ifndef NICURSOR_D3DHEADERS_H
#define NICURSOR_D3DHEADERS_H

// Only one of these can be defined!
//#define _DX8
#define _DX9

#if defined(_USRDLL)
    #if defined(_DX9)
        #define NIDX9RENDERER_IMPORT
    #elif defined(_DX8)
        #define NIDX8RENDERER_IMPORT
    #endif  //
#endif  //#if defined(_USRDLL)

#include <NiD3DRendererHeaders.h>

#endif  //#ifndef NICURSOR_D3DHEADERS_H
