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
inline void NiPS2Control::Reset()
{
    m_uiCall = 0;
}

//---------------------------------------------------------------------------
inline void NiPS2Control::VuLower::Bal15(int iOffset)
{
    // Make sure the offset fits into the branch instruction's 11 bit field.
    assert(iOffset >= -2048 && iOffset <= 2047);

    // Is the 11 bit mask necessary? The VU manual shows bits 11 to 15 of the
    // BAL instruction as '0', not as 'X'.

    m_uiInstruction = 0x420f0000 | (iOffset & 0x7ff);
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Control::GetDmaSize() const
{
    return m_uiCall + 1;
}

//---------------------------------------------------------------------------
inline const u_long128* NiPS2Control::GetDmaData() const
{
    return (u_long128*) &m_akNOP[0];
}