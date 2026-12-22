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
//  NiMAXTextureConverter inline functions
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetSaveTexturesSeparately(
    bool bSaveTexuresSeparately)
{ 
    ms_bSaveTexturesSeparately = bSaveTexuresSeparately; 
}
//---------------------------------------------------------------------------
inline bool NiMAXTextureConverter::GetSaveTexturesSeparately() 
{ 
    return ms_bSaveTexturesSeparately; 
}
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetUseOrigExt(bool bUseOrigExt)
{ 
    ms_bUseOrigExt = bUseOrigExt; 
}
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetUseOrigExtVRAM(bool bUseOrigExtVRAM)
{ 
    ms_bUseOrigExtVRAM = bUseOrigExtVRAM; 
}
//---------------------------------------------------------------------------
inline bool NiMAXTextureConverter::GetUseOrigExt() 
{ 
    return ms_bUseOrigExt; 
}
//---------------------------------------------------------------------------
inline bool NiMAXTextureConverter::GetUseOrigExtVRAM() 
{ 
    return ms_bUseOrigExtVRAM; 
}
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetPlatform(
    NiDevImageConverter::Platform ePlatform)
{
    ms_ePlatform = ePlatform;
}
//---------------------------------------------------------------------------
inline NiDevImageConverter::Platform NiMAXTextureConverter::GetPlatform()
{
    return ms_ePlatform;
}
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetPixelLayout(
    NiTexture::FormatPrefs::PixelLayout ePixelLayout)
{
    ms_ePixelLayout = ePixelLayout;
}
//---------------------------------------------------------------------------
inline NiTexture::FormatPrefs::PixelLayout 
    NiMAXTextureConverter::GetPixelLayout()
{
    return ms_ePixelLayout;
}
//---------------------------------------------------------------------------
inline void NiMAXTextureConverter::SetPS23Pass(bool bPS23Pass)
{
    ms_bPS23Pass = bPS23Pass;
}
//---------------------------------------------------------------------------
inline bool NiMAXTextureConverter::GetPS23Pass()
{
    return ms_bPS23Pass;
}
//---------------------------------------------------------------------------
inline bool NiMAXTextureConverter::GetDevImageQuantizerFound()
{
    return ms_bDevImageQuantizerFound;
}
//---------------------------------------------------------------------------
