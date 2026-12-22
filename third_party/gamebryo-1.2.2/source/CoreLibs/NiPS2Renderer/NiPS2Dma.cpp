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

#include "NiPS2Dma.h"

// Use of DMA interrupt handlers for channels 1 and 2 prevents us from using
// the bus-friendly bc0f method of detecting that those channels are idle.
// No harm is done since these functions are not used to wait for channel 1/2
// DMA completion in performance-critical situations. For example, SwapBuffers 
// uses a semaphore (signaled by the channel 1 interrupt handler) to wait for
// channel 1 to become idle.

//---------------------------------------------------------------------------
void NiPS2Dma::Wait1()
{
#if 1
    while ((DGET_D1_CHCR() & D_CHCR_STR_M) != 0)
    {
    }
#else
    // If DMA channel 1 fails to terminate, this code is helpful in narrowing
    // down why. If the alternate code in NiPS2VifCode::Nop is activated, the
    // value of VIF1_MARK is especially useful.

    unsigned int i;

    for (i = 0; ; i++)
    {
        unsigned int uiVal = (DGET_D1_CHCR() & D_CHCR_STR_M);
        if (uiVal == 0)
            break;
        if (i == 10000000)
        {
            printf("DMA channel 1\n");
            printf("  CHCR: %#x\n", DGET_D1_CHCR());
            printf("  MADR: %#x\n", DGET_D1_MADR());
            printf("  TADR: %#x\n", DGET_D1_TADR());
            printf("  ASR0: %#x\n", DGET_D1_ASR0());
            printf("  ASR1: %#x\n", DGET_D1_ASR1());
            printf("  QWC: %#x\n", DGET_D1_QWC());

            printf("DMA channel 2\n");
            printf("  CHCR: %#x\n", DGET_D2_CHCR());
            printf("  MADR: %#x\n", DGET_D2_MADR());
            printf("  TADR: %#x\n", DGET_D2_TADR());
            printf("  ASR0: %#x\n", DGET_D2_ASR0());
            printf("  ASR1: %#x\n", DGET_D2_ASR1());
            printf("  QWC: %#x\n", DGET_D2_QWC());

            // Stop the VIF:
            DPUT_VIF1_FBRST(VIF1_FBRST_FBK_M);

            printf("VIF1\n");
            printf("  R[0-3]: %#x %#x %#x %#x\n", DGET_VIF1_R0(),
                DGET_VIF1_R1(), DGET_VIF1_R2(), DGET_VIF1_R3());
            printf("  C[0-3]: %#x %#x %#x %#x\n", DGET_VIF1_C0(),
                DGET_VIF1_C1(), DGET_VIF1_C2(), DGET_VIF1_C3());
            printf("  CYCLE: %#x\n", DGET_VIF1_CYCLE());
            printf("  MASK: %#x\n", DGET_VIF1_MASK());
            printf("  MODE: %#x\n", DGET_VIF1_MODE());
            printf("  ITOP: %#x\n", DGET_VIF1_ITOP());
            printf("  ITOPS: %#x\n", DGET_VIF1_ITOPS());
            printf("  BASE: %#x\n", DGET_VIF1_BASE());
            printf("  OFST: %#x\n", DGET_VIF1_OFST());
            printf("  TOP: %#x\n", DGET_VIF1_TOP());
            printf("  TOPS: %#x\n", DGET_VIF1_TOPS());
            printf("  MARK: %#x\n", DGET_VIF1_MARK());
            printf("  NUM: %#x\n", DGET_VIF1_NUM());
            printf("  CODE: %#x\n", DGET_VIF1_CODE());
            printf("  STAT: %#x\n", DGET_VIF1_STAT());
            printf("  ERR: %#x\n", DGET_VIF1_ERR());

            // Stop the GIF:
            DPUT_GIF_CTRL(GIF_CTRL_PSE_M);

            printf("GIF\n");
            printf("  MODE: %#x\n", (*GIF_MODE));
            printf("  STAT: %#x\n", DGET_GIF_STAT());
            printf("  TAG0: %#x\n", DGET_GIF_TAG0());
            printf("  TAG1: %#x\n", DGET_GIF_TAG1());
            printf("  TAG2: %#x\n", DGET_GIF_TAG2());
            printf("  TAG3: %#x\n", DGET_GIF_TAG3());
            printf("  CNT: %#x\n", DGET_GIF_CNT());
            printf("  P3CNT: %#x\n", DGET_GIF_P3CNT());
            printf("  P3TAG: %#x\n", DGET_GIF_P3TAG());
        }
    }
#endif
}

//---------------------------------------------------------------------------
void NiPS2Dma::Wait2()
{
    while ((DGET_D2_CHCR() & D_CHCR_STR_M) != 0)
    {
    }
}

//---------------------------------------------------------------------------
void NiPS2Dma::Wait3()
{
    DPUT_D_PCR(D_PCR_CPC3_M);
    if ((DGET_D3_CHCR() & D_CHCR_STR_M) != 0)
    {
        asm __volatile__("
            sync.p  
            sync.l
        niwait3: 
            nop
            nop
            nop
            nop
            nop
            bc0f niwait3
        ");
    }
}

//---------------------------------------------------------------------------
void NiPS2Dma::Wait9()
{
    // Don't bother with bc0f since we leave cycle stealing off and channel 9
    // is burst mode.

    while ((DGET_D9_CHCR() & D_CHCR_STR_M) != 0)
    {
    }
}