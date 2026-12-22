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
inline const NiPixelFormat* NiPS2ThreePassTextureData::GetPixelFormat() const
{
    return &NiPixelFormat::PAL8;
}

//---------------------------------------------------------------------------
inline bool NiPS2ThreePassTextureData::CompareRevisionIDs(
    const NiPixelData* pkData)
{
    // Dynamic three pass data is not supported
    return true;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2ThreePassTextureData::GetPassAddressOffset(
    NiPS2VramSrcTxfr* pkData, unsigned int uiPass)
{
    unsigned int uiAddressOffset = 0;
    if (uiPass)
    {
        switch (pkData->GetImageHeight())
        {
            case 16:
                uiAddressOffset = (uiPass == 1) ? 2 : 8;
                break;
            case 32:
                uiAddressOffset = (uiPass == 1) ? 8 : 
                    pkData->GetBlocksWidth();
                break;
            default:
                uiAddressOffset = uiPass * pkData->GetBlocksWidth();
                break;
        }

        return uiAddressOffset;
    }
    else
    {
        return 0;
    }
}