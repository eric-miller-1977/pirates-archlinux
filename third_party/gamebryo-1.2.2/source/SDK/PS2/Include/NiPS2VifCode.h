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

#ifndef NIPS2VIFCODE_H
#define NIPS2VIFCODE_H

#include <assert.h>

class NiPS2VifCode
{
public:
    // 255 is the maximum number of quadwords that can be unpacked by a 
    // single unpack vif command.
    enum 
    { 
        MAX_QUADS_PER_UNPACK = 255 
    };

    typedef enum
    {
        NOP,
        STCYCL,
        OFFSET,
        BASE,
        ITOP,
        STMOD,
        MSKPATH3,
        MARK,
        FLUSHE = 0x10,
        FLUSH,
        FLUSHA = 0x13,
        MSCAL,
        MSCNT = 0x17,
        MSCALF = 0x15,
        STMASK = 0x20,
        STROW = 0x30,
        STCOL = 0x31,
        MPG = 0x4a,
        DIRECT = 0x50,
        DIRECTHL = 0x51,
        UNPACK = 0x60 // N.B.: lower 5 bits of UNPACK opcode are variable
    } Cmd;

    typedef enum
    {
        S_32,
        S_16,
        S_8,
        V2_32 = 0x4,
        V2_16,
        V2_8,
        V3_32 = 0x8,
        V3_16,
        V3_8,
        V4_32 = 0xc,
        V4_16,
        V4_8,
        V4_5
    } Format;

    static unsigned int Unpack(unsigned int uiAddr, unsigned int uiNum,
        Format eFmt, bool m, bool bFlg, bool bUnsigned = false);
    static unsigned int StCycl(unsigned int uiWL, unsigned int uiCL);
    static unsigned int MsCal(unsigned int uiAddr);
    static unsigned int MsCalF(unsigned int uiAddr);
    static const unsigned int Nop();
    static const unsigned int StRow();
    static const unsigned int StMask();
    static unsigned int Base(unsigned int uiBase);
    static unsigned int Offset(unsigned int uiOffset);
    static const unsigned int FlushE();
    static const unsigned int Flush();
    static const unsigned int FlushA();
    static unsigned int Mpg(unsigned int uiNum, unsigned int uiAddr);
    static unsigned int Direct(unsigned int uiQWC);
    static unsigned int Mark(unsigned int uiMark);
    static unsigned int Itop(unsigned int uiTops);

    void operator=(unsigned int uiVifCode);
    unsigned int GetNum() const;
    unsigned int GetImm() const;

protected:
    unsigned int m_uiVifCode;
};

#include "NiPS2VifCode.inl"

#endif // NIPS2VIFCODE_H
