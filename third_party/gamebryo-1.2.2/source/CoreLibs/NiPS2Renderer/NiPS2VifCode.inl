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
inline unsigned int NiPS2VifCode::Unpack(unsigned int uiAddr,
    unsigned int uiNum, Format eFmt, bool m, bool bFlg, bool bUnsigned)
{
    assert((uiAddr & ~0x3ff) == 0);
    assert((uiNum & ~0xff) == 0);

    unsigned int uiImm = uiAddr | (bFlg << 15) | (bUnsigned << 14);
    unsigned int uiCmd = UNPACK | eFmt | (m << 4);

    return (uiCmd << 24) | (uiNum << 16) | uiImm;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::StCycl(unsigned int uiWL, unsigned int uiCL)
{
    unsigned int uiImm = (uiWL << 8) | uiCL;

    return (STCYCL << 24) | uiImm;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::MsCal(unsigned int uiAddr)
{
    assert(uiAddr < 2048);

    return (MSCAL << 24) | uiAddr;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::MsCalF(unsigned int uiAddr)
{
    assert(uiAddr < 2048);

    return (MSCALF << 24) | uiAddr;
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::Nop()
{
#if 0
    // This version is useful for debugging. If DMA channel 1 never
    // terminates, use this to narrow down how far VIF1 got before hanging.

    static unsigned short susMark = 100;

    return (MARK << 24) | susMark++;
#else
    return NOP << 24;
#endif
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::StRow()
{
    return STROW << 24;
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::StMask()
{
    return STMASK << 24;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Base(unsigned int uiBase)
{
    assert((uiBase & ~0x3ff) == 0);

    return (BASE << 24) | uiBase;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Offset(unsigned int uiOffset)
{
    assert((uiOffset & ~0x3ff) == 0);

    return (OFFSET << 24) | uiOffset;
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::Flush()
{
    return FLUSH << 24;
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::FlushA()
{
    return FLUSHA << 24;
}

//---------------------------------------------------------------------------
inline const unsigned int NiPS2VifCode::FlushE()
{
    return FLUSHE << 24;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Mpg(unsigned int uiNum, unsigned int uiAddr)
{
    return (MPG << 24) | (uiNum << 16) | uiAddr;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Direct(unsigned int uiQWC)
{
    return (DIRECT << 24) | uiQWC;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Mark(unsigned int uiMark)
{
    return (MARK << 24) | uiMark;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::Itop(unsigned int uiTops)
{
    assert(uiTops <= 0x3ff); // 10 bit value

    return (ITOP << 24) | uiTops;
}

//---------------------------------------------------------------------------
inline void NiPS2VifCode::operator=(unsigned int uiVifCode)
{
    m_uiVifCode = uiVifCode;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::GetNum() const
{
    return (m_uiVifCode >> 16) & 0xff;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2VifCode::GetImm() const
{
    return m_uiVifCode & 0xffff;
}
