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

#include "NiPS2Control.h"
#include "NiPS2Dvpasm.h"
#include <eeregs.h>

//---------------------------------------------------------------------------
inline NiPS2Control::VuLower::VuLower()
{
    m_uiInstruction = 0x8000033c;
}

//---------------------------------------------------------------------------
inline NiPS2Control::VuUpper::VuUpper()
{
    m_uiInstruction = 0x2ff;
}

//---------------------------------------------------------------------------
NiPS2Control::NiPS2Control()
{
    m_akNOP[0] = NiPS2VifCode::Nop();
    m_akNOP[1] = NiPS2VifCode::Nop();
    m_akNOP[2] = NiPS2VifCode::Nop();
}

//---------------------------------------------------------------------------
void NiPS2Control::AddCall(unsigned int uiAddr)
{
    assert(m_uiCall < MAX_CALLS);

    int iDelaySlotAddr = CONTROL_ADDR + 1 + 2 * m_uiCall;
    int iBranchOffset = uiAddr - iDelaySlotAddr;
    m_akVuCode[m_uiCall++].m_kBranch.Bal15(iBranchOffset);
}

//---------------------------------------------------------------------------
void NiPS2Control::Finish()
{
    m_kMpg = NiPS2VifCode::Mpg(2 * m_uiCall, CONTROL_ADDR);
}
