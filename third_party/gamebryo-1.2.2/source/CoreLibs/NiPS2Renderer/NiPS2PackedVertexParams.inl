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
inline void NiPS2PackedVertexParams::SetUncached()
{
    m_pkVert = Uncached(m_pkVert);
    m_pkTex = Uncached(m_pkTex);
    m_pkNorm = Uncached(m_pkNorm);
    m_pkColor = Uncached(m_pkColor);
    m_pfWeight = Uncached(m_pfWeight);
}