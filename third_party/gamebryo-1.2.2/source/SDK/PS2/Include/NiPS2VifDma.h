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

#ifndef NIPS2VIFDMA_H
#define NIPS2VIFDMA_H

#include "NiPS2DmaPacket.h"
#include "NiPS2VifCode.h"

class NiPS2VifDma : public NiPS2DmaPacket
{
public:
    NiPS2VifDma(unsigned int uiBlockSize);

    void OpenGifADPacket();
    void CloseGifADPacket(unsigned int uiFlush);
    void SaveFlushPointer();
    void RequestInterrupt();
    void RequestBlt();
    void InsertPurgeStall();
    void Send();
    void Reset();

protected:
    static u_long128 ms_auqNop[24];

    u_long128* m_puqOpenGifADPacket;
    unsigned int* m_puiFlush;
    u_long128* m_puqLastBlt;
};

#include "NiPS2VifDma.inl"

#endif // NIPS2VIFDMA_H
