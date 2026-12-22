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

#ifndef NIPS2PALETTEDATA8BIT_H
#define NIPS2PALETTEDATA8BIT_H

#include "NiPS2PaletteData.h"

class NiPS2PaletteData8Bit : public NiPS2PaletteData
{
public:
    enum { NUM_ENTRIES = 256 };

    // *** begin NDL internal use only ***
    NiPS2PaletteData8Bit(NiPalette* pkPalette);
    void SwizzleEntries(unsigned char* pucIncoming);
    void MakeRamp();
    // *** end NDL internal use only ***
};
//---------------------------------------------------------------------------

#endif // NIPS2PALETTEDATA8BIT_H
