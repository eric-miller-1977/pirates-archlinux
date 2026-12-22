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

#include "NiRendererExtraData.h"

//---------------------------------------------------------------------------
NiRendererExtraData::~NiRendererExtraData()
{
    //  Free all data...
    if (!m_pkDataStreamEntries)
        return;
    
    for (unsigned int i = 0; i < m_aDataBlocks.GetSize(); i++)
        RemoveDataBlock(i);

    //  Just delete the entries.
    delete [] m_pkDataStreamEntries;
}
//---------------------------------------------------------------------------
NiRendererExtraData* NiRendererExtraData::Create(
    unsigned int uiDataStreamCount)
{
    NiRendererExtraData* pkRED = new NiRendererExtraData();
    if (pkRED)
    {
        pkRED->m_uiDataStreamCount = uiDataStreamCount;
        pkRED->m_pkDataStreamEntries = 
            new NiREDDataStream[uiDataStreamCount];
        if (pkRED->m_pkDataStreamEntries == 0)
        {
            delete pkRED;
            pkRED = 0;
        }
    }

    return pkRED;
}
//---------------------------------------------------------------------------
bool NiRendererExtraData::SetDataBlock(unsigned int uiIndex, 
    unsigned char* pucData, unsigned int uiTotalSize)
{
    NiREDDataBlock* pkBlock = NULL;
    if (uiIndex < m_aDataBlocks.GetSize())
        pkBlock = m_aDataBlocks.GetAt(uiIndex);

    if (pkBlock == 0)
    {
        //  There wasn't any data there to begin with. Create one.
        pkBlock = new NiREDDataBlock();
        if (pkBlock == 0)
        {
            assert(pkBlock);
            return false;
        }
    }
    else
    {
        if (pkBlock->m_uiDataBlockSize != uiTotalSize)
        {
            delete [] pkBlock->m_pucDataBlock;
            pkBlock->m_pucDataBlock = 0;
        }
    }

    if (pkBlock->m_pucDataBlock == 0)
    {
        pkBlock->m_uiDataBlockSize = uiTotalSize;
        pkBlock->m_pucDataBlock = new unsigned char[uiTotalSize];
        assert(pkBlock->m_pucDataBlock);
    }

    memcpy((void*)pkBlock->m_pucDataBlock, (const void*)pucData, 
        uiTotalSize);

    m_aDataBlocks.SetAtGrow(uiIndex, pkBlock);

    return true;
}
//---------------------------------------------------------------------------
const unsigned char* NiRendererExtraData::GetDataBlock(
    unsigned int uiIndex, unsigned int& uiBlockSize)
{
    uiBlockSize = 0;

    if (uiIndex >= m_aDataBlocks.GetSize())
        return 0;

    NiREDDataBlock* pkBlock = m_aDataBlocks.GetAt(uiIndex);
    if (pkBlock == 0)
        return 0;

    uiBlockSize = pkBlock->m_uiDataBlockSize;

    return pkBlock->m_pucDataBlock;
}
//---------------------------------------------------------------------------
bool NiRendererExtraData::RemoveDataBlock(unsigned int uiIndex)
{
    NiREDDataBlock* pkBlock = NULL;
    if (uiIndex < m_aDataBlocks.GetSize())
        pkBlock = m_aDataBlocks.GetAt(uiIndex);

    if (pkBlock == 0)
        return false;

    delete [] pkBlock->m_pucDataBlock;
    delete pkBlock;

    m_aDataBlocks.SetAt(uiIndex, 0);

    return true;
}
//---------------------------------------------------------------------------
bool NiRendererExtraData::SetDataStream(unsigned int uiStreamIndex, 
    unsigned char* pucData, unsigned int uiType, unsigned int uiCount, 
    unsigned int uiUnitSize, unsigned int uiStride)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    pkDataStream->m_uiType = uiType;
    pkDataStream->m_pucData = pucData;
    pkDataStream->m_uiCount = uiCount;
    pkDataStream->m_uiStride = uiStride;
    pkDataStream->m_uiUnitSize = uiUnitSize;
    pkDataStream->m_uiTotalSize = uiStride * uiCount;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiRendererExtraData::GetDataStreamType(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_uiType;

    return RED_NITYPE_INVALID;
}
//---------------------------------------------------------------------------
unsigned int NiRendererExtraData::GetDataStreamCount(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_uiCount;

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiRendererExtraData::GetDataStreamUnitSize(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_uiUnitSize;

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiRendererExtraData::GetDataStreamTotalSize(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_uiTotalSize;

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiRendererExtraData::GetDataStreamStride(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_uiStride;

    return 0;
}
//---------------------------------------------------------------------------
unsigned char* NiRendererExtraData::GetDataStreamData(
    unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    if (pkDataStream)
        return pkDataStream->m_pucData;

    return 0;
}
//---------------------------------------------------------------------------
bool NiRendererExtraData::GetDataStream(unsigned int uiStreamIndex, 
    unsigned char*& pucData, unsigned int uiType, unsigned int& uiCount, 
    unsigned int& uiTotalSize, unsigned int& uiUnitSize, 
    unsigned int& uiStride)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    uiType = pkDataStream->m_uiType;
    pucData = pkDataStream->m_pucData;
    uiCount = pkDataStream->m_uiCount;
    uiTotalSize = pkDataStream->m_uiTotalSize;
    uiUnitSize = pkDataStream->m_uiUnitSize;
    uiStride = pkDataStream->m_uiStride;

    return true;
}
//---------------------------------------------------------------------------
bool NiRendererExtraData::RemoveDataStream(unsigned int uiStreamIndex)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    //  See if there is already data there...
    NiREDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    pkDataStream->m_uiType = RED_NITYPE_INVALID;
    pkDataStream->m_pucData = 0;
    pkDataStream->m_uiCount = 0;
    pkDataStream->m_uiTotalSize = 0;
    pkDataStream->m_uiUnitSize = 0;
    pkDataStream->m_uiStride = 0;

    return true;
}
//---------------------------------------------------------------------------
