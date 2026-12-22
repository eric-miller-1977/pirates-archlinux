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
inline void NiPS2Dma::NormalSend1ToMem(unsigned int uiQWC, const void* pvMem)
{
    assert(((unsigned int) pvMem & 0xf0000000) == 0);

    DPUT_D1_QWC(uiQWC);
    DPUT_D1_MADR((unsigned int ) pvMem);
    DPUT_D1_CHCR(D_CHCR_STR_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::NormalSend1(unsigned int uiQWC, const void* pvMem)
{
    assert(((unsigned int) pvMem & 0xf0000000) == 0);

    DPUT_D1_QWC(uiQWC);
    DPUT_D1_MADR((unsigned int ) pvMem);
    DPUT_D1_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::ChainSendTTE1(const void *pvTag)
{
    assert(((unsigned int) pvTag & 0xf0000000) == 0);

    DPUT_D_STAT(D_STAT_CIS1_M);
    DPUT_D1_TADR((unsigned int) pvTag);
    DPUT_D1_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M | MODE_CHAIN | D_CHCR_TTE_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::NormalSend2(unsigned int uiQWC, const void* pvMem)
{
    assert(((unsigned int) pvMem & 0xf0000000) == 0);

    DPUT_D2_QWC(uiQWC);
    DPUT_D2_MADR((unsigned int) pvMem);
    DPUT_D2_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::NormalSend3(unsigned int uiQWC, const void* pvMem)
{
    assert(((unsigned int) pvMem & 0xf0000000) == 0);

    DPUT_D_STAT(D_STAT_CIS3_M);
    DPUT_D3_QWC(uiQWC);
    DPUT_D3_MADR((unsigned int) pvMem);
    DPUT_D3_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::NormalSend9(unsigned int uiQWC, const void* pvMem,
    unsigned int uiSADR)
{
    assert(((unsigned int) pvMem & 0xf0000000) == 0);

    DPUT_D9_QWC(uiQWC);
    DPUT_D9_MADR((unsigned int) pvMem);
    DPUT_D9_SADR(uiSADR);
    DPUT_D9_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::ChainSend1(const void* pvTag)
{
    assert(((unsigned int) pvTag & 0xf0000000) == 0);

    DPUT_D_STAT(D_STAT_CIS1_M);
    DPUT_D1_TADR((unsigned int) pvTag);
    DPUT_D1_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M | MODE_CHAIN);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::ChainSend2(const void* pvTag)
{
    assert(((unsigned int) pvTag & 0xf0000000) == 0);

    DPUT_D_STAT(D_STAT_CIS2_M);
    DPUT_D2_TADR((unsigned int) pvTag);
    DPUT_D2_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M | MODE_CHAIN | D_CHCR_TIE_M);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline void NiPS2Dma::ChainSend4(const void* pvTag)
{
    assert(((unsigned int) pvTag & 0xf0000000) == 0);

    DPUT_D_STAT(D_STAT_CIS4_M);
    DPUT_D4_TADR((unsigned int) pvTag);
    DPUT_D4_CHCR(D_CHCR_STR_M | D_CHCR_DIR_M | MODE_CHAIN);
    asm __volatile__("sync.l");
}

//---------------------------------------------------------------------------
inline bool NiPS2Dma::Busy1()
{
    return ((DGET_D1_CHCR() & D_CHCR_STR_M) != 0);
}

//---------------------------------------------------------------------------
inline bool NiPS2Dma::Busy2()
{
    return ((DGET_D2_CHCR() & D_CHCR_STR_M) != 0);
}

//---------------------------------------------------------------------------
inline bool NiPS2Dma::Busy3()
{
    return ((DGET_D3_CHCR() & D_CHCR_STR_M) != 0);
}