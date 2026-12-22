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

#ifndef NIPS2PREPACKEDPASS_H
#define NIPS2PREPACKEDPASS_H

#include <eetypes.h>
#include <NiBool.h>
#include <NiTexturingProperty.h>

class NiColorA;
class NiPoint4;
class NiPoint3;
class NiPoint2;
class NiPS2TransferArgs;
class NiPS2PackedVertexParams;
class NiPS2VertexFormat;

class NiPS2PrePackedPass
{
public:
    NiPS2PrePackedPass();
    ~NiPS2PrePackedPass();

    void Init(const NiPS2VertexFormat& kFormat,
        unsigned int uiBufferAddress, unsigned int uiPackets);
    u_long128* GetDmaData() const;

    void SetTexRangeInv(const NiPoint2& kTexRangeInv);
    void GetTexRangeInv(NiPoint2& kTexRangeInv) const;
    void CopyTexRangeInv(const NiPS2PrePackedPass* pkSrc);

    static unsigned int GetTrianglePacketSize(
        const NiPS2VertexFormat& kFormat);
    static unsigned int GetPointPacketSize(bool bPackRGBA);
    static void SetRet(u_long128* puqPacket);
    static u_long128* PrepareTriangles(u_long128* puqData,
        unsigned int uiVerts, const NiPS2PackedVertexParams& kParams,
        const NiPS2TransferArgs* pkArgs);
    static u_long128* PreparePoints(u_long128* puqData, unsigned int uiVerts,
        const NiPoint3 *pkVert, const NiColorA *pkColor, const float *pfSize,
        const NiPS2TransferArgs* pkArgs, unsigned int uiVUBufferAddr);

    static unsigned int GetLinesPacketSize(bool bPackRGBA, bool bTex);
    static u_long128* PrepareLines(u_long128* puqPacket, unsigned int uiVerts,
            const NiPoint3* pkVert, const NiColorA* pkColor,
            const NiPoint2* pkTex, const NiBool* pbFlags,
            const NiPS2TransferArgs* pkArgs, unsigned int uiVUBufferAddr);

protected:
    u_long128* m_puqData;
    NiPoint2 m_kTexRangeInv;
};

#include "NiPS2PrePackedPass.inl"

#endif // NIPS2PREPACKEDPASS_H
