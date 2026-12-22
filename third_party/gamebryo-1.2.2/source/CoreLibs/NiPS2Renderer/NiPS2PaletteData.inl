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
inline bool NiPS2PaletteData::IsLoaded() const
{
    return m_kTxfrData.GetAddress() != 0;
}

//---------------------------------------------------------------------------
inline bool NiPS2PaletteData::CompareRevisionIDs(const NiPalette* pkPal)
{
    if (m_uiRevisionID != pkPal->GetRevisionID())
    {
        m_uiRevisionID = pkPal->GetRevisionID();
        m_kTxfrData.MarkAsRemoved();
        SwizzleEntries((unsigned char*) pkPal->GetEntries());
        return false;
    }

    return true;
}

//---------------------------------------------------------------------------
inline NiPS2VramSrcTxfr* NiPS2PaletteData::GetVramTxfrData()
{
    return &m_kTxfrData;
}