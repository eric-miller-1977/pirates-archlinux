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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiDX8Resource.h"

//---------------------------------------------------------------------------
NiDX8Resource::NiDX8Resource()
{
    m_uiResID = 0xFFFFFFFF;
    m_eType = TYPE_INVALID;
    m_ePool = D3DPOOL_DEFAULT;
    m_pkD3DResource = NULL;
}
//---------------------------------------------------------------------------
NiDX8Resource::~NiDX8Resource()
{
    //  We are going under the assumption that any specific resource
    //  handling will occur first...
    if (m_pkD3DResource)
    {
        D3D_POINTER_RELEASE(m_pkD3DResource);
        m_pkD3DResource = NULL;
    }
}
//---------------------------------------------------------------------------
