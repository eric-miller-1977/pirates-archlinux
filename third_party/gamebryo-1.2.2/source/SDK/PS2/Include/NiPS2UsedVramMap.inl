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
inline unsigned int NiPS2UsedVramMap::GetCount() const
{ 
    return m_uiCount;
}

//---------------------------------------------------------------------------
inline unsigned int 
NiPS2UsedVramMap::KeyToBucket(unsigned int uiBlocks) const
{
    // Number of blocks should be multiple of 32.
    assert((uiBlocks & 0x1f) == 0);

    unsigned int uiPages = (uiBlocks >> 5);

    // Number of pages should be power of 2.
    assert((uiPages & (uiPages - 1)) == 0);

    unsigned int uiBucket = NiFastLog(uiPages);

    assert(uiBucket < BUCKETS);

    return uiBucket;
}

//---------------------------------------------------------------------------
inline void NiPS2UsedVramMap::Add(NiPS2VramSrcTxfr* pkData)
{
    unsigned int uiBucket = KeyToBucket(pkData->GetBlockSize());
    
    if ((pkData->m_pkNext = m_apkHeads[uiBucket]) != NULL) 
    {        
        m_apkHeads[uiBucket]->m_pkPrev = pkData;
    }
    else
    {
        m_apkTails[uiBucket] = pkData;
    }

    m_apkHeads[uiBucket] = pkData;
    pkData->m_pkPrev = NULL;

    m_uiCount++;
}

//---------------------------------------------------------------------------
inline void NiPS2UsedVramMap::SetMaxImageBlocks(unsigned int uiMaxImageBlocks)
{
    m_uiMaxImageBlocks = uiMaxImageBlocks;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2UsedVramMap::GetMaxImageBlocks() const
{
    return m_uiMaxImageBlocks;
}