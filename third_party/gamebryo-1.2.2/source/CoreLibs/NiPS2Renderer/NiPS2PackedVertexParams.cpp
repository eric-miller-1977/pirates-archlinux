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

#include "NiPS2PackedVertexParams.h"

#include "NiColor.h"
#include "NiPoint2.h"
#include "NiPoint4_PS2.h"

//---------------------------------------------------------------------------
void NiPS2PackedVertexParams::BumpPackedArrays(unsigned int uiVerts)
{
    m_pkVert = &m_pkVert[uiVerts];

    if (m_pkTex != NULL)
    {
        if (m_kFormat.HasCompressedTextureCoords())
        {
            m_puiTex += uiVerts;
        }
        else
        {
            m_pkTex += uiVerts;
        }
    }

    if (m_pkNorm != NULL)
    {
        if (m_kFormat.HasCompressedNormals())
        {
            m_puiNorm += uiVerts;
        }
        else
        {
            m_pkNorm += uiVerts;
        }
    }

    if (m_pkColor != NULL)
    {
        if (m_kFormat.HasCompressedColors())
        {
            m_puiColor += uiVerts;
        }
        else
        {
            m_pkColor += uiVerts;
        }
    }

    if (m_pfWeight != NULL)
    {
        if (m_kFormat.HasCompressedWeights())
        {
            m_puiWeight += uiVerts;
        }
        else
        {
            m_pfWeight += 4 * uiVerts;
        }
    }
}