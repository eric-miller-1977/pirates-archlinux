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

#ifndef NIPS2CONTROL_H
#define NIPS2CONTROL_H

#include "NiPS2Dma.h"
#include "NiPS2VifCode.h"
#include "NiPS2RenderData.h"

class NiPS2Control
{
public:
    NiPS2Control();
    void AddCall(unsigned int uiAddr);
    void Finish();
    void Reset();
    unsigned int GetDmaSize() const;
    const u_long128* GetDmaData() const;

protected:
    enum 
    { 
        MAX_CALLS = 
            3 + // uncompress
            1 + // skin
            1 + // texture transform
            1 + // emit
            NiPS2RenderData::MAX_LIGHTS +  // lights
            1 + // fog
            1   // clip/project
    };

    class VuUpper
    {
    public:
        VuUpper();
        unsigned int m_uiInstruction;
    };

    class VuLower
    {
    public:
        VuLower();
        void Bal15(int iOffset);
        unsigned int m_uiInstruction;
    };

    class VuPair
    {
    public:
        VuLower m_kBranch;
        VuUpper m_kUpperNop0;
        VuLower m_kLowerNop;
        VuUpper m_kUpperNop1;
    };

    NiPS2VifCode m_akNOP[3] __attribute__((aligned(16)));
    NiPS2VifCode m_kMpg;
    VuPair m_akVuCode[MAX_CALLS];

    unsigned int m_uiCall;
};

#include "NiPS2Control.inl"

#endif // NIPS2CONTROL_H
