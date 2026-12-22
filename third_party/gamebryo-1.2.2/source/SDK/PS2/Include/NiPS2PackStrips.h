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

#ifndef NIPS2PACKSTRIPS_H
#define NIPS2PACKSTRIPS_H

#include "NiPS2Macros.h"
#include "NiPS2PackedVertexParams.h"
#include "NiPS2SourceVertexParams.h"
#include <NiSkinPartition.h>
#include <NiTriStripsData.h>
#include <NiTriShapeData.h>

class NiPoint4;
class NiPS2VertexFormat;

class NiPS2PackStrips
{
public:
    void Init(const NiTriBasedGeomData* pkData);
    void Init(const NiSkinPartition::Partition* pkPartition);

    const unsigned short* GetStripLengths() const;
    unsigned short GetStripCount() const;
    unsigned int GetStripLengthSum() const;
    unsigned int GetStripLengthIncrement() const;

    void PackVertexBuffers(const NiPS2SourceVertexParams& kSource,
        unsigned int uiTextures, unsigned int uiVertices,
        NiPS2PrePackedBuffers* pkBuffer, unsigned int uiRevID,
        unsigned int uiWrapFlags);

    // source arrays
    const NiPoint3 *m_pkSourceVert;      // 0 (offset for assembly code)
    const NiPoint2 *m_pkSourceTex;       // 4
    const NiPoint3 *m_pkSourceNorm;      // 8
    const NiColorA *m_pkSourceColor;     // 12
    const unsigned short *m_pusTriList;  // 16

    // packed arrays
    NiPoint4 *m_pkPackedVert;            // 20
    NiPoint2 *m_pkPackedTex;             // 24
    NiPoint3 *m_pkPackedNorm;            // 28
    NiColorA *m_pkPackedColor;           // 32

    // skinning
    const unsigned short* m_pusVertexMap;
    const u_long128* m_puqSourceWeight;
    u_long128* m_puqPackedWeight;

    const unsigned short* m_pusStripLengths;
    unsigned short m_usStripCount;
    unsigned int m_uiStripLengthSum;
    unsigned int m_uiStripLengthIncrement;

protected:
    void SetPackedArrays(const NiPS2PackedVertexParams& kPacked);
    void SetPackedTexture(NiPoint2* pkTex);
    void NextSourceTexture(unsigned int uiVertices);
    void PackGeneral(const NiPS2PackedVertexParams& kPacked,
        unsigned int uiTextures, unsigned int uiVertices,
        unsigned int uiWrapFlags);

    typedef void (*PackFunc)(NiPS2PackStrips* pkPackStrips,
        unsigned int uiVerts);
    static const PackFunc ms_aaaapfnPackFunc[2][2][2][2];
    static const unsigned short ms_usShapeStripLength;
};

#include "NiPS2PackStrips.inl"

#endif // NIPS2PACKSTRIPS_H
