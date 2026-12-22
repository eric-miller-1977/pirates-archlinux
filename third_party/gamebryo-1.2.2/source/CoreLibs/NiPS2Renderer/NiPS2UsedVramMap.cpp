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

#include "NiPS2UsedVramMap.h"

//---------------------------------------------------------------------------
NiPS2UsedVramMap::NiPS2UsedVramMap()
{
    m_uiCount = 0;

    for (unsigned int i = 0; i < BUCKETS; i++)
    {
        m_apkHeads[i] = m_apkTails[i] = NULL;
    }
}

//---------------------------------------------------------------------------
NiPS2UsedVramMap::~NiPS2UsedVramMap()
{
    RemoveAll(); 
}

//---------------------------------------------------------------------------
unsigned int NiPS2UsedVramMap::FindFreeBaseAddr() const
{
    int iMax = 0;

    for (unsigned int i = 0; i < BUCKETS; i++) 
    {
        NiPS2VramSrcTxfr* pkData = m_apkHeads[i];
        while (pkData != NULL)
        {
            int iEnd = pkData->GetAddress() + pkData->GetBlockSize();
            iMax = NiMax(iMax, iEnd);
            pkData = pkData->m_pkNext;
        }
    }

    return iMax;
}

//---------------------------------------------------------------------------
void NiPS2UsedVramMap::RemoveAllUnlocked()
{
    for (unsigned int i = 0; i < BUCKETS; i++) 
    {
        NiPS2VramSrcTxfr* pkData = m_apkHeads[i];
        m_apkTails[i] = NULL;

        while (pkData != NULL)
        {
            NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;

            if (!pkData->GetAppLock()) 
            {
                NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;

                ((pkPrev == NULL) ? m_apkHeads[i] : pkPrev->m_pkNext) = pkNext;

                if (pkNext != NULL)
                {
                    pkNext->m_pkPrev = pkPrev;
                }

                pkData->MarkAsRemoved();
                pkData->m_pkNext = pkData->m_pkPrev = NULL;
                m_uiCount--;
            }
            else
            {
                m_apkTails[i] = pkData;
            }

            pkData = pkNext;
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2UsedVramMap::RemoveAll()
{
    for (unsigned int i = 0; i < BUCKETS; i++) 
    {
        NiPS2VramSrcTxfr* pkData = m_apkHeads[i];

        while (pkData != NULL) 
        {
            NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
            pkData->MarkAsRemoved();
            pkData->m_pkNext = pkData->m_pkPrev = NULL;
            pkData = pkNext;
        }

        m_apkHeads[i] = m_apkTails[i] = NULL;
    }

    m_uiCount = 0;
}

//---------------------------------------------------------------------------
void NiPS2UsedVramMap::EndFrame()
{
    // defrag?

    // Eviction code will evict textures that haven't been used recently,
    // regardless of whether they are locked. To prevent rendered textures from
    // being evicted, mark them as used.

    for (unsigned int i = 0; i < BUCKETS; i++) 
    {
        NiPS2VramSrcTxfr* pkData = m_apkHeads[i];

        while (pkData != NULL) 
        {
            NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;

            if (pkData->GetAppLock())
            {
                pkData->SetStamp();
                MoveToHead(pkData);
            }
            
            pkData = pkNext;
        }
    }

    NiPS2VramSrcTxfr::EndFrame();
}

//---------------------------------------------------------------------------
void NiPS2UsedVramMap::MoveToHead(NiPS2VramSrcTxfr* pkData)
{
    NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;

    // If pkPrev is NULL, pkData is already at the head of its list.

    if (pkPrev != NULL)
    {
        unsigned int uiBucket = KeyToBucket(pkData->GetBlockSize());
        NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
        pkPrev->m_pkNext = pkNext;    
        ((pkNext == NULL) ? m_apkTails[uiBucket] : pkNext->m_pkPrev) = pkPrev;
        
        // Insert at head:
        pkData->m_pkPrev = NULL;
        m_apkHeads[uiBucket]->m_pkPrev = pkData;
        pkData->m_pkNext = m_apkHeads[uiBucket];
        m_apkHeads[uiBucket] = pkData;
    }
}

//---------------------------------------------------------------------------
bool NiPS2UsedVramMap::Evict(unsigned int uiBlockSize,
    NiPS2VramSrcTxfr*& pkEvict)
{
    assert(uiBlockSize <= m_uiMaxImageBlocks);

    unsigned int uiEvictSize = uiBlockSize;

    // First, check for a texture that has not been used in the current frame
    // and was not used in the previous frame. (Don't want to evict a texture
    // just because it hasn't been used in the current frame, since it may
    // yet be used.) Start with bucket that holds images whose size is
    // uiBlockSize, and proceed to buckets that hold larger images.

    // age == 0: used in current frame
    // age == 1: used in previous frame
    // age >= 2: not used in current or previous frame

    unsigned int uiStartBucket = KeyToBucket(uiEvictSize);    
    unsigned int uiBucket = uiStartBucket;

    do
    {
        NiPS2VramSrcTxfr* pkData = m_apkTails[uiBucket];

        if (pkData != NULL && pkData->GetAge() >= 2)
        {
            assert(!pkData->GetLock());

            NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
            NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;
            
            ((pkPrev == NULL) ? m_apkHeads[uiBucket] : pkPrev->m_pkNext) =
                pkNext;
            ((pkNext == NULL) ? m_apkTails[uiBucket] : pkNext->m_pkPrev) =
                pkPrev;
            pkData->m_pkNext = pkData->m_pkPrev = NULL;
            
            m_uiCount--;
            pkEvict = pkData;
            return true;
        }

        uiBucket++;
        uiEvictSize *= 2;
    } while (uiEvictSize <= m_uiMaxImageBlocks);

    // Didn't find a texture that hadn't been used recently, so evict any
    // unlocked texture.

    uiBucket = uiStartBucket;
    uiEvictSize = uiBlockSize;

    do
    {
        NiPS2VramSrcTxfr* pkData = m_apkTails[uiBucket];

        while (pkData != NULL)
        {
            if (!pkData->GetLock())
            {
                NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
                NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;
                
                ((pkPrev == NULL) ? m_apkHeads[uiBucket] : pkPrev->m_pkNext) =
                    pkNext;
                ((pkNext == NULL) ? m_apkTails[uiBucket] : pkNext->m_pkPrev) =
                    pkPrev;
                pkData->m_pkNext = pkData->m_pkPrev = NULL;
                
                m_uiCount--;    
                pkEvict = pkData;
                return true;
            }

            pkData = pkData->m_pkPrev;
        }

        uiBucket++;
        uiEvictSize *= 2;

    } while (uiEvictSize <= m_uiMaxImageBlocks);

    return false;
}

//---------------------------------------------------------------------------
bool NiPS2UsedVramMap::RemoveAt(unsigned int uiBlocks,
    NiPS2VramSrcTxfr*& pkData)
{
    // Begin at the tail of a bucket and move toward the head. 
    // until finding an entry with an unlocked image 
    // or the head of the list.

    unsigned int uiBucket = KeyToBucket(uiBlocks);
    pkData = m_apkTails[uiBucket];

    for (;;)
    {
        if (pkData == NULL)
            return false;

        if (!pkData->GetLock())
        {
            NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
            NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;
            
            ((pkPrev == NULL) ? m_apkHeads[uiBucket] : pkPrev->m_pkNext) =
                pkNext;    
            ((pkNext == NULL) ? m_apkTails[uiBucket] : pkNext->m_pkPrev) =
                pkPrev;
            pkData->m_pkNext = pkData->m_pkPrev = NULL;
            
            m_uiCount--;    
            return true;
        }

        pkData = pkData->m_pkPrev;
    }
}

//---------------------------------------------------------------------------
bool NiPS2UsedVramMap::RemoveAt(NiPS2VramSrcTxfr* pkData)
{
    // This version of RemoveAt removes the entry of pkData

    NiPS2VramSrcTxfr* pkNext = pkData->m_pkNext;
    NiPS2VramSrcTxfr* pkPrev = pkData->m_pkPrev;
    unsigned int uiBucket = KeyToBucket(pkData->GetBlockSize());
    
    // If pkNext and pkPrev are NULL and the object is not the head of the
    // list, the object is not in the list, so there's nothing to do.

    if (pkNext == NULL && pkPrev == NULL && m_apkHeads[uiBucket] != pkData)
    {
        return false;
    }

    ((pkPrev == NULL) ? m_apkHeads[uiBucket] : pkPrev->m_pkNext) = pkNext;
    ((pkNext == NULL) ? m_apkTails[uiBucket] : pkNext->m_pkPrev) = pkPrev;
    pkData->m_pkNext = pkData->m_pkPrev = NULL;

    m_uiCount--;
    return true;
}
