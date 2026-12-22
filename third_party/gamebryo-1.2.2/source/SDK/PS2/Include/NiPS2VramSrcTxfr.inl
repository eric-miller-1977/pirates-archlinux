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
inline NiPS2VramSrcTxfr::NiPS2VramSrcTxfr()
{
    MarkAsRemoved();
    m_uiStamp = ~0;
    m_pkNext = m_pkPrev = NULL;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::SetAppLock()
{
    m_ucLock |= APP_LOCK;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::ClearAppLock()
{
    m_ucLock &= ~APP_LOCK;
}

//---------------------------------------------------------------------------
inline bool NiPS2VramSrcTxfr::GetAppLock() const
{
    return (m_ucLock & APP_LOCK) != 0;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::SetStamp()
{
    m_uiStamp = ms_uiFrame; // Indicate texture was used in current frame.
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::SetRendLock()
{
    SetStamp();
    m_ucLock |= REND_LOCK;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::ClearRendLock()
{
    m_ucLock &= ~REND_LOCK;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::MarkAsRemoved()
{
    m_ucLock = 0;
    m_uiBlockAddr = 0;
    m_bInVRAM = false;
}

//---------------------------------------------------------------------------
inline bool NiPS2VramSrcTxfr::GetLock() const
{
    return (m_ucLock != 0);
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::ClearLock()
{
    m_ucLock = 0;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::SetAddress(unsigned int uiAddr)
{
    m_uiBlockAddr = uiAddr;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetAddress() const
{
    return m_uiBlockAddr;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetBlockSize() const
{
    return m_uiBlockSize;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetBlocksWidth() const
{
    return m_uiBlocksWidth;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetBufferWidth() const
{
    return m_uiBW;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetImageHeight() const
{
    return m_uiImageHeight;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::Transfer(NiPS2GifDma& kGifDma)
{
    unsigned long ulBitBltBuf = m_ulBitBltBuf |
        ((unsigned long) m_uiBlockAddr << GS_BITBLTBUF_DBP_O);

    NiPS2VramTxfr::Transfer(kGifDma, ulBitBltBuf,
        SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));

    m_bInVRAM = true;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::CalcBlockSize(
    unsigned int uiLog2W, unsigned int uiLog2H)
{
    return (uiLog2W * uiLog2H) << 5;
}

//---------------------------------------------------------------------------
inline bool NiPS2VramSrcTxfr::PackWithParent() const
{
    return m_bPackWithParent;
}

//---------------------------------------------------------------------------
inline bool NiPS2VramSrcTxfr::PagePartiallyFree(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiPageWidth, unsigned int uiPageHeight)
{
    return
       (uiWidth <  uiPageWidth && uiHeight <= uiPageHeight ||
        uiWidth <= uiPageWidth && uiHeight <  uiPageHeight);
}

//---------------------------------------------------------------------------
inline bool NiPS2VramSrcTxfr::InVRAM() const
{
    return m_bInVRAM;
}

//---------------------------------------------------------------------------
inline void NiPS2VramSrcTxfr::EndFrame()
{
    ms_uiFrame++;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VramSrcTxfr::GetAge() const
{
    return ms_uiFrame - m_uiStamp;
}