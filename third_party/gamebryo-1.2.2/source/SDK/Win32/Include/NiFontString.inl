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
// NiFontString inline functions
//---------------------------------------------------------------------------
inline const char* NiFontString::GetText()
{
    return m_pcString;
}
//---------------------------------------------------------------------------
inline const NiColorA& NiFontString::GetColor() const
{
    return m_kColor;
}
//---------------------------------------------------------------------------
