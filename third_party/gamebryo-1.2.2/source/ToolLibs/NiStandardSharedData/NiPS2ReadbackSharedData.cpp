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

#include "NiPS2ReadBackSharedData.h"

NiImplementRTTI(NiPS2ReadBackSharedData, NiSharedData);

//---------------------------------------------------------------------------
NiPS2ReadBackSharedData::NiPS2ReadBackSharedData(NiPSX2ReadBackData* 
                                                 pkReadBackData,
                                                 unsigned int uiNumEntries)
{
    m_pkReadBackData = pkReadBackData;
    m_uiNumEntries = uiNumEntries;
}
//---------------------------------------------------------------------------
NiPS2ReadBackSharedData::~NiPS2ReadBackSharedData()
{
    delete [] m_pkReadBackData;
    m_uiNumEntries = 0;
}
//---------------------------------------------------------------------------
NiPSX2ReadBackData* NiPS2ReadBackSharedData::GetReadBackData()
{
    return m_pkReadBackData;
}
//---------------------------------------------------------------------------
void NiPS2ReadBackSharedData::SetReadBackData(NiPSX2ReadBackData* pkReadBackData,
                                              unsigned int uiNumEntries)
{
    delete [] m_pkReadBackData;
    m_pkReadBackData = pkReadBackData;
    m_uiNumEntries = uiNumEntries;
}
//---------------------------------------------------------------------------
unsigned int NiPS2ReadBackSharedData::GetNumEntries()
{
    return m_uiNumEntries;
}
//---------------------------------------------------------------------------
NiPS2GeometryStreamer* NiPS2ReadBackSharedData::GetPS2Geometry() const
{
    return m_spPS2Geom;
}
//---------------------------------------------------------------------------
void NiPS2ReadBackSharedData::SetPS2Geometry(NiPS2GeometryStreamer* pkPS2Geom)
{
    m_spPS2Geom = pkPS2Geom;
}

