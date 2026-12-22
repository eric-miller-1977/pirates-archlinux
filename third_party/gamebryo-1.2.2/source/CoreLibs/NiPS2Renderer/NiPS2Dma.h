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

#ifndef NIPS2DMA_H
#define NIPS2DMA_H

#include <eeregs.h>
#include <NiRTLib.h>

class NiPS2Dma
{
protected:
    enum
    {
        MODE_NORMAL = 0x0 << 2,
        MODE_CHAIN = 0x1 << 2,
        MODE_INTERLEAVE = 0x2 << 2
    };

public:
    static void Wait1();
    static void Wait2();
    static void Wait3();
    static void Wait9();

    static void NormalSend1ToMem(unsigned int uiQWC, const void* pvMem);
    static void NormalSend1(unsigned int uiQWC, const void* pvMem);
    static void ChainSendTTE1(const void *pvTag);
    static void NormalSend2(unsigned int uiQWC, const void* pvMem);
    static void NormalSend3(unsigned int uiQWC, const void* pvMem);
    static void NormalSend9(unsigned int uiQWC, const void* pvMem,
        unsigned int uiSADR);

    static void ChainSend1(const void* pvTag);
    static void ChainSend2(const void* pvTag);
    static void ChainSend4(const void* pvTag);

    static bool Busy1();
    static bool Busy2();
    static bool Busy3();
};

#include "NiPS2Dma.inl"

#endif  // NIPS2DMA_H
