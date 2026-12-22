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
inline NiPS2ADRegister::NiPS2ADRegister(unsigned long ulVal,
    unsigned long ulAddr)
{
    asm("
        pcpyld %0, %1, %2
    ": "=r" (m_uqData)
     : "r" (ulAddr), "r" (ulVal)
    );
}

//---------------------------------------------------------------------------
inline NiPS2ADRegister::operator u_long128() const
{
    return m_uqData;
}

#endif // !defined(_WIN32)