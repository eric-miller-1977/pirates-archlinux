/* A Bison parser, made by GNU Bison 1.875.  */

/* Skeleton parser for Yacc-like parsing with Bison,
   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */

/* As a special exception, when this file is copied by Bison into a
   Bison output file, you may use that output file without restriction.
   This special exception was added by the Free Software Foundation
   in version 1.24 of Bison.  */

/* Written by Richard Stallman by simplifying the original so called
   ``semantic'' parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0

/* If NAME_PREFIX is specified substitute the variables and functions
   names.  */
#define yyparse NSFParserparse
#define yylex   NSFParserlex
#define yyerror NSFParsererror
#define yylval  NSFParserlval
#define yychar  NSFParserchar
#define yydebug NSFParserdebug
#define yynerrs NSFParsernerrs


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     EOLN = 258,
     PATH = 259,
     L_ACCOLADE = 260,
     R_ACCOLADE = 261,
     L_PARENTHESE = 262,
     R_PARENTHESE = 263,
     L_BRACKET = 264,
     R_BRACKET = 265,
     L_ANGLEBRACKET = 266,
     R_ANGLEBRACKET = 267,
     OR = 268,
     ASSIGN = 269,
     COMMA = 270,
     UNDERSCORE = 271,
     ASTERIK = 272,
     FORWARDSLASH = 273,
     PLUS = 274,
     MINUS = 275,
     N_HEX = 276,
     N_FLOAT = 277,
     N_INT = 278,
     N_STRING = 279,
     N_QUOTE = 280,
     N_BOOL = 281,
     N_VERSION = 282,
     NSFSHADER = 283,
     ARTIST = 284,
     HIDDEN = 285,
     SAVE = 286,
     ATTRIBUTES = 287,
     GLOBALATTRIBUTES = 288,
     ATTRIB = 289,
     ATTRIB_BOOL = 290,
     ATTRIB_STRING = 291,
     ATTRIB_UINT = 292,
     ATTRIB_FLOAT = 293,
     ATTRIB_POINT2 = 294,
     ATTRIB_POINT3 = 295,
     ATTRIB_POINT4 = 296,
     ATTRIB_MATRIX3 = 297,
     ATTRIB_TRANSFORM = 298,
     ATTRIB_COLOR = 299,
     ATTRIB_TEXTURE = 300,
     PACKINGDEF = 301,
     PD_STREAM = 302,
     PD_FIXEDFUNCTION = 303,
     PDP_POSITION = 304,
     PDP_BLENDWEIGHTS = 305,
     PDP_BLENDINDICES = 306,
     PDP_NORMAL = 307,
     PDP_POINTSIZE = 308,
     PDP_COLOR = 309,
     PDP_COLOR2 = 310,
     PDP_TEXCOORD0 = 311,
     PDP_TEXCOORD1 = 312,
     PDP_TEXCOORD2 = 313,
     PDP_TEXCOORD3 = 314,
     PDP_TEXCOORD4 = 315,
     PDP_TEXCOORD5 = 316,
     PDP_TEXCOORD6 = 317,
     PDP_TEXCOORD7 = 318,
     PDP_POSITION2 = 319,
     PDP_NORMAL2 = 320,
     PDP_TANGENT = 321,
     PDP_BINORMAL = 322,
     PDP_EXTRADATA = 323,
     PDT_FLOAT1 = 324,
     PDT_FLOAT2 = 325,
     PDT_FLOAT3 = 326,
     PDT_FLOAT4 = 327,
     PDT_UBYTECOLOR = 328,
     PDT_SHORT1 = 329,
     PDT_SHORT2 = 330,
     PDT_SHORT3 = 331,
     PDT_SHORT4 = 332,
     PDT_UBYTE4 = 333,
     PDT_NORMSHORT1 = 334,
     PDT_NORMSHORT2 = 335,
     PDT_NORMSHORT3 = 336,
     PDT_NORMSHORT4 = 337,
     PDT_NORMPACKED3 = 338,
     PDT_PBYTE1 = 339,
     PDT_PBYTE2 = 340,
     PDT_PBYTE3 = 341,
     PDT_PBYTE4 = 342,
     PDT_FLOAT2H = 343,
     PDT_NORMUBYTE4 = 344,
     PDT_NORMUSHORT2 = 345,
     PDT_NORMUSHORT4 = 346,
     PDT_UDEC3 = 347,
     PDT_NORMDEC3 = 348,
     PDT_FLOAT16_2 = 349,
     PDT_FLOAT16_4 = 350,
     PDTESS_DEFAULT = 351,
     PDTESS_PARTIALU = 352,
     PDTESS_PARTIALV = 353,
     PDTESS_CROSSUV = 354,
     PDTESS_UV = 355,
     PDTESS_LOOKUP = 356,
     PDTESS_LOOKUPPRESAMPLED = 357,
     PDU_POSITION = 358,
     PDU_BLENDWEIGHT = 359,
     PDU_BLENDINDICES = 360,
     PDU_NORMAL = 361,
     PDU_PSIZE = 362,
     PDU_TEXCOORD = 363,
     PDU_TANGENT = 364,
     PDU_BINORMAL = 365,
     PDU_TESSFACTOR = 366,
     PDU_POSITIONT = 367,
     PDU_COLOR = 368,
     PDU_FOG = 369,
     PDU_DEPTH = 370,
     PDU_SAMPLE = 371,
     RENDERSTATES = 372,
     CMDEFINED = 373,
     CMATTRIBUTE = 374,
     CMCONSTANT = 375,
     CMGLOBAL = 376,
     CMOPERATOR = 377,
     VSCONSTANTMAP = 378,
     VSPROGRAM = 379,
     PSCONSTANTMAP = 380,
     PSPROGRAM = 381,
     PROGRAM = 382,
     ENTRYPOINT = 383,
     SHADERTARGET = 384,
     SOFTWAREVP = 385,
     BONEMATRIX3 = 386,
     BONEMATRIX4 = 387,
     SKINBONEMATRIX3 = 388,
     SKINBONEMATRIX4 = 389,
     REQUIREMENTS = 390,
     VSVERSION = 391,
     PSVERSION = 392,
     USERVERSION = 393,
     PLATFORM = 394,
     BONESPERPARTITION = 395,
     BINORMALTANGENTMETHOD = 396,
     NBTMETHOD_NONE = 397,
     NBTMETHOD_NI = 398,
     NBTMETHOD_MAX = 399,
     NBTMETHOD_ATI = 400,
     USERDEFINEDDATA = 401,
     IMPLEMENTATION = 402,
     CLASSNAME = 403,
     PASS = 404,
     STAGE = 405,
     TSS_TEXTURE = 406,
     TSS_COLOROP = 407,
     TSS_COLORARG0 = 408,
     TSS_COLORARG1 = 409,
     TSS_COLORARG2 = 410,
     TSS_ALPHAOP = 411,
     TSS_ALPHAARG0 = 412,
     TSS_ALPHAARG1 = 413,
     TSS_ALPHAARG2 = 414,
     TSS_RESULTARG = 415,
     TSS_CONSTANT = 416,
     TSS_BUMPENVMAT00 = 417,
     TSS_BUMPENVMAT01 = 418,
     TSS_BUMPENVMAT10 = 419,
     TSS_BUMPENVMAT11 = 420,
     TSS_BUMPENVLSCALE = 421,
     TSS_BUMPENVLOFFSET = 422,
     TSS_TEXCOORDINDEX = 423,
     TSS_TEXTURETRANSFORMFLAGS = 424,
     TSS_TEXTRANSMATRIX = 425,
     TTFF_DISABLE = 426,
     TTFF_COUNT1 = 427,
     TTFF_COUNT2 = 428,
     TTFF_COUNT3 = 429,
     TTFF_COUNT4 = 430,
     TTFF_PROJECTED = 431,
     PROJECTED = 432,
     USEMAPINDEX = 433,
     INVERSE = 434,
     TRANSPOSE = 435,
     TTSRC_GLOBAL = 436,
     TTSRC_CONSTANT = 437,
     TT_WORLD_PARALLEL = 438,
     TT_WORLD_PERSPECTIVE = 439,
     TT_WORLD_SPHERE_MAP = 440,
     TT_CAMERA_SPHERE_MAP = 441,
     TT_SPECULAR_CUBE_MAP = 442,
     TT_DIFFUSE_CUBE_MAP = 443,
     TCI_PASSTHRU = 444,
     TCI_CAMERASPACENORMAL = 445,
     TCI_CAMERASPACEPOSITION = 446,
     TCI_CAMERASPACEREFLECT = 447,
     TCI_SPHEREMAP = 448,
     TOP_DISABLE = 449,
     TOP_SELECTARG1 = 450,
     TOP_SELECTARG2 = 451,
     TOP_MODULATE = 452,
     TOP_MODULATE2X = 453,
     TOP_MODULATE4X = 454,
     TOP_ADD = 455,
     TOP_ADDSIGNED = 456,
     TOP_ADDSIGNED2X = 457,
     TOP_SUBTRACT = 458,
     TOP_ADDSMOOTH = 459,
     TOP_BLENDDIFFUSEALPHA = 460,
     TOP_BLENDTEXTUREALPHA = 461,
     TOP_BLENDFACTORALPHA = 462,
     TOP_BLENDTEXTUREALPHAPM = 463,
     TOP_BLENDCURRENTALPHA = 464,
     TOP_PREMODULATE = 465,
     TOP_MODULATEALPHA_ADDCOLOR = 466,
     TOP_MODULATECOLOR_ADDALPHA = 467,
     TOP_MODULATEINVALPHA_ADDCOLOR = 468,
     TOP_MODULATEINVCOLOR_ADDALPHA = 469,
     TOP_BUMPENVMAP = 470,
     TOP_BUMPENVMAPLUMINANCE = 471,
     TOP_DOTPRODUCT3 = 472,
     TOP_MULTIPLYADD = 473,
     TOP_LERP = 474,
     TA_CURRENT = 475,
     TA_DIFFUSE = 476,
     TA_SELECTMASK = 477,
     TA_SPECULAR = 478,
     TA_TEMP = 479,
     TA_TEXTURE = 480,
     TA_TFACTOR = 481,
     TA_ALPHAREPLICATE = 482,
     TA_COMPLEMENT = 483,
     NTM_BASE = 484,
     NTM_DARK = 485,
     NTM_DETAIL = 486,
     NTM_GLOSS = 487,
     NTM_GLOW = 488,
     NTM_BUMP = 489,
     NTM_DECAL = 490,
     SAMPLER = 491,
     TSAMP_ADDRESSU = 492,
     TSAMP_ADDRESSV = 493,
     TSAMP_ADDRESSW = 494,
     TSAMP_BORDERCOLOR = 495,
     TSAMP_MAGFILTER = 496,
     TSAMP_MINFILTER = 497,
     TSAMP_MIPFILTER = 498,
     TSAMP_MIPMAPLODBIAS = 499,
     TSAMP_MAXMIPLEVEL = 500,
     TSAMP_MAXANISOTROPY = 501,
     TSAMP_SRGBTEXTURE = 502,
     TSAMP_ELEMENTINDEX = 503,
     TSAMP_DMAPOFFSET = 504,
     TSAMP_ALPHAKILL = 505,
     TSAMP_COLORKEYOP = 506,
     TSAMP_COLORSIGN = 507,
     TSAMP_COLORKEYCOLOR = 508,
     TADDR_WRAP = 509,
     TADDR_MIRROR = 510,
     TADDR_CLAMP = 511,
     TADDR_BORDER = 512,
     TADDR_MIRRORONCE = 513,
     TADDR_CLAMPTOEDGE = 514,
     TEXF_NONE = 515,
     TEXF_POINT = 516,
     TEXF_LINEAR = 517,
     TEXF_ANISOTROPIC = 518,
     TEXF_PYRAMIDALQUAD = 519,
     TEXF_GAUSSIANQUAD = 520,
     TEXF_QUINCUNX = 521,
     TEXF_FLATCUBIC = 522,
     TEXF_GAUSSIANCUBIC = 523,
     DTEXF_MAX = 524,
     TAK_DISABLE = 525,
     TAK_ENABLE = 526,
     TCKOP_DISABLE = 527,
     TCKOP_ALPHA = 528,
     TCKOP_RGBA = 529,
     TCKOP_KILL = 530
   };
#endif
#define EOLN 258
#define PATH 259
#define L_ACCOLADE 260
#define R_ACCOLADE 261
#define L_PARENTHESE 262
#define R_PARENTHESE 263
#define L_BRACKET 264
#define R_BRACKET 265
#define L_ANGLEBRACKET 266
#define R_ANGLEBRACKET 267
#define OR 268
#define ASSIGN 269
#define COMMA 270
#define UNDERSCORE 271
#define ASTERIK 272
#define FORWARDSLASH 273
#define PLUS 274
#define MINUS 275
#define N_HEX 276
#define N_FLOAT 277
#define N_INT 278
#define N_STRING 279
#define N_QUOTE 280
#define N_BOOL 281
#define N_VERSION 282
#define NSFSHADER 283
#define ARTIST 284
#define HIDDEN 285
#define SAVE 286
#define ATTRIBUTES 287
#define GLOBALATTRIBUTES 288
#define ATTRIB 289
#define ATTRIB_BOOL 290
#define ATTRIB_STRING 291
#define ATTRIB_UINT 292
#define ATTRIB_FLOAT 293
#define ATTRIB_POINT2 294
#define ATTRIB_POINT3 295
#define ATTRIB_POINT4 296
#define ATTRIB_MATRIX3 297
#define ATTRIB_TRANSFORM 298
#define ATTRIB_COLOR 299
#define ATTRIB_TEXTURE 300
#define PACKINGDEF 301
#define PD_STREAM 302
#define PD_FIXEDFUNCTION 303
#define PDP_POSITION 304
#define PDP_BLENDWEIGHTS 305
#define PDP_BLENDINDICES 306
#define PDP_NORMAL 307
#define PDP_POINTSIZE 308
#define PDP_COLOR 309
#define PDP_COLOR2 310
#define PDP_TEXCOORD0 311
#define PDP_TEXCOORD1 312
#define PDP_TEXCOORD2 313
#define PDP_TEXCOORD3 314
#define PDP_TEXCOORD4 315
#define PDP_TEXCOORD5 316
#define PDP_TEXCOORD6 317
#define PDP_TEXCOORD7 318
#define PDP_POSITION2 319
#define PDP_NORMAL2 320
#define PDP_TANGENT 321
#define PDP_BINORMAL 322
#define PDP_EXTRADATA 323
#define PDT_FLOAT1 324
#define PDT_FLOAT2 325
#define PDT_FLOAT3 326
#define PDT_FLOAT4 327
#define PDT_UBYTECOLOR 328
#define PDT_SHORT1 329
#define PDT_SHORT2 330
#define PDT_SHORT3 331
#define PDT_SHORT4 332
#define PDT_UBYTE4 333
#define PDT_NORMSHORT1 334
#define PDT_NORMSHORT2 335
#define PDT_NORMSHORT3 336
#define PDT_NORMSHORT4 337
#define PDT_NORMPACKED3 338
#define PDT_PBYTE1 339
#define PDT_PBYTE2 340
#define PDT_PBYTE3 341
#define PDT_PBYTE4 342
#define PDT_FLOAT2H 343
#define PDT_NORMUBYTE4 344
#define PDT_NORMUSHORT2 345
#define PDT_NORMUSHORT4 346
#define PDT_UDEC3 347
#define PDT_NORMDEC3 348
#define PDT_FLOAT16_2 349
#define PDT_FLOAT16_4 350
#define PDTESS_DEFAULT 351
#define PDTESS_PARTIALU 352
#define PDTESS_PARTIALV 353
#define PDTESS_CROSSUV 354
#define PDTESS_UV 355
#define PDTESS_LOOKUP 356
#define PDTESS_LOOKUPPRESAMPLED 357
#define PDU_POSITION 358
#define PDU_BLENDWEIGHT 359
#define PDU_BLENDINDICES 360
#define PDU_NORMAL 361
#define PDU_PSIZE 362
#define PDU_TEXCOORD 363
#define PDU_TANGENT 364
#define PDU_BINORMAL 365
#define PDU_TESSFACTOR 366
#define PDU_POSITIONT 367
#define PDU_COLOR 368
#define PDU_FOG 369
#define PDU_DEPTH 370
#define PDU_SAMPLE 371
#define RENDERSTATES 372
#define CMDEFINED 373
#define CMATTRIBUTE 374
#define CMCONSTANT 375
#define CMGLOBAL 376
#define CMOPERATOR 377
#define VSCONSTANTMAP 378
#define VSPROGRAM 379
#define PSCONSTANTMAP 380
#define PSPROGRAM 381
#define PROGRAM 382
#define ENTRYPOINT 383
#define SHADERTARGET 384
#define SOFTWAREVP 385
#define BONEMATRIX3 386
#define BONEMATRIX4 387
#define SKINBONEMATRIX3 388
#define SKINBONEMATRIX4 389
#define REQUIREMENTS 390
#define VSVERSION 391
#define PSVERSION 392
#define USERVERSION 393
#define PLATFORM 394
#define BONESPERPARTITION 395
#define BINORMALTANGENTMETHOD 396
#define NBTMETHOD_NONE 397
#define NBTMETHOD_NI 398
#define NBTMETHOD_MAX 399
#define NBTMETHOD_ATI 400
#define USERDEFINEDDATA 401
#define IMPLEMENTATION 402
#define CLASSNAME 403
#define PASS 404
#define STAGE 405
#define TSS_TEXTURE 406
#define TSS_COLOROP 407
#define TSS_COLORARG0 408
#define TSS_COLORARG1 409
#define TSS_COLORARG2 410
#define TSS_ALPHAOP 411
#define TSS_ALPHAARG0 412
#define TSS_ALPHAARG1 413
#define TSS_ALPHAARG2 414
#define TSS_RESULTARG 415
#define TSS_CONSTANT 416
#define TSS_BUMPENVMAT00 417
#define TSS_BUMPENVMAT01 418
#define TSS_BUMPENVMAT10 419
#define TSS_BUMPENVMAT11 420
#define TSS_BUMPENVLSCALE 421
#define TSS_BUMPENVLOFFSET 422
#define TSS_TEXCOORDINDEX 423
#define TSS_TEXTURETRANSFORMFLAGS 424
#define TSS_TEXTRANSMATRIX 425
#define TTFF_DISABLE 426
#define TTFF_COUNT1 427
#define TTFF_COUNT2 428
#define TTFF_COUNT3 429
#define TTFF_COUNT4 430
#define TTFF_PROJECTED 431
#define PROJECTED 432
#define USEMAPINDEX 433
#define INVERSE 434
#define TRANSPOSE 435
#define TTSRC_GLOBAL 436
#define TTSRC_CONSTANT 437
#define TT_WORLD_PARALLEL 438
#define TT_WORLD_PERSPECTIVE 439
#define TT_WORLD_SPHERE_MAP 440
#define TT_CAMERA_SPHERE_MAP 441
#define TT_SPECULAR_CUBE_MAP 442
#define TT_DIFFUSE_CUBE_MAP 443
#define TCI_PASSTHRU 444
#define TCI_CAMERASPACENORMAL 445
#define TCI_CAMERASPACEPOSITION 446
#define TCI_CAMERASPACEREFLECT 447
#define TCI_SPHEREMAP 448
#define TOP_DISABLE 449
#define TOP_SELECTARG1 450
#define TOP_SELECTARG2 451
#define TOP_MODULATE 452
#define TOP_MODULATE2X 453
#define TOP_MODULATE4X 454
#define TOP_ADD 455
#define TOP_ADDSIGNED 456
#define TOP_ADDSIGNED2X 457
#define TOP_SUBTRACT 458
#define TOP_ADDSMOOTH 459
#define TOP_BLENDDIFFUSEALPHA 460
#define TOP_BLENDTEXTUREALPHA 461
#define TOP_BLENDFACTORALPHA 462
#define TOP_BLENDTEXTUREALPHAPM 463
#define TOP_BLENDCURRENTALPHA 464
#define TOP_PREMODULATE 465
#define TOP_MODULATEALPHA_ADDCOLOR 466
#define TOP_MODULATECOLOR_ADDALPHA 467
#define TOP_MODULATEINVALPHA_ADDCOLOR 468
#define TOP_MODULATEINVCOLOR_ADDALPHA 469
#define TOP_BUMPENVMAP 470
#define TOP_BUMPENVMAPLUMINANCE 471
#define TOP_DOTPRODUCT3 472
#define TOP_MULTIPLYADD 473
#define TOP_LERP 474
#define TA_CURRENT 475
#define TA_DIFFUSE 476
#define TA_SELECTMASK 477
#define TA_SPECULAR 478
#define TA_TEMP 479
#define TA_TEXTURE 480
#define TA_TFACTOR 481
#define TA_ALPHAREPLICATE 482
#define TA_COMPLEMENT 483
#define NTM_BASE 484
#define NTM_DARK 485
#define NTM_DETAIL 486
#define NTM_GLOSS 487
#define NTM_GLOW 488
#define NTM_BUMP 489
#define NTM_DECAL 490
#define SAMPLER 491
#define TSAMP_ADDRESSU 492
#define TSAMP_ADDRESSV 493
#define TSAMP_ADDRESSW 494
#define TSAMP_BORDERCOLOR 495
#define TSAMP_MAGFILTER 496
#define TSAMP_MINFILTER 497
#define TSAMP_MIPFILTER 498
#define TSAMP_MIPMAPLODBIAS 499
#define TSAMP_MAXMIPLEVEL 500
#define TSAMP_MAXANISOTROPY 501
#define TSAMP_SRGBTEXTURE 502
#define TSAMP_ELEMENTINDEX 503
#define TSAMP_DMAPOFFSET 504
#define TSAMP_ALPHAKILL 505
#define TSAMP_COLORKEYOP 506
#define TSAMP_COLORSIGN 507
#define TSAMP_COLORKEYCOLOR 508
#define TADDR_WRAP 509
#define TADDR_MIRROR 510
#define TADDR_CLAMP 511
#define TADDR_BORDER 512
#define TADDR_MIRRORONCE 513
#define TADDR_CLAMPTOEDGE 514
#define TEXF_NONE 515
#define TEXF_POINT 516
#define TEXF_LINEAR 517
#define TEXF_ANISOTROPIC 518
#define TEXF_PYRAMIDALQUAD 519
#define TEXF_GAUSSIANQUAD 520
#define TEXF_QUINCUNX 521
#define TEXF_FLATCUBIC 522
#define TEXF_GAUSSIANCUBIC 523
#define DTEXF_MAX 524
#define TAK_DISABLE 525
#define TAK_ENABLE 526
#define TCKOP_DISABLE 527
#define TCKOP_ALPHA 528
#define TCKOP_RGBA 529
#define TCKOP_KILL 530




/* Copy the first part of user declarations.  */
#line 1 "NSFGrammar.y"

#if defined(_XBOX)
    #include <xtl.h>
#else   //#if defined(_XBOX)
    #include "windows.h"
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <math.h>
    #include <malloc.h>
#endif  //#if defined(_XBOX)
    #include "NSFTextFile.h"
    #include "NSFParsedShader.h"

    #include <NiD3DDefines.h>
    #include <NiD3DShaderFactory.h>
    
    #include <NSBStateGroup.h>
    #include <NSBRenderStates.h>
    #include <NSBStageAndSamplerStates.h>

    #include <NSBShader.h>
    #include <NSBAttributeTable.h>
    #include <NSBPackingDef.h>
    #include <NSBImplementation.h>
    #include <NSBStateGroup.h>
    #include <NSBConstantMap.h>
    #include <NSBPass.h>
    #include <NSBTextureStage.h>
    
    #include <NSBUserDefinedDataSet.h>
    
    #include <NiD3DUtils.h>
    #include <NiD3DTextureStage.h>
    
    void NSFParsererror2 (char *s);
    void NSFParsererror  (char *s);
    int  yylex    (void);

    NSFTextFile* g_pkFile = 0;
    
    extern int NSFParserGetLineNumber();

//    #define _ENABLE_DEBUG_STRING_OUT_
    char g_szDSO[1024];
    bool g_bFirstDSOFileAccess = true;
    int g_iDSOIndent = 0;
    FILE* g_pfDSOFile = 0;
    void DebugStringOut(char* pszOut, bool bIndent = true);

    #define YYDEBUG                 1
    #define NSFParsererror_VERBOSE  1
    #define YYERROR_VERBOSE         1

    #define ERR_INVALID_ENUM    "Invalid enumerant"
    #define ERR_INVALID_COMMAND "Invalid command in block"

    // NDL
    #define FLOAT_ARRAY_SIZE        64

    unsigned int    g_uiFloatValues;
    float           g_afValues[FLOAT_ARRAY_SIZE];
    
    unsigned int ResetFloatValueArray(void);
    unsigned int AddFloatToValueArray(float fValue);
    
    void ResetFloatRangeArrays(void);
    unsigned int AddFloatToLowArray(float fValue);
    unsigned int AddFloatToHighArray(float fValue);
    
    // Ranges
    bool g_bRanged;
    unsigned int g_uiLow, g_uiHigh;
    unsigned int g_uiLowFloatValues;
    float g_afLowValues[FLOAT_ARRAY_SIZE];
    unsigned int g_uiHighFloatValues;
    float g_afHighValues[FLOAT_ARRAY_SIZE];
    
    typedef enum
    {
        CONSTMAP_VERTEX = 0,
        CONSTMAP_PIXEL
    } NiConstantMapMode;
    
    NiConstantMapMode g_eConstMapMode;
    unsigned int g_uiCurrentPlatforms;
    bool g_bConstantMapPlatformBlock = false;
    
    unsigned int DecodeAttribTypeString(char* pszAttribType);
    unsigned int DecodePlatformString(char* pszPlatform);
    bool AddGlobalAttributeToConstantMap(char* pszName, 
        unsigned int uiRegisterStart, unsigned int uiRegisterCount);
    bool SetupOperatorEntry(char* pszName, int iRegStart, int iRegCount, 
        char* pszEntry1, int iOperation, char* pszEntry2, bool bInverse, 
        bool bTranspose);
    NiShaderAttributeDesc::AttributeType DetermineOperatorResult(
        int iOperation, NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultMultiply(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultDivide(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultAdd(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultSubtract(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);

    NiTPointerList<NSFParsedShader*> g_kParsedShaderList;
    NSFParsedShader* g_pkCurrShader = 0;

    // Binary Shader
    NSBShader* g_pkCurrNSBShader = 0;
    // Attribute Table
    bool g_bGlobalAttributes = false;
    NSBAttributeTable* g_pkCurrAttribTable = 0;
    // Packing Definition
    unsigned int g_uiCurrPDStream = 0;    
    bool g_bCurrPDFixedFunction = false;
    NSBPackingDef* g_pkCurrPackingDef = 0;
    // Requirements
    NSBRequirements* g_pkCurrRequirements = 0;
    // Implementation
    unsigned int g_uiCurrImplementation = 0;
    NSBImplementation* g_pkCurrImplementation = 0;
    // RenderState Group
    NSBStateGroup* g_pkCurrRSGroup = 0;
    // ConstantMap
    NSBConstantMap* g_pkCurrConstantMap = 0;
    // Pass
    unsigned int g_uiCurrPassIndex = 0;
    NSBPass* g_pkCurrPass = 0;
    // TextureStage
    NSBTextureStage* g_pkCurrTextureStage = 0;

    unsigned int g_uiCurrStateState = 0;
    unsigned int g_uiCurrStateValue = 0;    

    NSBUserDefinedDataSet* g_pkCurrUDDataSet = 0;
    NSBUserDefinedDataBlock* g_pkCurrUDDataBlock = 0;
    


/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

#if ! defined (YYSTYPE) && ! defined (YYSTYPE_IS_DECLARED)
#line 148 "NSFGrammar.y"
typedef union YYSTYPE {
    float fval;
    int   ival;
    char* sval;
    unsigned int uival;
    unsigned long  dword;
    unsigned short word;
    unsigned char  byte;
    bool bval;
    unsigned int vers;
} YYSTYPE;
/* Line 191 of yacc.c.  */
#line 792 "..\\NSFGrammar.cpp"
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 214 of yacc.c.  */
#line 804 "..\\NSFGrammar.cpp"

#if ! defined (yyoverflow) || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# if YYSTACK_USE_ALLOCA
#  define YYSTACK_ALLOC alloca
# else
#  ifndef YYSTACK_USE_ALLOCA
#   if defined (alloca) || defined (_ALLOCA_H)
#    define YYSTACK_ALLOC alloca
#   else
#    ifdef __GNUC__
#     define YYSTACK_ALLOC __builtin_alloca
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning. */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
# else
#  if defined (__STDC__) || defined (__cplusplus)
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   define YYSIZE_T size_t
#  endif
#  define YYSTACK_ALLOC malloc
#  define YYSTACK_FREE free
# endif
#endif /* ! defined (yyoverflow) || YYERROR_VERBOSE */


#if (! defined (yyoverflow) \
     && (! defined (__cplusplus) \
	 || (YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  short yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (short) + sizeof (YYSTYPE))				\
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  register YYSIZE_T yyi;		\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (0)
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (0)

#endif

#if defined (__STDC__) || defined (__cplusplus)
   typedef signed char yysigned_char;
#else
   typedef short yysigned_char;
#endif

/* YYFINAL -- State number of the termination state. */
#define YYFINAL  7
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1123

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  278
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  208
/* YYNRULES -- Number of rules. */
#define YYNRULES  551
/* YYNRULES -- Number of states. */
#define YYNSTATES  994

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   530

#define YYTRANSLATE(YYX) 						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned short yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     276,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   277,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,   219,   220,   221,   222,   223,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const unsigned short yyprhs[] =
{
       0,     0,     3,     6,     8,     9,    10,    19,    22,    23,
      25,    28,    30,    32,    34,    36,    38,    40,    41,    43,
      45,    48,    49,    51,    52,    54,    56,    58,    60,    64,
      65,    86,   103,   104,   125,   126,   143,   144,   157,   158,
     163,   165,   167,   169,   171,   173,   175,   177,   179,   211,
     235,   253,   269,   277,   283,   291,   297,   301,   303,   304,
     310,   311,   317,   320,   322,   324,   326,   328,   330,   332,
     334,   336,   338,   340,   342,   344,   346,   351,   352,   359,
     360,   367,   368,   375,   376,   383,   384,   391,   392,   398,
     399,   405,   406,   413,   419,   420,   427,   430,   431,   433,
     435,   437,   439,   441,   443,   445,   447,   449,   451,   453,
     455,   457,   459,   461,   463,   465,   467,   469,   471,   473,
     475,   477,   479,   481,   483,   485,   488,   490,   492,   494,
     496,   498,   500,   502,   504,   506,   508,   510,   512,   514,
     516,   518,   520,   522,   524,   526,   528,   530,   532,   534,
     536,   538,   540,   542,   544,   546,   548,   550,   552,   554,
     556,   558,   560,   562,   564,   566,   568,   571,   573,   576,
     579,   582,   590,   595,   602,   606,   607,   613,   616,   618,
     620,   622,   625,   627,   629,   631,   633,   635,   638,   642,
     646,   650,   654,   658,   662,   665,   667,   669,   671,   673,
     675,   677,   679,   680,   681,   690,   696,   702,   708,   714,
     720,   726,   732,   738,   743,   748,   754,   755,   762,   763,
     769,   779,   781,   783,   785,   787,   790,   791,   793,   794,
     796,   797,   803,   804,   810,   814,   817,   820,   823,   827,
     830,   832,   836,   840,   844,   846,   849,   851,   855,   859,
     863,   864,   865,   875,   877,   879,   882,   885,   888,   892,
     895,   897,   901,   905,   909,   911,   914,   916,   920,   924,
     925,   926,   936,   938,   940,   941,   947,   950,   952,   954,
     956,   958,   960,   962,   964,   966,   969,   973,   977,   981,
     985,   993,   999,  1003,  1005,  1009,  1013,  1017,  1019,  1021,
    1023,  1025,  1028,  1030,  1032,  1033,  1041,  1042,  1044,  1047,
    1049,  1051,  1053,  1055,  1057,  1059,  1062,  1064,  1066,  1068,
    1070,  1072,  1074,  1076,  1078,  1080,  1082,  1084,  1086,  1088,
    1090,  1092,  1094,  1096,  1098,  1101,  1105,  1109,  1113,  1115,
    1117,  1119,  1121,  1123,  1125,  1128,  1132,  1136,  1140,  1144,
    1148,  1152,  1156,  1160,  1164,  1168,  1172,  1176,  1180,  1184,
    1188,  1192,  1196,  1200,  1204,  1208,  1212,  1216,  1221,  1226,
    1231,  1235,  1239,  1241,  1243,  1245,  1247,  1248,  1250,  1252,
    1254,  1256,  1258,  1260,  1262,  1264,  1266,  1268,  1270,  1272,
    1274,  1276,  1278,  1280,  1282,  1284,  1286,  1288,  1290,  1292,
    1294,  1296,  1298,  1300,  1302,  1305,  1308,  1311,  1314,  1317,
    1320,  1323,  1326,  1327,  1329,  1332,  1335,  1337,  1339,  1340,
    1342,  1344,  1346,  1348,  1350,  1353,  1357,  1361,  1362,  1367,
    1368,  1370,  1372,  1374,  1376,  1378,  1380,  1383,  1384,  1392,
    1393,  1395,  1398,  1400,  1402,  1404,  1406,  1409,  1411,  1413,
    1415,  1417,  1419,  1421,  1423,  1425,  1427,  1429,  1431,  1433,
    1435,  1437,  1439,  1441,  1443,  1446,  1450,  1454,  1458,  1462,
    1466,  1470,  1474,  1478,  1482,  1486,  1490,  1494,  1498,  1502,
    1506,  1510,  1514,  1518,  1522,  1526,  1530,  1534,  1538,  1542,
    1546,  1550,  1554,  1556,  1558,  1560,  1562,  1564,  1566,  1569,
    1571,  1573,  1575,  1577,  1579,  1581,  1583,  1585,  1587,  1589,
    1592,  1594,  1596,  1599,  1601,  1603,  1605,  1607,  1610,  1613,
    1615,  1617,  1619,  1621,  1623,  1625,  1627,  1629,  1630,  1637,
    1638,  1640,  1643,  1645,  1647,  1649,  1651,  1653,  1655,  1657,
    1659,  1661,  1662,  1663,  1672,  1676,  1680,  1684,  1688,  1690,
    1693,  1694
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short yyrhs[] =
{
     279,     0,    -1,   279,   280,    -1,   280,    -1,    -1,    -1,
      28,    24,     5,   281,   288,   282,   283,     6,    -1,     1,
     276,    -1,    -1,   284,    -1,   284,   285,    -1,   285,    -1,
     307,    -1,   309,    -1,   332,    -1,   479,    -1,   484,    -1,
      -1,    24,    -1,    25,    -1,   287,    25,    -1,    -1,   287,
      -1,    -1,    25,    -1,     4,    -1,    24,    -1,    25,    -1,
      11,    24,    12,    -1,    -1,     9,     7,    22,    15,    22,
      15,    22,    15,    22,     8,     7,    22,    15,    22,    15,
      22,    15,    22,     8,    10,    -1,     9,     7,    22,    15,
      22,    15,    22,     8,     7,    22,    15,    22,    15,    22,
       8,    10,    -1,    -1,     9,     7,    22,    15,    22,    15,
      22,    15,    22,     8,     7,    22,    15,    22,    15,    22,
      15,    22,     8,    10,    -1,    -1,     9,     7,    22,    15,
      22,    15,    22,     8,     7,    22,    15,    22,    15,    22,
       8,    10,    -1,    -1,     9,     7,    22,    15,    22,     8,
       7,    22,    15,    22,     8,    10,    -1,    -1,     9,    22,
      22,    10,    -1,   298,    -1,   299,    -1,   300,    -1,   301,
      -1,   303,    -1,   304,    -1,   305,    -1,   306,    -1,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      -1,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    -1,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    -1,    22,    15,    22,    15,    22,    15,    22,
      15,    22,    15,    22,    15,    22,    15,    22,    -1,    22,
      15,    22,    15,    22,    15,    22,    -1,    22,    15,    22,
      15,    22,    -1,    22,    15,    22,    15,    22,    15,    22,
      -1,    22,    15,    22,    15,    22,    -1,    22,    15,    22,
      -1,    22,    -1,    -1,    32,     5,   308,   311,     6,    -1,
      -1,    33,     5,   310,   311,     6,    -1,   311,   312,    -1,
     312,    -1,   314,    -1,   315,    -1,   317,    -1,   319,    -1,
     321,    -1,   323,    -1,   325,    -1,   327,    -1,   329,    -1,
     331,    -1,    29,    -1,    30,    -1,    35,    24,   313,    26,
      -1,    -1,    37,   316,    24,   313,    23,   296,    -1,    -1,
      38,   318,    24,   313,    22,   296,    -1,    -1,    39,   320,
      24,   313,   305,   295,    -1,    -1,    40,   322,    24,   313,
     304,   294,    -1,    -1,    41,   324,    24,   313,   303,   293,
      -1,    -1,    42,   326,    24,   313,   300,    -1,    -1,    43,
     328,    24,   313,   298,    -1,    -1,    44,   330,    24,   313,
     302,   292,    -1,    45,    24,   313,    23,   289,    -1,    -1,
      46,    24,     5,   333,   339,     6,    -1,    46,    24,    -1,
      -1,    69,    -1,    70,    -1,    71,    -1,    72,    -1,    73,
      -1,    74,    -1,    75,    -1,    76,    -1,    77,    -1,    78,
      -1,    79,    -1,    80,    -1,    81,    -1,    82,    -1,    83,
      -1,    84,    -1,    85,    -1,    86,    -1,    87,    -1,    88,
      -1,    89,    -1,    90,    -1,    91,    -1,    92,    -1,    93,
      -1,    94,    -1,    95,    -1,     1,   276,    -1,    49,    -1,
      50,    -1,    51,    -1,    52,    -1,    53,    -1,    54,    -1,
      55,    -1,    56,    -1,    57,    -1,    58,    -1,    59,    -1,
      60,    -1,    61,    -1,    62,    -1,    63,    -1,    64,    -1,
      65,    -1,    66,    -1,    67,    -1,    96,    -1,    97,    -1,
      98,    -1,    99,    -1,   100,    -1,   101,    -1,   102,    -1,
     103,    -1,   104,    -1,   105,    -1,   106,    -1,   107,    -1,
     108,    -1,   109,    -1,   110,    -1,   111,    -1,   112,    -1,
     113,    -1,   114,    -1,   115,    -1,   116,    -1,   339,   340,
      -1,   340,    -1,     1,   276,    -1,    47,    23,    -1,    48,
      26,    -1,    68,    23,    23,   335,   337,   338,    23,    -1,
      68,    23,    23,   335,    -1,   336,    23,   335,   337,   338,
      23,    -1,   336,    23,   335,    -1,    -1,   117,     5,   342,
     343,     6,    -1,   343,   344,    -1,   344,    -1,   345,    -1,
     346,    -1,   346,    31,    -1,   349,    -1,   351,    -1,   350,
      -1,   347,    -1,   348,    -1,     1,   276,    -1,    24,    14,
     291,    -1,    24,    14,    24,    -1,    24,    14,    26,    -1,
      24,    14,    22,    -1,    24,    14,    21,    -1,    24,    14,
      23,    -1,   352,   353,    -1,   353,    -1,   357,    -1,   358,
      -1,   359,    -1,   361,    -1,   363,    -1,   354,    -1,    -1,
      -1,     5,   355,   139,    14,   398,   356,   352,     6,    -1,
     118,   131,    23,    23,    23,    -1,   118,   131,   290,    23,
      23,    -1,   118,   132,    23,    23,    23,    -1,   118,   132,
     290,    23,    23,    -1,   118,   133,    23,    23,    23,    -1,
     118,   133,   290,    23,    23,    -1,   118,   134,    23,    23,
      23,    -1,   118,   134,   290,    23,    23,    -1,   118,   290,
      23,    23,    -1,   118,   290,   290,    23,    -1,   119,   290,
      23,    23,    23,    -1,    -1,   120,   360,   290,    23,    23,
     297,    -1,    -1,   121,   362,   290,    23,    23,    -1,   122,
      24,    23,    23,    24,   364,    24,   366,   365,    -1,    17,
      -1,    18,    -1,    19,    -1,    20,    -1,     1,   276,    -1,
      -1,   180,    -1,    -1,   179,    -1,    -1,   123,     5,   368,
     352,     6,    -1,    -1,   125,     5,   370,   352,     6,    -1,
     148,    14,   290,    -1,   124,     4,    -1,   124,    24,    -1,
     124,    25,    -1,   372,    24,    24,    -1,   372,    24,    -1,
     372,    -1,   127,    14,     4,    -1,   127,    14,    24,    -1,
     127,    14,    25,    -1,   376,    -1,   376,   375,    -1,   374,
      -1,   128,    14,    24,    -1,   129,    14,    24,    -1,   130,
      14,    26,    -1,    -1,    -1,   124,     5,   378,   139,    14,
     398,   379,   375,     6,    -1,   377,    -1,   373,    -1,   126,
       4,    -1,   126,    24,    -1,   126,    25,    -1,   381,    24,
      24,    -1,   381,    24,    -1,   381,    -1,   127,    14,     4,
      -1,   127,    14,    24,    -1,   127,    14,    25,    -1,   385,
      -1,   385,   384,    -1,   383,    -1,   128,    14,    24,    -1,
     129,    14,    24,    -1,    -1,    -1,   126,     5,   387,   139,
      14,   398,   388,   384,     6,    -1,   386,    -1,   382,    -1,
      -1,   135,     5,   391,   392,     6,    -1,   392,   393,    -1,
     393,    -1,   394,    -1,   395,    -1,   396,    -1,   397,    -1,
     400,    -1,   401,    -1,   399,    -1,     1,   276,    -1,   136,
      14,    27,    -1,   137,    14,    27,    -1,   138,    14,    27,
      -1,   139,    14,   398,    -1,    24,    13,    24,    13,    24,
      13,    24,    -1,    24,    13,    24,    13,    24,    -1,    24,
      13,    24,    -1,    24,    -1,    24,    14,    26,    -1,   140,
      14,    23,    -1,   141,    14,   402,    -1,   142,    -1,   143,
      -1,   144,    -1,   145,    -1,     1,   276,    -1,   404,    -1,
     444,    -1,    -1,   150,    23,   286,     5,   405,   406,     6,
      -1,    -1,   407,    -1,   407,   408,    -1,   408,    -1,   412,
      -1,   440,    -1,   409,    -1,   410,    -1,   411,    -1,   411,
      31,    -1,   415,    -1,   416,    -1,   417,    -1,   418,    -1,
     419,    -1,   420,    -1,   421,    -1,   422,    -1,   423,    -1,
     424,    -1,   425,    -1,   426,    -1,   427,    -1,   428,    -1,
     429,    -1,   430,    -1,   431,    -1,   432,    -1,     1,   276,
      -1,   151,    14,   413,    -1,   151,    14,   414,    -1,   151,
      14,   291,    -1,   229,    -1,   230,    -1,   231,    -1,   232,
      -1,   233,    -1,   234,    -1,   235,    23,    -1,   152,    14,
     435,    -1,   153,    14,   436,    -1,   154,    14,   436,    -1,
     155,    14,   436,    -1,   156,    14,   435,    -1,   157,    14,
     436,    -1,   158,    14,   436,    -1,   159,    14,   436,    -1,
     160,    14,   436,    -1,   161,    14,    21,    -1,   162,    14,
      22,    -1,   162,    14,   291,    -1,   163,    14,    22,    -1,
     163,    14,   291,    -1,   164,    14,    22,    -1,   164,    14,
     291,    -1,   165,    14,    22,    -1,   165,    14,   291,    -1,
     166,    14,    22,    -1,   166,    14,   291,    -1,   167,    14,
      22,    -1,   167,    14,   291,    -1,   168,    14,   439,    23,
      -1,   168,    14,   439,   178,    -1,   169,    14,   433,   434,
      -1,   169,    14,   176,    -1,   169,    14,   171,    -1,   172,
      -1,   173,    -1,   174,    -1,   175,    -1,    -1,   176,    -1,
     194,    -1,   195,    -1,   196,    -1,   197,    -1,   198,    -1,
     199,    -1,   200,    -1,   201,    -1,   202,    -1,   203,    -1,
     204,    -1,   205,    -1,   206,    -1,   207,    -1,   208,    -1,
     209,    -1,   210,    -1,   211,    -1,   212,    -1,   213,    -1,
     214,    -1,   215,    -1,   216,    -1,   217,    -1,   218,    -1,
     219,    -1,     1,   276,    -1,   220,   437,    -1,   221,   437,
      -1,   222,   437,    -1,   223,   437,    -1,   224,   437,    -1,
     225,   437,    -1,   226,   437,    -1,    -1,   438,    -1,   227,
     228,    -1,   228,   227,    -1,   227,    -1,   228,    -1,    -1,
     189,    -1,   190,    -1,   191,    -1,   192,    -1,   193,    -1,
       1,   276,    -1,   170,    14,   441,    -1,   181,   443,    24,
      -1,    -1,   182,   442,   443,   298,    -1,    -1,   183,    -1,
     184,    -1,   185,    -1,   186,    -1,   187,    -1,   188,    -1,
       1,   276,    -1,    -1,   236,    23,   286,     5,   445,   446,
       6,    -1,    -1,   447,    -1,   447,   448,    -1,   448,    -1,
     449,    -1,   450,    -1,   412,    -1,   450,    31,    -1,   451,
      -1,   452,    -1,   453,    -1,   454,    -1,   455,    -1,   456,
      -1,   457,    -1,   458,    -1,   459,    -1,   460,    -1,   461,
      -1,   462,    -1,   463,    -1,   464,    -1,   465,    -1,   466,
      -1,   467,    -1,     1,   276,    -1,   237,    14,   468,    -1,
     238,    14,   468,    -1,   239,    14,   468,    -1,   240,    14,
      21,    -1,   240,    14,   291,    -1,   241,    14,   469,    -1,
     242,    14,   469,    -1,   243,    14,   469,    -1,   244,    14,
      23,    -1,   244,    14,   291,    -1,   245,    14,    23,    -1,
     245,    14,   291,    -1,   246,    14,    23,    -1,   246,    14,
     291,    -1,   247,    14,    23,    -1,   247,    14,   291,    -1,
     248,    14,    23,    -1,   248,    14,   291,    -1,   249,    14,
      23,    -1,   249,    14,   291,    -1,   250,    14,   470,    -1,
     250,    14,   291,    -1,   251,    14,   471,    -1,   252,    14,
      24,    -1,   252,    14,   277,    -1,   253,    14,    21,    -1,
     253,    14,   291,    -1,   254,    -1,   255,    -1,   256,    -1,
     257,    -1,   258,    -1,   259,    -1,     1,   276,    -1,   260,
      -1,   261,    -1,   262,    -1,   263,    -1,   264,    -1,   265,
      -1,   266,    -1,   267,    -1,   268,    -1,   269,    -1,     1,
     276,    -1,   270,    -1,   271,    -1,     1,   276,    -1,   272,
      -1,   273,    -1,   274,    -1,   275,    -1,     1,   276,    -1,
     472,   473,    -1,   473,    -1,   341,    -1,   380,    -1,   367,
      -1,   389,    -1,   369,    -1,   403,    -1,   484,    -1,    -1,
     149,   286,     5,   475,   472,     6,    -1,    -1,   477,    -1,
     477,   478,    -1,   478,    -1,   341,    -1,   334,    -1,   474,
      -1,   390,    -1,   367,    -1,   369,    -1,   371,    -1,   484,
      -1,    -1,    -1,   147,    24,     5,   480,   288,   481,   476,
       6,    -1,   290,    14,    23,    -1,   290,    14,    26,    -1,
     290,    14,   297,    -1,   290,    14,   290,    -1,   482,    -1,
     482,   483,    -1,    -1,   146,    24,     5,   485,   483,     6,
      -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short yyrline[] =
{
       0,   416,   416,   417,   424,   458,   421,   480,   487,   489,
     493,   494,   498,   499,   500,   501,   502,   509,   510,   514,
     518,   526,   527,   531,   532,   533,   537,   538,   542,   550,
     553,   572,   593,   596,   619,   622,   643,   646,   661,   664,
     676,   677,   678,   679,   680,   681,   682,   683,   687,   712,
     732,   749,   764,   771,   780,   790,   799,   807,   820,   818,
     849,   847,   877,   878,   883,   884,   885,   886,   887,   888,
     889,   890,   891,   892,   898,   899,   904,   934,   933,   993,
     992,  1051,  1050,  1113,  1112,  1176,  1175,  1242,  1241,  1281,
    1280,  1326,  1325,  1445,  1477,  1474,  1508,  1542,  1543,  1544,
    1545,  1546,  1547,  1548,  1549,  1550,  1551,  1552,  1553,  1554,
    1555,  1556,  1557,  1558,  1559,  1560,  1561,  1562,  1563,  1564,
    1565,  1566,  1567,  1568,  1569,  1570,  1578,  1579,  1580,  1581,
    1582,  1583,  1584,  1585,  1586,  1587,  1588,  1589,  1590,  1591,
    1592,  1593,  1594,  1595,  1596,  1600,  1601,  1602,  1603,  1604,
    1605,  1606,  1610,  1611,  1612,  1613,  1614,  1615,  1616,  1617,
    1618,  1619,  1620,  1621,  1622,  1623,  1627,  1628,  1629,  1637,
    1643,  1649,  1700,  1735,  1778,  1818,  1816,  1851,  1852,  1856,
    1863,  1873,  1877,  1878,  1879,  1880,  1881,  1882,  1890,  1913,
    1951,  1978,  2004,  2027,  2056,  2057,  2061,  2062,  2063,  2064,
    2065,  2066,  2071,  2083,  2070,  2096,  2132,  2170,  2206,  2244,
    2280,  2318,  2354,  2392,  2415,  2442,  2473,  2472,  2524,  2523,
    2547,  2578,  2580,  2582,  2584,  2586,  2594,  2595,  2599,  2600,
    2608,  2606,  2647,  2645,  2685,  2700,  2710,  2720,  2733,  2749,
    2762,  2771,  2772,  2773,  2777,  2778,  2782,  2792,  2800,  2808,
    2820,  2826,  2818,  2839,  2840,  2847,  2857,  2867,  2880,  2896,
    2909,  2918,  2919,  2920,  2924,  2925,  2929,  2939,  2947,  2960,
    2966,  2958,  2979,  2980,  2989,  2987,  3024,  3025,  3029,  3030,
    3031,  3032,  3033,  3034,  3035,  3036,  3044,  3055,  3072,  3083,
    3094,  3142,  3180,  3209,  3231,  3258,  3269,  3283,  3284,  3285,
    3286,  3287,  3297,  3298,  3307,  3305,  3337,  3339,  3343,  3344,
    3348,  3349,  3350,  3354,  3369,  3387,  3391,  3392,  3393,  3394,
    3395,  3396,  3397,  3398,  3399,  3400,  3401,  3402,  3403,  3404,
    3405,  3406,  3407,  3408,  3409,  3418,  3423,  3428,  3469,  3470,
    3471,  3472,  3473,  3474,  3479,  3486,  3498,  3510,  3522,  3534,
    3546,  3558,  3570,  3582,  3594,  3606,  3615,  3625,  3634,  3644,
    3653,  3663,  3672,  3682,  3691,  3701,  3710,  3720,  3730,  3746,
    3761,  3774,  3790,  3791,  3792,  3793,  3798,  3799,  3804,  3806,
    3808,  3810,  3812,  3814,  3816,  3818,  3820,  3822,  3824,  3826,
    3828,  3830,  3832,  3834,  3836,  3838,  3840,  3842,  3844,  3846,
    3848,  3850,  3852,  3854,  3856,  3864,  3866,  3868,  3870,  3872,
    3874,  3876,  3881,  3882,  3886,  3891,  3896,  3898,  3904,  3905,
    3907,  3909,  3911,  3913,  3915,  3923,  3930,  3947,  3946,  3987,
    3988,  3989,  3990,  3991,  3992,  3993,  3994,  4007,  4005,  4032,
    4034,  4038,  4039,  4043,  4058,  4073,  4081,  4085,  4086,  4087,
    4088,  4089,  4090,  4091,  4092,  4093,  4094,  4095,  4096,  4097,
    4098,  4099,  4100,  4101,  4102,  4110,  4122,  4134,  4146,  4155,
    4165,  4177,  4189,  4201,  4210,  4220,  4229,  4239,  4248,  4258,
    4267,  4277,  4286,  4296,  4305,  4315,  4324,  4334,  4346,  4380,
    4393,  4402,  4412,  4414,  4416,  4418,  4420,  4422,  4424,  4432,
    4434,  4436,  4438,  4440,  4442,  4444,  4446,  4448,  4450,  4452,
    4460,  4462,  4464,  4472,  4474,  4476,  4478,  4480,  4491,  4492,
    4496,  4497,  4498,  4499,  4500,  4501,  4502,  4508,  4506,  4537,
    4539,  4543,  4544,  4548,  4549,  4550,  4551,  4552,  4553,  4554,
    4555,  4561,  4580,  4559,  4606,  4635,  4664,  4745,  4778,  4779,
    4785,  4783
};
#endif

#if YYDEBUG || YYERROR_VERBOSE
/* YYTNME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals. */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "EOLN", "PATH", "L_ACCOLADE", "R_ACCOLADE", 
  "L_PARENTHESE", "R_PARENTHESE", "L_BRACKET", "R_BRACKET", 
  "L_ANGLEBRACKET", "R_ANGLEBRACKET", "OR", "ASSIGN", "COMMA", 
  "UNDERSCORE", "ASTERIK", "FORWARDSLASH", "PLUS", "MINUS", "N_HEX", 
  "N_FLOAT", "N_INT", "N_STRING", "N_QUOTE", "N_BOOL", "N_VERSION", 
  "NSFSHADER", "ARTIST", "HIDDEN", "SAVE", "ATTRIBUTES", 
  "GLOBALATTRIBUTES", "ATTRIB", "ATTRIB_BOOL", "ATTRIB_STRING", 
  "ATTRIB_UINT", "ATTRIB_FLOAT", "ATTRIB_POINT2", "ATTRIB_POINT3", 
  "ATTRIB_POINT4", "ATTRIB_MATRIX3", "ATTRIB_TRANSFORM", "ATTRIB_COLOR", 
  "ATTRIB_TEXTURE", "PACKINGDEF", "PD_STREAM", "PD_FIXEDFUNCTION", 
  "PDP_POSITION", "PDP_BLENDWEIGHTS", "PDP_BLENDINDICES", "PDP_NORMAL", 
  "PDP_POINTSIZE", "PDP_COLOR", "PDP_COLOR2", "PDP_TEXCOORD0", 
  "PDP_TEXCOORD1", "PDP_TEXCOORD2", "PDP_TEXCOORD3", "PDP_TEXCOORD4", 
  "PDP_TEXCOORD5", "PDP_TEXCOORD6", "PDP_TEXCOORD7", "PDP_POSITION2", 
  "PDP_NORMAL2", "PDP_TANGENT", "PDP_BINORMAL", "PDP_EXTRADATA", 
  "PDT_FLOAT1", "PDT_FLOAT2", "PDT_FLOAT3", "PDT_FLOAT4", 
  "PDT_UBYTECOLOR", "PDT_SHORT1", "PDT_SHORT2", "PDT_SHORT3", 
  "PDT_SHORT4", "PDT_UBYTE4", "PDT_NORMSHORT1", "PDT_NORMSHORT2", 
  "PDT_NORMSHORT3", "PDT_NORMSHORT4", "PDT_NORMPACKED3", "PDT_PBYTE1", 
  "PDT_PBYTE2", "PDT_PBYTE3", "PDT_PBYTE4", "PDT_FLOAT2H", 
  "PDT_NORMUBYTE4", "PDT_NORMUSHORT2", "PDT_NORMUSHORT4", "PDT_UDEC3", 
  "PDT_NORMDEC3", "PDT_FLOAT16_2", "PDT_FLOAT16_4", "PDTESS_DEFAULT", 
  "PDTESS_PARTIALU", "PDTESS_PARTIALV", "PDTESS_CROSSUV", "PDTESS_UV", 
  "PDTESS_LOOKUP", "PDTESS_LOOKUPPRESAMPLED", "PDU_POSITION", 
  "PDU_BLENDWEIGHT", "PDU_BLENDINDICES", "PDU_NORMAL", "PDU_PSIZE", 
  "PDU_TEXCOORD", "PDU_TANGENT", "PDU_BINORMAL", "PDU_TESSFACTOR", 
  "PDU_POSITIONT", "PDU_COLOR", "PDU_FOG", "PDU_DEPTH", "PDU_SAMPLE", 
  "RENDERSTATES", "CMDEFINED", "CMATTRIBUTE", "CMCONSTANT", "CMGLOBAL", 
  "CMOPERATOR", "VSCONSTANTMAP", "VSPROGRAM", "PSCONSTANTMAP", 
  "PSPROGRAM", "PROGRAM", "ENTRYPOINT", "SHADERTARGET", "SOFTWAREVP", 
  "BONEMATRIX3", "BONEMATRIX4", "SKINBONEMATRIX3", "SKINBONEMATRIX4", 
  "REQUIREMENTS", "VSVERSION", "PSVERSION", "USERVERSION", "PLATFORM", 
  "BONESPERPARTITION", "BINORMALTANGENTMETHOD", "NBTMETHOD_NONE", 
  "NBTMETHOD_NI", "NBTMETHOD_MAX", "NBTMETHOD_ATI", "USERDEFINEDDATA", 
  "IMPLEMENTATION", "CLASSNAME", "PASS", "STAGE", "TSS_TEXTURE", 
  "TSS_COLOROP", "TSS_COLORARG0", "TSS_COLORARG1", "TSS_COLORARG2", 
  "TSS_ALPHAOP", "TSS_ALPHAARG0", "TSS_ALPHAARG1", "TSS_ALPHAARG2", 
  "TSS_RESULTARG", "TSS_CONSTANT", "TSS_BUMPENVMAT00", "TSS_BUMPENVMAT01", 
  "TSS_BUMPENVMAT10", "TSS_BUMPENVMAT11", "TSS_BUMPENVLSCALE", 
  "TSS_BUMPENVLOFFSET", "TSS_TEXCOORDINDEX", "TSS_TEXTURETRANSFORMFLAGS", 
  "TSS_TEXTRANSMATRIX", "TTFF_DISABLE", "TTFF_COUNT1", "TTFF_COUNT2", 
  "TTFF_COUNT3", "TTFF_COUNT4", "TTFF_PROJECTED", "PROJECTED", 
  "USEMAPINDEX", "INVERSE", "TRANSPOSE", "TTSRC_GLOBAL", "TTSRC_CONSTANT", 
  "TT_WORLD_PARALLEL", "TT_WORLD_PERSPECTIVE", "TT_WORLD_SPHERE_MAP", 
  "TT_CAMERA_SPHERE_MAP", "TT_SPECULAR_CUBE_MAP", "TT_DIFFUSE_CUBE_MAP", 
  "TCI_PASSTHRU", "TCI_CAMERASPACENORMAL", "TCI_CAMERASPACEPOSITION", 
  "TCI_CAMERASPACEREFLECT", "TCI_SPHEREMAP", "TOP_DISABLE", 
  "TOP_SELECTARG1", "TOP_SELECTARG2", "TOP_MODULATE", "TOP_MODULATE2X", 
  "TOP_MODULATE4X", "TOP_ADD", "TOP_ADDSIGNED", "TOP_ADDSIGNED2X", 
  "TOP_SUBTRACT", "TOP_ADDSMOOTH", "TOP_BLENDDIFFUSEALPHA", 
  "TOP_BLENDTEXTUREALPHA", "TOP_BLENDFACTORALPHA", 
  "TOP_BLENDTEXTUREALPHAPM", "TOP_BLENDCURRENTALPHA", "TOP_PREMODULATE", 
  "TOP_MODULATEALPHA_ADDCOLOR", "TOP_MODULATECOLOR_ADDALPHA", 
  "TOP_MODULATEINVALPHA_ADDCOLOR", "TOP_MODULATEINVCOLOR_ADDALPHA", 
  "TOP_BUMPENVMAP", "TOP_BUMPENVMAPLUMINANCE", "TOP_DOTPRODUCT3", 
  "TOP_MULTIPLYADD", "TOP_LERP", "TA_CURRENT", "TA_DIFFUSE", 
  "TA_SELECTMASK", "TA_SPECULAR", "TA_TEMP", "TA_TEXTURE", "TA_TFACTOR", 
  "TA_ALPHAREPLICATE", "TA_COMPLEMENT", "NTM_BASE", "NTM_DARK", 
  "NTM_DETAIL", "NTM_GLOSS", "NTM_GLOW", "NTM_BUMP", "NTM_DECAL", 
  "SAMPLER", "TSAMP_ADDRESSU", "TSAMP_ADDRESSV", "TSAMP_ADDRESSW", 
  "TSAMP_BORDERCOLOR", "TSAMP_MAGFILTER", "TSAMP_MINFILTER", 
  "TSAMP_MIPFILTER", "TSAMP_MIPMAPLODBIAS", "TSAMP_MAXMIPLEVEL", 
  "TSAMP_MAXANISOTROPY", "TSAMP_SRGBTEXTURE", "TSAMP_ELEMENTINDEX", 
  "TSAMP_DMAPOFFSET", "TSAMP_ALPHAKILL", "TSAMP_COLORKEYOP", 
  "TSAMP_COLORSIGN", "TSAMP_COLORKEYCOLOR", "TADDR_WRAP", "TADDR_MIRROR", 
  "TADDR_CLAMP", "TADDR_BORDER", "TADDR_MIRRORONCE", "TADDR_CLAMPTOEDGE", 
  "TEXF_NONE", "TEXF_POINT", "TEXF_LINEAR", "TEXF_ANISOTROPIC", 
  "TEXF_PYRAMIDALQUAD", "TEXF_GAUSSIANQUAD", "TEXF_QUINCUNX", 
  "TEXF_FLATCUBIC", "TEXF_GAUSSIANCUBIC", "DTEXF_MAX", "TAK_DISABLE", 
  "TAK_ENABLE", "TCKOP_DISABLE", "TCKOP_ALPHA", "TCKOP_RGBA", 
  "TCKOP_KILL", "'\\n'", "'0'", "$accept", "shader_file", "shader", "@1", 
  "@2", "nsfshader_components_optional", "nsfshader_components_list", 
  "nsfshader_component", "optional_string", "optional_multi_string", 
  "optional_description", "optional_filename", "string_or_quote", 
  "attribute_name", "range_color_optional", "range_point4_optional", 
  "range_point3_optional", "range_point2_optional", 
  "range_float_optional", "float_values_list", "float_values_16", 
  "float_values_12", "float_values_9", "float_values_8", 
  "float_values_color", "float_values_4", "float_values_3", 
  "float_values_2", "float_values_1", "attribute_list_with_brackets", 
  "@3", "global_attribute_list_with_brackets", "@4", "attribute_list", 
  "attribute_value", "artist_conditional", "attribute_bool", 
  "attribute_uint", "@5", "attribute_float", "@6", "attribute_point2", 
  "@7", "attribute_point3", "@8", "attribute_point4", "@9", 
  "attribute_matrix3", "@10", "attribute_transform", "@11", 
  "attribute_color", "@12", "attribute_texture", 
  "packing_definition_definition", "@13", 
  "packing_definition_declaration", "packing_definition_type", 
  "packing_definition_parameter", "packing_definition_tesselator", 
  "packing_definition_usage", "packing_definition_entries", 
  "packing_definition_entry", "renderstate_list_with_brackets", "@14", 
  "renderstate_list", "renderstate_entry_save_optional", 
  "renderstate_entry_save", "renderstate_entry", "renderstate_attribute", 
  "renderstate_string", "renderstate_bool", "renderstate_float", 
  "renderstate_hex", "constantmap_list", "constantmap_entry", 
  "constantmap_platform_block", "@15", "@16", "constantmap_entry_defined", 
  "constantmap_entry_attribute", "constantmap_entry_constant", "@17", 
  "constantmap_entry_global", "@18", "constantmap_entry_operator", 
  "operator_type", "operator_optional_transpose", 
  "operator_optional_inverse", "vs_constantmap_with_brackets", "@19", 
  "ps_constantmap_with_brackets", "@20", "userdefined_classname", 
  "vertexshader_program_name", "vertexshader_program", 
  "vertexshader_program_name_only", 
  "vertexshader_program_bracket_contents_list", 
  "vertexshader_program_bracket_content", "vertexshader_program_bracket", 
  "@21", "@22", "vertexshader_program_entry", "pixelshader_program_name", 
  "pixelshader_program", "pixelshader_program_name_only", 
  "pixelshader_program_bracket_contents_list", 
  "pixelshader_program_bracket_content", "pixelshader_program_bracket", 
  "@23", "@24", "pixelshader_program_entry", 
  "requirement_list_with_brackets", "@25", "requirement_list", 
  "requirement_entry", "requirement_vsversion", "requirement_psversion", 
  "requirement_userdefined", "requirement_platform", 
  "requirement_platform_list", "requirement_remaining", 
  "requirement_bonesperpartition", "requirement_usesbinormaltangent", 
  "binormaltanget_method", "stage_or_sampler", "stage", "@26", 
  "stage_entry_list_optional", "stage_entry_list", 
  "stage_entry_or_texture", "stage_entry_save_optional", 
  "stage_entry_save", "stage_entry", "stage_texture", 
  "stage_texture_map_ndl", "stage_texture_map_ndl_decal", 
  "stage_color_op", "stage_color_arg0", "stage_color_arg1", 
  "stage_color_arg2", "stage_alpha_op", "stage_alpha_arg0", 
  "stage_alpha_arg1", "stage_alpha_arg2", "stage_result_arg", 
  "stage_constant", "stage_bumpenvmat00", "stage_bumpenvmat01", 
  "stage_bumpenvmat10", "stage_bumpenvmat11", "stage_bumpenvlscale", 
  "stage_bumpenvloffset", "stage_texcoordindex", "stage_textransflags", 
  "stage_texturetransformflags_count", 
  "stage_texturetransformflags_optional_projection", 
  "stage_texture_operation", "stage_texture_argument", 
  "stage_texture_argument_modifiers_optional", 
  "stage_texture_argument_modifier", "stage_texcoordindex_flags", 
  "stage_textransmatrix", "stage_textransmatrix_assignment", "@27", 
  "stage_textransmatrix_option", "sampler", "@28", 
  "sampler_entry_list_optional", "sampler_entry_list", 
  "sampler_entry_save_optional", "sampler_entry_save", "sampler_entry", 
  "sampler_addressu", "sampler_addressv", "sampler_addressw", 
  "sampler_bordercolor", "sampler_magfilter", "sampler_minfilter", 
  "sampler_mipfilter", "sampler_mipmaplodbias", "sampler_maxmiplevel", 
  "sampler_maxanisotropy", "sampler_srgbtexture", "sampler_elementindex", 
  "sampler_dmapoffset", "sampler_alphakill", "sampler_colorkeyop", 
  "sampler_colorsign", "sampler_colorkeycolor", "sampler_texture_address", 
  "sampler_texture_filter", "sampler_texture_alphakill", 
  "sampler_texture_colorkeyop", "pass_component_list", "pass_component", 
  "pass", "@29", "implementation_component_list_optional", 
  "implementation_component_list", "implementation_component", 
  "implementation", "@30", "@31", "userdefineddata", 
  "userdefineddata_list", "userdefineddata_block", "@32", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const unsigned short yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   416,   417,   418,   419,   420,   421,   422,   423,   424,
     425,   426,   427,   428,   429,   430,   431,   432,   433,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   447,   448,   449,   450,   451,   452,   453,   454,
     455,   456,   457,   458,   459,   460,   461,   462,   463,   464,
     465,   466,   467,   468,   469,   470,   471,   472,   473,   474,
     475,   476,   477,   478,   479,   480,   481,   482,   483,   484,
     485,   486,   487,   488,   489,   490,   491,   492,   493,   494,
     495,   496,   497,   498,   499,   500,   501,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513,   514,
     515,   516,   517,   518,   519,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,    10,    48
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned short yyr1[] =
{
       0,   278,   279,   279,   281,   282,   280,   280,   283,   283,
     284,   284,   285,   285,   285,   285,   285,   286,   286,   287,
     287,   288,   288,   289,   289,   289,   290,   290,   291,   292,
     292,   292,   293,   293,   294,   294,   295,   295,   296,   296,
     297,   297,   297,   297,   297,   297,   297,   297,   298,   299,
     300,   301,   302,   302,   303,   304,   305,   306,   308,   307,
     310,   309,   311,   311,   312,   312,   312,   312,   312,   312,
     312,   312,   312,   312,   313,   313,   314,   316,   315,   318,
     317,   320,   319,   322,   321,   324,   323,   326,   325,   328,
     327,   330,   329,   331,   333,   332,   334,   335,   335,   335,
     335,   335,   335,   335,   335,   335,   335,   335,   335,   335,
     335,   335,   335,   335,   335,   335,   335,   335,   335,   335,
     335,   335,   335,   335,   335,   335,   336,   336,   336,   336,
     336,   336,   336,   336,   336,   336,   336,   336,   336,   336,
     336,   336,   336,   336,   336,   337,   337,   337,   337,   337,
     337,   337,   338,   338,   338,   338,   338,   338,   338,   338,
     338,   338,   338,   338,   338,   338,   339,   339,   339,   340,
     340,   340,   340,   340,   340,   342,   341,   343,   343,   344,
     344,   345,   346,   346,   346,   346,   346,   346,   347,   348,
     349,   350,   351,   351,   352,   352,   353,   353,   353,   353,
     353,   353,   355,   356,   354,   357,   357,   357,   357,   357,
     357,   357,   357,   357,   357,   358,   360,   359,   362,   361,
     363,   364,   364,   364,   364,   364,   365,   365,   366,   366,
     368,   367,   370,   369,   371,   372,   372,   372,   373,   373,
     373,   374,   374,   374,   375,   375,   376,   376,   376,   376,
     378,   379,   377,   380,   380,   381,   381,   381,   382,   382,
     382,   383,   383,   383,   384,   384,   385,   385,   385,   387,
     388,   386,   389,   389,   391,   390,   392,   392,   393,   393,
     393,   393,   393,   393,   393,   393,   394,   395,   396,   397,
     398,   398,   398,   398,   399,   400,   401,   402,   402,   402,
     402,   402,   403,   403,   405,   404,   406,   406,   407,   407,
     408,   408,   408,   409,   409,   410,   411,   411,   411,   411,
     411,   411,   411,   411,   411,   411,   411,   411,   411,   411,
     411,   411,   411,   411,   411,   412,   412,   412,   413,   413,
     413,   413,   413,   413,   414,   415,   416,   417,   418,   419,
     420,   421,   422,   423,   424,   425,   425,   426,   426,   427,
     427,   428,   428,   429,   429,   430,   430,   431,   431,   432,
     432,   432,   433,   433,   433,   433,   434,   434,   435,   435,
     435,   435,   435,   435,   435,   435,   435,   435,   435,   435,
     435,   435,   435,   435,   435,   435,   435,   435,   435,   435,
     435,   435,   435,   435,   435,   436,   436,   436,   436,   436,
     436,   436,   437,   437,   438,   438,   438,   438,   439,   439,
     439,   439,   439,   439,   439,   440,   441,   442,   441,   443,
     443,   443,   443,   443,   443,   443,   443,   445,   444,   446,
     446,   447,   447,   448,   448,   448,   449,   450,   450,   450,
     450,   450,   450,   450,   450,   450,   450,   450,   450,   450,
     450,   450,   450,   450,   450,   451,   452,   453,   454,   454,
     455,   456,   457,   458,   458,   459,   459,   460,   460,   461,
     461,   462,   462,   463,   463,   464,   464,   465,   466,   466,
     467,   467,   468,   468,   468,   468,   468,   468,   468,   469,
     469,   469,   469,   469,   469,   469,   469,   469,   469,   469,
     470,   470,   470,   471,   471,   471,   471,   471,   472,   472,
     473,   473,   473,   473,   473,   473,   473,   475,   474,   476,
     476,   477,   477,   478,   478,   478,   478,   478,   478,   478,
     478,   480,   481,   479,   482,   482,   482,   482,   483,   483,
     485,   484
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     2,     1,     0,     0,     8,     2,     0,     1,
       2,     1,     1,     1,     1,     1,     1,     0,     1,     1,
       2,     0,     1,     0,     1,     1,     1,     1,     3,     0,
      20,    16,     0,    20,     0,    16,     0,    12,     0,     4,
       1,     1,     1,     1,     1,     1,     1,     1,    31,    23,
      17,    15,     7,     5,     7,     5,     3,     1,     0,     5,
       0,     5,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     0,     6,     0,
       6,     0,     6,     0,     6,     0,     6,     0,     5,     0,
       5,     0,     6,     5,     0,     6,     2,     0,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     2,     1,     2,     2,
       2,     7,     4,     6,     3,     0,     5,     2,     1,     1,
       1,     2,     1,     1,     1,     1,     1,     2,     3,     3,
       3,     3,     3,     3,     2,     1,     1,     1,     1,     1,
       1,     1,     0,     0,     8,     5,     5,     5,     5,     5,
       5,     5,     5,     4,     4,     5,     0,     6,     0,     5,
       9,     1,     1,     1,     1,     2,     0,     1,     0,     1,
       0,     5,     0,     5,     3,     2,     2,     2,     3,     2,
       1,     3,     3,     3,     1,     2,     1,     3,     3,     3,
       0,     0,     9,     1,     1,     2,     2,     2,     3,     2,
       1,     3,     3,     3,     1,     2,     1,     3,     3,     0,
       0,     9,     1,     1,     0,     5,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     3,     3,     3,     3,
       7,     5,     3,     1,     3,     3,     3,     1,     1,     1,
       1,     2,     1,     1,     0,     7,     0,     1,     2,     1,
       1,     1,     1,     1,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     3,     3,     3,     1,     1,
       1,     1,     1,     1,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     4,     4,     4,
       3,     3,     1,     1,     1,     1,     0,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     2,     2,     2,     2,
       2,     2,     0,     1,     2,     2,     1,     1,     0,     1,
       1,     1,     1,     1,     2,     3,     3,     0,     4,     0,
       1,     1,     1,     1,     1,     1,     2,     0,     7,     0,
       1,     2,     1,     1,     1,     1,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     1,     1,     1,     1,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       1,     1,     2,     1,     1,     1,     1,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     0,     6,     0,
       1,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     0,     0,     8,     3,     3,     3,     3,     1,     2,
       0,     6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned short yydefact[] =
{
       0,     0,     0,     0,     3,     7,     0,     1,     2,     4,
      21,    19,    22,     5,    20,     8,     0,     0,     0,     0,
       0,     0,     9,    11,    12,    13,    14,    15,    16,    58,
      60,     0,     0,     0,     6,    10,     0,     0,    94,   550,
     541,     0,    77,    79,    81,    83,    85,    87,    89,    91,
       0,     0,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    73,     0,     0,     0,    21,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    59,    62,    61,
       0,     0,     0,   126,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,     0,     0,     0,   167,    26,    27,     0,   548,
       0,   542,    74,    75,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   168,   169,   170,     0,     0,    95,
     166,     0,   549,   551,   529,    76,     0,     0,     0,     0,
       0,     0,     0,     0,    23,     0,     0,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   174,    57,   544,   545,   547,   546,
      40,    41,    42,    43,    44,    45,    46,    47,     0,     0,
       0,     0,     0,     0,    17,   534,   533,   537,   538,   539,
     536,   535,     0,   530,   532,   540,    38,    38,     0,    36,
       0,    34,     0,    32,     0,    88,     0,    90,     0,    29,
      25,    24,    93,   172,   125,   145,   146,   147,   148,   149,
     150,   151,     0,     0,    96,   175,   230,   232,   274,     0,
      18,     0,   543,   531,     0,    78,    80,     0,     0,    82,
       0,     0,    84,     0,     0,    86,     0,     0,     0,     0,
      92,     0,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,     0,    56,     0,     0,
       0,     0,   234,   527,     0,    56,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   173,     0,     0,     0,
       0,   178,   179,   180,   185,   186,   182,   184,   183,   202,
       0,     0,   216,   218,     0,     0,   195,   201,   196,   197,
     198,   199,   200,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   277,   278,   279,   280,   281,   284,   282,
     283,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   171,    55,   187,     0,   176,   177,   181,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   231,
     194,   233,   285,     0,     0,     0,     0,     0,     0,     0,
     275,   276,     0,     0,     0,     0,   520,   522,   524,   240,
     254,   253,   521,   260,   273,   272,   523,   525,   302,   303,
       0,   519,   526,    39,     0,    55,     0,     0,     0,     0,
       0,    53,     0,     0,     0,   192,   191,   193,   189,   190,
     188,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   286,   287,   288,
     293,   289,   295,     0,   297,   298,   299,   300,   296,   235,
     250,   236,   237,   255,   269,   256,   257,    17,    17,   239,
     259,   528,   518,     0,     0,     0,     0,     0,     0,     0,
       0,    54,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   213,   214,     0,     0,     0,     0,     0,   301,
       0,     0,     0,     0,   238,   258,     0,     0,    54,     0,
       0,     0,    52,     0,     0,    28,   203,   205,   206,   207,
     208,   209,   210,   211,   212,   215,     0,   219,     0,   292,
       0,     0,   304,   437,     0,     0,     0,     0,     0,     0,
       0,     0,   217,     0,   221,   222,   223,   224,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   225,   228,   291,   251,   270,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   309,   312,   313,   314,   310,   316,   317,   318,   319,
     320,   321,   322,   323,   324,   325,   326,   327,   328,   329,
     330,   331,   332,   333,   311,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   445,     0,     0,   442,   443,   444,   447,
     448,   449,   450,   451,   452,   453,   454,   455,   456,   457,
     458,   459,   460,   461,   462,   463,     0,     0,     0,     0,
       0,     0,     0,     0,   204,   229,   226,     0,     0,     0,
     334,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   305,   308,   315,   464,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   438,   441,   446,     0,     0,     0,     0,     0,
       0,     0,     0,   227,   220,   290,     0,     0,     0,     0,
     246,     0,   244,     0,     0,     0,   266,     0,   264,   338,
     339,   340,   341,   342,   343,     0,   337,   335,   336,     0,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
     388,   389,   390,   391,   392,   393,   394,   395,   396,   397,
     398,   399,   400,   401,   402,   403,   345,   412,   412,   412,
     412,   412,   412,   412,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   365,   366,     0,   419,   420,   421,   422,
     423,     0,   371,   372,   373,   374,   375,   370,   376,     0,
     427,   425,     0,   492,   493,   494,   495,   496,   497,   465,
     466,   467,   468,   469,     0,   499,   500,   501,   502,   503,
     504,   505,   506,   507,   508,   470,   471,   472,   473,   474,
     475,   476,   477,   478,   479,   480,   481,   482,   483,   484,
       0,   510,   511,   486,   485,     0,   513,   514,   515,   516,
     487,   488,   489,   490,   491,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   252,   245,     0,
       0,     0,   271,   265,   344,   404,   416,   417,   405,   413,
     406,   407,   408,   409,   410,   411,   424,   367,   368,   377,
     369,     0,   430,   431,   432,   433,   434,   435,     0,     0,
     498,   509,   512,   517,    37,     0,     0,     0,     0,     0,
       0,     0,   241,   242,   243,   247,   248,   249,   261,   262,
     263,   267,   268,   414,   415,   436,   426,     0,     0,     0,
       0,     0,     0,     0,    51,   428,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    50,
      35,     0,    50,     0,    31,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,    30,     0,     0,    49,     0,     0,     0,     0,     0,
       0,     0,     0,    48
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short yydefgoto[] =
{
      -1,     3,     4,    10,    15,    21,    22,    23,   241,    12,
      13,   222,   108,   420,   260,   255,   252,   249,   245,   179,
     180,   181,   182,   183,   219,   184,   185,   186,   187,    24,
      36,    25,    37,    51,    52,   114,    53,    54,    68,    55,
      69,    56,    70,    57,    71,    58,    72,    59,    73,    60,
      74,    61,    75,    62,    26,    64,   195,   174,   103,   232,
     276,   104,   105,   196,   278,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   315,   316,   317,   359,   531,   318,
     319,   320,   366,   321,   367,   322,   538,   714,   656,   197,
     279,   198,   280,   199,   389,   390,   720,   721,   722,   391,
     490,   658,   392,   393,   394,   726,   727,   728,   395,   491,
     659,   396,   200,   281,   332,   333,   334,   335,   336,   337,
     441,   338,   339,   340,   448,   397,   398,   542,   579,   580,
     581,   582,   583,   584,   585,   737,   738,   586,   587,   588,
     589,   590,   591,   592,   593,   594,   595,   596,   597,   598,
     599,   600,   601,   602,   603,   808,   900,   766,   774,   888,
     889,   801,   604,   811,   909,   908,   399,   543,   624,   625,
     626,   627,   628,   629,   630,   631,   632,   633,   634,   635,
     636,   637,   638,   639,   640,   641,   642,   643,   644,   645,
     819,   835,   854,   860,   400,   401,   201,   341,   202,   203,
     204,    27,    66,   134,   109,   110,    28,    65
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -533
static const short yypact[] =
{
      18,  -242,    45,    49,  -533,  -533,    81,  -533,  -533,  -533,
      65,  -533,    74,  -533,  -533,    11,   154,   186,   224,   233,
     324,   356,    11,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,   385,   386,   420,  -533,  -533,   396,   396,  -533,  -533,
    -533,   402,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
     418,   379,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,   409,   345,    98,    65,    22,   419,   421,
     431,   432,   527,   528,   585,   586,    22,  -533,  -533,  -533,
     347,   601,   599,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,   603,   605,   523,  -533,  -533,  -533,   615,    98,
     624,  -533,  -533,  -533,   612,    22,    22,    22,    22,    22,
      22,    22,    22,   616,  -533,  -533,  -533,   618,   426,  -533,
    -533,   579,  -533,  -533,   -28,  -533,   619,   621,   622,   623,
     625,   626,   627,   628,    17,   426,   370,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,   448,   636,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,   629,   647,
     649,   650,   651,   643,   634,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,   653,   -28,  -533,  -533,   652,   652,   645,   654,
     655,   656,   657,   658,   659,  -533,   660,  -533,   661,   662,
    -533,  -533,  -533,   448,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,   427,   640,  -533,  -533,  -533,  -533,  -533,    98,
    -533,   663,  -533,  -533,   642,  -533,  -533,   644,   666,  -533,
     664,   670,  -533,   665,   671,  -533,   667,   668,   669,   672,
    -533,   427,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,   646,   673,    35,    27,
      27,   213,  -533,  -533,   674,  -533,   675,   677,   676,   678,
     679,   680,   684,   685,   681,   682,  -533,   686,   404,   688,
      57,  -533,  -533,   683,  -533,  -533,  -533,  -533,  -533,  -533,
      -2,    98,  -533,  -533,   687,    21,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,   339,   406,   690,   692,   693,   695,   696,
     698,   699,   113,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,   -86,   705,   701,   697,   702,   700,   703,   704,   706,
     707,   708,  -533,   709,  -533,    87,  -533,  -533,  -533,   542,
     210,   405,   544,   583,   594,   710,    98,    98,   711,  -533,
    -533,  -533,  -533,   694,   712,   713,   714,   718,   715,    77,
    -533,  -533,    51,    67,   720,   721,  -533,  -533,  -533,   722,
    -533,  -533,  -533,   723,  -533,  -533,  -533,  -533,  -533,  -533,
      10,  -533,  -533,  -533,   726,  -533,   727,   716,   728,   717,
     730,   736,   731,   732,   733,  -533,  -533,  -533,  -533,  -533,
    -533,   738,   735,   737,   739,   740,   741,   742,   743,   744,
     745,   746,   747,   748,   749,   750,  -533,  -533,  -533,  -533,
     724,  -533,  -533,   407,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,   634,   634,   751,
     752,  -533,  -533,   719,   759,   734,   762,   756,   757,   758,
     766,   767,   771,   718,   761,   763,   764,   765,   768,   769,
     770,   773,  -533,  -533,   774,   775,   776,   777,   778,  -533,
     545,   546,   689,   725,  -533,  -533,   729,   772,  -533,   781,
     785,   789,  -533,   783,   784,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,   786,  -533,    84,   794,
     795,   796,  -533,  -533,   790,   753,   798,   792,   793,   146,
     801,    27,  -533,   445,  -533,  -533,  -533,  -533,   787,   797,
     718,   718,    14,    47,   802,   782,   800,   803,   804,   813,
     805,   806,   350,  -533,   556,   810,  -533,  -533,   449,   811,
     812,   815,   816,   817,   818,   819,   820,   821,   822,   823,
     824,   825,   826,   827,   828,   829,   830,   831,   832,   779,
     212,  -533,  -533,  -533,   833,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,   479,   834,   835,   836,   837,
     838,   839,   840,   841,   842,   843,   844,   845,   846,   847,
     848,   849,   851,  -533,   860,    64,  -533,  -533,   850,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,   852,   853,   859,   854,
     855,   856,   861,   809,  -533,  -533,   610,   858,   231,   493,
    -533,    -3,   124,   334,   334,   334,   124,   334,   334,   334,
     334,   862,   133,   140,   141,   142,   214,   236,    12,   291,
       5,  -533,  -533,  -533,  -533,    24,    24,    24,    94,     1,
       1,     1,    50,    73,    83,   101,   105,   115,     6,     0,
     -21,   336,  -533,  -533,  -533,   863,   857,   866,   864,   865,
     869,   878,   867,  -533,  -533,  -533,   872,   873,   874,   876,
    -533,   885,   231,   879,   880,   881,  -533,   886,   493,  -533,
    -533,  -533,  -533,  -533,  -533,   875,  -533,  -533,  -533,   483,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,   -11,   -11,   -11,
     -11,   -11,   -11,   -11,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,   571,  -533,  -533,  -533,  -533,
    -533,     7,  -533,  -533,  -533,  -533,  -533,  -533,   754,     9,
    -533,  -533,   592,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,   620,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
     630,  -533,  -533,  -533,  -533,   631,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,   887,   877,   882,   883,   888,
     889,   890,   893,    43,   891,   892,   894,  -533,  -533,    58,
     895,   897,  -533,  -533,  -533,  -533,   755,   691,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,   633,  -533,  -533,  -533,  -533,  -533,  -533,   898,    23,
    -533,  -533,  -533,  -533,  -533,   899,   902,   908,   909,   910,
     911,   905,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,   627,   906,   907,
     912,   913,   914,   915,   916,  -533,   924,   918,   923,   925,
     931,   926,   920,   903,   921,   922,   927,   935,   928,   932,
    -533,   933,  -533,   936,  -533,   937,   934,   938,   939,   940,
     942,   945,   943,   946,   941,   949,   944,   954,   950,  -533,
     952,  -533,   947,   948,   953,   953,   951,   956,   955,   957,
     958,   959,   960,  -533
};

/* YYPGOTO[NTERM-NUM].  */
static const short yypgoto[] =
{
    -533,  -533,   900,  -533,  -533,  -533,  -533,   962,  -258,  -533,
     919,  -533,  -122,   -61,  -533,  -533,  -533,  -533,   780,   354,
    -142,  -533,   760,  -533,  -533,   868,   807,   871,  -533,  -533,
    -533,  -533,  -533,   961,     3,   477,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,   870,  -533,   788,
     639,  -533,   884,  -313,  -533,  -533,   602,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -276,  -309,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -312,
    -533,  -300,  -533,  -533,  -533,  -533,  -533,   253,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,   227,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,   791,  -533,  -533,  -533,  -533,
    -461,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
     398,  -533,  -533,  -533,  -532,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,   310,  -281,  -207,
    -533,  -533,  -533,  -533,  -533,    70,  -533,  -533,  -533,  -533,
     361,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,  -533,
    -463,  -431,  -533,  -533,  -533,   581,  -533,  -533,  -533,  -533,
     799,  -533,  -533,  -533,  -533,   896,  -129,  -533
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -441
static const short yytable[] =
{
     217,   855,   824,   861,   323,   205,   370,   850,   414,   178,
     901,   623,   506,   795,   370,   558,   461,   414,   188,     1,
    -306,   220,   106,   107,   901,   812,   309,   369,   386,   387,
     897,   189,   309,  -429,     5,  -418,   298,   190,   382,   191,
     383,   388,   221,    16,    17,  -429,     2,   922,   605,     7,
       1,   112,   113,  -439,    78,   449,   450,    18,   298,   299,
      19,   414,   928,   356,   384,   605,    78,   923,   924,     6,
    -440,   453,   454,   838,   205,   451,   452,     2,   443,   556,
     557,   299,   929,   930,   414,   533,     9,   386,   387,   189,
      11,   455,   456,   623,   414,   190,   840,   191,   414,    14,
     388,   534,   535,   536,   537,   414,   842,   192,   415,   416,
     417,   418,   414,   419,   324,   822,   414,   282,    19,   380,
     193,   194,   106,   107,   844,   739,   414,   189,   846,   360,
     361,   362,   363,   190,   382,   191,   383,   325,   848,   310,
     311,   312,   313,   314,   414,   310,   311,   312,   313,   314,
     385,   414,   414,   414,   549,   783,    19,    19,    20,    29,
     384,   550,   785,   787,   789,   559,   560,   561,   562,   563,
     564,   565,   566,   567,   568,   569,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   898,   809,   810,   364,   365,
    -418,    30,   902,   903,   904,   905,   906,   907,   559,   492,
     493,   796,   797,   798,   799,   800,   902,   903,   904,   905,
     906,   907,   402,   558,   324,   559,   886,   887,  -307,   444,
     445,   446,   447,   820,   821,   414,   729,   730,   731,   732,
     733,   734,   735,   422,   106,   107,   791,   325,   423,   425,
     427,   429,   431,   370,   433,   434,   385,   414,    31,   326,
     327,   328,   329,   330,   331,   552,   862,    32,   793,   836,
     837,   825,   826,   827,   828,   829,   830,   831,   832,   833,
     834,   402,   856,   857,   858,   859,   851,   852,   813,   814,
     815,   816,   817,   818,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   740,   741,
     742,   743,   744,   745,   746,   747,   748,   749,   750,   751,
     752,   753,   754,   755,   756,   757,   758,   759,   760,   761,
     762,   763,   764,   765,   309,   371,    80,   414,    33,   326,
     327,   328,   329,   330,   331,   309,   654,   863,   716,   717,
     718,   719,    34,   559,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   775,   776,    77,   778,   779,   780,   781,
      38,    39,    81,    82,    83,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,    95,    96,    97,    98,
      99,   100,   101,   102,    41,    79,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    40,    67,   146,   424,   106,
     107,    41,   -97,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    76,   115,    41,   116,    42,    43,    44,    45,
      46,    47,    48,    49,    50,   117,   118,   310,   311,   312,
     313,   314,   802,   803,   804,   805,   806,   807,   310,   311,
     312,   313,   314,   -97,   -97,   -97,   -97,   -97,   -97,   -97,
     -97,   -97,   -97,   -97,   -97,   -97,   -97,   -97,   -97,   -97,
     -97,   -97,   -97,   -97,   -97,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   -97,   -97,   -97,   -97,   -97,   -97,   -97,   129,
     262,   263,   264,   265,   266,   267,   268,   269,   270,   271,
     272,   273,   274,   275,   225,   226,   227,   228,   229,   230,
     231,   119,   120,   123,   767,   768,   769,   770,   771,   772,
     773,   890,   891,   892,   893,   894,   895,   426,   106,   107,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,   136,   137,   138,   139,   140,   141,   142,   143,
     736,   175,   176,   106,   107,   177,   428,   106,   107,   121,
     122,   784,   786,   788,   790,   792,   794,   430,   106,   107,
     723,   724,   725,   124,   125,   126,   127,   823,   128,   131,
     133,   839,   841,   843,   845,   847,   849,   853,   135,   144,
     864,   145,   206,   207,   208,   210,   224,   212,   214,   216,
     218,   233,   235,   234,   236,   237,   238,   239,   240,   242,
     247,   244,   277,   248,   284,   251,   285,   254,   283,   296,
     250,   259,   253,   286,   256,   257,   258,   288,   290,   294,
     354,   421,   372,   489,   520,   521,   287,   289,   297,   291,
     292,   293,   344,   346,   522,   348,   342,   343,   345,   349,
     350,   347,   355,   351,   373,   352,   374,   375,   353,   376,
     377,   368,   378,   379,   358,   403,   404,   406,   408,   405,
     436,   553,   407,   412,   413,   660,   409,   496,   410,   411,
     523,   465,   467,   432,   435,   655,   524,   488,   442,   437,
     438,   439,   440,   457,   458,   468,   459,   460,   463,   464,
     466,   469,   473,   470,   471,   684,   498,   472,   474,   885,
     475,   545,   476,   477,   478,   479,   480,   481,   482,   483,
     484,   485,   486,   487,   497,   494,   495,   499,   500,   501,
     502,   503,   504,   505,   507,   681,   508,   509,   510,   647,
     713,   511,   512,   513,   525,   945,   514,   515,   516,   517,
     527,   518,   519,   526,   528,   529,   530,   539,   175,   540,
     541,   554,   544,   546,   547,   548,   551,   646,   649,   650,
     651,   555,   648,   657,   712,   661,   662,   652,   653,   663,
     664,   665,   666,   667,   668,   669,   670,   671,   672,   673,
     674,   675,   676,   677,   678,   679,   680,   896,   685,   686,
     687,   688,   689,   690,   691,   692,   693,   694,   695,   696,
     697,   698,   699,   700,   683,   701,   702,   707,   910,   711,
     532,   865,   866,   867,   705,   706,   708,   709,   710,   868,
     869,   704,   715,   782,   870,   871,   873,   874,   875,   872,
     876,   877,   882,   879,   880,   881,   911,   914,   884,   915,
     295,   215,   357,     8,   916,   917,   912,   913,   921,   935,
     918,   919,   920,   960,   938,   925,   926,   939,   934,   931,
     927,   932,   936,   940,   941,   942,   943,   944,   946,   947,
     899,   952,   953,   954,   948,   949,   950,   951,   955,   957,
     956,   958,   959,   961,   962,   964,   211,   966,   967,   963,
     965,   968,   969,   975,   977,   883,   970,   974,   976,   979,
     971,   972,   973,   978,   981,   982,   980,   983,   986,   984,
     985,   988,   990,   987,   992,   878,   777,   989,   682,   937,
     991,   462,   993,   933,    35,   111,   703,   246,   130,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    63,     0,
       0,     0,   243,     0,     0,   132,     0,     0,   213,   209,
       0,   261,     0,     0,     0,   223,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   381
};

static const short yycheck[] =
{
     142,     1,     1,    24,   280,   134,   315,     1,    11,   131,
       1,   543,   473,     1,   323,     1,     6,    11,    46,     1,
       6,     4,    24,    25,     1,     1,     5,     6,   341,   341,
      23,   117,     5,    24,   276,    23,     1,   123,   124,   125,
     126,   341,    25,    32,    33,    22,    28,     4,     1,     0,
       1,    29,    30,     6,    51,     4,     5,    46,     1,    24,
     146,    11,     4,     6,   150,     1,    63,    24,    25,    24,
       6,     4,     5,    23,   203,    24,    25,    28,     1,   540,
     541,    24,    24,    25,    11,     1,     5,   400,   400,   117,
      25,    24,    25,   625,    11,   123,    23,   125,    11,    25,
     400,    17,    18,    19,    20,    11,    23,   135,    21,    22,
      23,    24,    11,    26,     1,    21,    11,   239,   146,     6,
     148,   149,    24,    25,    23,     1,    11,   117,    23,   131,
     132,   133,   134,   123,   124,   125,   126,    24,    23,   118,
     119,   120,   121,   122,    11,   118,   119,   120,   121,   122,
     236,    11,    11,    11,     8,    22,   146,   146,   147,     5,
     150,    15,    22,    22,    22,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,   169,   170,   178,   181,   182,   310,   311,
     178,     5,   183,   184,   185,   186,   187,   188,   151,   457,
     458,   189,   190,   191,   192,   193,   183,   184,   185,   186,
     187,   188,   341,     1,     1,   151,   227,   228,     6,   142,
     143,   144,   145,   686,   687,    11,   229,   230,   231,   232,
     233,   234,   235,    23,    24,    25,    22,    24,   360,   361,
     362,   363,   364,   552,   366,   367,   236,    11,    24,   136,
     137,   138,   139,   140,   141,   531,   277,    24,    22,   690,
     691,   260,   261,   262,   263,   264,   265,   266,   267,   268,
     269,   400,   272,   273,   274,   275,   270,   271,   254,   255,
     256,   257,   258,   259,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   215,
     216,   217,   218,   219,     5,     6,     1,    11,    24,   136,
     137,   138,   139,   140,   141,     5,     6,    21,   127,   128,
     129,   130,     6,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,   170,   664,   665,     6,   667,   668,   669,   670,
       5,     5,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    35,     6,    37,    38,    39,    40,
      41,    42,    43,    44,    45,     5,    24,     1,    23,    24,
      25,    35,     6,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    24,    24,    35,    24,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    24,    24,   118,   119,   120,
     121,   122,   171,   172,   173,   174,   175,   176,   118,   119,
     120,   121,   122,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,     6,
     103,   104,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,    96,    97,    98,    99,   100,   101,
     102,    24,    24,    76,   220,   221,   222,   223,   224,   225,
     226,   768,   769,   770,   771,   772,   773,    23,    24,    25,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,   115,   116,   117,   118,   119,   120,   121,   122,
     661,    22,    23,    24,    25,    26,    23,    24,    25,    24,
      24,   672,   673,   674,   675,   676,   677,    23,    24,    25,
     127,   128,   129,   276,    23,    26,    23,   688,    23,    14,
       6,   692,   693,   694,   695,   696,   697,   698,    26,    23,
     701,    23,    23,    22,    22,    22,   276,    22,    22,    22,
      22,    15,     5,    24,     5,     5,     5,    14,    24,     6,
      15,     9,    22,     9,    22,     9,    22,     9,     5,    23,
      15,     9,    15,     7,    15,    15,    15,     7,     7,     7,
     276,   139,   276,   276,   139,   139,    22,    22,    15,    22,
      22,    22,    15,    15,     5,    15,    22,    22,    22,    15,
      15,    22,    14,    22,    14,    23,    14,    14,    22,    14,
      14,    24,    14,    14,    31,    10,    15,    15,    15,    22,
      26,   276,    22,    15,    15,   276,    22,     8,    22,    22,
       5,    15,    15,    23,    23,   179,     7,    13,    23,    27,
      27,    27,    24,    23,    23,    15,    24,    24,    22,    22,
      22,    15,    14,    22,    22,   276,    22,    24,    23,   276,
      23,     8,    23,    23,    23,    23,    23,    23,    23,    23,
      23,    23,    23,    23,    15,    24,    24,    15,    22,    22,
      22,    15,    15,    12,    23,     6,    23,    23,    23,     7,
     180,    23,    23,    23,    22,   937,    23,    23,    23,    23,
      15,    24,    24,    22,    15,    22,    22,    13,    22,    14,
      14,    24,    22,    15,    22,    22,    15,    15,    15,    15,
       7,    24,    22,    13,    15,    14,    14,    22,    22,    14,
      14,    14,    14,    14,    14,    14,    14,    14,    14,    14,
      14,    14,    14,    14,    14,    14,    14,   276,    14,    14,
      14,    14,    14,    14,    14,    14,    14,    14,    14,    14,
      14,    14,    14,    14,    31,    14,     6,     8,   276,     8,
     516,     8,    15,     7,    22,    22,    22,    22,    22,    15,
      15,    31,    24,    21,    15,     7,    14,    14,    14,    22,
      14,     6,     6,    14,    14,    14,   276,    10,    23,    22,
     261,   141,   300,     3,    22,    22,   276,   276,    15,   276,
      22,    22,    22,    10,    15,    24,    24,    15,   227,    24,
      26,    24,    24,    15,    15,    15,    15,    22,    22,    22,
     176,    15,     8,    15,    22,    22,    22,    22,    15,     8,
      15,    15,    22,    22,    22,    10,   139,    15,    15,    22,
      22,    15,    15,     8,     8,   728,    22,    15,    15,    10,
      22,    22,    22,    22,    10,    15,    22,    15,    15,    22,
      22,    15,    15,    22,    15,   722,   666,    22,   580,   909,
      22,   400,    22,   228,    22,    66,   625,   207,   104,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    37,    -1,
      -1,    -1,   203,    -1,    -1,   109,    -1,    -1,   140,   138,
      -1,   223,    -1,    -1,    -1,   145,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   332
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned short yystos[] =
{
       0,     1,    28,   279,   280,   276,    24,     0,   280,     5,
     281,    25,   287,   288,    25,   282,    32,    33,    46,   146,
     147,   283,   284,   285,   307,   309,   332,   479,   484,     5,
       5,    24,    24,    24,     6,   285,   308,   310,     5,     5,
       5,    35,    37,    38,    39,    40,    41,    42,    43,    44,
      45,   311,   312,   314,   315,   317,   319,   321,   323,   325,
     327,   329,   331,   311,   333,   485,   480,    24,   316,   318,
     320,   322,   324,   326,   328,   330,    24,     6,   312,     6,
       1,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,   336,   339,   340,    24,    25,   290,   482,
     483,   288,    29,    30,   313,    24,    24,    24,    24,    24,
      24,    24,    24,   313,   276,    23,    26,    23,    23,     6,
     340,    14,   483,     6,   481,    26,   313,   313,   313,   313,
     313,   313,   313,   313,    23,    23,     1,    69,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    83,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,    94,    95,   335,    22,    23,    26,   290,   297,
     298,   299,   300,   301,   303,   304,   305,   306,    46,   117,
     123,   125,   135,   148,   149,   334,   341,   367,   369,   371,
     390,   474,   476,   477,   478,   484,    23,    22,    22,   305,
      22,   304,    22,   303,    22,   300,    22,   298,    22,   302,
       4,    25,   289,   335,   276,    96,    97,    98,    99,   100,
     101,   102,   337,    15,    24,     5,     5,     5,     5,    14,
      24,   286,     6,   478,     9,   296,   296,    15,     9,   295,
      15,     9,   294,    15,     9,   293,    15,    15,    15,     9,
     292,   337,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   338,    22,   342,   368,
     370,   391,   290,     5,    22,    22,     7,    22,     7,    22,
       7,    22,    22,    22,     7,   338,    23,    15,     1,    24,
     343,   344,   345,   346,   347,   348,   349,   350,   351,     5,
     118,   119,   120,   121,   122,   352,   353,   354,   357,   358,
     359,   361,   363,   352,     1,    24,   136,   137,   138,   139,
     140,   141,   392,   393,   394,   395,   396,   397,   399,   400,
     401,   475,    22,    22,    15,    22,    15,    22,    15,    15,
      15,    22,    23,    22,   276,    14,     6,   344,    31,   355,
     131,   132,   133,   134,   290,   290,   360,   362,    24,     6,
     353,     6,   276,    14,    14,    14,    14,    14,    14,    14,
       6,   393,   124,   126,   150,   236,   341,   367,   369,   372,
     373,   377,   380,   381,   382,   386,   389,   403,   404,   444,
     472,   473,   484,    10,    15,    22,    15,    22,    15,    22,
      22,    22,    15,    15,    11,    21,    22,    23,    24,    26,
     291,   139,    23,   290,    23,   290,    23,   290,    23,   290,
      23,   290,    23,   290,   290,    23,    26,    27,    27,    27,
      24,   398,    23,     1,   142,   143,   144,   145,   402,     4,
       5,    24,    25,     4,     5,    24,    25,    23,    23,    24,
      24,     6,   473,    22,    22,    15,    22,    15,    15,    15,
      22,    22,    24,    14,    23,    23,    23,    23,    23,    23,
      23,    23,    23,    23,    23,    23,    23,    23,    13,   276,
     378,   387,   286,   286,    24,    24,     8,    15,    22,    15,
      22,    22,    22,    15,    15,    12,   398,    23,    23,    23,
      23,    23,    23,    23,    23,    23,    23,    23,    24,    24,
     139,   139,     5,     5,     7,    22,    22,    15,    15,    22,
      22,   356,   297,     1,    17,    18,    19,    20,   364,    13,
      14,    14,   405,   445,    22,     8,    15,    22,    22,     8,
      15,    15,   352,   276,    24,    24,   398,   398,     1,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   406,
     407,   408,   409,   410,   411,   412,   415,   416,   417,   418,
     419,   420,   421,   422,   423,   424,   425,   426,   427,   428,
     429,   430,   431,   432,   440,     1,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   412,   446,   447,   448,   449,   450,   451,
     452,   453,   454,   455,   456,   457,   458,   459,   460,   461,
     462,   463,   464,   465,   466,   467,    15,     7,    22,    15,
      15,     7,    22,    22,     6,   179,   366,    13,   379,   388,
     276,    14,    14,    14,    14,    14,    14,    14,    14,    14,
      14,    14,    14,    14,    14,    14,    14,    14,    14,    14,
      14,     6,   408,    31,   276,    14,    14,    14,    14,    14,
      14,    14,    14,    14,    14,    14,    14,    14,    14,    14,
      14,    14,     6,   448,    31,    22,    22,     8,    22,    22,
      22,     8,    15,   180,   365,    24,   127,   128,   129,   130,
     374,   375,   376,   127,   128,   129,   383,   384,   385,   229,
     230,   231,   232,   233,   234,   235,   291,   413,   414,     1,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,   213,
     214,   215,   216,   217,   218,   219,   435,   220,   221,   222,
     223,   224,   225,   226,   436,   436,   436,   435,   436,   436,
     436,   436,    21,    22,   291,    22,   291,    22,   291,    22,
     291,    22,   291,    22,   291,     1,   189,   190,   191,   192,
     193,   439,   171,   172,   173,   174,   175,   176,   433,   181,
     182,   441,     1,   254,   255,   256,   257,   258,   259,   468,
     468,   468,    21,   291,     1,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   469,   469,   469,    23,   291,
      23,   291,    23,   291,    23,   291,    23,   291,    23,   291,
       1,   270,   271,   291,   470,     1,   272,   273,   274,   275,
     471,    24,   277,    21,   291,     8,    15,     7,    15,    15,
      15,     7,    22,    14,    14,    14,    14,     6,   375,    14,
      14,    14,     6,   384,    23,   276,   227,   228,   437,   438,
     437,   437,   437,   437,   437,   437,   276,    23,   178,   176,
     434,     1,   183,   184,   185,   186,   187,   188,   443,   442,
     276,   276,   276,   276,    10,    22,    22,    22,    22,    22,
      22,    15,     4,    24,    25,    24,    24,    26,     4,    24,
      25,    24,    24,   228,   227,   276,    24,   443,    15,    15,
      15,    15,    15,    15,    22,   298,    22,    22,    22,    22,
      22,    22,    15,     8,    15,    15,    15,     8,    15,    22,
      10,    22,    22,    22,    10,    22,    15,    15,    15,    15,
      22,    22,    22,    22,    15,     8,    15,     8,    22,    10,
      22,    10,    15,    15,    22,    22,    15,    22,    15,    22,
      15,    22,    15,    22
};

#if ! defined (YYSIZE_T) && defined (__SIZE_TYPE__)
# define YYSIZE_T __SIZE_TYPE__
#endif
#if ! defined (YYSIZE_T) && defined (size_t)
# define YYSIZE_T size_t
#endif
#if ! defined (YYSIZE_T)
# if defined (__STDC__) || defined (__cplusplus)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# endif
#endif
#if ! defined (YYSIZE_T)
# define YYSIZE_T unsigned int
#endif

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrlab1

/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK;						\
      goto yybackup;						\
    }								\
  else								\
    { 								\
      yyerror ("syntax error: cannot back up");\
      YYERROR;							\
    }								\
while (0)

#define YYTERROR	1
#define YYERRCODE	256

/* YYLLOC_DEFAULT -- Compute the default location (before the actions
   are run).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)         \
  Current.first_line   = Rhs[1].first_line;      \
  Current.first_column = Rhs[1].first_column;    \
  Current.last_line    = Rhs[N].last_line;       \
  Current.last_column  = Rhs[N].last_column;
#endif

/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (0)

# define YYDSYMPRINT(Args)			\
do {						\
  if (yydebug)					\
    yysymprint Args;				\
} while (0)

# define YYDSYMPRINTF(Title, Token, Value, Location)		\
do {								\
  if (yydebug)							\
    {								\
      YYFPRINTF (stderr, "%s ", Title);				\
      yysymprint (stderr, 					\
                  Token, Value);	\
      YYFPRINTF (stderr, "\n");					\
    }								\
} while (0)

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (cinluded).                                                   |
`------------------------------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yy_stack_print (short *bottom, short *top)
#else
static void
yy_stack_print (bottom, top)
    short *bottom;
    short *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (/* Nothing. */; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yy_reduce_print (int yyrule)
#else
static void
yy_reduce_print (yyrule)
    int yyrule;
#endif
{
  int yyi;
  unsigned int yylineno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %u), ",
             yyrule - 1, yylineno);
  /* Print the symbols being reduced, and their result.  */
  for (yyi = yyprhs[yyrule]; 0 <= yyrhs[yyi]; yyi++)
    YYFPRINTF (stderr, "%s ", yytname [yyrhs[yyi]]);
  YYFPRINTF (stderr, "-> %s\n", yytname [yyr1[yyrule]]);
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (Rule);		\
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YYDSYMPRINT(Args)
# define YYDSYMPRINTF(Title, Token, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   SIZE_MAX < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#if YYMAXDEPTH == 0
# undef YYMAXDEPTH
#endif

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined (__GLIBC__) && defined (_STRING_H)
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
static YYSIZE_T
#   if defined (__STDC__) || defined (__cplusplus)
yystrlen (const char *yystr)
#   else
yystrlen (yystr)
     const char *yystr;
#   endif
{
  register const char *yys = yystr;

  while (*yys++ != '\0')
    continue;

  return yys - yystr - 1;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined (__GLIBC__) && defined (_STRING_H) && defined (_GNU_SOURCE)
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
#   if defined (__STDC__) || defined (__cplusplus)
yystpcpy (char *yydest, const char *yysrc)
#   else
yystpcpy (yydest, yysrc)
     char *yydest;
     const char *yysrc;
#   endif
{
  register char *yyd = yydest;
  register const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

#endif /* !YYERROR_VERBOSE */



#if YYDEBUG
/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yysymprint (FILE *yyoutput, int yytype, YYSTYPE *yyvaluep)
#else
static void
yysymprint (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvaluep;

  if (yytype < YYNTOKENS)
    {
      YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
# ifdef YYPRINT
      YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# endif
    }
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  switch (yytype)
    {
      default:
        break;
    }
  YYFPRINTF (yyoutput, ")");
}

#endif /* ! YYDEBUG */
/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yydestruct (int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yytype, yyvaluep)
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvaluep;

  switch (yytype)
    {

      default:
        break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
int yyparse (void *YYPARSE_PARAM);
# else
int yyparse ();
# endif
#else /* ! YYPARSE_PARAM */
#if defined (__STDC__) || defined (__cplusplus)
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
int yyparse (void *YYPARSE_PARAM)
# else
int yyparse (YYPARSE_PARAM)
  void *YYPARSE_PARAM;
# endif
#else /* ! YYPARSE_PARAM */
#if defined (__STDC__) || defined (__cplusplus)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  register int yystate;
  register int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken = 0;

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  short	yyssa[YYINITDEPTH];
  short *yyss = yyssa;
  register short *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  register YYSTYPE *yyvsp;



#define YYPOPSTACK   (yyvsp--, yyssp--)

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* When reducing, the number of symbols on the RHS of the reduced
     rule.  */
  int yylen;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed. so pushing a state here evens the stacks.
     */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack. Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	short *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow ("parser stack overflow",
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyoverflowlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyoverflowlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	short *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyoverflowlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

/* Do appropriate processing given the current state.  */
/* Read a lookahead token if we need one and don't already have one.  */
/* yyresume: */

  /* First try to decide what to do without reference to lookahead token.  */

  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YYDSYMPRINTF ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Shift the lookahead token.  */
  YYDPRINTF ((stderr, "Shifting token %s, ", yytname[yytoken]));

  /* Discard the token being shifted unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  *++yyvsp = yylval;


  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  yystate = yyn;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 4:
#line 424 "NSFGrammar.y"
    {
                g_bGlobalAttributes = false;
                g_pkCurrAttribTable = 0;
                g_uiCurrPDStream = 0;    
                g_bCurrPDFixedFunction = false;
                g_pkCurrPackingDef = 0;
                g_pkCurrRequirements = 0;
                g_uiCurrImplementation = 0;
                g_pkCurrImplementation = 0;
                g_pkCurrRSGroup = 0;
                g_pkCurrConstantMap = 0;
                g_uiCurrPassIndex = 0;
                g_pkCurrPass = 0;
                g_pkCurrTextureStage = 0;
                
                g_pkCurrShader = new NSFParsedShader();
                if (g_pkCurrShader)
                {
                    g_kParsedShaderList.AddTail(g_pkCurrShader);
                    g_pkCurrNSBShader = g_pkCurrShader->GetShader();
                    g_pkCurrNSBShader->SetName(yyvsp[-1].sval);
                    g_uiCurrImplementation = 0;
                }
                else
                {
                    DebugStringOut("Failed to create NSFParsedShader!\n");
                }
                
                g_iDSOIndent = 0;
                sprintf(g_szDSO, "\nNSF Shader - %s\n",yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            ;}
    break;

  case 5:
#line 458 "NSFGrammar.y"
    {
                    sprintf(g_szDSO, "Description: %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                    
                    if (g_pkCurrNSBShader)
                        g_pkCurrNSBShader->SetDescription(yyvsp[0].sval);
                        
                    if (yyvsp[0].sval && strcmp(yyvsp[0].sval, ""))
                        delete [] yyvsp[0].sval;
                ;}
    break;

  case 6:
#line 470 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Completed NSF Shader - %s\n",yyvsp[-6].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrShader = 0;
                g_pkCurrNSBShader = 0;
                
                delete [] yyvsp[-6].sval;
            ;}
    break;

  case 7:
#line 481 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: shader");
                yyclearin;
            ;}
    break;

  case 17:
#line 509 "NSFGrammar.y"
    {   yyval.sval = "";    ;}
    break;

  case 18:
#line 510 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 19:
#line 515 "NSFGrammar.y"
    {
                yyval.sval = yyvsp[0].sval;
            ;}
    break;

  case 20:
#line 519 "NSFGrammar.y"
    {
                yyval.sval = strcat(yyvsp[-1].sval, yyvsp[0].sval);
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 21:
#line 526 "NSFGrammar.y"
    {   yyval.sval = "";    ;}
    break;

  case 22:
#line 527 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 23:
#line 531 "NSFGrammar.y"
    {   yyval.sval = "";    ;}
    break;

  case 24:
#line 532 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 25:
#line 533 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 26:
#line 537 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 27:
#line 538 "NSFGrammar.y"
    {   yyval.sval = yyvsp[0].sval;    ;}
    break;

  case 28:
#line 542 "NSFGrammar.y"
    {   yyval.sval = yyvsp[-1].sval;    ;}
    break;

  case 29:
#line 550 "NSFGrammar.y"
    {
                g_bRanged = false;
            ;}
    break;

  case 30:
#line 561 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-17].fval);
                AddFloatToLowArray(yyvsp[-15].fval);
                AddFloatToLowArray(yyvsp[-13].fval);
                AddFloatToLowArray(yyvsp[-11].fval);
                AddFloatToHighArray(yyvsp[-8].fval);
                AddFloatToHighArray(yyvsp[-6].fval);
                AddFloatToHighArray(yyvsp[-4].fval);
                AddFloatToHighArray(yyvsp[-2].fval);
            ;}
    break;

  case 31:
#line 580 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-13].fval);
                AddFloatToLowArray(yyvsp[-11].fval);
                AddFloatToLowArray(yyvsp[-9].fval);
                AddFloatToHighArray(yyvsp[-6].fval);
                AddFloatToHighArray(yyvsp[-4].fval);
                AddFloatToHighArray(yyvsp[-2].fval);
            ;}
    break;

  case 32:
#line 593 "NSFGrammar.y"
    {
                g_bRanged = false;
            ;}
    break;

  case 33:
#line 604 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-17].fval);
                AddFloatToLowArray(yyvsp[-15].fval);
                AddFloatToLowArray(yyvsp[-13].fval);
                AddFloatToLowArray(yyvsp[-11].fval);
                AddFloatToHighArray(yyvsp[-8].fval);
                AddFloatToHighArray(yyvsp[-6].fval);
                AddFloatToHighArray(yyvsp[-4].fval);
                AddFloatToHighArray(yyvsp[-2].fval);
            ;}
    break;

  case 34:
#line 619 "NSFGrammar.y"
    {
                g_bRanged = false;
            ;}
    break;

  case 35:
#line 630 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-13].fval);
                AddFloatToLowArray(yyvsp[-11].fval);
                AddFloatToLowArray(yyvsp[-9].fval);
                AddFloatToHighArray(yyvsp[-6].fval);
                AddFloatToHighArray(yyvsp[-4].fval);
                AddFloatToHighArray(yyvsp[-2].fval);
            ;}
    break;

  case 36:
#line 643 "NSFGrammar.y"
    {
                g_bRanged = false;
            ;}
    break;

  case 37:
#line 650 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-9].fval);
                AddFloatToLowArray(yyvsp[-7].fval);
                AddFloatToHighArray(yyvsp[-4].fval);
                AddFloatToHighArray(yyvsp[-2].fval);
            ;}
    break;

  case 38:
#line 661 "NSFGrammar.y"
    {
                g_bRanged = false;
            ;}
    break;

  case 39:
#line 665 "NSFGrammar.y"
    {
                g_bRanged    = true;
                AddFloatToLowArray(yyvsp[-2].fval);
                AddFloatToHighArray(yyvsp[-1].fval);
            ;}
    break;

  case 48:
#line 691 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-30].fval);
                AddFloatToValueArray(yyvsp[-28].fval);
                AddFloatToValueArray(yyvsp[-26].fval);
                AddFloatToValueArray(yyvsp[-24].fval);
                AddFloatToValueArray(yyvsp[-22].fval);
                AddFloatToValueArray(yyvsp[-20].fval);
                AddFloatToValueArray(yyvsp[-18].fval);
                AddFloatToValueArray(yyvsp[-16].fval);
                AddFloatToValueArray(yyvsp[-14].fval);
                AddFloatToValueArray(yyvsp[-12].fval);
                AddFloatToValueArray(yyvsp[-10].fval);
                AddFloatToValueArray(yyvsp[-8].fval);
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 49:
#line 715 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-22].fval);
                AddFloatToValueArray(yyvsp[-20].fval);
                AddFloatToValueArray(yyvsp[-18].fval);
                AddFloatToValueArray(yyvsp[-16].fval);
                AddFloatToValueArray(yyvsp[-14].fval);
                AddFloatToValueArray(yyvsp[-12].fval);
                AddFloatToValueArray(yyvsp[-10].fval);
                AddFloatToValueArray(yyvsp[-8].fval);
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 50:
#line 735 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-16].fval);
                AddFloatToValueArray(yyvsp[-14].fval);
                AddFloatToValueArray(yyvsp[-12].fval);
                AddFloatToValueArray(yyvsp[-10].fval);
                AddFloatToValueArray(yyvsp[-8].fval);
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 51:
#line 751 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-14].fval);
                AddFloatToValueArray(yyvsp[-12].fval);
                AddFloatToValueArray(yyvsp[-10].fval);
                AddFloatToValueArray(yyvsp[-8].fval);
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 52:
#line 765 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 53:
#line 772 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 54:
#line 781 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-6].fval);
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 55:
#line 791 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-4].fval);
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 56:
#line 800 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[-2].fval);
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 57:
#line 808 "NSFGrammar.y"
    {
                AddFloatToValueArray(yyvsp[0].fval);
            ;}
    break;

  case 58:
#line 820 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Attribute Table Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = false;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetAttributeTable();
                }
                else
                {
                    g_pkCurrAttribTable = 0;
                }
            ;}
    break;

  case 59:
#line 838 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Attribute Table End\n");
                DebugStringOut(g_szDSO);
                g_pkCurrAttribTable = 0;
            ;}
    break;

  case 60:
#line 849 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Global Attribute Table Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = true;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetGlobalAttributeTable();
                }
                else
                {
                    g_pkCurrAttribTable = 0;
                }
            ;}
    break;

  case 61:
#line 867 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Global Attribute Table End\n");
                DebugStringOut(g_szDSO);
                g_pkCurrAttribTable = 0;
            ;}
    break;

  case 74:
#line 898 "NSFGrammar.y"
    {   yyval.bval = true;      ;}
    break;

  case 75:
#line 899 "NSFGrammar.y"
    {   yyval.bval = false;     ;}
    break;

  case 76:
#line 908 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Bool(
                        yyvsp[-2].sval, 0, yyvsp[-1].bval ? false : true, yyvsp[0].bval))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Bool at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
                    }
                }                
                sprintf(g_szDSO, "    Boolean: %16s - %6s - %s\n",
                    yyvsp[-2].sval, yyvsp[-1].bval ? "ARTIST" : "HIDDEN", 
                    yyvsp[0].bval ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 77:
#line 934 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 78:
#line 942 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_UnsignedInt(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, (unsigned int)yyvsp[-1].ival,
                            (unsigned int)g_afLowValues[0], 
                            (unsigned int)g_afHighValues[0]))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_UnsignedInt at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_UnsignedInt(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, (unsigned int)yyvsp[-1].ival))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_UnsignedInt at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                }                

                sprintf(g_szDSO, "       uint: %16s - %6s - %d\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", (int)yyvsp[-1].ival);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[%4d..%4d]\n", 
                        (unsigned int)g_afLowValues[0], 
                        (unsigned int)g_afHighValues[0]);
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 79:
#line 993 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 80:
#line 1001 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Float(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, yyvsp[-1].fval,
                            g_afLowValues[0], g_afHighValues[0]))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Float at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Float(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, yyvsp[-1].fval))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Float at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                }                

                sprintf(g_szDSO, "      Float: %16s - %6s - %8.5f\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", yyvsp[-1].fval);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[%8.5f..%8.5f]\n",
                        g_afLowValues[0], g_afHighValues[0]);
                    DebugStringOut(g_szDSO);
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 81:
#line 1051 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 82:
#line 1059 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point2(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point2 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point2(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point2 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point2: %16s - %6s - "
                    "%8.5f,%8.5f\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f)..(%8.5f,%8.5f)]\n",
                        g_afLowValues[0], g_afLowValues[1],
                        g_afHighValues[0], g_afHighValues[1]);
                    DebugStringOut(g_szDSO);
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 83:
#line 1113 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 84:
#line 1121 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point3(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point3 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point3(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point3 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point3: %16s - %6s - "
                    "%8.5f,%8.5f,%8.5f\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1], g_afValues[2]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f,%8.5f)..(%8.5f,%8.5f,%8.5f)]"
                        "\n",
                        g_afLowValues[0], g_afLowValues[1], g_afLowValues[2],
                        g_afHighValues[0], g_afHighValues[1], g_afHighValues[2]);
                    DebugStringOut(g_szDSO);
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 85:
#line 1176 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 86:
#line 1184 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point4(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point4 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point4(
                            yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point4 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), yyvsp[-3].sval);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point4: %16s - %6s - "
                    "%8.5f,%8.5f,%8.5f,%8.5f\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1], 
                    g_afValues[2], g_afValues[3]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f,%8.5f,%8.5f).."
                        "(%8.5f,%8.5f,%8.5f,%8.5f)]\n",
                        g_afLowValues[0], g_afLowValues[1], 
                        g_afLowValues[2], g_afLowValues[3],
                        g_afHighValues[0], g_afHighValues[1], 
                        g_afHighValues[2], g_afHighValues[3]);
                    DebugStringOut(g_szDSO);
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 87:
#line 1242 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 88:
#line 1249 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Matrix3(
                            yyvsp[-2].sval, 0, yyvsp[-1].bval ? false : true, g_afValues))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Matrix3 at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
                    }
                }                

                sprintf(g_szDSO, 
                    "    Matrix3: %16s - %6s - %8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f\n",
                    yyvsp[-2].sval, yyvsp[-1].bval ? "ARTIST" : "HIDDEN", 
                              g_afValues[0], g_afValues[1], g_afValues[2],
                    " ", " ", g_afValues[3], g_afValues[4], g_afValues[5],
                    " ", " ", g_afValues[6], g_afValues[7], g_afValues[8]);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 89:
#line 1281 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 90:
#line 1288 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Matrix4(
                            yyvsp[-2].sval, 0, yyvsp[-1].bval ? false : true, g_afValues))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Matrix4 at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
                    }
                }                

                sprintf(g_szDSO, 
                    "  Transform: %16s - %6s - %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n",
                    yyvsp[-2].sval, yyvsp[-1].bval ? "ARTIST" : "HIDDEN", 
                              g_afValues[ 0], g_afValues[ 1], 
                              g_afValues[ 2], g_afValues[ 3],
                    " ", " ", g_afValues[ 4], g_afValues[ 5], 
                              g_afValues[ 6], g_afValues[ 7],
                    " ", " ", g_afValues[ 8], g_afValues[ 9], 
                              g_afValues[10], g_afValues[11],
                    " ", " ", g_afValues[12], g_afValues[13], 
                              g_afValues[14], g_afValues[15]);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 91:
#line 1326 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 92:
#line 1334 "NSFGrammar.y"
    {
                if (g_uiFloatValues == 3)
                {
                    if (g_pkCurrAttribTable)
                    {
                        if (g_bRanged && !g_bGlobalAttributes)
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_Color(
                                yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_Color at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), yyvsp[-3].sval);
                            }
                        }
                        else
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_Color(
                                yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_Color at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), yyvsp[-3].sval);
                            }
                        }
                    }                

                    sprintf(g_szDSO, "      Color: %16s - %6s - "
                        "%8.5f,%8.5f,%8.5f\n",
                        yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", 
                        g_afValues[0], g_afValues[1], g_afValues[2]);
                    DebugStringOut(g_szDSO);
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        sprintf(g_szDSO, "             Range: "
                            "[(%8.5f,%8.5f,%8.5f).."
                            "(%8.5f,%8.5f,%8.5f)]\n",
                            g_afLowValues[0], g_afLowValues[1], 
                            g_afLowValues[2],
                            g_afHighValues[0], g_afHighValues[1], 
                            g_afHighValues[2]);
                        DebugStringOut(g_szDSO);
                    }
                }
                else
                {
                    if (g_pkCurrAttribTable)
                    {
                        if (g_bRanged && !g_bGlobalAttributes)
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_ColorA(
                                yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_ColorA at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), yyvsp[-3].sval);
                            }
                        }
                        else
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_ColorA(
                                yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_ColorA at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), yyvsp[-3].sval);
                            }
                        }
                    }                

                    sprintf(g_szDSO, "     ColorA: %16s - %6s - "
                        "%8.5f,%8.5f,%8.5f,%8.5f\n",
                        yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", 
                        g_afValues[0], g_afValues[1], 
                        g_afValues[2], g_afValues[3]);
                    DebugStringOut(g_szDSO);
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        sprintf(g_szDSO, "             Range: "
                            "[(%8.5f,%8.5f,%8.5f,%8.5f).."
                            "(%8.5f,%8.5f,%8.5f,%8.5f)]\n",
                            g_afLowValues[0], g_afLowValues[1], 
                            g_afLowValues[2], g_afLowValues[3],
                            g_afHighValues[0], g_afHighValues[1], 
                            g_afHighValues[2], g_afHighValues[3]);
                        DebugStringOut(g_szDSO);
                    }
                }

                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 93:
#line 1446 "NSFGrammar.y"
    {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Texture(
                        yyvsp[-3].sval, 0, yyvsp[-2].bval ? false : true, (unsigned int)yyvsp[-1].ival, yyvsp[0].sval))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Texture at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].bval);
                    }
                }                
                sprintf(g_szDSO, "    Texture: %16s - %6s - Slot %d\n",
                    yyvsp[-3].sval, yyvsp[-2].bval ? "ARTIST" : "HIDDEN", (int)yyvsp[-1].ival);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[-3].sval;
                if (strcmp(yyvsp[0].sval, ""))
                    delete [] yyvsp[0].sval;
            ;}
    break;

  case 94:
#line 1477 "NSFGrammar.y"
    {
                if (g_pkCurrNSBShader)
                {
                    g_pkCurrPackingDef = 
                        g_pkCurrNSBShader->GetPackingDef(yyvsp[-1].sval, true);
                }
                else
                {
                    g_pkCurrPackingDef = 0;
                }

                g_bCurrPDFixedFunction = false;
                
                sprintf(g_szDSO, "PackingDefinition Start %s\n", yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            ;}
    break;

  case 95:
#line 1496 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PackingDefinition End %s\n", yyvsp[-4].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrPackingDef = 0;
                
                delete [] yyvsp[-4].sval;
            ;}
    break;

  case 96:
#line 1510 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Using PackingDefinition %s\n",yyvsp[0].sval);
                DebugStringOut(g_szDSO);
                if (g_pkCurrNSBShader)
                {
                    NSBPackingDef* pkPackingDef = 
                        g_pkCurrNSBShader->GetPackingDef(yyvsp[0].sval, false);
                    if (!pkPackingDef)
                    {
                        sprintf(g_szDSO, "    WARNING: PackingDefinition %s "
                            "NOT FOUND\n",yyvsp[0].sval);
                        DebugStringOut(g_szDSO);
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition %s\n"
                            "    at line %d\n"
                            "    NOT FOUND!\n",
                            g_pkFile->GetFilename(), yyvsp[0].sval, 
                            NSFParserGetLineNumber());
                    }
                    else
                    {
                        if (g_pkCurrImplementation)
                            g_pkCurrImplementation->SetPackingDef(yyvsp[0].sval);
                    }
                }

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 97:
#line 1542 "NSFGrammar.y"
    {   yyval.ival = 0x7fffffff;                            ;}
    break;

  case 98:
#line 1543 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT1;        ;}
    break;

  case 99:
#line 1544 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT2;        ;}
    break;

  case 100:
#line 1545 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT3;        ;}
    break;

  case 101:
#line 1546 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT4;        ;}
    break;

  case 102:
#line 1547 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_UBYTECOLOR;    ;}
    break;

  case 103:
#line 1548 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_SHORT1;        ;}
    break;

  case 104:
#line 1549 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_SHORT2;        ;}
    break;

  case 105:
#line 1550 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_SHORT3;        ;}
    break;

  case 106:
#line 1551 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_SHORT4;        ;}
    break;

  case 107:
#line 1552 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_UBYTE4;        ;}
    break;

  case 108:
#line 1553 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMSHORT1;    ;}
    break;

  case 109:
#line 1554 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMSHORT2;    ;}
    break;

  case 110:
#line 1555 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMSHORT3;    ;}
    break;

  case 111:
#line 1556 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMSHORT4;    ;}
    break;

  case 112:
#line 1557 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMPACKED3;   ;}
    break;

  case 113:
#line 1558 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_PBYTE1;        ;}
    break;

  case 114:
#line 1559 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_PBYTE2;        ;}
    break;

  case 115:
#line 1560 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_PBYTE3;        ;}
    break;

  case 116:
#line 1561 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_PBYTE4;        ;}
    break;

  case 117:
#line 1562 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT2H;       ;}
    break;

  case 118:
#line 1563 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMUBYTE4;    ;}
    break;

  case 119:
#line 1564 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMUSHORT2;   ;}
    break;

  case 120:
#line 1565 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMUSHORT4;   ;}
    break;

  case 121:
#line 1566 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_UDEC3;         ;}
    break;

  case 122:
#line 1567 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_NORMDEC3;      ;}
    break;

  case 123:
#line 1568 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT16_2;     ;}
    break;

  case 124:
#line 1569 "NSFGrammar.y"
    {   yyval.ival = NSBPackingDef::NID3DPDT_FLOAT16_4;     ;}
    break;

  case 125:
#line 1571 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: packing_definition_type");
                yyclearin;
            ;}
    break;

  case 126:
#line 1578 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION;       ;}
    break;

  case 127:
#line 1579 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_BLENDWEIGHT;    ;}
    break;

  case 128:
#line 1580 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_BLENDINDICES;   ;}
    break;

  case 129:
#line 1581 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL;         ;}
    break;

  case 130:
#line 1582 "NSFGrammar.y"
    {   yyval.ival =    0;                                                  ;}
    break;

  case 131:
#line 1583 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_COLOR;          ;}
    break;

  case 132:
#line 1584 "NSFGrammar.y"
    {   yyval.ival =    0;                                                  ;}
    break;

  case 133:
#line 1585 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0;      ;}
    break;

  case 134:
#line 1586 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD1;      ;}
    break;

  case 135:
#line 1587 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD2;      ;}
    break;

  case 136:
#line 1588 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD3;      ;}
    break;

  case 137:
#line 1589 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD4;      ;}
    break;

  case 138:
#line 1590 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD5;      ;}
    break;

  case 139:
#line 1591 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD6;      ;}
    break;

  case 140:
#line 1592 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD7;      ;}
    break;

  case 141:
#line 1593 "NSFGrammar.y"
    {   yyval.ival =    0;                                                  ;}
    break;

  case 142:
#line 1594 "NSFGrammar.y"
    {   yyval.ival =    0;                                                  ;}
    break;

  case 143:
#line 1595 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_TANGENT;        ;}
    break;

  case 144:
#line 1596 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SHADERPARAM_NI_BINORMAL;       ;}
    break;

  case 145:
#line 1600 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_DEFAULT;            ;}
    break;

  case 146:
#line 1601 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_PARTIALU;           ;}
    break;

  case 147:
#line 1602 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_PARTIALV;           ;}
    break;

  case 148:
#line 1603 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_CROSSUV;            ;}
    break;

  case 149:
#line 1604 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_UV;                 ;}
    break;

  case 150:
#line 1605 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_LOOKUP;             ;}
    break;

  case 151:
#line 1606 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPTESS_LOOKUPPRESAMPLED;   ;}
    break;

  case 152:
#line 1610 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_POSITION;      ;}
    break;

  case 153:
#line 1611 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_BLENDWEIGHT;   ;}
    break;

  case 154:
#line 1612 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_BLENDINDICES;  ;}
    break;

  case 155:
#line 1613 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_NORMAL;        ;}
    break;

  case 156:
#line 1614 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_PSIZE;         ;}
    break;

  case 157:
#line 1615 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_TEXCOORD;      ;}
    break;

  case 158:
#line 1616 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_TANGENT;       ;}
    break;

  case 159:
#line 1617 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_BINORMAL;      ;}
    break;

  case 160:
#line 1618 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_TESSFACTOR;    ;}
    break;

  case 161:
#line 1619 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_POSITIONT;     ;}
    break;

  case 162:
#line 1620 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_COLOR;         ;}
    break;

  case 163:
#line 1621 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_FOG;           ;}
    break;

  case 164:
#line 1622 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_DEPTH;         ;}
    break;

  case 165:
#line 1623 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderDeclaration::SPUSAGE_SAMPLE;        ;}
    break;

  case 168:
#line 1630 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: packing_definition_entries");
                yyclearin;
            ;}
    break;

  case 169:
#line 1638 "NSFGrammar.y"
    {
                g_uiCurrPDStream    = (unsigned int)yyvsp[0].ival;
                sprintf(g_szDSO, "Stream %d\n", g_uiCurrPDStream);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 170:
#line 1644 "NSFGrammar.y"
    {
                g_bCurrPDFixedFunction = yyvsp[0].bval;
                if (g_pkCurrPackingDef)
                    g_pkCurrPackingDef->SetFixedFunction(yyvsp[0].bval);
            ;}
    break;

  case 171:
#line 1656 "NSFGrammar.y"
    {
                unsigned int uiParam = 
                    NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK;
                uiParam |= yyvsp[-5].ival;
                unsigned int uiRegister = (unsigned int)yyvsp[-4].ival;

                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)yyvsp[-3].ival;
                NiD3DShaderDeclaration::ShaderParameterTesselator eTess = 
                    (NiD3DShaderDeclaration::ShaderParameterTesselator)yyvsp[-2].ival;
                NiD3DShaderDeclaration::ShaderParameterUsage eUsage = 
                    (NiD3DShaderDeclaration::ShaderParameterUsage)yyvsp[-1].ival;
                unsigned int uiUsageIndex = (unsigned int)yyvsp[0].ival;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType, 
                        eTess, eUsage, uiUsageIndex))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s - "
                    "0x%08x, 0x%08x, 0x%08x\n", 
                    pszParam, (int)yyvsp[-5].ival, uiRegister, pszType, eTess, eUsage, 
                    uiUsageIndex);
                DebugStringOut(g_szDSO);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s\n", 
                    pszParam, (int)yyvsp[-5].ival, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 172:
#line 1701 "NSFGrammar.y"
    {
                unsigned int uiParam = 
                    NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK;
                uiParam |= yyvsp[-2].ival;
                unsigned int uiRegister = (unsigned int)yyvsp[-1].ival;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)yyvsp[0].ival;
                
                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(g_uiCurrPDStream, 
                        uiRegister, uiParam, eType,

                        NiD3DShaderDeclaration::SPTESS_DEFAULT, 
                        NiD3DShaderDeclaration::SPUSAGE_COUNT, 0))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }
                
                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s\n", 
                    pszParam, (int)yyvsp[-2].ival, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 173:
#line 1741 "NSFGrammar.y"
    {
                unsigned int uiParam = yyvsp[-5].ival;
                unsigned int uiRegister = (unsigned int)yyvsp[-4].ival;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)yyvsp[-3].ival;
                NiD3DShaderDeclaration::ShaderParameterTesselator eTess = 
                    (NiD3DShaderDeclaration::ShaderParameterTesselator)yyvsp[-2].ival;
                NiD3DShaderDeclaration::ShaderParameterUsage eUsage = 
                    (NiD3DShaderDeclaration::ShaderParameterUsage)yyvsp[-1].ival;
                unsigned int uiUsageIndex = (unsigned int)yyvsp[0].ival;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType, 
                        eTess, eUsage, uiUsageIndex))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s    - Reg %3d - %16s - "
                    "0x%08x, 0x%08x, 0x%08x\n", 
                    pszParam, uiRegister, pszType, eTess, eUsage, 
                    uiUsageIndex);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 174:
#line 1779 "NSFGrammar.y"
    {
                unsigned int uiParam = yyvsp[-2].ival;
                unsigned int uiRegister = (unsigned int)yyvsp[-1].ival;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)yyvsp[0].ival;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType,
                        NiD3DShaderDeclaration::SPTESS_DEFAULT, 
                        NiD3DShaderDeclaration::SPUSAGE_COUNT, 0))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s    - Reg %3d - %16s\n", 
                    pszParam, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 175:
#line 1818 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "RenderState List Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            
                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrRSGroup = g_pkCurrPass->GetRenderStateGroup();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRSGroup = 
                        g_pkCurrImplementation->GetRenderStateGroup();
                }
                else
                {
                    g_pkCurrRSGroup = 0;
                }
            ;}
    break;

  case 176:
#line 1841 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "RenderState List End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrRSGroup = 0;
            ;}
    break;

  case 179:
#line 1857 "NSFGrammar.y"
    {
                g_pkCurrRSGroup->SetState(g_uiCurrStateState, 
                    g_uiCurrStateValue, true);

                DebugStringOut("    SAVE\n", false);
            ;}
    break;

  case 180:
#line 1864 "NSFGrammar.y"
    {
                g_pkCurrRSGroup->SetState(g_uiCurrStateState, 
                    g_uiCurrStateValue, false);

                DebugStringOut("\n", false);
            ;}
    break;

  case 187:
#line 1883 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: renderstate_entry");
                yyclearin;
            ;}
    break;

  case 188:
#line 1891 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }
                
                sprintf(g_szDSO, "    %32s = ATTRIBUTE - %s", yyvsp[-2].sval, yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[-2].sval;
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 189:
#line 1914 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue; 
                if (!NSBRenderStates::LookupRenderStateValue(eRS, yyvsp[0].sval, 
                    uiValue))
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    Invalid RenderStateValue (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[0].sval, 
                        NSFParserGetLineNumber());
                }

                sprintf(g_szDSO, "    %32s = %s", yyvsp[-2].sval, yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] yyvsp[-2].sval;
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 190:
#line 1952 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = yyvsp[0].bval ? 1 : 0;
                sprintf(g_szDSO, "    %32s = %s", yyvsp[-2].sval, 
                    yyvsp[0].bval ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 191:
#line 1979 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = F2DW(yyvsp[0].fval);
                sprintf(g_szDSO, "    %32s = %8.5f", yyvsp[-2].sval, yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 192:
#line 2005 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = yyvsp[0].dword;
                sprintf(g_szDSO, "    %32s = 0x%08x", yyvsp[-2].sval, yyvsp[0].dword);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 193:
#line 2028 "NSFGrammar.y"
    {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState(yyvsp[-2].sval);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), yyvsp[-2].sval, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = yyvsp[0].ival;
                sprintf(g_szDSO, "    %32s = 0x%08x", yyvsp[-2].sval, yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 202:
#line 2071 "NSFGrammar.y"
    {
                if (g_bConstantMapPlatformBlock)
                {
                    NSFParsererror("Syntax Error: "
                        "Embedded ConstantMap Platform-block");
                }
                sprintf(g_szDSO, "ConstantMap Platform-block Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                g_bConstantMapPlatformBlock = true;
            ;}
    break;

  case 203:
#line 2083 "NSFGrammar.y"
    {
					g_uiCurrentPlatforms = yyvsp[0].ival;
				;}
    break;

  case 204:
#line 2088 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "ConstantMap Platform-block End\n");
                DebugStringOut(g_szDSO);
                g_bConstantMapPlatformBlock = false;
            ;}
    break;

  case 205:
#line 2097 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 3 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }
                else
                {
    		        g_pkCurrConstantMap->AddEntry("BoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix3              "
                    "%3d %3d %3d\n", (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 206:
#line 2133 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 3 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }
                else
                {
    		        g_pkCurrConstantMap->AddEntry("BoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix3              "
                    "%24s %3d %3d\n", yyvsp[-2].sval, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 207:
#line 2171 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 4 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("BoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix4              "
                    "%3d %3d %3d\n", (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 208:
#line 2207 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 4 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("BoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix4              "
                    "%24s %3d %3d\n", yyvsp[-2].sval, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval
            ;}
    break;

  case 209:
#line 2245 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 3 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%3d %3d %3d\n", (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 210:
#line 2281 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 3 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%24s %3d %3d\n", yyvsp[-2].sval, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval
            ;}
    break;

  case 211:
#line 2319 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 4 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)yyvsp[-2].ival, uiRegCount, (char*)0);
                }
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%3d %3d %3d\n", (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 212:
#line 2355 "NSFGrammar.y"
    {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)yyvsp[-1].ival |
                    ((unsigned int)yyvsp[0].ival << 16);
                unsigned int uiRegCount = 4 * (unsigned int)yyvsp[0].ival;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, yyvsp[-2].sval);
                }
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%24s %3d %3d\n", yyvsp[-2].sval, (int)yyvsp[-1].ival, int(yyvsp[0].ival));
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval
            ;}
    break;

  case 213:
#line 2393 "NSFGrammar.y"
    {
                // Name, RegStart, Extra
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, yyvsp[-2].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, (unsigned int)yyvsp[-1].ival, 0, 0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry(yyvsp[-2].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, (unsigned int)yyvsp[-1].ival, 0, 0);
                }
                            
                sprintf(g_szDSO, "    Defined: %24s %3d %3d\n",
                    yyvsp[-2].sval, (int)yyvsp[-1].ival, (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 214:
#line 2416 "NSFGrammar.y"
    {
                // Name, VariableName, Extra
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, yyvsp[-2].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, -1, 0, yyvsp[-1].sval);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry(yyvsp[-2].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, -1, 0, yyvsp[-1].sval);
                }
                
                sprintf(g_szDSO, "    Defined: %24s %3d %24s %3d\n",
                    yyvsp[-2].sval, -1, yyvsp[-1].sval, (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-2].sval;
                delete [] yyvsp[-1].sval;
            ;}
    break;

  case 215:
#line 2443 "NSFGrammar.y"
    {
                // Name, type, RegStart, RegCount, Extra
                unsigned int uiAType = DecodeAttribTypeString(yyvsp[-3].sval);
                
                unsigned int uiFlags = uiAType | 
                    NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, yyvsp[-3].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, (unsigned int)yyvsp[-2].ival, 
                        (unsigned int)yyvsp[-1].ival, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry(yyvsp[-3].sval, uiFlags, 
                        (unsigned int)yyvsp[0].ival, (unsigned int)yyvsp[-2].ival, 
                        (unsigned int)yyvsp[-1].ival, (char*)0);
                }
                
                sprintf(g_szDSO, "     Attrib: %24s %3d %3d %3d\n",
                    yyvsp[-3].sval, (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
                
                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 216:
#line 2473 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 217:
#line 2478 "NSFGrammar.y"
    {
                // Name, RegStart, RegCount, Values
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, yyvsp[-3].sval, uiFlags, 
                        0, (unsigned int)yyvsp[-2].ival, (unsigned int)yyvsp[-1].ival, (char*)0, 
                        g_uiFloatValues * sizeof(float),
                        sizeof(float), g_afValues, true);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry(yyvsp[-3].sval, uiFlags, 
                        0, (unsigned int)yyvsp[-2].ival, (unsigned int)yyvsp[-1].ival, (char*)0, 
                        g_uiFloatValues * sizeof(float),
                        sizeof(float), g_afValues, true);
                }
                
                sprintf(g_szDSO, "      Const: %24s %3d %3d - %3d values\n",
                    yyvsp[-3].sval, (int)yyvsp[-2].ival, (int)yyvsp[-1].ival, g_uiFloatValues);
                DebugStringOut(g_szDSO);
                
                sprintf(g_szDSO, "             %24s         - ", " ");
                DebugStringOut(g_szDSO);
                
                for (unsigned int ui = 0; ui < g_uiFloatValues; ui++)
                {
                    sprintf(g_szDSO, "%8.5f,", g_afValues[ui]);
                    if ((((ui + 1) % 4) == 0) || (ui == (g_uiFloatValues - 1)))
                        strcat(g_szDSO, "\n");
                    DebugStringOut(g_szDSO, false);
                    if ((((ui + 1) % 4) == 0) && (ui < (g_uiFloatValues - 1)))
                    {
                        sprintf(g_szDSO, "             %24s         - ", " ");
                        DebugStringOut(g_szDSO);
                    }
                }
                
                delete [] yyvsp[-3].sval;
            ;}
    break;

  case 218:
#line 2524 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 219:
#line 2529 "NSFGrammar.y"
    {
                // Name, RegStart, RegCount
                if (!AddGlobalAttributeToConstantMap(yyvsp[-2].sval, yyvsp[-1].ival, yyvsp[0].ival))
                {
                    // Report the error
                    NSFParsererror("Syntax Error: AddGlobalAttributeToConstantMap!");
                    yyclearin;
                }

                sprintf(g_szDSO, "     Global: %24s %3d %3d\n",
                    yyvsp[-2].sval, (int)yyvsp[-1].ival, (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
                                
                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 220:
#line 2556 "NSFGrammar.y"
    {
                // Name, type, RegStart, RegCount, Entry1 * Entry2
                if (!SetupOperatorEntry(yyvsp[-7].sval, yyvsp[-6].ival, yyvsp[-5].ival, yyvsp[-4].sval, (int)yyvsp[-3].ival, 
                    yyvsp[-2].sval, yyvsp[-1].bval, yyvsp[0].bval))
                {
                    delete [] yyvsp[-7].sval;
                    delete [] yyvsp[-4].sval;
                    delete [] yyvsp[-2].sval;
                    // Report the error
                    NSFParsererror("Syntax Error: SetupOperatorEntry!");
                    yyclearin;
                }
                else
                {
                    delete [] yyvsp[-7].sval;
                    delete [] yyvsp[-4].sval;
                    delete [] yyvsp[-2].sval;
                }
            ;}
    break;

  case 221:
#line 2579 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY;   ;}
    break;

  case 222:
#line 2581 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE;     ;}
    break;

  case 223:
#line 2583 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD;        ;}
    break;

  case 224:
#line 2585 "NSFGrammar.y"
    {   yyval.ival = NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT;   ;}
    break;

  case 225:
#line 2587 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: operator_type");
                yyclearin;
            ;}
    break;

  case 226:
#line 2594 "NSFGrammar.y"
    {   yyval.bval = false;     ;}
    break;

  case 227:
#line 2595 "NSFGrammar.y"
    {   yyval.bval = true;      ;}
    break;

  case 228:
#line 2599 "NSFGrammar.y"
    {   yyval.bval = false;     ;}
    break;

  case 229:
#line 2600 "NSFGrammar.y"
    {   yyval.bval = true;      ;}
    break;

  case 230:
#line 2608 "NSFGrammar.y"
    {
                g_eConstMapMode = CONSTMAP_VERTEX;
                sprintf(g_szDSO, "VertexShader ConstantMap Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrPass->GetVertexConstantMap();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrImplementation->GetVertexConstantMap();
                }
                else
                {
                    g_pkCurrConstantMap = 0;
                }
            ;}
    break;

  case 231:
#line 2633 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "VertexShader ConstantMap End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrConstantMap = 0;
            ;}
    break;

  case 232:
#line 2647 "NSFGrammar.y"
    {
                g_eConstMapMode = CONSTMAP_PIXEL;
                sprintf(g_szDSO, "PixelShader ConstantMap Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrPass->GetPixelConstantMap();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrImplementation->GetPixelConstantMap();
                }
                else
                {
                    g_pkCurrConstantMap = 0;
                }
            ;}
    break;

  case 233:
#line 2672 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PixelShader ConstantMap End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrConstantMap = 0;
            ;}
    break;

  case 234:
#line 2686 "NSFGrammar.y"
    {
                if (g_pkCurrImplementation)
                    g_pkCurrImplementation->SetClassName(yyvsp[0].sval);

                sprintf(g_szDSO, "ClassName = %s\n", yyvsp[0].sval);
                DebugStringOut(g_szDSO);
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 235:
#line 2701 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 236:
#line 2711 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 237:
#line 2721 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 238:
#line 2734 "NSFGrammar.y"
    {
                // shader, entry point, shader target
                sprintf(g_szDSO, "VertexShader File EP %s, ST %s\n", 
                    yyvsp[-1].sval, yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint(yyvsp[-1].sval);
                    g_pkCurrPass->SetVertexShaderProgramShaderTarget(yyvsp[0].sval);
                }
                    
                delete [] yyvsp[-1].sval;
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 239:
#line 2750 "NSFGrammar.y"
    {
                // shader, entry point
                sprintf(g_szDSO, "VertexShader File EP %s\n", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint(yyvsp[0].sval);
                }
                    
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 240:
#line 2763 "NSFGrammar.y"
    {
                // shader
                sprintf(g_szDSO, "VertexShader File\n");
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 241:
#line 2771 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 242:
#line 2772 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 243:
#line 2773 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 246:
#line 2783 "NSFGrammar.y"
    {
			    if (g_uiCurrentPlatforms & NiShader::NISHADER_XBOX)
				    g_pkCurrPass->SetVertexShaderProgramFileXBox(yyvsp[0].sval);
                if (g_uiCurrentPlatforms & NiShader::NISHADER_DX8)
	                g_pkCurrPass->SetVertexShaderProgramFileDX8(yyvsp[0].sval);
                if (g_uiCurrentPlatforms & NiShader::NISHADER_DX9)
		            g_pkCurrPass->SetVertexShaderProgramFileDX9(yyvsp[0].sval);
                delete [] yyvsp[0].sval;
			;}
    break;

  case 247:
#line 2793 "NSFGrammar.y"
    {
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint(yyvsp[0].sval);
                    delete [] yyvsp[0].sval;
                }
			;}
    break;

  case 248:
#line 2801 "NSFGrammar.y"
    {
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetVertexShaderProgramShaderTarget(yyvsp[0].sval);
                    delete [] yyvsp[0].sval;
                }
			;}
    break;

  case 249:
#line 2809 "NSFGrammar.y"
    {
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetSoftwareVertexProcessing(yyvsp[0].bval);
                }
			;}
    break;

  case 250:
#line 2820 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "VertexShader Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            ;}
    break;

  case 251:
#line 2826 "NSFGrammar.y"
    {
					g_uiCurrentPlatforms = yyvsp[0].ival;
				;}
    break;

  case 252:
#line 2831 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "VertexShader End\n");
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 255:
#line 2848 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 256:
#line 2858 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 257:
#line 2868 "NSFGrammar.y"
    {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8(yyvsp[0].sval);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9(yyvsp[0].sval);
                }
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 258:
#line 2881 "NSFGrammar.y"
    {
                // shader, entry point, shader target
                sprintf(g_szDSO, "PixelShader File EP %s, ST %s\n", 
                    yyvsp[-1].sval, yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint(yyvsp[-1].sval);
                    g_pkCurrPass->SetPixelShaderProgramShaderTarget(yyvsp[0].sval);
                }
                    
                delete [] yyvsp[-1].sval;
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 259:
#line 2897 "NSFGrammar.y"
    {
                // shader, entry point
                sprintf(g_szDSO, "PixelShader File EP %s\n", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint(yyvsp[0].sval);
                }
                    
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 260:
#line 2910 "NSFGrammar.y"
    {
                // shader
                sprintf(g_szDSO, "PixelShader File\n");
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 261:
#line 2918 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 262:
#line 2919 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 263:
#line 2920 "NSFGrammar.y"
    {	yyval.sval = yyvsp[0].sval;	;}
    break;

  case 266:
#line 2930 "NSFGrammar.y"
    {
					if (g_uiCurrentPlatforms & NiShader::NISHADER_XBOX)
						g_pkCurrPass->SetPixelShaderProgramFileXBox(yyvsp[0].sval);
					if (g_uiCurrentPlatforms & NiShader::NISHADER_DX8)
	                    g_pkCurrPass->SetPixelShaderProgramFileDX8(yyvsp[0].sval);
					if (g_uiCurrentPlatforms & NiShader::NISHADER_DX9)
		                g_pkCurrPass->SetPixelShaderProgramFileDX9(yyvsp[0].sval);
		            delete [] yyvsp[0].sval;
			;}
    break;

  case 267:
#line 2940 "NSFGrammar.y"
    {
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint(yyvsp[0].sval);
                    delete [] yyvsp[0].sval;
                }
			;}
    break;

  case 268:
#line 2948 "NSFGrammar.y"
    {
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetPixelShaderProgramShaderTarget(yyvsp[0].sval);
                    delete [] yyvsp[0].sval;
                }
			;}
    break;

  case 269:
#line 2960 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "PixelShader Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            ;}
    break;

  case 270:
#line 2966 "NSFGrammar.y"
    {
					g_uiCurrentPlatforms = yyvsp[0].ival;
				;}
    break;

  case 271:
#line 2971 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PixelShader End\n");
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 274:
#line 2989 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Requirement List Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                }
            ;}
    break;

  case 275:
#line 3002 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Requirement List End\n");
                DebugStringOut(g_szDSO);

                if (g_pkCurrNSBShader && g_pkCurrRequirements)
                {
                    // Update the shader requirements
                    g_pkCurrNSBShader->AddPixelShaderVersion(
                        g_pkCurrRequirements->GetPSVersion());
                    g_pkCurrNSBShader->AddVertexShaderVersion(
                        g_pkCurrRequirements->GetVSVersion());
                    g_pkCurrNSBShader->AddUserVersion(
                        g_pkCurrRequirements->GetUserVersion());
                    g_pkCurrNSBShader->AddPlatform(
                        g_pkCurrRequirements->GetPlatformFlags());
                }
                g_pkCurrRequirements = 0;
            ;}
    break;

  case 285:
#line 3037 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: requirement_entry");
                yyclearin;
            ;}
    break;

  case 286:
#line 3045 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "    VSVersion   0x%08x\n", yyvsp[0].vers);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetVSVersion(yyvsp[0].vers);
            ;}
    break;

  case 287:
#line 3056 "NSFGrammar.y"
    {
                // The N_VERSION method uses the VS method to set the value.
                // We need to flip it back to the PS method here
                unsigned int uiMaj = D3DSHADER_VERSION_MAJOR(yyvsp[0].vers);
                unsigned int uiMin = D3DSHADER_VERSION_MINOR(yyvsp[0].vers);
                unsigned int uiVers = D3DPS_VERSION(uiMaj, uiMin);
                
                sprintf(g_szDSO, "    PSVersion   0x%08x\n", uiVers);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetPSVersion(uiVers);
            ;}
    break;

  case 288:
#line 3073 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "    UserDefined 0x%08x\n", yyvsp[0].vers);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetUserVersion(yyvsp[0].vers);
            ;}
    break;

  case 289:
#line 3084 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "       Platform 0x%08x\n", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetPlatformFlags(yyvsp[0].ival);
            ;}
    break;

  case 290:
#line 3095 "NSFGrammar.y"
    {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString(yyvsp[-6].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-6].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[-4].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-4].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[-2].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-2].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[0].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;

                if (yyvsp[-6].sval)
                     delete [] yyvsp[-6].sval;
                if (yyvsp[-4].sval)
                     delete [] yyvsp[-4].sval;
                if (yyvsp[-2].sval)
                     delete [] yyvsp[-2].sval;
                if (yyvsp[0].sval)
                     delete [] yyvsp[0].sval;
                yyval.ival = uiPlatform;
            ;}
    break;

  case 291:
#line 3143 "NSFGrammar.y"
    {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString(yyvsp[-4].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-4].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[-2].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-2].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[0].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;

                if (yyvsp[-4].sval)
                     delete [] yyvsp[-4].sval;
                if (yyvsp[-2].sval)
                     delete [] yyvsp[-2].sval;
                if (yyvsp[0].sval)
                     delete [] yyvsp[0].sval;
                yyval.ival = uiPlatform;
            ;}
    break;

  case 292:
#line 3181 "NSFGrammar.y"
    {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString(yyvsp[-2].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[-2].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString(yyvsp[0].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                
                if (yyvsp[-2].sval)
                     delete [] yyvsp[-2].sval;
                if (yyvsp[0].sval)
                     delete [] yyvsp[0].sval;

                yyval.ival = uiPlatform;
            ;}
    break;

  case 293:
#line 3210 "NSFGrammar.y"
    {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString(yyvsp[0].sval);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                
                if (yyvsp[0].sval)
                     delete [] yyvsp[0].sval;

                yyval.ival = uiPlatform;
            ;}
    break;

  case 294:
#line 3232 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "%15s %s\n", yyvsp[-2].sval,
                    yyvsp[0].bval ? "true" : "false");
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                {
                    // Determine the requirement field
                    if (stricmp(yyvsp[-2].sval, "USESNIRENDERSTATE") == 0)
                        g_pkCurrRequirements->SetUsesNiRenderState(yyvsp[0].bval);
                    else
                    if (stricmp(yyvsp[-2].sval, "USESNILIGHTSTATE") == 0)
                        g_pkCurrRequirements->SetUsesNiLightState(yyvsp[0].bval);
                    else
                    if (stricmp(yyvsp[-2].sval, "SOFTWAREVPREQUIRED") == 0)
                        g_pkCurrRequirements->SetSoftwareVPRequired(yyvsp[0].bval);
                    else
                    if (stricmp(yyvsp[-2].sval, "SOFTWAREVPFALLBACK") == 0)
                        g_pkCurrRequirements->SetSoftwareVPAcceptable(yyvsp[0].bval);
                }
                
                delete [] yyvsp[-2].sval;
            ;}
    break;

  case 295:
#line 3259 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Bones/Partition %d\n", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetBonesPerPartition(yyvsp[0].ival);
            ;}
    break;

  case 296:
#line 3270 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BinormalTangent %d\n", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                {
                    g_pkCurrRequirements->SetBinormalTangentMethod(
                        (NiGeometryData::DataFlags)yyvsp[0].ival);
                }
            ;}
    break;

  case 297:
#line 3283 "NSFGrammar.y"
    {   yyval.ival = NiGeometryData::NBT_METHOD_NONE;   ;}
    break;

  case 298:
#line 3284 "NSFGrammar.y"
    {   yyval.ival = NiGeometryData::NBT_METHOD_NDL;    ;}
    break;

  case 299:
#line 3285 "NSFGrammar.y"
    {   yyval.ival = NiGeometryData::NBT_METHOD_MAX;    ;}
    break;

  case 300:
#line 3286 "NSFGrammar.y"
    {   yyval.ival = NiGeometryData::NBT_METHOD_ATI;    ;}
    break;

  case 301:
#line 3288 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: binormaltanget_method");
                yyclearin;
            ;}
    break;

  case 304:
#line 3307 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Stage Start %3d - %s\n", yyvsp[-2].ival, yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                if (g_pkCurrPass)
                {
                    g_pkCurrTextureStage = 
                        g_pkCurrPass->GetStage((int)yyvsp[-2].ival);
                    if (g_pkCurrTextureStage)
                    {
                        g_pkCurrTextureStage->SetUseTextureTransformation(
                            false);
                    }
                }
            ;}
    break;

  case 305:
#line 3325 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Stage End %3d - %s\n", (int)yyvsp[-5].ival, yyvsp[-4].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrTextureStage = 0;

                if (strcmp(yyvsp[-4].sval, ""))
                    delete [] yyvsp[-4].sval;
            ;}
    break;

  case 313:
#line 3355 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetTextureStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, true);
                    }
                }
                
                DebugStringOut("    SAVE\n", false);
            ;}
    break;

  case 314:
#line 3370 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetTextureStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, false);
                    }
                }
                
                DebugStringOut("\n", false);
            ;}
    break;

  case 334:
#line 3410 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: stage_entry");
                yyclearin;
            ;}
    break;

  case 335:
#line 3419 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetNDLMap(yyvsp[0].ival);
            ;}
    break;

  case 336:
#line 3424 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetDecalMap(yyvsp[0].ival);
            ;}
    break;

  case 337:
#line 3429 "NSFGrammar.y"
    {
                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = false;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetAttributeTable();
                }
                if (g_pkCurrAttribTable)
                {
                    NiShaderAttributeDesc* pkAttrib = 
                        g_pkCurrAttribTable->GetAttributeByName(yyvsp[0].sval);
                    if (!pkAttrib)
                    {
                        // ERROR
                    }
                    else
                    {
                        unsigned int uiValue;
                        const char* pszValue;
                        
                        if (!pkAttrib->GetValue_Texture(uiValue, pszValue) )
                        {
                            // ERROR
                        }
                        else
                        {
                            uiValue |= NiD3DTextureStage::TSTF_MAP_SHADER;
                            if (g_pkCurrTextureStage)
                                g_pkCurrTextureStage->SetShaderMap(uiValue);
                        }
                    }
                }
                g_pkCurrAttribTable = 0;
                
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 338:
#line 3469 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_BASE;      ;}
    break;

  case 339:
#line 3470 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_DARK;      ;}
    break;

  case 340:
#line 3471 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_DETAIL;    ;}
    break;

  case 341:
#line 3472 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_GLOSS;     ;}
    break;

  case 342:
#line 3473 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_GLOW;      ;}
    break;

  case 343:
#line 3474 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTF_NDL_BUMP;      ;}
    break;

  case 344:
#line 3480 "NSFGrammar.y"
    {
                yyval.ival = NiD3DTextureStage::TSTF_MAP_DECAL | yyvsp[0].ival;
            ;}
    break;

  case 345:
#line 3487 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ColorOp            = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLOROP;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 346:
#line 3499 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ColorArg0          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG0;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 347:
#line 3511 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ColorArg1          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG1;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 348:
#line 3523 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ColorArg2          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG2;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 349:
#line 3535 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "AlphaOp            = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAOP;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 350:
#line 3547 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "AlphaArg0          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG0;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 351:
#line 3559 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "AlphaArg1          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG1;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 352:
#line 3571 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "AlphaArg2          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG2;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 353:
#line 3583 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ResultArg          = 0x%08x", yyvsp[0].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_RESULTARG;
                g_uiCurrStateValue = yyvsp[0].ival;    
            ;}
    break;

  case 354:
#line 3595 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Constant           = 0x%08x", yyvsp[0].dword);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_CONSTANT;
                g_uiCurrStateValue = yyvsp[0].dword;    
            ;}
    break;

  case 355:
#line 3607 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat00       = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT00;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 356:
#line 3616 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat00       = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 357:
#line 3626 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat01       = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT01;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 358:
#line 3635 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat01       = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 359:
#line 3645 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat10       = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT10;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 360:
#line 3654 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat10       = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 361:
#line 3664 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat11       = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT11;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 362:
#line 3673 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvMat11       = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 363:
#line 3683 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvLScale      = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVLSCALE;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 364:
#line 3692 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvLScale      = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 365:
#line 3702 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvLOffset     = %8.5f", yyvsp[0].fval);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVLOFFSET;
                g_uiCurrStateValue = F2DW(yyvsp[0].fval);
            ;}
    break;

  case 366:
#line 3711 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BumpEnvLOffset     = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 367:
#line 3721 "NSFGrammar.y"
    {
                int iValue = yyvsp[-1].ival | yyvsp[0].ival;
                sprintf(g_szDSO, "TexCoordIndex      = 0x%08x", iValue);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXCOORDINDEX;
                g_uiCurrStateValue = iValue;
            ;}
    break;

  case 368:
#line 3731 "NSFGrammar.y"
    {
                int iValue = yyvsp[-1].ival;
                sprintf(g_szDSO, "TexCoordIndex      = 0x%08x", iValue);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXCOORDINDEX;
                g_uiCurrStateValue = iValue;

                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseIndexFromMap(true);
            ;}
    break;

  case 369:
#line 3750 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "TextureTransformFlags= COUNT%d", (int)yyvsp[-1].ival);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = (unsigned int)yyvsp[-1].ival | (unsigned int)yyvsp[0].ival;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            ;}
    break;

  case 370:
#line 3762 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "TextureTransformFlags= NID3DTTFF_PROJECTED");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = (unsigned int)
                    NSBStageAndSamplerStates::NID3DTTFF_PROJECTED;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            ;}
    break;

  case 371:
#line 3775 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "TextureTransformFlags= DISABLE");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = 
                    NSBStageAndSamplerStates::NID3DTTFF_DISABLE;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            ;}
    break;

  case 372:
#line 3790 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTTFF_COUNT1; ;}
    break;

  case 373:
#line 3791 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTTFF_COUNT2; ;}
    break;

  case 374:
#line 3792 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTTFF_COUNT3; ;}
    break;

  case 375:
#line 3793 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTTFF_COUNT4; ;}
    break;

  case 376:
#line 3798 "NSFGrammar.y"
    {   yyval.ival = 0; ;}
    break;

  case 377:
#line 3800 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTTFF_PROJECTED;  ;}
    break;

  case 378:
#line 3805 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_DISABLE;                    ;}
    break;

  case 379:
#line 3807 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_SELECTARG1;                 ;}
    break;

  case 380:
#line 3809 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_SELECTARG2;                 ;}
    break;

  case 381:
#line 3811 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATE;                   ;}
    break;

  case 382:
#line 3813 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATE2X;                 ;}
    break;

  case 383:
#line 3815 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATE4X;                 ;}
    break;

  case 384:
#line 3817 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_ADD;                        ;}
    break;

  case 385:
#line 3819 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_ADDSIGNED;                  ;}
    break;

  case 386:
#line 3821 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_ADDSIGNED2X;                ;}
    break;

  case 387:
#line 3823 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_SUBTRACT;                   ;}
    break;

  case 388:
#line 3825 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_ADDSMOOTH;                  ;}
    break;

  case 389:
#line 3827 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BLENDDIFFUSEALPHA;          ;}
    break;

  case 390:
#line 3829 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BLENDTEXTUREALPHA;          ;}
    break;

  case 391:
#line 3831 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BLENDFACTORALPHA;           ;}
    break;

  case 392:
#line 3833 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BLENDTEXTUREALPHAPM;        ;}
    break;

  case 393:
#line 3835 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BLENDCURRENTALPHA;          ;}
    break;

  case 394:
#line 3837 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_PREMODULATE;                ;}
    break;

  case 395:
#line 3839 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATEALPHA_ADDCOLOR;     ;}
    break;

  case 396:
#line 3841 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATECOLOR_ADDALPHA;     ;}
    break;

  case 397:
#line 3843 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATEINVALPHA_ADDCOLOR;  ;}
    break;

  case 398:
#line 3845 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MODULATEINVCOLOR_ADDALPHA;  ;}
    break;

  case 399:
#line 3847 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BUMPENVMAP;                 ;}
    break;

  case 400:
#line 3849 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_BUMPENVMAPLUMINANCE;        ;}
    break;

  case 401:
#line 3851 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_DOTPRODUCT3;                ;}
    break;

  case 402:
#line 3853 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_MULTIPLYADD;                ;}
    break;

  case 403:
#line 3855 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTOP_LERP;                       ;}
    break;

  case 404:
#line 3857 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: stage_texture_operation");
                yyclearin;
            ;}
    break;

  case 405:
#line 3865 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_CURRENT | yyvsp[0].ival;    ;}
    break;

  case 406:
#line 3867 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_DIFFUSE | yyvsp[0].ival;    ;}
    break;

  case 407:
#line 3869 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_SELECTMASK | yyvsp[0].ival; ;}
    break;

  case 408:
#line 3871 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_SPECULAR | yyvsp[0].ival;   ;}
    break;

  case 409:
#line 3873 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_TEMP | yyvsp[0].ival;       ;}
    break;

  case 410:
#line 3875 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_TEXTURE | yyvsp[0].ival;    ;}
    break;

  case 411:
#line 3877 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_TFACTOR | yyvsp[0].ival;    ;}
    break;

  case 412:
#line 3881 "NSFGrammar.y"
    {   yyval.ival = 0;     ;}
    break;

  case 413:
#line 3882 "NSFGrammar.y"
    {   yyval.ival = yyvsp[0].ival;    ;}
    break;

  case 414:
#line 3887 "NSFGrammar.y"
    {
                yyval.ival = NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE | 
                    NSBStageAndSamplerStates::NID3DTA_COMPLEMENT;
            ;}
    break;

  case 415:
#line 3892 "NSFGrammar.y"
    {
                yyval.ival = NSBStageAndSamplerStates::NID3DTA_COMPLEMENT |
                    NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE;
            ;}
    break;

  case 416:
#line 3897 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE;    ;}
    break;

  case 417:
#line 3899 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTA_COMPLEMENT;        ;}
    break;

  case 418:
#line 3904 "NSFGrammar.y"
    {   yyval.ival = 0;                                                                 ;}
    break;

  case 419:
#line 3906 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTSI_PASSTHRU;                       ;}
    break;

  case 420:
#line 3908 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACENORMAL;              ;}
    break;

  case 421:
#line 3910 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACEPOSITION;            ;}
    break;

  case 422:
#line 3912 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACEREFLECTIONVECTOR;    ;}
    break;

  case 423:
#line 3914 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTSI_SPHEREMAP;                      ;}
    break;

  case 424:
#line 3916 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: stage_texcoordindex_flags");
                yyclearin;
            ;}
    break;

  case 425:
#line 3924 "NSFGrammar.y"
    {
                // The set will be performed in the assignment section!
            ;}
    break;

  case 426:
#line 3931 "NSFGrammar.y"
    {
                unsigned int uiFlags = NiD3DTextureStage::TSTTF_GLOBAL;
                
                uiFlags |= (int)yyvsp[-1].ival;

                if (g_pkCurrTextureStage)
                {
                    const char* pszGlobalName = yyvsp[0].sval;
                    g_pkCurrTextureStage->SetTextureTransformFlags(uiFlags);
                    g_pkCurrTextureStage->SetGlobalName(pszGlobalName);
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
                }
                
                delete [] yyvsp[0].sval;
            ;}
    break;

  case 427:
#line 3947 "NSFGrammar.y"
    {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 428:
#line 3952 "NSFGrammar.y"
    {
                unsigned int uiFlags = NiD3DTextureStage::TSTTF_CONSTANT;
        
                uiFlags |= (int)yyvsp[-1].ival;

                if (g_pkCurrTextureStage)
                {
                    D3DMATRIX kTrans;
                    
                    kTrans._11 = g_afValues[ 0];
                    kTrans._12 = g_afValues[ 1];
                    kTrans._13 = g_afValues[ 2];
                    kTrans._14 = g_afValues[ 3];
                    kTrans._21 = g_afValues[ 4];
                    kTrans._22 = g_afValues[ 5];
                    kTrans._23 = g_afValues[ 6];
                    kTrans._24 = g_afValues[ 7];
                    kTrans._31 = g_afValues[ 8];
                    kTrans._32 = g_afValues[ 9];
                    kTrans._33 = g_afValues[10];
                    kTrans._34 = g_afValues[11];
                    kTrans._41 = g_afValues[12];
                    kTrans._42 = g_afValues[13];
                    kTrans._43 = g_afValues[14];
                    kTrans._44 = g_afValues[15];
                    
                    g_pkCurrTextureStage->SetTextureTransformFlags(uiFlags);
                    g_pkCurrTextureStage->SetTextureTransformation(kTrans);
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
                }
                
            ;}
    break;

  case 429:
#line 3987 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_NO_CALC;           ;}
    break;

  case 430:
#line 3988 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_WORLD_PARALLEL;    ;}
    break;

  case 431:
#line 3989 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_WORLD_PERSPECTIVE; ;}
    break;

  case 432:
#line 3990 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_WORLD_SPHERE_MAP;  ;}
    break;

  case 433:
#line 3991 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_CAMERA_SPHERE_MAP; ;}
    break;

  case 434:
#line 3992 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_SPECULAR_CUBE_MAP; ;}
    break;

  case 435:
#line 3993 "NSFGrammar.y"
    {   yyval.ival = NiD3DTextureStage::TSTTF_NI_DIFFUSE_CUBE_MAP;  ;}
    break;

  case 436:
#line 3995 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: stage_textransmatrix_option");
                yyclearin;
            ;}
    break;

  case 437:
#line 4007 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Sampler Start %3d - %s\n", yyvsp[-2].ival, yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrPass)
                {
                    g_pkCurrTextureStage = 
                        g_pkCurrPass->GetStage((int)yyvsp[-2].ival);
                }
            ;}
    break;

  case 438:
#line 4020 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Sampler End %3d - %s\n", (int)yyvsp[-5].ival, yyvsp[-4].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrTextureStage = 0;

                if (strcmp(yyvsp[-4].sval, ""))
                    delete [] yyvsp[-4].sval;
            ;}
    break;

  case 443:
#line 4044 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetSamplerStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, true);
                    }
                }
                
                DebugStringOut("    SAVE\n", false);
            ;}
    break;

  case 444:
#line 4059 "NSFGrammar.y"
    {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetSamplerStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, false);
                    }
                }
                
                DebugStringOut("\n", false);
            ;}
    break;

  case 445:
#line 4074 "NSFGrammar.y"
    {
                // Do nothing. It's handles in the stage_texture block!
                DebugStringOut("Sampler Texture!\n");
            ;}
    break;

  case 464:
#line 4103 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: sampler_entry");
                yyclearin;
            ;}
    break;

  case 465:
#line 4111 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSU;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "AddressU             = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 466:
#line 4123 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSV;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "AddressV             = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 467:
#line 4135 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSW;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "AddressW             = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 468:
#line 4147 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_BORDERCOLOR;
                g_uiCurrStateValue = yyvsp[0].dword;
                
                sprintf(g_szDSO, "BorderColor         = 0x%08x", (int)yyvsp[0].dword);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 469:
#line 4156 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "BorderColor         = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 470:
#line 4166 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAGFILTER;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "MagFilter          = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 471:
#line 4178 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MINFILTER;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "MinFilter          = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 472:
#line 4190 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MIPFILTER;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "MipFilter          = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 473:
#line 4202 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MIPMAPLODBIAS;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "MipMapLODBias      = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 474:
#line 4211 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "MipMapLODBias      = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 475:
#line 4221 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAXMIPLEVEL;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "MaxMipLevel        = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 476:
#line 4230 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "MaxMipLevel        = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 477:
#line 4240 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAXANISOTROPY;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "MaxAnisotropy      = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 478:
#line 4249 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "MaxAnisotropy      = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 479:
#line 4259 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_SRGBTEXTURE;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "SRGBTexture        = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 480:
#line 4268 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "SRGBTexture        = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 481:
#line 4278 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ELEMENTINDEX;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "ElementIndex       = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 482:
#line 4287 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ElementIndex       = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 483:
#line 4297 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_DMAPOFFSET;
                g_uiCurrStateValue = (unsigned int)yyvsp[0].ival;
                
                sprintf(g_szDSO, "DMapOffset         = %d", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 484:
#line 4306 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "DMapOffset         = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 485:
#line 4316 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ALPHAKILL;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "AlphaKill          = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 486:
#line 4325 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "AlphaKill          = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 487:
#line 4335 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORKEYOP;
                g_uiCurrStateValue = yyvsp[0].ival;
                
                sprintf(g_szDSO, "ColorKeyOp         = 0x%08x", (int)yyvsp[0].ival);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 488:
#line 4347 "NSFGrammar.y"
    {
                g_uiCurrStateValue = 0;
                
                sprintf(g_szDSO, "ColorSign          = ");
                // See if there is an r,g,b, and/or a
                // in the string
                if (strtok(yyvsp[0].sval, "r") || strtok(yyvsp[0].sval, "R"))
                {
                    g_uiCurrStateValue |= 0x20000000;
                    strcat(g_szDSO, "Rs");
                }
                if (strtok(yyvsp[0].sval, "g") || strtok(yyvsp[0].sval, "G"))
                {
                    g_uiCurrStateValue |= 0x40000000;
                    strcat(g_szDSO, "Gs");
                }
                if (strtok(yyvsp[0].sval, "b") || strtok(yyvsp[0].sval, "B"))
                {
                    g_uiCurrStateValue |= 0x80000000;
                    strcat(g_szDSO, "Bs");
                }
                if (strtok(yyvsp[0].sval, "a") || strtok(yyvsp[0].sval, "A"))
                {
                    g_uiCurrStateValue |= 0x10000000;
                    strcat(g_szDSO, "As");
                }
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORSIGN;

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 489:
#line 4381 "NSFGrammar.y"
    {
                // No color sign!
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORSIGN;
                g_uiCurrStateValue = 0;
                
                sprintf(g_szDSO, "ColorSign          = UNSIGNED");
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 490:
#line 4394 "NSFGrammar.y"
    {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORKEYCOLOR;
                g_uiCurrStateValue = yyvsp[0].dword;
                
                sprintf(g_szDSO, "ColorKeyColor      = 0x%08x", (int)yyvsp[0].dword);
                DebugStringOut(g_szDSO);
            ;}
    break;

  case 491:
#line 4403 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "ColorKeyColor      = %s", yyvsp[0].sval);
                DebugStringOut(g_szDSO);

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 492:
#line 4413 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_WRAP;          ;}
    break;

  case 493:
#line 4415 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_MIRROR;        ;}
    break;

  case 494:
#line 4417 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_CLAMP;         ;}
    break;

  case 495:
#line 4419 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_BORDER;        ;}
    break;

  case 496:
#line 4421 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_MIRRORONCE;    ;}
    break;

  case 497:
#line 4423 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTADDRESS_CLAMPTOEDGE;   ;}
    break;

  case 498:
#line 4425 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: sampler_texture_address");
                yyclearin;
            ;}
    break;

  case 499:
#line 4433 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_NONE;              ;}
    break;

  case 500:
#line 4435 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_POINT;             ;}
    break;

  case 501:
#line 4437 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_LINEAR;            ;}
    break;

  case 502:
#line 4439 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_ANISOTROPIC;       ;}
    break;

  case 503:
#line 4441 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_PYRAMIDALQUAD;     ;}
    break;

  case 504:
#line 4443 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_GAUSSIANQUAD;      ;}
    break;

  case 505:
#line 4445 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_QUINCUNX;          ;}
    break;

  case 506:
#line 4447 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_FLATCUBIC;         ;}
    break;

  case 507:
#line 4449 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_GAUSSIANCUBIC;     ;}
    break;

  case 508:
#line 4451 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTEXF_MAX;               ;}
    break;

  case 509:
#line 4453 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: sampler_texture_filter");
                yyclearin;
            ;}
    break;

  case 510:
#line 4461 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTALPHAKILL_DISABLE;     ;}
    break;

  case 511:
#line 4463 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTALPHAKILL_ENABLE;      ;}
    break;

  case 512:
#line 4465 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: sampler_texture_alphakill");
                yyclearin;
            ;}
    break;

  case 513:
#line 4473 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_DISABLE;    ;}
    break;

  case 514:
#line 4475 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_ALPHA;      ;}
    break;

  case 515:
#line 4477 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_RGBA;       ;}
    break;

  case 516:
#line 4479 "NSFGrammar.y"
    {   yyval.ival = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_KILL;       ;}
    break;

  case 517:
#line 4481 "NSFGrammar.y"
    {
                NSFParsererror("Syntax Error: sampler_colorkeyop");
                yyclearin;
            ;}
    break;

  case 527:
#line 4508 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Pass Start %s\n", yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrPass = 
                        g_pkCurrImplementation->GetPass(g_uiCurrPassIndex);
                }
            ;}
    break;

  case 528:
#line 4521 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Pass End %s\n", yyvsp[-4].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrPass = 0;
                g_uiCurrPassIndex++;

                if (strcmp(yyvsp[-4].sval, ""))
                    delete [] yyvsp[-4].sval;
            ;}
    break;

  case 541:
#line 4561 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Implementation Start %s\n", yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_pkCurrImplementation = 
                        g_pkCurrNSBShader->GetImplementation(yyvsp[-1].sval, true,
                            g_uiCurrImplementation);
                    if (g_pkCurrImplementation->GetIndex() == 
                        g_uiCurrImplementation)
                    {
                        g_uiCurrImplementation++;
                    }
                    g_uiCurrPassIndex = 0;
                }                    
            ;}
    break;

  case 542:
#line 4580 "NSFGrammar.y"
    {
                    sprintf(g_szDSO, "Description: %s\n", yyvsp[0].sval);
                    DebugStringOut(g_szDSO);
                    
                    if (g_pkCurrImplementation)
                        g_pkCurrImplementation->SetDesc(yyvsp[0].sval);
                    if (yyvsp[0].sval && strcmp(yyvsp[0].sval, ""))
                        delete [] yyvsp[0].sval;
                ;}
    break;

  case 543:
#line 4591 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Implementation End %s\n", yyvsp[-6].sval);
                DebugStringOut(g_szDSO);

                g_pkCurrImplementation = 0;
                
                delete [] yyvsp[-6].sval;
            ;}
    break;

  case 544:
#line 4607 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Integer............%s\n", yyvsp[-2].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%d\n", yyvsp[0].ival);
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
					unsigned int uiValue = (unsigned int)yyvsp[0].ival;
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
					if (!g_pkCurrUDDataBlock->AddEntry(yyvsp[-2].sval, uiFlags, 
						sizeof(unsigned int), sizeof(unsigned int), 
						(void*)&uiValue, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
					}
				}                
            ;}
    break;

  case 545:
#line 4636 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Boolean............%s\n", yyvsp[-2].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%s\n", yyvsp[0].bval ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;

				if (g_pkCurrUDDataBlock)
				{
					bool bValue = yyvsp[0].bval ? true : false;
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
					if (!g_pkCurrUDDataBlock->AddEntry(yyvsp[-2].sval, uiFlags, 
						sizeof(bool), sizeof(bool), (void*)&bValue, 
						true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
					}
				}                
            ;}
    break;

  case 546:
#line 4665 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "Floats (%2d)........%s\n", 
                    g_uiFloatValues, yyvsp[-2].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                for (unsigned int ui = 0; ui < g_uiFloatValues; ui++)
                {
                    if ((ui % 4) == 0)
                        DebugStringOut("");
                    sprintf(g_szDSO, "%-8.5f", g_afValues[ui]);
                    if ((((ui + 1) % 4) == 0) || (ui + 1 == g_uiFloatValues))
                        strcat(g_szDSO, "\n");
                    DebugStringOut(g_szDSO, false);
                }
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
					unsigned int uiFlags = 0;
					
					switch (g_uiFloatValues)
					{
					case 1:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
						break;
					case 2:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
						break;
					case 3:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
						break;
					case 4:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
						break;
					case 8:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8;
						break;
					case 9:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
						break;
					case 12:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12;
						break;
					case 16:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
						break;
					}
                    uiFlags |= 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;
					
					if (uiFlags == 0)
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Invalid number of floats!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
					}
					else
					if (!g_pkCurrUDDataBlock->AddEntry(yyvsp[-2].sval, uiFlags, 
						sizeof(float) * g_uiFloatValues, 
						sizeof(float), (void*)g_afValues, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
					}
				}                

                // Reset the float arrays, so any entries that follow this
                // one will be handled correctly
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            ;}
    break;

  case 547:
#line 4746 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "String.............%s\n", yyvsp[-2].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%s\n", yyvsp[0].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_STRING;
					if (!g_pkCurrUDDataBlock->AddEntry(yyvsp[-2].sval, uiFlags, 
						sizeof(char) * strlen(yyvsp[0].sval), sizeof(char) * strlen(yyvsp[0].sval), 
						(void*)yyvsp[0].sval, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-2].sval);
					}
				}                

                delete [] yyvsp[0].sval;
            ;}
    break;

  case 550:
#line 4785 "NSFGrammar.y"
    {
                sprintf(g_szDSO, "UserDefinedDataBlock Start %s\n", yyvsp[-1].sval);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                // Reset the float arrays, then each one will reset them
                // when they are done being processed
                ResetFloatValueArray();
                ResetFloatRangeArrays();

			    if (g_pkCurrPass)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrPass->GetUserDefinedDataSet();
				}
				else
				if (g_pkCurrImplementation)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrImplementation->GetUserDefinedDataSet();
				}
				else
				if (g_pkCurrNSBShader)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrNSBShader->GetUserDefinedDataSet();
				}

                if (!g_pkCurrUDDataSet)
                {
                    g_pkCurrUDDataSet = new NSBUserDefinedDataSet();
                }

                if (!g_pkCurrUDDataSet)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* ALLOCATION ERROR: %s\n"
                        "    UserDefinedDataSet creation at line %d\n", 
                        g_pkFile->GetFilename(), 
                        NSFParserGetLineNumber());
                }
                else
                {
			        if (g_pkCurrPass)
			        {
					    g_pkCurrPass->SetUserDefinedDataSet(
					        g_pkCurrUDDataSet);
				    }
				    else
				    if (g_pkCurrImplementation)
			        {
						g_pkCurrImplementation->SetUserDefinedDataSet(
						    g_pkCurrUDDataSet);
				    }
				    else
				    if (g_pkCurrNSBShader)
			        {
						g_pkCurrNSBShader->SetUserDefinedDataSet(
						    g_pkCurrUDDataSet);
				    }
                }
				
				if (g_pkCurrUDDataSet)
				{
					g_pkCurrUDDataBlock = 
						g_pkCurrUDDataSet->GetBlock(yyvsp[-1].sval, false);
					if (g_pkCurrUDDataBlock)
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedDataBlock at line %d\n"
                            "    Name = %s\n"
                            "	 ALREADY EXISTS!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), yyvsp[-1].sval);
					}
					else
					{
						g_pkCurrUDDataBlock = 
							g_pkCurrUDDataSet->GetBlock(yyvsp[-1].sval, true);
					}
					assert(g_pkCurrUDDataBlock);
				}
            ;}
    break;

  case 551:
#line 4871 "NSFGrammar.y"
    {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "UserDefinedDataBlock End %s\n", yyvsp[-4].sval);
                DebugStringOut(g_szDSO);

				g_pkCurrUDDataSet = 0;
				g_pkCurrUDDataBlock = 0;

                delete [] yyvsp[-4].sval;
            ;}
    break;


    }

/* Line 991 of yacc.c.  */
#line 7774 "..\\NSFGrammar.cpp"

  yyvsp -= yylen;
  yyssp -= yylen;


  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if YYERROR_VERBOSE
      yyn = yypact[yystate];

      if (YYPACT_NINF < yyn && yyn < YYLAST)
	{
	  YYSIZE_T yysize = 0;
	  int yytype = YYTRANSLATE (yychar);
	  char *yymsg;
	  int yyx, yycount;

	  yycount = 0;
	  /* Start YYX at -YYN if negative to avoid negative indexes in
	     YYCHECK.  */
	  for (yyx = yyn < 0 ? -yyn : 0;
	       yyx < (int) (sizeof (yytname) / sizeof (char *)); yyx++)
	    if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	      yysize += yystrlen (yytname[yyx]) + 15, yycount++;
	  yysize += yystrlen ("syntax error, unexpected ") + 1;
	  yysize += yystrlen (yytname[yytype]);
	  yymsg = (char *) YYSTACK_ALLOC (yysize);
	  if (yymsg != 0)
	    {
	      char *yyp = yystpcpy (yymsg, "syntax error, unexpected ");
	      yyp = yystpcpy (yyp, yytname[yytype]);

	      if (yycount < 5)
		{
		  yycount = 0;
		  for (yyx = yyn < 0 ? -yyn : 0;
		       yyx < (int) (sizeof (yytname) / sizeof (char *));
		       yyx++)
		    if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
		      {
			const char *yyq = ! yycount ? ", expecting " : " or ";
			yyp = yystpcpy (yyp, yyq);
			yyp = yystpcpy (yyp, yytname[yyx]);
			yycount++;
		      }
		}
	      yyerror (yymsg);
	      YYSTACK_FREE (yymsg);
	    }
	  else
	    yyerror ("syntax error; also virtual memory exhausted");
	}
      else
#endif /* YYERROR_VERBOSE */
	yyerror ("syntax error");
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      /* Return failure if at end of input.  */
      if (yychar == YYEOF)
        {
	  /* Pop the error token.  */
          YYPOPSTACK;
	  /* Pop the rest of the stack.  */
	  while (yyss < yyssp)
	    {
	      YYDSYMPRINTF ("Error: popping", yystos[*yyssp], yyvsp, yylsp);
	      yydestruct (yystos[*yyssp], yyvsp);
	      YYPOPSTACK;
	    }
	  YYABORT;
        }

      YYDSYMPRINTF ("Error: discarding", yytoken, &yylval, &yylloc);
      yydestruct (yytoken, &yylval);
      yychar = YYEMPTY;

    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab2;


/*----------------------------------------------------.
| yyerrlab1 -- error raised explicitly by an action.  |
`----------------------------------------------------*/
yyerrlab1:

  /* Suppress GCC warning that yyerrlab1 is unused when no action
     invokes YYERROR.  */
#if defined (__GNUC_MINOR__) && 2093 <= (__GNUC__ * 1000 + __GNUC_MINOR__)
  __attribute__ ((__unused__))
#endif


  goto yyerrlab2;


/*---------------------------------------------------------------.
| yyerrlab2 -- pop states until the error token can be shifted.  |
`---------------------------------------------------------------*/
yyerrlab2:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      YYDSYMPRINTF ("Error: popping", yystos[*yyssp], yyvsp, yylsp);
      yydestruct (yystos[yystate], yyvsp);
      yyvsp--;
      yystate = *--yyssp;

      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  YYDPRINTF ((stderr, "Shifting error token, "));

  *++yyvsp = yylval;


  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*----------------------------------------------.
| yyoverflowlab -- parser overflow comes here.  |
`----------------------------------------------*/
yyoverflowlab:
  yyerror ("parser stack overflow");
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  return yyresult;
}


#line 4885 "NSFGrammar.y"


//---------------------------------------------------------------------------
int iErrors = 0;
extern void NSFParserResetLineNumber();
extern void NSFParserReset(); 
extern void NSFParserReleaseBuffer();
//---------------------------------------------------------------------------
int ParseShader(const char* pszFileName)
{ 
    NSFParserResetLineNumber();
    g_pkFile = new NSFTextFile();

    NSFParserlval.fval = 0.0f;
    NSFParserlval.ival = 0;
    NSFParserlval.sval = 0;
    NSFParserlval.dword = 0;
    NSFParserlval.word = 0;
    NSFParserlval.byte = 0;
    NSFParserlval.bval = false;

    if (!pszFileName)
    {
        delete g_pkFile;
        sprintf(g_szDSO, "err: need input file\n");
        DebugStringOut(g_szDSO);
        return -1;
    };

    NSFParsedShader* pkParsedShader;
    NiTListIterator    pos = g_kParsedShaderList.GetHeadPos();
    while (pos)
    {
        pkParsedShader = g_kParsedShaderList.GetNext(pos);
        delete pkParsedShader;
    }
    g_kParsedShaderList.RemoveAll();
    g_pkCurrShader = 0;

    if (g_pkFile->Load(pszFileName) != 0)
    {
        delete g_pkFile;
        sprintf(g_szDSO, "err: file not found!\n");
        DebugStringOut(g_szDSO);
        return -1;
    }

    iErrors = -1;
    yyparse ();
    if (iErrors != -1)
    {
        iErrors++;
        printf ( "*FAILURE! %d errors found.\n" , iErrors);
        sprintf(g_szDSO, "*FAILURE! %d errors found.\n" , iErrors);
        DebugStringOut(g_szDSO);

        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            false, "* PARSE ERROR: %s\n"
            "    FAILED - %d errors found\n",
            g_pkFile->GetFilename(), iErrors);
    }
        
    delete g_pkFile;
    g_pkFile = 0;

    if (iErrors == -1)    
        return 0;

    return iErrors;
}
//---------------------------------------------------------------------------
void ResetParser()
{
    NSFParserReset();
} 
//---------------------------------------------------------------------------
void CleanupParser()
{
    NSFParserReleaseBuffer();
}
//---------------------------------------------------------------------------
void DebugStringOut(char* pszOut, bool bIndent)
{
#if defined(_ENABLE_DEBUG_STRING_OUT_)
    if (g_bFirstDSOFileAccess)
    {
        g_pfDSOFile = fopen("NSFShaderParser.out", "wt");
        g_bFirstDSOFileAccess = false;
    }
    else
    {
        g_pfDSOFile = fopen("NSFShaderParser.out", "at");
    }

    if (bIndent)
    {
        for (int ii = 0; ii < g_iDSOIndent; ii++)
        {
            printf(" ");
            OutputDebugString(" ");
            if (g_pfDSOFile)
                fprintf(g_pfDSOFile, " ");
        }
    }
    printf(pszOut);
    OutputDebugString(pszOut);
    if (g_pfDSOFile)
    {
        fprintf(g_pfDSOFile, pszOut);
        fclose(g_pfDSOFile);
    }
#endif    //#if defined(_ENABLE_DEBUG_STRING_OUT_)
}
//---------------------------------------------------------------------------
unsigned int ResetFloatValueArray(void)
{
    g_uiFloatValues = 0;
    return g_uiFloatValues;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToValueArray(float fValue)
{
    if ((g_uiFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("Float array overflow!");
        return 0;
    }
    g_afValues[g_uiFloatValues++] = fValue;
    return g_uiFloatValues;
}
//---------------------------------------------------------------------------
void ResetFloatRangeArrays(void)
{
    g_uiLowFloatValues    = 0;
    g_uiHighFloatValues    = 0;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToLowArray(float fValue)
{
    if ((g_uiLowFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("Low Float array overflow!");
        return 0;
    }
    g_afLowValues[g_uiLowFloatValues++] = fValue;
    return g_uiLowFloatValues;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToHighArray(float fValue)
{
    if ((g_uiHighFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("High Float array overfHigh!");
        return 0;
    }
    g_afHighValues[g_uiHighFloatValues++] = fValue;
    return g_uiHighFloatValues;
}
//---------------------------------------------------------------------------
unsigned int DecodeAttribTypeString(char* pszAttribType)
{
    if (!pszAttribType || (strcmp(pszAttribType, "") == 0))
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        
    // We need to look up the attribute in the attribute map, and then
    // return the type
    if (!g_pkCurrNSBShader)
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;

    // Local attributes override global!
    g_pkCurrAttribTable = g_pkCurrNSBShader->GetAttributeTable();
    if (!g_pkCurrAttribTable)
    {
        assert(!"Invalid attribute table during parse!");
        return 0;
    }
    
    NiShaderAttributeDesc* pkAttribDesc = 
        g_pkCurrAttribTable->GetAttributeByName(pszAttribType);
    if (!pkAttribDesc)
    {
        g_pkCurrAttribTable = g_pkCurrNSBShader->GetGlobalAttributeTable();
        if (!g_pkCurrAttribTable)
        {
            assert(!"Invalid attribute table during parse!");
            return 0;
        }
        pkAttribDesc = g_pkCurrAttribTable->GetAttributeByName(pszAttribType);
        if (!pkAttribDesc)
        {
            assert(!"Attribute not found!");
            return 0;
        }
    }
    
    g_pkCurrAttribTable = 0;
    
    return (unsigned int)(pkAttribDesc->GetType());
}
//---------------------------------------------------------------------------
unsigned int DecodePlatformString(char* pszPlatform)
{
    if (!pszPlatform || (strcmp(pszPlatform, "") == 0))
        return 0;
        
    char acTemp[64];

    unsigned int ui = 0;
    for (; ui < strlen(pszPlatform); ui++)
        acTemp[ui] = toupper(pszPlatform[ui]);
    acTemp[ui] = 0;
    
    if (stricmp(acTemp, "DX8") == 0)
        return NiShader::NISHADER_DX8;
    if (stricmp(acTemp, "DX9") == 0)
        return NiShader::NISHADER_DX9;
    if (stricmp(acTemp, "XBOX") == 0)
        return NiShader::NISHADER_XBOX;

    return 0;
}
//---------------------------------------------------------------------------
bool AddGlobalAttributeToConstantMap(char* pszName, 
    unsigned int uiRegisterStart, unsigned int uiRegisterCount)
{
    if (!g_pkCurrConstantMap)
        return false;
    
    // Cheat to force a copy of the data
    unsigned int uiFlags = 
        NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;

    unsigned int uiSize;

    // Look up the global attribute
    if (g_pkCurrNSBShader)
    {
        g_pkCurrAttribTable = 
            g_pkCurrNSBShader->GetGlobalAttributeTable();

        NiShaderAttributeDesc* pkAttribDesc = 
            g_pkCurrAttribTable->GetAttributeByName(pszName);
        if (pkAttribDesc)
        {
            if (NiD3DShaderConstantMapEntry::IsBool(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
                uiSize = sizeof(bool);
                bool bValue;
                
                pkAttribDesc->GetValue_Bool(bValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&bValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&bValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsUnsignedInt(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
                uiSize = sizeof(unsigned int);
                unsigned int uiValue;
                
                pkAttribDesc->GetValue_UnsignedInt(uiValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&uiValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&uiValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsFloat(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
                uiSize = sizeof(float);
                float fValue;
                
                pkAttribDesc->GetValue_Float(fValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&fValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&fValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint2(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
                uiSize = sizeof(NiPoint2);
                NiPoint2 kPt2Value;
                
                pkAttribDesc->GetValue_Point2(kPt2Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt2Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt2Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint3(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
                uiSize = sizeof(NiPoint3);
                NiPoint3 kPt3Value;
                
                pkAttribDesc->GetValue_Point3(kPt3Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt3Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt3Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint4(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
                uiSize = sizeof(float) * 4;
                float afValue[4];
                float* pfValue = &afValue[0];
                
                pkAttribDesc->GetValue_Point4(pfValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsMatrix3(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
                uiSize = sizeof(NiMatrix3);
                NiMatrix3 kMat3Value;
                
                pkAttribDesc->GetValue_Matrix3(kMat3Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kMat3Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kMat3Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsMatrix4(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
                uiSize = sizeof(float) * 16;
                float afValue[16];
                float* pfValue = &afValue[0];
                
                pkAttribDesc->GetValue_Matrix4(pfValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsColor(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
                uiSize = sizeof(NiColorA);
                NiColorA kClrValue;
                
                pkAttribDesc->GetValue_ColorA(kClrValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kClrValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kClrValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            {
                assert(!"Invalid Global Attribute Type");
                return false;
            }
        }
    }        
    else
    {
        return false;
    }
    
    return true;
}
//---------------------------------------------------------------------------
bool SetupOperatorEntry(char* pszName, int iRegStart, int iRegCount, 
    char* pszEntry1, int iOperation, char* pszEntry2, bool bInverse, 
    bool bTranspose)
{
    if (!g_pkCurrConstantMap)
        return false;

    // Look up the 2 entries
    NSBConstantMap::NSBCM_Entry* pkEntry1;
    NSBConstantMap::NSBCM_Entry* pkEntry2;
    
    pkEntry1 = g_pkCurrConstantMap->GetEntryByKey(pszEntry1);
    pkEntry2 = g_pkCurrConstantMap->GetEntryByKey(pszEntry2);

    if (!pkEntry1 || !pkEntry2)    
    {
        NSFParsererror("CM_Operator operand not found\n");
        return false;
    }
    if (!(pkEntry1->IsDefined() || pkEntry1->IsGlobal() ||
          pkEntry1->IsAttribute() || pkEntry1->IsConstant()))
    {
        NSFParsererror("CM_Operator operand INVALID TYPE\n");
        return false;
    }
    if (!(pkEntry2->IsDefined() || pkEntry2->IsGlobal() ||
          pkEntry2->IsAttribute() || pkEntry2->IsConstant()))
    {
        NSFParsererror("CM_Operator operand INVALID TYPE\n");
        return false;
    }

    unsigned int uiEntry1;
    unsigned int uiEntry2;
    
    uiEntry1 = g_pkCurrConstantMap->GetEntryIndexByKey(pszEntry1);
    uiEntry2 = g_pkCurrConstantMap->GetEntryIndexByKey(pszEntry2);

    if ((uiEntry1 == 0xffffffff) || (uiEntry2 == 0xffffffff))    
    {
        NSFParsererror("CM_Operator operand INVALID INDEX\n");
        return false;
    }

    // Determine the results data type and set it in the flags
    NiShaderAttributeDesc::AttributeType eType1 = 
        pkEntry1->GetAttributeType();
    NiShaderAttributeDesc::AttributeType eType2 = 
        pkEntry2->GetAttributeType();

    if (pkEntry1->IsDefined())
    {
        // We have to look-up the type
        if (g_eConstMapMode == CONSTMAP_VERTEX)
        {
            eType1 = NiD3DSCM_Vertex::LookUpPredefinedMappingType(
                pkEntry1->GetKey());
        }
        else
        if (g_eConstMapMode == CONSTMAP_PIXEL)
        {
            eType1 = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        else
        {
            assert(!"Invalid constant map mode!");
            return false;
        }
    }
    if (pkEntry2->IsDefined())
    {
        // We have to look-up the type
        if (g_eConstMapMode == CONSTMAP_VERTEX)
        {
            eType2 = NiD3DSCM_Vertex::LookUpPredefinedMappingType(
                pkEntry2->GetKey());
        }
        else
        if (g_eConstMapMode == CONSTMAP_PIXEL)
        {
            eType2 = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        else
        {
            assert(!"Invalid constant map mode!");
            return false;
        }
    }
        
    if ((eType1 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        NiD3DShaderConstantMapEntry::IsBool(eType1) ||
        NiD3DShaderConstantMapEntry::IsString(eType1) ||
        NiD3DShaderConstantMapEntry::IsTexture(eType1) ||
        (eType2 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        NiD3DShaderConstantMapEntry::IsBool(eType2) ||
        NiD3DShaderConstantMapEntry::IsString(eType2) ||
        NiD3DShaderConstantMapEntry::IsTexture(eType2))
    {
        NSFParsererror("Invalid Operator Type");
        return false;
    }

    NiShaderAttributeDesc::AttributeType eResultType = 
        DetermineOperatorResult(iOperation, eType1, eType2);
    if (eResultType == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED)
    {
        NSFParsererror("Invalid Operator - Result was invalid");
        return false;
    }
    
    // We have two valid entries, so let's setup the ConstantMapEntry
    // NOTE: If NSBConstantMap did not store it's list the proper way,
    // ie, via AddTail, this method would not work!
    unsigned int uiExtra = iOperation | uiEntry1 | 
        (uiEntry2 << NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_SHIFT);
    if (bTranspose)
        uiExtra |= NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_TRANSPOSE;
    if (bInverse)
        uiExtra |= NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_INVERSE;

    unsigned int uiFlags = NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR | 
        NiD3DShaderConstantMapEntry::GetAttributeFlags(eResultType);

    if (g_bConstantMapPlatformBlock)
    {
		if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		    g_uiCurrentPlatforms, pszName, uiFlags, uiExtra, 
            iRegStart, iRegCount, (char*)0))
        {
            // PROBLEM
            return false;
        }
    }
    else
    {
        if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, uiExtra, 
            iRegStart, iRegCount, (char*)0))
        {
            // PROBLEM
            return false;
        }
    }
        
    return true;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineOperatorResult(int iOperation, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (iOperation)
    {
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY:
        return DetermineResultMultiply(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE:
        return DetermineResultDivide(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD:
        return DetermineResultAdd(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT:
        return DetermineResultSubtract(eType1, eType2);
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultMultiply(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultDivide(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultAdd(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultSubtract(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------

