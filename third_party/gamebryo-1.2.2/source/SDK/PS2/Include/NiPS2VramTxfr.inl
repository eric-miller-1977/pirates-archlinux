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

//----------------------------------------------------------------------------
inline NiPS2VramTxfr::NiPS2VramTxfr()
{
    m_ucFormat = NORMAL;
}

//----------------------------------------------------------------------------
inline void NiPS2VramTxfr::ResetStats()
{
    ms_uiImages = ms_uiQWC = 0;
}

//----------------------------------------------------------------------------
inline void NiPS2VramTxfr::GetStats(unsigned int& uiImages,
    unsigned int& uiBytes)
{
    uiImages = ms_uiImages;
    uiBytes = 16 * ms_uiQWC;
}