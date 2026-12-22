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

#ifndef NIPS2DMAPACKET_H
#define NIPS2DMAPACKET_H

#include <assert.h>
#include <eetypes.h>
#include "NiPS2ADRegister.h"

class NiPS2DmaPacket
{
public:
    void OpenTag(unsigned int uiMaxSize);
    void AddQuad(u_long128 uqQuad);
    void AddQuads(const u_long128* puqData, unsigned int uiQuads);
    void CloseCntTag();
    void CloseEndTag();
    void CloseCallTag(const void* pvTag);
    void AddRefTag(unsigned int uiQWC, const void* pvData);
    void AddTag(u_long128 uqTag);
    void AddCallTag(const void* pvTag);
    void AddEndTag();
    void AddADQuad(unsigned long ulVal, unsigned long ulAddr);
    u_long128* Reserve(unsigned int uiQuads);
    u_long128* Skip(unsigned int uiQuads);
    u_long128* GetData() const;
    void StartNewTransfer(bool bFlip);

protected:
    NiPS2DmaPacket(unsigned int uiSlicesPerBlock);
    ~NiPS2DmaPacket();
    void StartNewBlock();
    void Need(unsigned int uiQuads);

    struct DmaBlock
    {
        DmaBlock(unsigned int uiSlices);
        ~DmaBlock();
        
        u_long128* m_puqData;
        DmaBlock* m_pkNext;
    };

    DmaBlock* m_apkHead[2];
    DmaBlock* m_pkCurrentBlock;
    unsigned int m_uiSlicesPerBlock;
    unsigned int m_uiAvailQWC;
    u_long128* m_puqCurrentQuad;
    u_long128* m_puqOpenTag;
    unsigned char m_ucWhich;

    enum State
    {
        OPEN,
        DMA,
        GIF,
        CLOSED
    };

    State m_eState;
    unsigned int m_uiQWC;
};

#include "NiPS2DmaPacket.inl"

#endif // NIPS2DMAPACKET_H
