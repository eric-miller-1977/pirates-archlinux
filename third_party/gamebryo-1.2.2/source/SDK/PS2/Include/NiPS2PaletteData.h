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

#ifndef NIPS2PALETTEDATA_H
#define NIPS2PALETTEDATA_H

#include <NiPalette.h>
#include "NiPS2VramSrcTxfr.h"

class NiPS2PaletteData : public NiPalette::RendererData
{
public:
    // *** begin NDL internal use only ***
    NiPS2PaletteData();
    NiPS2PaletteData(NiPalette* pkPalette);
    ~NiPS2PaletteData();

    bool IsLoaded() const;
    bool CompareRevisionIDs(const NiPalette* pkPal);
    NiPS2VramSrcTxfr* GetVramTxfrData();
    
    virtual void SwizzleEntries(unsigned char* pucIncoming);
    // *** end NDL internal use only ***

protected:
    unsigned int m_uiRevisionID;
    NiPS2VramSrcTxfr m_kTxfrData;
};

#include "NiPS2PaletteData.inl"

#endif // NIPS2PALETTEDATA_H
