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
inline unsigned long NiPS2GifTag::Lower(unsigned long ulEOP,
    unsigned long ulLoop, unsigned long ulFlag, unsigned long ulRegs)
{
    return ulLoop | (ulEOP << 15) | (ulFlag << 58) | (ulRegs << 60);
}

//---------------------------------------------------------------------------
inline unsigned long NiPS2GifTag::Lower(unsigned long ulEOP,
    unsigned long ulLoop, unsigned long ulPrim, unsigned long ulFlag,
    unsigned long ulRegs)
{
    return ulLoop | (ulEOP << 15) | (1l << 46) | (ulPrim << 47) |
        (ulFlag << 58) | (ulRegs << 60);
}

//---------------------------------------------------------------------------
inline unsigned long NiPS2GifTag::Lower(unsigned long ulEOP,
    unsigned long ulLoop, unsigned long ulPRE, unsigned long ulPrim,
    unsigned long ulFlag, unsigned long ulRegs)
{
    return ulLoop | (ulEOP << 15) | (ulPRE << 46) | (ulPrim << 47) |
        (ulFlag << 58) | (ulRegs << 60);
}

//---------------------------------------------------------------------------
inline NiPS2GifTag::NiPS2GifTag()
{
}

//---------------------------------------------------------------------------
inline NiPS2GifTag::NiPS2GifTag(unsigned long ulEOP, unsigned long ulLoop, 
    unsigned long ulFlag, unsigned long ulRegs, unsigned long ulRegDesc)
{
    assert((ulLoop & ~0x7fff) == 0);

    unsigned long ulLower = Lower(ulEOP, ulLoop, ulFlag, ulRegs);

    asm("
        pcpyld %0, %1, %2
    ": "=r" (m_uqData)
     : "r" (ulRegDesc), "r" (ulLower)
     );
}

//---------------------------------------------------------------------------
inline NiPS2GifTag::NiPS2GifTag(unsigned long ulEOP, unsigned long ulLoop, 
    unsigned long ulPrim, unsigned long ulFlag, unsigned long ulRegs, 
    unsigned long ulRegDesc)
{
    unsigned long ulLower = Lower(ulEOP, ulLoop, ulPrim, ulFlag, ulRegs);

    asm("
        pcpyld %0, %1, %2
    ": "=r" (m_uqData)
     : "r" (ulRegDesc), "r" (ulLower)
     );
}

//---------------------------------------------------------------------------
inline NiPS2GifTag::operator u_long128() const
{
    return m_uqData;
}

//---------------------------------------------------------------------------
inline unsigned long NiPS2GifTag::GetRegDesc() const
{
    unsigned long ulRegDesc;

    asm("
        pcpyud %0, $0, %1
    ": "=r" (ulRegDesc)
     : "r" (m_uqData)
    );

    return ulRegDesc;
}

#endif // !defined(_WIN32)
