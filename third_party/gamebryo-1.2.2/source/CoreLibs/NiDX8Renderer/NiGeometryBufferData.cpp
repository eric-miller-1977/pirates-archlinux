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

#include <NiGeometryGroup.h>
#include "NiGeometryBufferData.h"
#include "NiVBChip.h"

//---------------------------------------------------------------------------
NiGeometryBufferData::~NiGeometryBufferData()
{
    if (m_pkGeometryGroup)
    {
        for (unsigned int i = 0; i < m_uiStreamCount; i++)
            m_pkGeometryGroup->ReleaseChip(this, i);
    }

    RemoveIB();

    delete[] m_ppkVBChip;
    delete[] m_puiVertexStride;

#if defined(_XBOX)
    if (m_bCompressedData)
    {
        NiXBoxRenderer* pkRenderer = 
            (NiXBoxRenderer*)NiRenderer::GetRenderer();

        NiD3DShaderProgramFactory* pkFactory = 
            NiD3DShaderProgramFactory::GetInstance();
        pkFactory->ReleaseVertexShader(m_uiFVF);
    }
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------
bool NiGeometryBufferData::IsVBChipValid() const
{
    if (m_uiStreamCount == 0)
        return false;

    for (unsigned int i = 0; i < m_uiStreamCount; i++)
    {
        if (m_ppkVBChip[i] == NULL || 
            m_ppkVBChip[i]->GetVB() == NULL)
        {
            return false;
        }
    }
    return true;
}
//---------------------------------------------------------------------------
void NiGeometryBufferData::RemoveIB()
{
    m_uiIBSize = 0;
    if (m_pkIB)
    {
#if defined(_XBOX)
        if (m_pkIB->IsBusy())
            m_pkIB->BlockUntilNotBusy();
#endif //#if defined(_XBOX)
        m_pkIB->Release();
        m_pkIB = NULL;
    }
}
//---------------------------------------------------------------------------
void NiGeometryBufferData::SetStreamCount(unsigned int uiStreamCount)
{
    if (uiStreamCount == m_uiStreamCount)
        return;

    assert (uiStreamCount > 0);

    NiVBChip** ppkVBChip = new NiVBChip*[uiStreamCount];
    unsigned int* puiVertexStride = new unsigned int[uiStreamCount];
    if (uiStreamCount < m_uiStreamCount)
    {
        memcpy(ppkVBChip, m_ppkVBChip, uiStreamCount * sizeof(*ppkVBChip));
        memcpy(puiVertexStride, m_puiVertexStride, 
            uiStreamCount * sizeof(*puiVertexStride));
        if (m_pkGeometryGroup)
        {
            for (unsigned int i = uiStreamCount; i < m_uiStreamCount; i++)
                m_pkGeometryGroup->ReleaseChip(this, i);
        }
    }
    else
    {
        memcpy(ppkVBChip, m_ppkVBChip, m_uiStreamCount * sizeof(*ppkVBChip));
        memcpy(puiVertexStride, m_puiVertexStride, 
            m_uiStreamCount * sizeof(*puiVertexStride));
        memset(ppkVBChip + m_uiStreamCount, 0, 
            (uiStreamCount - m_uiStreamCount) * sizeof(*ppkVBChip)); 
        memset(puiVertexStride + m_uiStreamCount, 0, 
            (uiStreamCount - m_uiStreamCount) * sizeof(*puiVertexStride)); 
    }

    delete[] m_ppkVBChip;
    delete[] m_puiVertexStride;
    m_ppkVBChip = ppkVBChip;
    m_puiVertexStride = puiVertexStride;
    m_uiStreamCount = uiStreamCount;
}
//---------------------------------------------------------------------------
