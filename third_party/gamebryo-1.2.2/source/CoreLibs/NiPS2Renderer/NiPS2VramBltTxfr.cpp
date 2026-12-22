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

#include "NiPS2VramBltTxfr.h"

#include "NiPS2ADRegister.h"
#include <eestruct.h>

//----------------------------------------------------------------------------
void NiPS2VramBltTxfr::Blt(NiPS2GifDma& kGifDma, unsigned long ulBitBltBuf,
    unsigned int uiX, unsigned int uiY, unsigned int uiWidth,
    unsigned int uiHeight)
{
    if (m_ucFormat != NORMAL)
    {
        if (uiX != m_usLastX || uiY != m_usLastY)
        {
            m_usLastX = uiX;
            m_usLastY = uiY;
            unsigned int uiMBX = uiWidth / 16;
            unsigned int uiRowsPerBlock = (m_ucFormat == IPU_COLUMN_MAJOR) ? 
                uiHeight : 16;
            unsigned int uiMBY = uiHeight / uiRowsPerBlock;
            u_long128* puqGifPacket = m_puqGifPacket;
            
            for (unsigned int j = 0; j < uiMBY; j++)
            {
                for (unsigned int i = 0; i < uiMBX; i++)
                {
                    puqGifPacket[2] = NiPS2ADRegister(SCE_GS_SET_TRXPOS(
                        0, 0, uiX + 16 * i, uiY + 16 * j, 0), SCE_GS_TRXPOS);
                    puqGifPacket += 6;
                }
            }
        }
    }

    unsigned long ulTrxPos = SCE_GS_SET_TRXPOS(0, 0, uiX, uiY, 0);
    Transfer(kGifDma, ulBitBltBuf, ulTrxPos);
}