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

#ifndef NIPS2GIFDMA_H
#define NIPS2GIFDMA_H

#include "NiPS2DmaPacket.h"

class NiPS2GifDma : public NiPS2DmaPacket
{
public:
    NiPS2GifDma(unsigned int uiBlockSize);
    const u_long128* GetHead() const;
    void EndTransfer();
};

#include "NiPS2GifDma.inl"

#endif // NIPS2GIFDMA_H
