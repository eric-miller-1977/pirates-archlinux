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

#ifndef NIPS2DVPASM_H
#define NIPS2DVPASM_H

// The size variables here don't have to be exactly equal to the size of
// the corresponding block of code. They need to be greater than or equal
// to the size of the code. The exception is the preamble size, which must be
// exact. Assertions in NiPS2Render::MpgAssert insure the sizes defined here 
// are OK.

#define EMIT_ADDR               0
#define EMIT_SIZE               22
#define MOVEALPHA_ADDR          (EMIT_ADDR + EMIT_SIZE)
#define MOVEALPHA_SIZE          20
#define AMB_ADDR                (MOVEALPHA_ADDR + MOVEALPHA_SIZE)
#define AMB_SIZE                20
#define INFFAST_ADDR            (AMB_ADDR + AMB_SIZE)
#define INFFAST_SIZE            70
#define INF_ADDR                (INFFAST_ADDR + INFFAST_SIZE)
#define INF_SIZE                40
#define PNTFAST_ADDR            (INF_ADDR + INF_SIZE)
#define PNTFAST_SIZE            50
#define PNT_ADDR                (PNTFAST_ADDR + PNTFAST_SIZE)
#define PNT_SIZE                75
#define SPOTFAST_ADDR           (PNT_ADDR + PNT_SIZE)
#define SPOTFAST_SIZE           85
#define SPOT_ADDR               (SPOTFAST_ADDR + SPOTFAST_SIZE)
#define SPOT_SIZE               85

#define FOGLIN_ADDR             (SPOT_ADDR + SPOT_SIZE)
#define FOGLIN_SIZE             35
#define FOGSQUARE_ADDR          (FOGLIN_ADDR + FOGLIN_SIZE)
#define FOGSQUARE_SIZE          35

#define PROJECT3_ADDR           (FOGSQUARE_ADDR + FOGSQUARE_SIZE)
#define PROJECT3_SIZE           40
#define PROJECT2_ADDR           (PROJECT3_ADDR + PROJECT3_SIZE)
#define PROJECT2_SIZE           40
#define PROJECT3FOG_ADDR        (PROJECT2_ADDR + PROJECT2_SIZE)
#define PROJECT3FOG_SIZE        55
#define PROJECT3DYNTEX_ADDR     (PROJECT3FOG_ADDR + PROJECT3FOG_SIZE)
#define PROJECT3DYNTEX_SIZE     40
#define PROJECT3TEXVERT_ADDR    (PROJECT3DYNTEX_ADDR + PROJECT3DYNTEX_SIZE)
#define PROJECT3TEXVERT_SIZE    40

#define SKINVERT_ADDR           (PROJECT3TEXVERT_ADDR + PROJECT3TEXVERT_SIZE)
#define SKINVERT_SIZE           50
#define SKINVERTNORM_ADDR       (SKINVERT_ADDR + SKINVERT_SIZE)
#define SKINVERTNORM_SIZE       50

#define TEXTRANSVERT_ADDR       (SKINVERTNORM_ADDR + SKINVERTNORM_SIZE)
#define TEXTRANSVERT_SIZE       25

#define TEXTRANSTEX_ADDR        (TEXTRANSVERT_ADDR + TEXTRANSVERT_SIZE)
#define TEXTRANSTEX_SIZE        25

#define SPHEREMAP_ADDR          (TEXTRANSTEX_ADDR + TEXTRANSTEX_SIZE)
#define SPHEREMAP_SIZE          80

#define UNCOMPRESSCOLOR_ADDR    (SPHEREMAP_ADDR + SPHEREMAP_SIZE)
#define UNCOMPRESSCOLOR_SIZE    20

#define UNCOMPRESSNORMAL_ADDR   (UNCOMPRESSCOLOR_ADDR + UNCOMPRESSCOLOR_SIZE)
#define UNCOMPRESSNORMAL_SIZE   20

#define UNCOMPRESSTEX_ADDR      (UNCOMPRESSNORMAL_ADDR + UNCOMPRESSNORMAL_SIZE)
#define UNCOMPRESSTEX_SIZE      20

#define UNCOMPRESSWEIGHT_ADDR   (UNCOMPRESSTEX_ADDR + UNCOMPRESSTEX_SIZE)
#define UNCOMPRESSWEIGHT_SIZE   20

#define PARTICLE_ADDR           (UNCOMPRESSWEIGHT_ADDR + UNCOMPRESSWEIGHT_SIZE)
#define PARTICLE_SIZE           120

#define LINES_ADDR              (PARTICLE_ADDR + PARTICLE_SIZE)
#define LINES_SIZE              100

#define CLIP_ADDR               (LINES_ADDR + LINES_SIZE)
#define CLIP_SIZE               400

#define PREAMBLE_ADDR           (CLIP_ADDR + CLIP_SIZE)
#define PREAMBLE_SIZE           8

#define CONTROL_ADDR            (PREAMBLE_ADDR + PREAMBLE_SIZE)

#define CLIP_BUFFER_SIZE 75

#endif // NIPS2DVPASM_H
