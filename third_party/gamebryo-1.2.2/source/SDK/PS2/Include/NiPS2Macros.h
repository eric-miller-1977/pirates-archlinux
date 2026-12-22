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

#ifndef NIPS2MACROS_H
#define NIPS2MACROS_H

#include <assert.h>
#include "libgraph.h"

#if !defined(_WIN32)

//---------------------------------------------------------------------------
inline bool ValidFrameBufferWidth(unsigned int uiWidth)
{
    return (uiWidth % 64) == 0;
}

//---------------------------------------------------------------------------
inline bool ValidBufferFormats(unsigned int uiFBPSF, unsigned int uiZBPSF,
    bool bZBuffer)
{
    if (!bZBuffer)
        return true;

    if (uiFBPSF == SCE_GS_PSMCT32 ||
        uiFBPSF == SCE_GS_PSMCT24 ||
        uiFBPSF == SCE_GS_PSMCT16S)
    {
        return 
            uiZBPSF == SCE_GS_PSMZ32 ||
            uiZBPSF == SCE_GS_PSMZ24 ||
            uiZBPSF == SCE_GS_PSMZ16S;
    }

    if (uiFBPSF == SCE_GS_PSMCT16)
    {
        return uiZBPSF == SCE_GS_PSMZ16;
    }

    return false;
}

//---------------------------------------------------------------------------
template <class T> inline void GrowArray(T*& pArray, unsigned int& uiSize,
    unsigned int uiNeedSize)
{
    if (uiNeedSize > uiSize)
    {
        delete[] pArray;
        pArray = new T[uiNeedSize];
        uiSize = uiNeedSize;
    }
}

//---------------------------------------------------------------------------
template <class T> inline T* Uncached(T* pItem)
{
    return (T*) ((unsigned int) pItem | 0x20000000);
}

//---------------------------------------------------------------------------
inline u_long128 NiQuad(unsigned long ulLong1, unsigned long ulLong0)
{
    u_long128 uqRet;

    asm("
        pcpyld %0, %1, %2
    ": "=r" (uqRet)
     : "r" (ulLong1), "r" (ulLong0)
    );

    return uqRet;
}

//---------------------------------------------------------------------------
inline u_long128 NiQuad(unsigned int uiWord3, unsigned int uiWord2,
    unsigned int uiWord1, unsigned int uiWord0)
{
    unsigned long ulLong0 = (unsigned long) uiWord1 << 32 | uiWord0;
    unsigned long ulLong1 = (unsigned long) uiWord3 << 32 | uiWord2;

    return NiQuad(ulLong1, ulLong0);
}

//---------------------------------------------------------------------------
inline u_long128 NiQuad(unsigned long ulLong1, unsigned int uiWord1,
    unsigned int uiWord0)
{
    unsigned long ulLong0 = (unsigned long) uiWord1 << 32 | uiWord0;

    return NiQuad(ulLong1, ulLong0);
}

//---------------------------------------------------------------------------
inline u_long128 NiQuad(unsigned int uiWord3, unsigned int uiWord2,
    unsigned long ulLong0)
{
    unsigned long ulLong1 = (unsigned long) uiWord3 << 32 | uiWord2;

    return NiQuad(ulLong1, ulLong0);
}

#endif // !defined(_WIN32)
#endif // NIPS2MACROS_H
