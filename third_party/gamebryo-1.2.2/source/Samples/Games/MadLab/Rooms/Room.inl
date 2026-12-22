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
// Room inline functions
//---------------------------------------------------------------------------
inline Room::RoomType Room::GetType(void)
{
    return m_eType;
}
//---------------------------------------------------------------------------
inline void Room::SetName(char* pszName)
{
    delete [] m_pszName;
    m_pszName = 0;

    if (pszName)
    {
        m_pszName = new char[strlen(pszName) + 1];
        assert(m_pszName);
        strcpy(m_pszName, pszName);
    }
}
//---------------------------------------------------------------------------
inline char* Room::GetName(void)
{
    return m_pszName;
}
//---------------------------------------------------------------------------
inline NiNodePtr Room::GetRootNode(void)
{
    return m_spNode_Root;
}
//---------------------------------------------------------------------------
inline NiNodePtr Room::GetCenterNode(void)
{
    return m_spNode_Center;
}
//---------------------------------------------------------------------------
