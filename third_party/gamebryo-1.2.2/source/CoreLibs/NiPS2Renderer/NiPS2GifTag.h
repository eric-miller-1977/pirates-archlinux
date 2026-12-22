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

#ifndef NIPS2GIFTAG_H
#define NIPS2GIFTAG_H

#include <assert.h>
#include "eeregs.h"

class NiPS2GifTag
{
public:
    NiPS2GifTag();
    NiPS2GifTag(unsigned long ulEOP, unsigned long ulLoop, 
        unsigned long ulFlag, unsigned long ulRegs, unsigned long ulRegDesc);
    NiPS2GifTag(unsigned long ulEOP, unsigned long ulLoop, 
        unsigned long ulPrim, unsigned long ulFlag, unsigned long ulRegs,
        unsigned long ulRegDesc);

    static unsigned long Lower(unsigned long ulEOP, unsigned long ulLoop, 
        unsigned long ulFlag, unsigned long ulRegs);
    static unsigned long Lower(unsigned long ulEOP, unsigned long ulLoop, 
        unsigned long ulPrim, unsigned long ulFlag, unsigned long ulRegs);
    static unsigned long Lower(unsigned long ulEOP, unsigned long ulLoop, 
        unsigned long ulPRE, unsigned long ulPrim, unsigned long ulFlag,
        unsigned long ulRegs);

    operator u_long128() const;
    unsigned long GetRegDesc() const;

protected:
    u_long128 m_uqData;
};

#include "NiPS2GifTag.inl"

#endif // NIPS2GIFTAG_H
