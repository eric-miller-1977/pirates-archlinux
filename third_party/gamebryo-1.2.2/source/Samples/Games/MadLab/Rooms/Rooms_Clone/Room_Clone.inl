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
// Room_Clone inline functions
//---------------------------------------------------------------------------
inline bool Room_Clone::SheepClone::Initialize(int iIndex, NiNode* pkSheepSource)
{
    m_iIndex = iIndex;
    if (!CreateSheepClone(pkSheepSource))
        return false;

    return true;
}
//---------------------------------------------------------------------------
inline int Room_Clone::SheepClone::GetIndex()
{
    return m_iIndex;
}
//---------------------------------------------------------------------------
inline NiNode* Room_Clone::SheepClone::GetSheep()
{
    return m_spSheep;
}
//---------------------------------------------------------------------------
