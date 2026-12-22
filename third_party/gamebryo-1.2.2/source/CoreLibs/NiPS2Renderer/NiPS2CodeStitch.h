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

#ifndef NIPS2CODESTITCH_H
#define NIPS2CODESTITCH_H

class NiPS2DmaPacket;
class NiPS2DmaTag;
class NiTextureEffect;

#include "NiPS2DmaPacket.h"
#include "NiPS2DmaTag.h"
#include "NiPS2Global.h"
#include "NiPS2Macros.h"

class NiPS2CodeStitch
{
public:
    void BeginFrame();
    void BeginPrimitive(bool bClipBuffer, NiPS2DmaPacket& kDma);

    void PatchLightCode(bool bUseSource, NiPS2DmaPacket& kDma);
    void PatchSkinCode(bool bCompressedNormals, NiPS2DmaPacket& kDma);
    void AddParticleCode(bool bWire, unsigned int uiIndex,
        NiPS2DmaPacket& kDma);
    void AddClipStripsCode(bool bTex, 
        const NiTextureEffect *pkEffect, NiPS2DmaPacket& kDma);
    void PatchProjectFogCode(bool bTex, NiPS2DmaPacket& kDma);

protected:
    enum PrimType
    {
        // Order matters here. Value of primitive of this type is compared to
        // boolean bWire, so SOLID must be 0 and WIRE must be 1.

        SOLID,
        WIRE,
        NONE
    };

    void AddCode(NiPS2DmaTag *pkTag, NiPS2DmaPacket& kDma);

    bool m_bClipBuffer;
    bool m_bUseSource;
    bool m_bMulTexW;
    bool m_bClipTex;
    bool m_bFogTex;
    bool m_bSkinCompressedNormals;
    PrimType m_eParticleType;
    unsigned int m_uiParticleIndex;
};

#include "NiPS2CodeStitch.inl"

#endif // NIPS2CODESTITCH_H
