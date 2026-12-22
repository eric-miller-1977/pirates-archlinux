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

#include "NiPS2GeometryStreamer.h"

#include <NiNode.h>
#include <NiTriShape.h>
#include <NiTriStrips.h>
#include "NiPS2VertexFormat.h"

NiImplementRTTI(NiPS2GeometryStreamer, NiObject);

// NiPS2GeometryStreamer::PS2Geometry

struct NiPS2GeometryStreamer::PS2Geometry
{
    PS2Geometry();
    ~PS2Geometry();
    void SaveBinary(NiStream& kStream);
    void LoadBinary(NiStream& kStream);
    
    NiPS2VertexFormat m_kFormat;
    unsigned int m_uiVerts;
    unsigned char m_ucTextures;
    unsigned int m_uiBytes;
    char* m_pcVertexData;
};

//---------------------------------------------------------------------------
NiPS2GeometryStreamer::PS2Geometry::PS2Geometry()
{
    m_pcVertexData = NULL;
}

//---------------------------------------------------------------------------
NiPS2GeometryStreamer::PS2Geometry::~PS2Geometry()
{
    delete[] m_pcVertexData;
}

//---------------------------------------------------------------------------
NiPS2GeometryStreamer::~NiPS2GeometryStreamer()
{
    NiTMapIterator pos = m_kMap.GetFirstPos();
    while (pos)
    {
        NiObject* pkObject;
        PS2Geometry* pkGeom;
        m_kMap.GetNext(pos, pkObject, pkGeom);
        delete[] pkGeom;
    }
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::PS2Geometry::SaveBinary(NiStream& kStream)
{
    m_kFormat.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiVerts);
    unsigned char ucPasses = NiMax(m_ucTextures, 1);
    NiStreamSaveBinary(kStream, ucPasses);
    NiStreamSaveBinary(kStream, m_uiBytes);
    NiStreamSaveBinary(kStream, m_pcVertexData, m_uiBytes);
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::PS2Geometry::LoadBinary(NiStream& kStream)
{
    m_kFormat.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiVerts);
    NiStreamLoadBinary(kStream, m_ucTextures);
    NiStreamLoadBinary(kStream, m_uiBytes);
    assert(m_pcVertexData == NULL);
    m_pcVertexData = new char[m_uiBytes];
    NiStreamLoadBinary(kStream, m_pcVertexData, m_uiBytes);
}

//---------------------------------------------------------------------------

// NiPS2GeometryStreamer

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::ConvertObject(NiAVObject* pkObject)
{
    ConvertObject(pkObject, NULL);
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::ConvertObject(NiAVObject* pkObject,
    NiTexturingProperty* pkTexProp)
{
    NiTexturingProperty* pkNewTexProp = (NiTexturingProperty*)
        pkObject->GetProperty(NiProperty::TEXTURING);

    if (pkNewTexProp != NULL)
    {
        pkTexProp = pkNewTexProp;
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild != NULL)
            {
                ConvertObject(pkChild, pkTexProp);
            }
        }
    }
    else if (NiIsKindOf(NiTriShape, pkObject) || 
        NiIsKindOf(NiTriStrips, pkObject))
    {
        NiTriBasedGeom* pkGeometry = (NiTriBasedGeom*) pkObject;

        ConvertGeometry(pkGeometry, pkTexProp);
    }
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::ConvertGeometry(NiTriBasedGeom* pkGeometry,
    NiTexturingProperty* pkTexProp)
{
    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*)
        pkGeometry->GetModelData();
    assert(NiIsKindOf(NiTriBasedGeomData, pkData));

    if (pkData->GetConsistency() != NiGeometryData::STATIC)
        return;

    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    NiSkinPartition* pkSkinPartition;
    unsigned int uiPartitions;
    NiObject* pkObject;
    
    if (pkSkinInstance == NULL)
    {
        pkSkinPartition = NULL;
        uiPartitions = 1;
        pkObject = pkData;
    }
    else
    {
        pkSkinPartition = pkSkinInstance->GetSkinPartition();
        assert(pkSkinPartition != NULL);
        uiPartitions = pkSkinPartition->GetPartitionCount();
        pkObject = pkSkinPartition;
    }

    PS2Geometry* pkGeom;
    bool bMap = m_kMap.GetAt(pkObject, pkGeom);

    // Check if object has already been converted
    if (bMap)
        return;

    unsigned int uiWrapFlags = (pkTexProp == NULL) ?
        0 : NiRenderer::GetPrecacheFlags(pkTexProp);    

    pkGeom = new PS2Geometry[uiPartitions];

    unsigned short usShapeStripLength = 3;
    unsigned int uiStripLengthIncrement;
    unsigned short usStrips;
    const unsigned short* pusStripLengths;
    const unsigned short* pusTriList;

    if (pkSkinPartition == NULL)
    {
        pkGeom->m_ucTextures = (unsigned char) pkData->GetTextureSets();

        pkData->GetStripData(usStrips, pusStripLengths, pusTriList,
            pkGeom->m_uiVerts);

        if (pusStripLengths == NULL)
        {
            pusStripLengths = &usShapeStripLength;
            uiStripLengthIncrement = 0;
        }
        else
        {
            uiStripLengthIncrement = 1;
        }
        
        pkGeom->m_uiBytes = pkGeom->m_kFormat.Configure(pkGeom->m_uiVerts,
            pkGeom->m_ucTextures, pkData->GetNormals() != NULL,
            pkData->GetColors() != NULL, false, pkData->GetCompressFlags());
        pkGeom->m_pcVertexData = new char[pkGeom->m_uiBytes];

        // Initialize entire array to 0 so that unused words that do not
        // get touched by packing code are vifnops.
        memset(pkGeom->m_pcVertexData, 0, pkGeom->m_uiBytes);

        PackVerts(pkData, pkGeom, pusStripLengths, pusTriList, NULL, usStrips,
            NULL, uiStripLengthIncrement, uiWrapFlags);
    }
    else
    {
        unsigned int uiPartiions = pkSkinPartition->GetPartitionCount();
        NiSkinPartition::Partition* pkPartition = pkSkinPartition->
            GetPartitions();

        for (unsigned int i = 0; i < uiPartitions; i++)
        {
            pkGeom[i].m_ucTextures = (unsigned char) pkData->GetTextureSets();

            pusTriList = pkPartition->m_pusTriList;

            if (pkPartition->m_usStrips == 0)
            {
                assert(pkPartition->m_pusStripLengths == NULL);
                pusStripLengths = &usShapeStripLength;
                usStrips = pkPartition->m_usTriangles;
                pkGeom[i].m_uiVerts = 3 * usStrips;
                uiStripLengthIncrement = 0;
            }
            else
            {
                assert(pkPartition->m_pusStripLengths != NULL);
                pusStripLengths = pkPartition->m_pusStripLengths;
                uiStripLengthIncrement = 1;
                usStrips = pkPartition->m_usStrips;
                pkGeom[i].m_uiVerts = pkPartition->m_usTriangles + 2 * usStrips;
            }

            pkGeom[i].m_uiBytes = pkGeom[i].m_kFormat.Configure(
                pkGeom[i].m_uiVerts, pkGeom[i].m_ucTextures,
                pkData->GetNormals() != NULL, pkData->GetColors() != NULL,
                true, pkData->GetCompressFlags());
            pkGeom[i].m_pcVertexData = new char[pkGeom[i].m_uiBytes];

            memset(pkGeom[i].m_pcVertexData, 0, pkGeom[i].m_uiBytes);

            PackVerts(pkData, &pkGeom[i], pusStripLengths, pusTriList,
                pkPartition->m_pusVertexMap, usStrips,
                pkPartition->m_pfWeights, uiStripLengthIncrement, uiWrapFlags);

            pkPartition++;
        }
    }

    ThrowAwayOriginalData(pkGeometry);

    m_kMap.SetAt(pkObject, pkGeom);
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::PackVerts(NiGeometryData* pkData,
    PS2Geometry* pkGeom, const unsigned short *pusStripLength,
    const unsigned short *pusTriList, const unsigned short* pusVertexMap,
    unsigned short usStrips, const float* pfSourceWeight,
    unsigned int uiStripLengthIncrement, unsigned int uiWrapFlags)
{
    unsigned int i = 0;
    const NiPoint3* pkSourceVert = pkData->GetVertices();
    const NiColorA* pkSourceColor = pkData->GetColors();
    const NiPoint2* pkSourceTex = pkData->GetTextures();
    const NiPoint3* pkSourceNorm = pkData->GetNormals();
    unsigned int uiVertices = pkData->GetVertexCount();
    unsigned int uiTextures = pkData->GetTextureSets();
    unsigned int uiTextureBytesPerSet;
    const NiPS2VertexFormat& kFormat = pkGeom->m_kFormat;

    if (kFormat.HasTextureCoords())
    {
        uiTextureBytesPerSet = 128 * kFormat.GetTextureSlices(pkGeom->m_uiVerts);
    }

    unsigned int uiRemainingStripVerts = 0;
    NiPoint2 akMin[8], akMax[8], akBias[8];

    unsigned int uiTexOffset, uiNormOffset, uiColorOffset, uiWeightOffset;

    kFormat.GetPackedOffsets(pkGeom->m_uiVerts, uiTextures, uiTexOffset, uiNormOffset,
        uiColorOffset, uiWeightOffset);

    float* pfPackedVert = (float*) pkGeom->m_pcVertexData;

    union
    {
        float* m_pfPackedWeight;
        unsigned char* m_pucPackedWeight;
    } uw;

    uw.m_pfPackedWeight = (float*) &pkGeom->m_pcVertexData[uiWeightOffset];

    NiPoint2* pkPackedTex = (NiPoint2*) &pkGeom->m_pcVertexData[uiTexOffset];

    union
    {
        NiPoint3* m_pkPackedNorm;
        unsigned int* m_puiPackedNorm;
    } un;

    un.m_pkPackedNorm = (NiPoint3*) &pkGeom->m_pcVertexData[uiNormOffset];

    union
    {
        NiColorA* m_pkPackedColor;
        unsigned int* m_puiPackedColor;
    } uc;

    uc.m_pkPackedColor = (NiColorA*) &pkGeom->m_pcVertexData[uiColorOffset];

    do
    {
        // Bias the texture coordinates for each strip so they are centered as
        // closely as possible to 0. This reduces texture swimming.

        if (uiRemainingStripVerts == 0)
        {
            uiRemainingStripVerts = *pusStripLength;
            pusStripLength += uiStripLengthIncrement;
            unsigned int t;

            for (t = 0; t < uiTextures; t++)
            {
                akMin[t] = NiPoint2(FLT_MAX, FLT_MAX);
                akMax[t] = NiPoint2(-FLT_MAX, -FLT_MAX);
            }

            for (unsigned int v = 0; v < uiRemainingStripVerts; v++)
            {
                unsigned int uiIndex = pusTriList[i + v];
                
                if (pfSourceWeight != NULL)
                {
                    uiIndex = pusVertexMap[uiIndex];
                }

                const NiPoint2* pkSrc = pkSourceTex;

                for (t = 0; t < uiTextures; t++)
                {
                    akMin[t].x = NiMin(akMin[t].x, pkSrc[uiIndex].x);
                    akMin[t].y = NiMin(akMin[t].y, pkSrc[uiIndex].y);
                    akMax[t].x = NiMax(akMax[t].x, pkSrc[uiIndex].x);
                    akMax[t].y = NiMax(akMax[t].y, pkSrc[uiIndex].y);
                    pkSrc += uiVertices;
                }
            }

            unsigned int uiMask = NiRenderer::VERTEX_FLAG_WRAP_TEXTURE0;

            for (t = 0; t < uiTextures; t++)
            {
                if (uiMask & uiWrapFlags)
                {
                    akBias[t].x = (float) (int) (0.5f * (akMin[t].x + akMax[t].x));
                    akBias[t].y = (float) (int) (0.5f * (akMin[t].y + akMax[t].y));
                }
                else
                {
                    akBias[t] = NiPoint2::ZERO;
                }
                
                uiMask <<= 1;
            }
            
            // set ADC bit for first two verts in each strip
            
            *((unsigned int *) &pfPackedVert[3]) = 0x8000;
            *((unsigned int *) &pfPackedVert[7]) = 0x8000;
        }

        // pack vertex

        uiRemainingStripVerts--;

        unsigned int uiIndex = pusTriList[i];
        unsigned int uiMaxBone;

        if (pfSourceWeight != NULL)
        {
            const float* pfWeight = &pfSourceWeight[4 * uiIndex];
            float fMax = pfWeight[0];
            uiMaxBone = 0;
            
            for (unsigned int b = 1; b < 4; b++)
            {
                if (pfWeight[b] > fMax)
                {
                    uiMaxBone = b;
                    fMax = pfWeight[b];
                }
            }

            if (kFormat.HasCompressedWeights())
            {
                unsigned char* pucDest = &uw.m_pucPackedWeight[4 * i];
                pucDest[0] = (unsigned char) (255.0f * pfWeight[0]);
                pucDest[1] = (unsigned char) (255.0f * pfWeight[1]);
                pucDest[2] = (unsigned char) (255.0f * pfWeight[2]);
                pucDest[3] = (unsigned char) (255.0f * pfWeight[3]);
            }
            else
            {
                float* pfDest = &uw.m_pfPackedWeight[4 * i];
                pfDest[0] = pfWeight[0];
                pfDest[1] = pfWeight[1];
                pfDest[2] = pfWeight[2];
                pfDest[3] = pfWeight[3];
            }

            uiIndex = pusVertexMap[uiIndex];
        }

        pfPackedVert[0] = pkSourceVert[uiIndex].x;
        pfPackedVert[1] = pkSourceVert[uiIndex].y;
        pfPackedVert[2] = pkSourceVert[uiIndex].z;
        pfPackedVert += 4;

        if (pkSourceTex != NULL)
        {
            const NiPoint2* pkSrc = pkSourceTex;

            union
            {
                NiPoint2* m_pkSet;
                short* m_psSet;
            } uPacked;

            uPacked.m_pkSet = pkPackedTex;

            for (unsigned int t = 0; t < uiTextures; t++)
            {
                NiPoint2 kTex = pkSrc[uiIndex] - akBias[t];

                if (kFormat.HasCompressedTextureCoords())
                {
                    uPacked.m_psSet[2 * i] = (short) (kTex.x * (1 << 12));
                    uPacked.m_psSet[2 * i + 1] = (short) (kTex.y * (1 << 12));
                }
                else
                {
                    uPacked.m_pkSet[i] = kTex;
                }

                pkSrc += uiVertices;
                uPacked.m_pkSet = (NiPoint2*) ((unsigned char*) uPacked.m_pkSet +
                    uiTextureBytesPerSet);
            }
        }

        if (pkSourceNorm != NULL)
        {
            if (kFormat.HasCompressedNormals())
            {
                union
                {
                    char m_acNorm[4];
                    unsigned int m_uiInt;
                } u;
                const NiPoint3* pkSource = &pkSourceNorm[uiIndex];

                u.m_acNorm[0] = (char) (127.0f * pkSource->x);
                u.m_acNorm[1] = (char) (127.0f * pkSource->y);
                u.m_acNorm[2] = (char) (127.0f * pkSource->z);

                // Pack matrix offset into unused w component of 32-bit normal.
                u.m_acNorm[3] = 4 * uiMaxBone;

                un.m_puiPackedNorm[i] = u.m_uiInt;
            }
            else
            {
                un.m_pkPackedNorm[i] = pkSourceNorm[uiIndex];
                
                if (pfSourceWeight != NULL)
                {
                    union
                    {
                        float* m_pfNormal;
                        unsigned int* m_puiNormal;
                    } u;
                    
                    // Pack matrix offset into least significant 4 bits of x
                    // component of normal.

                    u.m_pfNormal = &un.m_pkPackedNorm[i].x;
                    *u.m_puiNormal = (*u.m_puiNormal & ~0xf) | (4 * uiMaxBone);
                }
            }
        }

        if (pkSourceColor != NULL)
        {
            if (kFormat.HasCompressedColors())
            {
                union
                {
                    unsigned char m_aucColor[4];
                    unsigned int m_uiInt;
                } u;
                const NiColorA* pkSource = &pkSourceColor[uiIndex];

                u.m_aucColor[0] = (unsigned char) (255.0f * pkSource->r);
                u.m_aucColor[1] = (unsigned char) (255.0f * pkSource->g);
                u.m_aucColor[2] = (unsigned char) (255.0f * pkSource->b);
                u.m_aucColor[3] = (unsigned char) (255.0f * pkSource->a);

                uc.m_puiPackedColor[i] = u.m_uiInt;
            }
            else
            {
                uc.m_pkPackedColor[i] = pkSourceColor[uiIndex];
            }
        }
    } while (++i < pkGeom->m_uiVerts);
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::ThrowAwayOriginalData(NiTriBasedGeom* pkGeometry)
{
    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*)
        pkGeometry->GetModelData();

    unsigned int uiKeepFlags = pkData->GetKeepFlags();

    NiPoint3* pkVert = (uiKeepFlags & NiGeometryData::KEEP_XYZ) ?
        pkData->GetVertices() : NULL;
    NiPoint3* pkNorm = (uiKeepFlags & NiGeometryData::KEEP_NORM) ?
        pkData->GetNormals() : NULL;
    NiColorA* pkColor = (uiKeepFlags & NiGeometryData::KEEP_COLOR) ?
        pkData->GetColors() : NULL;
    NiPoint2* pkTex;
    unsigned int uiTextureSets;
    
    if (uiKeepFlags & NiGeometryData::KEEP_UV)
    {
        pkTex = pkData->GetTextures();
        uiTextureSets = pkData->GetTextureSets();
    }
    else
    {
        pkTex = NULL;
        uiTextureSets = 0;
    }
    
    pkData->Replace(pkData->GetVertexCount(), pkVert, pkNorm, pkColor,
        pkTex, uiTextureSets, pkData->GetNormalBinormalTangentMethod());
    
    if ((uiKeepFlags & NiGeometryData::KEEP_INDICES) == 0)
    {
        if (NiIsKindOf(NiTriStripsData, pkData))
        {
            NiTriStripsData* pkStripsData = (NiTriStripsData*) pkData;
            pkStripsData->Replace(pkStripsData->GetStripCount(),
                pkStripsData->GetStripLengths(), NULL);
        }
        else
        {
            assert(NiIsKindOf(NiTriShapeData, pkData));
            NiTriShapeData* pkShapeData = (NiTriShapeData*) pkData;
            pkShapeData->Replace(pkData->GetTriangleCount(), NULL);
        }
    }

    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    
    if (pkSkinInstance != NULL)
    {            
        if ((uiKeepFlags & NiGeometryData::KEEP_BONEDATA) == 0)
        {
            pkSkinInstance->GetSkinData()->FreeBoneVertData();
            NiSkinPartition* pkSkinPartition =
                pkSkinInstance->GetSkinPartition();
            if (pkSkinPartition != NULL)
            {
                unsigned int uiPartitions =
                    pkSkinPartition->GetPartitionCount();
                NiSkinPartition::Partition* pkPartition =
                    pkSkinPartition->GetPartitions();
                for (unsigned int p = 0; p < uiPartitions; p++)
                {
                    pkPartition->PostPrecache();
                }
            }
        }
    }
}

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiPS2GeometryStreamer::CreateObject()
{
    return new NiPS2GeometryStreamer;
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiObjects;
    NiStreamLoadBinary(kStream, uiObjects);

    for (unsigned int i = 0; i < uiObjects; i++)
    {
        NiObject* pkObject = kStream.ResolveLinkID();
        PS2Geometry* pkGeom;

        if (NiIsKindOf(NiSkinPartition, pkObject))
        {
            NiSkinPartition* pkSkinPartition = (NiSkinPartition*) pkObject;

            // Order of registration guarantees that LoadBinary had already 
            // been called for pkSkinPartition, so we can dereference its
            // partition count.

            unsigned int uiPartitions = pkSkinPartition->GetPartitionCount();
            PS2Geometry* pkGeom = new PS2Geometry[uiPartitions];

            for (unsigned int p = 0; p < uiPartitions; p++)
            {
                pkGeom[p].LoadBinary(kStream);
            }            
        }
        else
        {
            assert(NiIsKindOf(NiGeometryData, pkObject));
            NiGeometryData* pkData = (NiGeometryData*) pkObject;

            pkGeom = new PS2Geometry[1];
            pkGeom->LoadBinary(kStream);
        }

        m_kMap.SetAt(pkObject, pkGeom);
    }
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

//---------------------------------------------------------------------------
bool NiPS2GeometryStreamer::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    // Although this object does contain references to other objects, they
    // should all be registered already.

    return true;
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    unsigned int uiObjects = m_kMap.GetCount();

    NiStreamSaveBinary(kStream, uiObjects);

    NiTMapIterator pos = m_kMap.GetFirstPos();
    while (pos)
    {
        NiObject* pkObject;
        PS2Geometry* pkGeom;
        m_kMap.GetNext(pos, pkObject, pkGeom);

        kStream.SaveLinkID(pkObject);

        if (NiIsKindOf(NiSkinPartition, pkObject))
        {
            NiSkinPartition* pkSkinPartition = (NiSkinPartition*) pkObject;
            unsigned int uiPartitions = pkSkinPartition->GetPartitionCount();

            for (unsigned int i = 0; i < uiPartitions; i++)
            {
                pkGeom[i].SaveBinary(kStream);
            }
        }
        else
        {
            pkGeom->SaveBinary(kStream);
        }

    }
}

//---------------------------------------------------------------------------
bool NiPS2GeometryStreamer::IsEqual(NiObject* pkObject)
{
    // Err.
    return true;
}
