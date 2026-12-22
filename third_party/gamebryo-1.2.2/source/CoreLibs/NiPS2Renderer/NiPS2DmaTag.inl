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

#if !defined(_WIN32)

//---------------------------------------------------------------------------
inline NiPS2DmaTag::NiPS2DmaTag()
{
}

//---------------------------------------------------------------------------
inline NiPS2DmaTag::NiPS2DmaTag(unsigned short usQWC, TagId eID,
    const void *pvAddr)
{
    unsigned long ulAddr = MakeAddr(pvAddr);

    m_ulTag = (ulAddr << 32) | (eID << 28) | usQWC;
}

//---------------------------------------------------------------------------
inline NiPS2DmaTag::NiPS2DmaTag(unsigned short usQWC, TagId eID)
{
    m_ulTag = (eID << 28) | usQWC;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2DmaTag::MakeAddr(const void* pvAddr)
{
    // address must be quadword aligned
    assert(((unsigned int) pvAddr & 0xf) == 0);

    unsigned int uiAddr = (unsigned int) pvAddr;
    if ((uiAddr & 0x70000000) == 0x70000000)
    {
        uiAddr |= 0x80000000;
    }

    return uiAddr;
}

//---------------------------------------------------------------------------
inline void NiPS2DmaTag::SetId(TagId eID)
{
    // Set PCE and IRQ to 0.

    m_ulTag = m_ulTag & ~0x70000000 | (eID << 28);
}

//---------------------------------------------------------------------------
inline void NiPS2DmaTag::SetIRQ()
{
    m_ulTag |= (1L << 31);
}

//---------------------------------------------------------------------------
inline NiPS2DmaTag::TagId NiPS2DmaTag::GetId() const
{
    return (TagId) (m_ulTag >> 28);
}

//---------------------------------------------------------------------------
inline void NiPS2DmaTag::SetQWC(unsigned short usQWC)
{
    m_ulTag = m_ulTag & ~0xffff | usQWC;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2DmaTag::GetQWC() const
{
    return m_ulTag & 0xffff;
}

//---------------------------------------------------------------------------
inline NiPS2DmaTag::operator u_long128() const
{
    u_long128 uqRet;

    asm("
        pcpyld %0, $0, %1
    ": "=r" (uqRet)
     : "r" (m_ulTag)
    );

    return uqRet;
}

//---------------------------------------------------------------------------
inline NiPS2DmaTag::operator unsigned long() const
{
    return m_ulTag;
}

#endif // !defined(_WIN32)