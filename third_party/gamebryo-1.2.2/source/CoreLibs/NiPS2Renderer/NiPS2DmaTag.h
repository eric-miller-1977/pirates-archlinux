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

#ifndef NIPS2DMATAG_H
#define NIPS2DMATAG_H

#include <assert.h>
#include <eetypes.h>

class NiPS2DmaTag
{
public:
    typedef enum
    {
        REFE,
        CNT,
        NEXT,
        REF,
        REFS,
        CALL,
        RET,
        END
    } TagId;

    NiPS2DmaTag();
    NiPS2DmaTag(unsigned short usQWC, TagId eID, const void *pvAddr);
    NiPS2DmaTag(unsigned short usQWC, TagId eID);

    void SetAddr(const void *pvAddr);
    void SetQWC(unsigned short usQWC);
    void SetId(TagId eID);
    void SetIRQ();
    operator u_long128() const;
    operator unsigned long() const;

    TagId GetId() const;
    unsigned int GetQWC() const;

protected:
    static unsigned int MakeAddr(const void* pvAddr);

    unsigned long m_ulTag;
} __attribute__((aligned(16)));

#include "NiPS2DmaTag.inl"

#endif NIPS2DMATAG_H
