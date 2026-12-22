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

#ifndef NIPS2PREPACKEDBUFFERS_H
#define NIPS2PREPACKEDBUFFERS_H

#include "NiPS2PrePackedPass.h"
#include "NiPS2VertexFormat.h"
#include <NiTSet.h>

class NiColorA;
class NiPoint4;
class NiPoint2;
class NiPoint3;
class NiGeometryData;

class NiPS2PrePackedBuffers
{
public:
    NiPS2PrePackedBuffers();
    ~NiPS2PrePackedBuffers();
    NiPS2PrePackedPass *GetPass(unsigned int uiTexture, bool bClip) const;
    NiPS2PrePackedPass *GetPasses(bool bClip) const;
    void GetPackedArrays(NiPS2PackedVertexParams& kParams,
        unsigned int uiTexture);
    void GetPackedTexture(NiPoint2 *&pkTex, unsigned int uiTexture);
    bool Matches(unsigned int uiRenderDataSpace, bool bApplyReplace) const;
    void AllocatePasses(bool bClip, unsigned int uiBase,
        unsigned int uiVertsPerPacket);
    void AllocateVertexBuffers(unsigned int uiStripLengthSum,
        unsigned int uiTextures, bool bPackNormal, bool bPackRGBA,
        bool bPackWeight, unsigned int uiCompressFlags);
    void FreePasses(bool bClip);
    unsigned int GetMaxStripLengthSum() const;
    unsigned short GetPassCount() const;
    static void EndFrame();
    static void FreeAll();
    void InvalidateTags();
    bool TagsAreValid(bool bClip) const;
    void ValidateTags(bool bClip);
    void SetStamp(unsigned int uiStamp);
    unsigned int GetStamp() const;
    const NiPS2VertexFormat& GetVertexFormat() const;
    unsigned int GetBase(bool bClip) const;
    bool Matches(bool bClip, unsigned int uiBase) const;

    void ComputeTextureRange();  // all texture sets
    void ComputeTextureRange(unsigned int uiTexture);
    void CopyTextureRange(NiPS2PrePackedBuffers* pkSrc);

    void LoadBinary(NiStream& kStream);

protected:
    static NiTSet<NiPS2PrePackedPass*> ms_akDeletedPasses[2];
    static NiTSet<char*> ms_kDeletedVertexBuffers;
    static unsigned char ms_ucWhich;

    NiPS2PrePackedPass* m_pkPass[2];
    char* m_pcPackedVert;
    unsigned int m_uiMaxStripLengthSum;
    unsigned int m_uiFrameStamp;
    unsigned char m_ucPassCount;
    NiPS2VertexFormat m_kVertexFormat;
    unsigned char m_aucValid[2];
    unsigned int m_auiBase[2];
};

#include "NiPS2PrePackedBuffers.inl"

#endif // NIPS2PREPACKEDBUFFERS_H
