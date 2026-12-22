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

//---------------------------------------------------------------------------
inline void NiPS2PackStrips::Init(const NiTriBasedGeomData* pkData)
{
    pkData->GetStripData(m_usStripCount, m_pusStripLengths, m_pusTriList,
        m_uiStripLengthSum);

    if (m_pusStripLengths == NULL)
    {
        m_pusStripLengths = &ms_usShapeStripLength;
        m_uiStripLengthIncrement = 0;
    }
    else
    {
        m_uiStripLengthIncrement = 1;
    }
}

//---------------------------------------------------------------------------
inline void NiPS2PackStrips::Init(
    const NiSkinPartition::Partition* pkPartition)
{
    m_pusTriList = pkPartition->m_pusTriList;

    if ((m_usStripCount = pkPartition->m_usStrips) == 0)
    {
        assert(pkPartition->m_pusStripLengths == NULL);
        m_pusStripLengths = &ms_usShapeStripLength;
        m_usStripCount = pkPartition->m_usTriangles;
        m_uiStripLengthSum = 3 * m_usStripCount;
        m_uiStripLengthIncrement = 0;
    }
    else
    {
        assert(pkPartition->m_pusStripLengths != NULL);
        m_pusStripLengths = pkPartition->m_pusStripLengths;
        m_uiStripLengthSum = pkPartition->m_usTriangles + 2 * m_usStripCount;
        m_uiStripLengthIncrement = 1;
    }
}

//---------------------------------------------------------------------------
inline void NiPS2PackStrips::NextSourceTexture(unsigned int uiVertices)
{
    m_pkSourceTex += uiVertices;
}

//---------------------------------------------------------------------------
inline const unsigned short* NiPS2PackStrips::GetStripLengths() const
{
    return m_pusStripLengths;
}

//---------------------------------------------------------------------------
inline unsigned short NiPS2PackStrips::GetStripCount() const
{
    return m_usStripCount;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PackStrips::GetStripLengthSum() const
{
    return m_uiStripLengthSum;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2PackStrips::GetStripLengthIncrement() const
{
    return m_uiStripLengthIncrement;
}

//---------------------------------------------------------------------------
inline void NiPS2PackStrips::SetPackedArrays(
    const NiPS2PackedVertexParams& kPacked)
{
    m_pkPackedVert = kPacked.m_pkVert;
    m_pkPackedTex = kPacked.m_pkTex;
    m_pkPackedNorm = kPacked.m_pkNorm;
    m_pkPackedColor = kPacked.m_pkColor;
    m_puqPackedWeight = (u_long128*) kPacked.m_pfWeight;
}

//---------------------------------------------------------------------------
inline void NiPS2PackStrips::SetPackedTexture(NiPoint2* pkTex)
{
    m_pkPackedTex = pkTex;
}