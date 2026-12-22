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

#ifndef NIPS2TRANSFERARGS_H
#define NIPS2TRANSFERARGS_H

#include <NiVertexColorProperty.h>
#include <NiTexturingProperty.h>
#include "NiPS2VifCode.h"

class NiTextureEffect;

class NiPS2TransferArgs
{
public:
    unsigned long m_ulPrim;

    // m_ulRegDesc becomes the REGS field of the GifTag.
    unsigned long m_ulRegDesc;

    // m_uiGifRegsPerVert refers to the number of quadwords that will be
    // packed into the gif packet per input vertex. It eventually becomes
    // the NREG field of the GifTag.
    unsigned int m_uiGifRegsPerVert;

    // m_uiInterleavedParams refers to the number of interleaved parameters
    // unpacked to the VIF. It is used to calculate the address to which
    // non-interleaved parameters can be unpacked.

    unsigned int m_uiInterleavedParams;
    unsigned int m_uiBase;
    unsigned int m_uiVUBufferSize;
    unsigned int m_uiVUBufferAddr;
    unsigned int m_uiVUBuffer;
    unsigned int m_uiVUBuffers;
    unsigned int m_uiKickOffset;

    // m_uiQuadsPerVert refers to the number of quadwords that will be
    // unpacked to the vif per input vertex. It is the sum of the number
    // of interleaved and non-interleaved parameters.

    unsigned int m_uiQuadsPerVert;
    unsigned int m_uiVertsPerPacket;
    unsigned int m_uiPatchIndex;
    NiVertexColorProperty::SourceVertexMode m_eSourceVertexMode;
    NiVertexColorProperty::LightingMode m_eLightingMode;
    NiTexturingProperty::ApplyMode m_eApply;

    bool m_bTexture;
    bool m_bFog;
    bool m_bClip;
    bool m_bDynamicMultiPass;
    bool m_bMultiPassRequired;
    NiTextureEffect* m_pkTextureEffect;
};

#endif // NIPS2TRANSFERARGS_H
