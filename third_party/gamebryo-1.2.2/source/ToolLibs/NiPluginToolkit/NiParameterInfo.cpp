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

#include "NiParameterInfo.h"
#include <assert.h>

//---------------------------------------------------------------------------
NiParameterInfo::NiParameterInfo()
{
}
//---------------------------------------------------------------------------
const NiString& NiParameterInfo::GetKey() const
{
    return m_strKey;
}
//---------------------------------------------------------------------------
const NiString& NiParameterInfo::GetValue() const
{
    return m_strValue;
}
//---------------------------------------------------------------------------
/// Set the key string
void NiParameterInfo::SetKey(const char* pcKey)
{
    m_strKey = pcKey;
}

//---------------------------------------------------------------------------
/// Set the value string
void NiParameterInfo::SetValue(const char* pcValue)
{
    m_strValue = pcValue;
}
//---------------------------------------------------------------------------
