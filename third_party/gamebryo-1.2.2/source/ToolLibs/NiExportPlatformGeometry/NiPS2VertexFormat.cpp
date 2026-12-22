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

#include "NiPS2VertexFormat.h"
#include <NiGeometryData.h>

//---------------------------------------------------------------------------
unsigned int NiPS2VertexFormat::Configure(unsigned int uiVerts,
    unsigned int uiTextures, bool bNormal, bool bRGBA, bool bWeight,
    unsigned int uiCompressFlags)
{
    // return value is number of bytes that need to be allocated to accomodate
    // all packed arrays.
    unsigned int uiPoint4Slices = Point4Slices(uiVerts);
    unsigned int uiBit32Slices = Bit32Slices(uiVerts);
    unsigned int uiSlices = uiPoint4Slices;

    if (uiTextures > 0)
    {
        if (uiCompressFlags & NiGeometryData::COMPRESS_UV)
        {
            uiSlices += uiTextures * uiBit32Slices;
            AddCompressedTextureCoords();
        }
        else
        {
            uiSlices += uiTextures * Point2Slices(uiVerts);
            AddFloatTextureCoords();
        }
    }

    if (bNormal)
    {
        if (uiCompressFlags & NiGeometryData::COMPRESS_NORM)
        {
            // For alignment purposes, we have to pack compressed normals
            // as 32 bits per vert instead of 24. Conveniently, that leaves us
            // a place to put the matrix index for skinned normals
            uiSlices += uiBit32Slices;
            AddCompressedNormals();
        }
        else
        {
            uiSlices += Point3Slices(uiVerts);
            AddFloatNormals();
        }
    }

    if (bRGBA)
    {
        if (uiCompressFlags & NiGeometryData::COMPRESS_COLOR)
        {
            uiSlices += uiBit32Slices;
            AddCompressedColors();
        }
        else
        {
            uiSlices += uiPoint4Slices;
            AddFloatColors();
        }
    }

    if (bWeight)
    {
        if (uiCompressFlags & NiGeometryData::COMPRESS_WEIGHT)
        {
            uiSlices += uiBit32Slices;
            AddCompressedWeights();
        }
        else
        {
            uiSlices += uiPoint4Slices;
            AddFloatWeights();
        }
    }

    unsigned int uiBytes = 128 * uiSlices;

    return uiBytes;
}

//---------------------------------------------------------------------------
void NiPS2VertexFormat::GetPackedOffsets(unsigned int uiVerts,
    unsigned int uiTextures, unsigned int& uiTexOffset,
    unsigned int& uiNormOffset, unsigned int& uiColorOffset,
    unsigned int& uiWeightOffset) const
{
    unsigned int uiPoint4Slices = NiPS2VertexFormat::Point4Slices(uiVerts);
    unsigned int uiOffset = 128 * uiPoint4Slices;

    if (HasTextureCoords())
    {
        uiTexOffset = uiOffset;
        unsigned int uiSlices = GetTextureSlices(uiVerts);
        unsigned int uiTextureSlices = uiTextures * uiSlices;
        uiOffset += 128 * uiTextureSlices;
    }

    if (HasNormals())
    {
        uiNormOffset = uiOffset;
        unsigned int uiSlices = GetNormalSlices(uiVerts);
        uiOffset += 128 * uiSlices;
    }

    if (HasColors())
    {
        uiColorOffset = uiOffset;
        unsigned int uiSlices = GetColorSlices(uiVerts);
        uiOffset += 128 * uiSlices;
    }

    uiWeightOffset = uiOffset;
}

//---------------------------------------------------------------------------
void NiPS2VertexFormat::LoadBinary(NiStream& kStream)
{
    NiStreamLoadBinary(kStream, m_ucFormat);
}

//---------------------------------------------------------------------------
void NiPS2VertexFormat::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, m_ucFormat);
}
