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
// DemoModel inline functions
//---------------------------------------------------------------------------
inline DemoModel::DemoModel() : m_uiTriangleCount(0), m_uiVertexCount(0),
    m_bStrips(false), m_uiStripLengthSum(0), m_pcName(0), m_pkAM(0), 
    m_uiBoneCount(0), m_uiPartitionCount(0), m_pkECArray(0)
{
}
//---------------------------------------------------------------------------
