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

#ifndef NIPS2VRAMBLTTXFR_H
#define NIPS2VRAMBLTTXFR_H

#include "NiPS2VramTxfr.h"

class NiPS2VramBltTxfr : public NiPS2VramTxfr
{
public:
    NiPS2VramBltTxfr();
    void Blt(NiPS2GifDma& kGifDma, unsigned long ulBitBltBuf,
        unsigned int uiX, unsigned int uiY, unsigned int uiWidth,
        unsigned int uiHeight);

protected:
    unsigned short m_usLastX;
    unsigned short m_usLastY;
};

#include "NiPS2VramBltTxfr.inl"

#endif // NIPS2VRAMBLTTXFR_H
