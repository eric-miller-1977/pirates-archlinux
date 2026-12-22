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
inline void NiPS2DmaPacket::AddQuad(u_long128 uqData)
{
    assert(m_uiAvailQWC > 0);

    *m_puqCurrentQuad++ = uqData;
    m_uiAvailQWC--;
}

//---------------------------------------------------------------------------
inline void NiPS2DmaPacket::AddADQuad(unsigned long ulVal,
    unsigned long ulAddr)
{
    AddQuad(NiPS2ADRegister(ulVal, ulAddr));
}

//---------------------------------------------------------------------------
inline u_long128* NiPS2DmaPacket::GetData() const
{
    return m_puqCurrentQuad;
}

//---------------------------------------------------------------------------
inline void NiPS2DmaPacket::Need(unsigned int uiQuads)
{
    assert(uiQuads < 8 * m_uiSlicesPerBlock);
    assert(m_uiAvailQWC > 0);

    if (m_uiAvailQWC <= uiQuads)
    {
        StartNewBlock();
    }
}