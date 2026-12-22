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

#include "NiD3DGlobalConstantEntry.h"

//---------------------------------------------------------------------------
void NiD3DGlobalConstantEntry::SetData(unsigned int uiDataSize, 
    void* pvDataSource)
{
    if (m_uiDataSize < uiDataSize)
    {
        delete [] m_pvDataSource;
        m_pvDataSource = 0;
        m_uiDataSize = uiDataSize;
    }

    if (!m_pvDataSource)
    {
        //m_uiDataSize is in bytes.  Allocation should be as such.
        m_pvDataSource = new unsigned char[m_uiDataSize];
        assert(m_pvDataSource);
    }

    if (pvDataSource)
        memcpy(m_pvDataSource, pvDataSource, uiDataSize);
}
//---------------------------------------------------------------------------
