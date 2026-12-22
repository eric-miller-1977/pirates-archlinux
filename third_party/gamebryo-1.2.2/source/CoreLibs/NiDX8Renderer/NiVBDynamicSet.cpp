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

#include "NiVBDynamicSet.h"
#include "NiD3DDefines.h"

//---------------------------------------------------------------------------
unsigned int NiVBDynamicSet::ms_uiDefBlockSize = 
    NiVBDynamicSet::NIVBDYNAMICSET_DEF_BLOCKSIZE;
//---------------------------------------------------------------------------
D3DVertexBufferPtr NiVBDynamicSet::AllocateBufferSpace(
    unsigned int uiSize, unsigned int& uiOffset, unsigned int& uiFlags, 
    bool bForceDiscard, bool bSoftwareVP)
{
    //  Make sure the block is big enough to begin with...
    if (m_uiBlockSize < uiSize)
    {
        //  It's not, release it...
        ReleaseVertexBuffer();
        //  Bump the block size. Make sure to note this in the stats tracking
        SetBlockSize(uiSize);
    }

    //  Create the vertex buffer, if needed
    if (m_pkVB == 0)
        CreateVertexBuffer(bSoftwareVP);

    assert(m_pkVB);

    //  Is there enough space in the current buffer?
    if (bForceDiscard || (m_uiBlockSize - m_uiCurrOffset) < uiSize)
    {
        //  Not enough space... tell the system to discard the old one
        uiOffset = 0;
        m_uiCurrOffset = uiSize;
#if defined(_XBOX)
        uiFlags = 0;
#else   //#if defined(_XBOX)
        uiFlags = D3DLOCK_DISCARD;
#endif  //#if defined(_XBOX)
    }
    else
    {
        //  Enough space.
        uiOffset = m_uiCurrOffset;
        m_uiCurrOffset += uiSize;

        //  Safety check...
        assert(m_uiCurrOffset <= m_uiBlockSize);

        uiFlags = D3DLOCK_NOOVERWRITE;
    }
#if !defined(_XBOX)
    // DISCARD needs to be specified on the first object of the block
    if (uiOffset == 0)
        uiFlags = D3DLOCK_DISCARD;
#endif

    return m_pkVB;
}
//---------------------------------------------------------------------------
void NiVBDynamicSet::CreateVertexBuffer(bool bSoftwareVP)
{
    assert(m_pkD3DDevice);
    //  Safety check... maybe we should just return?
    assert(!m_pkVB);

    unsigned int uiUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
#if !defined(_XBOX)
    if (bSoftwareVP)
        uiUsage |= D3DUSAGE_SOFTWAREPROCESSING;
#endif  //#if !defined(_XBOX)
    
    //  Create a vertex buffer of the determined size...
#if defined(_DX9)
    HRESULT d3dRet = m_pkD3DDevice->CreateVertexBuffer(m_uiBlockSize, 
        uiUsage, m_uiFVF, D3DPOOL_DEFAULT, &m_pkVB, NULL);
#else //#if defined(_DX9)
    HRESULT d3dRet = m_pkD3DDevice->CreateVertexBuffer(m_uiBlockSize, 
        uiUsage, m_uiFVF, D3DPOOL_DEFAULT, &m_pkVB);
#endif //#if defined(_DX9)

    if (FAILED(d3dRet))
    {
        assert(!"NiVBDynamicSet> CreateVertexBuffer FAILED!");
        return;
    }

    //  Ensure that we start at the beginning of the buffer
    m_uiCurrOffset = 0;
}
//---------------------------------------------------------------------------
void NiVBDynamicSet::ReleaseVertexBuffer(void)
{
    if (m_pkVB)
    {
#if defined(_XBOX)
        if (m_pkVB->IsBusy())
            m_pkVB->BlockUntilNotBusy();
#endif //#if defined(_XBOX)

        D3D_POINTER_RELEASE(m_pkVB);
    }
    m_pkVB = 0;
}
//---------------------------------------------------------------------------
