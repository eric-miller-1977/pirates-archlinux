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

#ifndef NIPS2GLOBAL_H
#define NIPS2GLOBAL_H

class NiPS2DmaTag;
class NiPS2VifCode;
class NiPS2Control;

//---------------------------------------------------------------------------
// declarations for variables defined in assembly files:

#define VUDATA __attribute__((section(".vudata")))

extern "C"
{
    extern NiPS2DmaTag g_kVifInitTag VUDATA;

    // calculate address of RenderData
    extern NiPS2DmaTag* g_pkCalcDataAddrTag VUDATA;

    // lighting
    extern NiPS2DmaTag* g_pkPatchLightTags VUDATA;

    // skinning
    extern NiPS2DmaTag* g_pkPatchSkinTags VUDATA;

    // particles
    extern NiPS2DmaTag g_kWireParticleTag VUDATA;
    extern NiPS2DmaTag* g_pkSolidParticleStoreTags VUDATA;
    extern NiPS2DmaTag* g_pkWireParticleStoreTags VUDATA;

    // clip
    extern NiPS2DmaTag g_kSolidTriDump VUDATA;
    extern NiPS2DmaTag* g_apkClipMulTexWTags[2] VUDATA;
    extern NiPS2DmaTag g_kClipScale128Tag VUDATA;
    extern NiPS2DmaTag g_kClipScale255Tag VUDATA;

    // project
    extern NiPS2DmaTag g_kProjScale128Tag VUDATA;
    extern NiPS2DmaTag g_kProjScale255Tag VUDATA;

#ifndef NDEBUG
    // MPG vifcodes are used in debug mode to assert that the blocks of code
    // aren't any larger than they are thought to be. This insures that none
    // of the blocks of code overlap.

    extern NiPS2VifCode g_kPreambleMpgCode VUDATA;
    extern NiPS2VifCode g_kMoveAlphaMpgCode VUDATA;
    extern NiPS2VifCode g_kEmitLightMpgCode VUDATA;
    extern NiPS2VifCode g_kAmbLightMpgCode VUDATA;
    extern NiPS2VifCode g_kInfLightFastMpgCode VUDATA;
    extern NiPS2VifCode g_kInfLightMpgCode VUDATA;
    extern NiPS2VifCode g_kPntLightFastMpgCode VUDATA;
    extern NiPS2VifCode g_kPntLightMpgCode VUDATA;
    extern NiPS2VifCode g_kSpotLightFastMpgCode VUDATA;
    extern NiPS2VifCode g_kSpotLightMpgCode VUDATA;
    extern NiPS2VifCode* g_pkFogMpgCodes VUDATA;
    extern NiPS2VifCode g_kParticleMpgCode VUDATA;
    extern NiPS2VifCode* g_pkWireParticleStoreMpgCodes VUDATA;
    extern NiPS2VifCode g_kProject3MpgCode VUDATA;
    extern NiPS2VifCode g_kProject2MpgCode VUDATA;
    extern NiPS2VifCode g_kProject3FogMpgCode VUDATA;
    extern NiPS2VifCode g_kProject3DynTexMpgCode VUDATA;
    extern NiPS2VifCode g_kProject3TexVertMpgCode VUDATA;
    extern NiPS2VifCode g_kTexTransVertMpgCode VUDATA;
    extern NiPS2VifCode g_kTexTransTexMpgCode VUDATA;
    extern NiPS2VifCode g_kSphereMapMpgCode VUDATA;
    extern NiPS2VifCode g_kSkinVertMpgCode VUDATA;
    extern NiPS2VifCode g_kSkinVertNormMpgCode VUDATA;
    extern NiPS2VifCode g_kUncompressColorMpgCode VUDATA;
    extern NiPS2VifCode g_kUncompressNormalMpgCode VUDATA;
    extern NiPS2VifCode g_kUncompressTexMpgCode VUDATA;
    extern NiPS2VifCode g_kUncompressWeightMpgCode VUDATA;
    extern NiPS2VifCode g_kLinesMpgCode VUDATA;
#endif

}

#endif // NIPS2GLOBAL_H
