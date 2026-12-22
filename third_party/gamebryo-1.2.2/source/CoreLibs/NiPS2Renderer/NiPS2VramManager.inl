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
inline void NiPS2VramManager::ResetFrameStats()
{
    m_uiNumDataRemoved = 0;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetStartPage() const
{
    return m_uiBaseAddr / BLOCKS_PER_PAGE;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetBlocksFree() const
{
    return m_uiBlocksFree;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetBlocksUsed() const
{
    return BLOCK_COUNT - m_uiBaseAddr - m_uiBlocksFree;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetTotalBlocks() const
{
    return BLOCK_COUNT;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetNumDataRemoved() const
{
    return m_uiNumDataRemoved;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramManager::GetInventorySize()
{
    return m_kUsedMemMap.GetCount();
}

//---------------------------------------------------------------------------
inline void NiPS2VramManager::EndFrame()
{
    m_kUsedMemMap.EndFrame();
}

//---------------------------------------------------------------------------
inline void NiPS2VramManager::LockAndStamp(NiPS2VramSrcTxfr* pkData)
{
    // If this is the first time pkData has been used this frame, move it
    // to the head of its list.

    if (pkData->GetAge() != 0)
    {
        m_kUsedMemMap.MoveToHead(pkData);
    }

    pkData->SetRendLock(); // side effect: sets age to 0
}