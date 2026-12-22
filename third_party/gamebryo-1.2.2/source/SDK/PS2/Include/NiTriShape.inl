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
//  NiTriShape inline functions

//---------------------------------------------------------------------------
inline unsigned int NiTriShape::GetTriListLength() const
{
    NiTriShapeData* pkData = NiSmartPointerCast(NiTriShapeData,m_spModelData);
    return pkData->GetTriListLength();
}
//---------------------------------------------------------------------------
inline unsigned short* NiTriShape::GetTriList() const
{
    NiTriShapeData* pkData = NiSmartPointerCast(NiTriShapeData,m_spModelData);
    return pkData->GetTriList();
}
//---------------------------------------------------------------------------
