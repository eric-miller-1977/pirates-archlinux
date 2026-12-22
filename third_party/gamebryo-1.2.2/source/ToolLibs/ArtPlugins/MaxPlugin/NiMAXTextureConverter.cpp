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

#include "MaxImmerse.h"
#include "NiMAXTextureConverter.h"
#include "NiMAXCustAttribConverter.h"
#include "MiUtils.h"

#include "NiPNGReader.h"
#define EXT_LEN 4
#define CODE_LEN 2

bool HashEq(const void *pSearch, const void *p, const void *p2Search, 
    const void *p2);
void HashFree(const void *p2, NiTexturePtr &spTex);
void CubeHashFree(const void *p2, NiSourceCubeMapPtr &spTex);

//---------------------------------------------------------------------------
NiTHash<NiTexturePtr> NiMAXTextureConverter::ms_kTexHTab(113, HashEq, HashFree);
NiTHash<NiSourceCubeMapPtr> NiMAXTextureConverter::ms_kCubeHTab(20, HashEq,
    CubeHashFree);

bool NiMAXTextureConverter::ms_bSaveTexturesSeparately = true;
bool NiMAXTextureConverter::ms_bUseOrigExt = false;
bool NiMAXTextureConverter::ms_bUseOrigExtVRAM = false;
bool NiMAXTextureConverter::ms_bPS23Pass = false;
bool NiMAXTextureConverter::ms_bPerTextureOverride = false;
NiDevImageConverter::Platform NiMAXTextureConverter::ms_ePlatform = 
    NiDevImageConverter::ANY;
NiTexture::FormatPrefs::PixelLayout NiMAXTextureConverter::ms_ePixelLayout = 
    NiTexture::FormatPrefs::PIX_DEFAULT;
NiTexture::FormatPrefs::PixelLayout NiMAXTextureConverter::ms_eLocalPixelLayout =
    NiTexture::FormatPrefs::PIX_DEFAULT;
void *NiMAXTextureConverter::ms_pvUserData = NULL;
bool NiMAXTextureConverter::ms_bDevImageQuantizerFound = false;

//---------------------------------------------------------------------------
NiMAXTextureConverter::NiMAXTextureConverter(TimeValue kAnimStart,
                                             TimeValue kAnimEnd)
{
    assert(NiDevImageConverter::NUM_PLATFORMS == 4);

    m_kAnimStart = kAnimStart;
    m_kAnimEnd = kAnimEnd;
}
//---------------------------------------------------------------------------

bool HashEq(const void *pSearch, const void *p, const void *p2Search, 
    const void *p2)
{
    // p2Search and p2 aren't used
    if (!strcmp((const char *) pSearch, (const char *) p))
        return(true);

    return(false);
}
//---------------------------------------------------------------------------

void HashFree(const void *p2, NiTexturePtr &spTex)
{
    spTex = NULL;
    // p2 isn't used
}
//---------------------------------------------------------------------------

void CubeHashFree(const void *p2, NiSourceCubeMapPtr &spTex)
{
    spTex = NULL;
}
//---------------------------------------------------------------------------
// For a given "uiSize" determine the largest power of two smaller than it.
static int NfResizeSub(unsigned int uiSize)
{
    unsigned int i;

    for (i = 2; uiSize >= i; i *= 2)
        ;

    i /= 2;
    if (i < 2)
        i = 2;

    return (i);
}

//---------------------------------------------------------------------------
// For a given "uiSize" determine the largest power of two smaller than it.
void NfResize(unsigned int uiXSize, unsigned int uiYSize, int *pXResult,
    int *pYResult)
{
    CHECK_MEMORY();
    unsigned int iXNew, iYNew;

    iXNew = NfResizeSub(uiXSize);
    iYNew = NfResizeSub(uiYSize);

    *pXResult = iXNew;
    *pYResult = iYNew;
}
//---------------------------------------------------------------------------
// Is "uiSize" a power of two
static bool NfIsPowerOfTwo(unsigned int uiSize)
{
    unsigned int i;

    if (uiSize != 1 && uiSize % 2)     // powers of two are always even
        return(false);

    for (i = 1; uiSize >= i; i *= 2)
    {
        if (uiSize == i)
            return(true);
    }

    return(false);
}
//---------------------------------------------------------------------------
#pragma optimize( "", off )
NiPixelData *NiMAXTextureConverter::ConvertColor64(Bitmap *pkSourceBitMap, 
                                                   NiPixelFormat eFormat)
{
    CHECK_MEMORY();
    NiPixelData* pkPixelData;
    BMM_Color_64* pkPixels;
    int iX, iY; 

    pkPixelData = new NiPixelData(
                            pkSourceBitMap->Width(),
                            pkSourceBitMap->Height(),
                            eFormat);
    if (pkPixelData == NULL)
        return(NULL);

    pkPixels = new BMM_Color_64[pkSourceBitMap->Width()];
    if (pkPixels == NULL)
    {
        delete pkPixelData;
        return(NULL);
    }
    
    for (iY = 0; iY < pkSourceBitMap->Height(); iY++)
    {
        pkSourceBitMap->GetPixels(0, iY, 
                                 pkSourceBitMap->Width(), 
                                 pkPixels);
        for (iX = 0; iX < pkSourceBitMap->Width(); iX++)
        {
            unsigned char *pucTmp = (*pkPixelData)(iX, iY);
            float r,g,b,a;
            r = pkPixels[iX].r;
            g = pkPixels[iX].g;
            b = pkPixels[iX].b;
            a = pkPixels[iX].a;
            r = r / 257.0f;
            g = g / 257.0f;
            b = b / 257.0f;
            a = a / 257.0f;

            // 255.0f * r / 65535.0f
            pucTmp[0] = unsigned char (r);  
            pucTmp[1] = unsigned char (g);
            pucTmp[2] = unsigned char (b);
            if (FormatSupportsAlpha(eFormat))
                pucTmp[3] = unsigned char (a);
        }
    }
    
    delete [] pkPixels;

    CHECK_MEMORY();
    return pkPixelData;
}
//---------------------------------------------------------------------------
NiPixelData *NiMAXTextureConverter::ShrinkColor64(Bitmap *pkSourceBitMap, 
                                                  NiPixelFormat eFormat)
{
    CHECK_MEMORY();
    int iNewX, iNewY, iX, iY, iXSample, iYSample;
    NiPixelData *pkPixelData;
    BMM_Color_64 *pkPixels;
    float fXTerm, fYTerm;
    unsigned char *pucTmp;

    NfResize(pkSourceBitMap->Width(), pkSourceBitMap->Height(),
             &iNewX, &iNewY);

    fXTerm = (pkSourceBitMap->Width()-1.0f)/(iNewX - 1.0f);
    fYTerm = (pkSourceBitMap->Height()-1.0f)/(iNewY - 1.0f);

    pkPixelData = new NiPixelData(iNewX, iNewY, eFormat);
    if (pkPixelData == NULL)
        return(NULL);

    pkPixels = new BMM_Color_64[pkSourceBitMap->Width()];
    if (pkPixels == NULL)
    {
        delete pkPixelData;
        return(NULL);
    }

    for (iY = 0; iY < iNewY; iY++)
    {
        iYSample = int(iY * fYTerm);

        pkSourceBitMap->GetPixels(0, iYSample, 
                                 pkSourceBitMap->Width(), 
                                 pkPixels);
        for (iX = 0; iX < iNewX; iX++)
        {
            pucTmp = (*pkPixelData)(iX, iY);
            
            iXSample = int(iX * fXTerm);

            assert(iXSample < pkSourceBitMap->Width());

            // 255 * r / 65535
            pucTmp[0] = unsigned char (pkPixels[iXSample].r / 257.0f); 
            pucTmp[1] = unsigned char (pkPixels[iXSample].g / 257.0f);
            pucTmp[2] = unsigned char (pkPixels[iXSample].b / 257.0f);
            if (FormatSupportsAlpha(eFormat))
                pucTmp[3] = unsigned char (pkPixels[iXSample].a / 257.0f);
        }
    }
    
    delete [] pkPixels;

    CHECK_MEMORY();
    return pkPixelData;
}
#pragma optimize( "", on ) 
//---------------------------------------------------------------------------
int NiMAXTextureConverter::ConvertBitmap(Bitmap* pkSourceBitMap, 
                                        BitmapInfo* pkBI,
                                        const TCHAR* pcFilePath,
                                        const TCHAR* pcFileName,
                                        NiTexture::FormatPrefs& kPrefs,
                                        NiTexture*& pkTexture,
                                        NiPixelFormat eFormat,
                                        unsigned int& uiSizeDivideBy, 
                                        NiTArray<NiString>*& pkFilenames,
                                        bool bSaveTexturesSeparately, 
                                        bool bUseOrigExt,
                                        bool bUseOrigExtVRAM, 
                                        bool bAutoWriteTextures,
                                        bool bUseAlpha)
{
    CHECK_MEMORY();
    pkTexture = NULL;
    NiPixelData* pkPixelData = NULL;
    if(NiMAXConverter::GetViewerRun())
    {
        bSaveTexturesSeparately = false;
        bUseOrigExt = false;
    }

    bool bAlreadyConverted = false;

    if (!(NfIsPowerOfTwo(pkBI->Width()) && NfIsPowerOfTwo(pkBI->Height())))
    {    
        char acString[1024];
        sprintf(acString, "Texture \"%s\" is not a power of two texture!\n"
            "We will be forced to sample it.", 
            pkBI->Filename());
        NILOGWARNING(acString);
    }
    else
    {
        bAlreadyConverted = ConvertBitmapByKnownDevice(pkSourceBitMap, pkBI, 
            pcFilePath, pcFileName, kPrefs,
            pkTexture, eFormat, uiSizeDivideBy, pkFilenames, bSaveTexturesSeparately, 
            bUseOrigExt, bUseOrigExtVRAM, bAutoWriteTextures, bUseAlpha);

        if (bAlreadyConverted)
            return (W3D_STAT_OK);
    }

    bAlreadyConverted = ConvertBitmapByUnknownDevice(pkSourceBitMap, pkBI, pcFilePath, 
        pcFileName, kPrefs, pkTexture, eFormat, uiSizeDivideBy, pkFilenames, 
        bSaveTexturesSeparately, bUseOrigExt, bUseOrigExtVRAM, bAutoWriteTextures, bUseAlpha);

    if (bAlreadyConverted)
    {
        return (W3D_STAT_OK);
    }
    else
    {
        char acString[1024];
        sprintf(acString, "Failed sampling the Max version of the texture, \"%s\"."
            " It will not be exported.", 
            pkBI->Filename());
        NILOGWARNING(acString);

        delete pkTexture;
        pkTexture = NULL;
        return (W3D_STAT_FAILED);
    }
}

//---------------------------------------------------------------------------
bool NiMAXTextureConverter::SupportLegacyMipMapSpecification(Bitmap* pkSourceBitMap, 
                                        BitmapInfo* pkBI,
                                        NiTexture::FormatPrefs& kPrefs,
                                        NiTexture*& pkTexture,
                                        NiPixelFormat eFormat,
                                        unsigned int& uiSizeDivideBy, 
                                        NiTArray<NiString>*& pkFilenames,
                                        bool& bSaveTexturesSeparately, 
                                        bool& bUseOrigExt, 
                                        bool& bUseOrigExtVRAM)
{
    int iNumPalColors = pkSourceBitMap->Paletted();
        
    NiDevImageConverter* pkConverter = (NiDevImageConverter*) 
        NiImageConverter::GetImageConverter();
    // calling pkSourceBitMap->Paletted() isn't always sufficient
    if (iNumPalColors == 0 && pkBI->Type() == BMM_PALETTED)
        iNumPalColors = 256;

    if (iNumPalColors && strcmp(pkBI->Device(),"PNG Image File") == 0)
    {
        if (kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES )
        {
            if (ms_ePlatform == NiDevImageConverter::PLAYSTATION2)
            {
                // The following is support for user defined palettized mipmaps 
                // The user names each mimmap texture level with a number just
                // prior to the dot extention. Mipmap levels must be in order
                // starting with 0.
                const char* pszName = pkBI->Name();
                int iNameLen = strlen(pkBI->Name());
                int iFlagLoc = iNameLen - (EXT_LEN + CODE_LEN); 

                // Break if MipMap code not found
                if (strncmp(&pszName[iFlagLoc],"_0",CODE_LEN)==0)
                {
                    // Build FileName list.
                    char* pszTex1 = new char[iNameLen+1];
                    strcpy( pszTex1, pszName );
                    char acBuf[20];
                
                    int iFileCnt = 0;
                    while ( pkConverter->CanReadImageFile( pszTex1 ) || iFileCnt >= 9 )
                    {
                        iFileCnt++;
                        pszTex1[iFlagLoc + (CODE_LEN - 1)] = *(itoa(iFileCnt,acBuf,10));
                    }

                    // Ensure enough levels found
                    if (iFileCnt > 1)
                    {
                        NiTArray<NiString>* pkFilenames = new NiTArray<NiString>;
                        

                        int i;
                        for (i=0; i<iFileCnt; i++)
                        {
                            pszTex1[iFlagLoc + (CODE_LEN - 1)] = *(itoa(i,acBuf,10));
                            pkFilenames->SetAt(i, pszTex1);
                        }

                    }

                    bUseOrigExt = false;
                    delete [] pszTex1;
                    return true;
                }
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiMAXTextureConverter::ConvertBitmapByKnownDevice(Bitmap* pkSourceBitMap, 
                                        BitmapInfo* pkBI,
                                        const TCHAR* pcFilePath,
                                        const TCHAR* pcFileName,
                                        NiTexture::FormatPrefs& kPrefs,
                                        NiTexture*& pkTexture,
                                        NiPixelFormat kDestFormat,
                                        unsigned int& uiSizeDivideBy, 
                                        NiTArray<NiString>*& pkFilenames,
                                        bool bSaveTexturesSeparately, 
                                        bool bUseOrigExt, 
                                        bool bUseOrigExtVRAM,
                                        bool bAutoWriteTextures, 
                                        bool bUseAlpha)
{
    if (BMMGetFullFilename(pkBI) == TRUE)
    {
        if (pcFilePath == NULL || pcFileName == NULL)
        {
            pcFilePath = pkBI->Name();
            pcFileName = pkBI->Filename();
        }

        NiDevImageQuantizer* pkConverter = 
            (NiDevImageQuantizer*) NiImageConverter::GetImageConverter();
        assert(pkConverter);
        if (pkConverter->CanReadImageFile(pcFilePath))
        {
            NiOutputDebugString("Convert Bitmap By Device..\n\t");
            NiOutputDebugString(pcFilePath);
            NiOutputDebugString("\n");        

            NiPixelFormat kOriginalFormat;
            bool bMipmap; 
            unsigned int uiWidth; 
            unsigned int uiHeight;
            pkTexture = NULL;
            bool bRequiresConversion = false;
            bool bSuccess = pkConverter->ReadImageFileInfo(pcFilePath, kOriginalFormat, bMipmap, 
                uiWidth, uiHeight);

            if (pkFilenames == NULL)
            {
                SupportLegacyMipMapSpecification(pkSourceBitMap, pkBI, kPrefs,
                    pkTexture, kDestFormat, uiSizeDivideBy, pkFilenames, 
                    bSaveTexturesSeparately, bUseOrigExt, bUseOrigExtVRAM);
            }

            if (kOriginalFormat.GetFormat() == NiPixelFormat::RGBA && 
                kDestFormat.GetFormat() == NiPixelFormat::PAL)
            {
                kDestFormat = NiPixelFormat::PALALPHA;
            }

            if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP && bUseOrigExt)
            {
                kDestFormat = kOriginalFormat;                
            }
            else if (kPrefs.m_ePixelLayout != NiTexture::FormatPrefs::PIX_DEFAULT && 
                kDestFormat != kOriginalFormat)
            {
                bRequiresConversion = true;
            }
            else if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
            {
                kDestFormat = kOriginalFormat;                
            }

            if (uiSizeDivideBy != 1)
                bRequiresConversion = true;

            if (bRequiresConversion && (bUseOrigExt || bUseOrigExtVRAM))
            {
                char acString[1024];
                sprintf(acString, "Texture conversion has been requested for image, \"%s\",\n "
                    "but you have also specified using the original file when loading."
                    "\nIn order to convert this texture, it will no longer use the original"
                    " file upon export\n", 
                    pkBI->Filename());
                NILOGWARNING(acString);

                bUseOrigExt = false;
            }

            if (bUseOrigExt || bUseOrigExtVRAM)
            {
                bool bUsePreload = NiSourceTexture::GetUsePreloading();
                NiSourceTexture::SetUsePreloading(false);
                pkTexture = NiSourceTexture::Create(
                    pcFileName, kPrefs);
                NiSourceTexture::SetUsePreloading(bUsePreload);

                if (bUseOrigExtVRAM && pkTexture != NULL)
                    ((NiSourceTexture*)pkTexture)->SetLoadDirectToRendererHint(true);

                return true;
            }
            NiPixelDataPtr spPixelData =  NULL;
            
            // Generate the mip-map pyramid from a group of files
            if (pkFilenames != NULL && kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES)
            {
                const char* apcFilenames[12];
                unsigned int uiNumLevels = NiPixelData::ComputeMipmapLevels(pkBI->Width(), 
                    pkBI->Height());

                assert(uiNumLevels > 1);
                unsigned int ui = 0;
                unsigned int uj = 0;

                // make sure the current bitmap is mip level 0
                if (!pkFilenames->GetAt(ui).EqualsNoCase(pcFilePath))
                {
                    apcFilenames[ui] = pcFilePath;
                    ui++;
                }

                // grab the filenames
                for (; ui < uiNumLevels; ui++, uj++)
                {
                    NiString strMipName = pkFilenames->GetAt(uj);
                    if (strMipName == "")                   
                        break;
                    apcFilenames[ui] = strMipName;
                }

                spPixelData = pkConverter->GenerateMipmapPyramidFromFiles((const char**)apcFilenames, 
                    uiNumLevels);
    
                assert(spPixelData);
                if (!spPixelData)
                    return false;
    
            }
            else 
            {
                spPixelData = pkConverter->ReadImageFile(pcFilePath, NULL);
                assert(spPixelData);
                if (!spPixelData)
                    return false;
            }

            bool bMipMapOn = false;
            
            if (kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES && spPixelData &&
                NiPixelData::ComputeMipmapLevels(spPixelData->GetWidth(), 
                spPixelData->GetHeight()) > 1)
            {
                bMipMapOn = true;
            }

            TSTR strSaveName;
            TSTR strName = pcFileName;
            TSTR strNameMinusExt;
            TSTR strExt;
            SplitFilename(strName, NULL, &strNameMinusExt, &strExt);
            TSTR strFullName = pkBI->Filename();
 
            char acErrorBuff[1024];
            acErrorBuff[0] = '\0';
            spPixelData = NiDevImageQuantizer::ProcessPixelData(spPixelData, kPrefs, bMipMapOn,  
                bUseAlpha, kDestFormat, uiSizeDivideBy, ms_bPS23Pass, ms_ePlatform, 
                m_fOutputLevel, strFullName, acErrorBuff, 1024);

            if (strlen(acErrorBuff) != 0)
                NILOGWARNING(acErrorBuff);
                  
            if (!spPixelData)
                    return false;
            
            if (bSaveTexturesSeparately && spPixelData)
            {
                NiOutputDebugString("Saving external nif..");
                NiOutputDebugString(strName);
                NiOutputDebugString("\n");
                
                // stream external nif
                strName = strNameMinusExt + _T(".nif");
                strSaveName = 
                    NiImageConverter::ConvertFilenameToPlatformSpecific(strName);

                if (bAutoWriteTextures)
                {
                    NiStream stream;
                    stream.InsertObject(spPixelData);        
                    stream.Save(strSaveName);
                }

                // create the source texture to hold the nif texture
                bool bUsePreload = NiSourceTexture::GetUsePreloading();
                NiSourceTexture::SetUsePreloading(false);
                pkTexture = NiSourceTexture::Create(
                    strName, kPrefs);
                NiSourceTexture::SetUsePreloading(bUsePreload);
                assert(pkTexture);
                return true;
            }
            else if (spPixelData)
            {
                NiOutputDebugString("Saving internal nif texture..");
                NiOutputDebugString(strName);
                NiOutputDebugString("\n");

                // create the source texture to hold the nif texture
                bool bUsePreload = NiSourceTexture::GetUsePreloading();
                NiSourceTexture::SetUsePreloading(false);
                pkTexture = NiSourceTexture::Create(spPixelData, kPrefs);
                assert(pkTexture);
                ((NiSourceTexture*) pkTexture)->SetFilename((const char*)strName);
                NiSourceTexture::SetUsePreloading(bUsePreload);    
                return true;
            }
        }
    }
    return false;
}
//---------------------------------------------------------------------------
bool NiMAXTextureConverter::ConvertBitmapByUnknownDevice(Bitmap* pkSourceBitMap, 
                                        BitmapInfo* pkBI,
                                        const TCHAR* pcFilePath,
                                        const TCHAR* pcFileName,
                                        NiTexture::FormatPrefs& kPrefs,
                                        NiTexture*& pkTexture,
                                        NiPixelFormat kDestFormat,
                                        unsigned int& uiSizeDivideBy, 
                                        NiTArray<NiString>*& pkFilenames,
                                        bool bSaveTexturesSeparately, 
                                        bool bUseOrigExt,
                                        bool bUseOrigExtVRAM,
                                        bool bAutoWriteTextures,
                                        bool bUseAlpha)
{
    bUseOrigExt = false;
    NiPixelDataPtr spPixelData = NULL;
    if (NfIsPowerOfTwo(pkBI->Width()) && NfIsPowerOfTwo(pkBI->Height()))
    {
        int iNumPalColors = pkSourceBitMap->Paletted();
            
        // calling pkSourceBitMap->Paletted() isn't always sufficient
        if (iNumPalColors == 0 && pkBI->Type() == BMM_PALETTED)
            iNumPalColors = 256;

        if (iNumPalColors)
        {
            BMM_Color_48 *pkPal;
            BYTE *pkPixels;
            int iX, iY;

            if (FormatSupportsAlpha(kDestFormat))
            {
                // If NOT png, then set spPixelData
                spPixelData = new NiPixelData(pkBI->Width(), pkBI->Height(),
                    NiPixelFormat::PALA8);
            }
            else
            {
                spPixelData = new NiPixelData(pkBI->Width(), pkBI->Height(),
                    NiPixelFormat::PAL8);
            }

            if (spPixelData == NULL)
                return false;

            pkPal = new BMM_Color_48[iNumPalColors];
            if (pkPal == NULL)
            {
                
                return false;
            }

            pkPixels = new BYTE[pkBI->Width()];
            if (pkPixels == NULL)
            {
                delete pkPal;
                
                return false;
            }
        
            pkSourceBitMap->GetPalette(0, iNumPalColors, pkPal);

            NiPalette *pkPalette = new NiPalette(FormatSupportsAlpha(kDestFormat), iNumPalColors);
        
            assert(pkPalette);
            NiPalette::PaletteEntry* pEntry = pkPalette->GetEntries();
            for (iY = 0; iY < iNumPalColors; iY++, pEntry++)
            {
                // 255 * r / 65535f
                pEntry->m_ucRed   = unsigned char (pkPal[iY].r / 257.0f); 
                pEntry->m_ucGreen = unsigned char (pkPal[iY].g / 257.0f);
                pEntry->m_ucBlue  = unsigned char (pkPal[iY].b / 257.0f); 
                pEntry->m_ucAlpha = 255;
            }

            delete [] pkPal;
        
            for (iY = 0; iY < pkBI->Height(); iY++)
            {
                pkSourceBitMap->GetIndexPixels(0, iY, 
                                              pkBI->Width(), 
                                              pkPixels);
                for (iX = 0; iX < pkBI->Width(); iX++)
                    *(*spPixelData)(iX, iY) = pkPixels[iX];
            }
          
            delete [] pkPixels;

            spPixelData->SetPalette(pkPalette);
            kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PALETTIZED_8;
        }
        else
        {
            spPixelData = ConvertColor64(pkSourceBitMap, NiPixelFormat::RGBA32);
            if (spPixelData == NULL)
                return false;
        }
    }
    else
    {
        spPixelData = ShrinkColor64(pkSourceBitMap, NiPixelFormat::RGBA32);
        if (spPixelData == NULL)
            return false;
    }

    NiDevImageConverter* pkConverter;
    pkConverter = 
        (NiDevImageConverter*)NiImageConverter::GetImageConverter();

    bool bMipMapOn = kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES;
    // construct filename to save
    TSTR strSaveName;
    TSTR strName = pcFileName;
    TSTR strNameMinusExt;
    TSTR strExt;
    TSTR strFullName = pkBI->Filename();

   
    char acErrorBuff[1024];
    acErrorBuff[0] = '\0';
    spPixelData = NiDevImageQuantizer::ProcessPixelData(spPixelData, kPrefs, bMipMapOn, 
        bUseAlpha, kDestFormat, uiSizeDivideBy, ms_bPS23Pass, ms_ePlatform, 
        m_fOutputLevel, strName, acErrorBuff, 1024);

    if (strlen(acErrorBuff) != 0)
        NILOGWARNING(acErrorBuff);

    if (pkBI->NumberFrames() > 1 )
    {
        // animated bitmap
        strName = GetFrameFilename(strFullName, pkBI->CurrentFrame());
    }
    else
    {
            char acString[1024];
            sprintf(acString, "Texture \"%s\" is not a commonly "
                "supported Gamebryo type.\n"
                "Resorting to sampling the Max version of the texture.\n", 
                pcFileName);
            NILOGWARNING(acString);
    }

    SplitFilename(strName, NULL, &strNameMinusExt, &strExt);
    
    // create NiTexture from NiPixelData using kPrefs.
    if (!bSaveTexturesSeparately)
    {
        pkTexture = NiSourceTexture::Create(spPixelData, kPrefs);
        ((NiSourceTexture*)pkTexture)->SetFilename(strNameMinusExt + strExt);
    }
    else if (bSaveTexturesSeparately)
    {
         // stream external nif
        strName = strNameMinusExt + _T(".nif");
        strSaveName = 
            NiImageConverter::ConvertFilenameToPlatformSpecific(strName);
        
        if (bAutoWriteTextures)
        {
            NiStream stream;
            stream.InsertObject(spPixelData);        
            stream.Save(strSaveName);
        }

        bool bUsePreload = NiSourceTexture::GetUsePreloading();
        NiSourceTexture::SetUsePreloading(false);
        pkTexture = NiSourceTexture::Create(strName, kPrefs);
        NiSourceTexture::SetUsePreloading(bUsePreload);
    }

    CHECK_MEMORY();
    return true;
}
//---------------------------------------------------------------------------
TSTR NiMAXTextureConverter::GetFrameFilename(TSTR kFullname, int iFrame)
{
    // note: returns no path or extension

    CHECK_MEMORY();
    TSTR kName;
    SplitFilename(kFullname, NULL, &kName, NULL);
    char acNum[5];
    sprintf(acNum, "_%02d", iFrame);

    return kName + _T(acNum);
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
int NiMAXTextureConverter::GetTexture(Bitmap* pkBitMap, BitmapInfo& kBI,
    const TCHAR* pcFilePath, const TCHAR* pcFileName, NiTexture*& pkTex, 
    NiTexture::FormatPrefs& kPrefs, NiPixelFormat eFormat, 
    unsigned int& uiSizeDivideBy, NiTArray<NiString>*& pkFilenames,
    bool bSaveTexturesSeparately, bool bUseOrigExt, bool bUseOrigExtVRAM,
    bool bAutoWriteTextures, bool bUseAlpha)
{
    CHECK_MEMORY();
    
    void* pvUnused = 0;
    pkTex = ms_kTexHTab.NameRetrieve((char*)pcFileName, pvUnused);
    if (!pkTex)
    {
        if (!pkBitMap)
            pkBitMap = TheManager->Load(&kBI);

        if (!pkBitMap)
            return(W3D_STAT_FAILED);

        int iStatus = ConvertBitmap(pkBitMap, &kBI, pcFilePath, pcFileName,
            kPrefs, pkTex, eFormat, uiSizeDivideBy, pkFilenames, 
            bSaveTexturesSeparately, bUseOrigExt, bUseOrigExtVRAM,
            bAutoWriteTextures, bUseAlpha);
        
        if (iStatus)
            return(iStatus);

        ms_kTexHTab.NameInsert((char*)pcFileName, pvUnused, pkTex);
    }

    CHECK_MEMORY();
    if (!pkTex)
        return(W3D_STAT_NO_MEMORY);
    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
int NiMAXTextureConverter::GetAnimatedTexture(Bitmap* pkBitMap, 
    BitmapInfo& kBI, NiTexture*& pkTex, NiTexture::FormatPrefs& kPrefs, 
    NiPixelFormat eFormat, NiFlipController*& pkFlipper, float fStart, float fRate,
    int iOOB, unsigned int& uiSizeDivideBy, NiTArray<NiString>*& pkFilenames,
    bool bSaveTexturesSeparately, bool bUseOrigExt, bool bUseOrigExtVRAM,
    bool bAutoWriteTextures, bool bUseAlpha)
{
    bool bIFL = false;
    if (!_tcscmp(kBI.Device(), _T("IFL Image File")))
        bIFL = true;

    assert(kBI.NumberFrames() > 1); // animated bitmap

    int iCustomStep = kBI.GetCustomStep();
    int iTotalNumFrames = kBI.NumberFrames();
    int iStart = kBI.FirstFrame();
    int iEnd = kBI.LastFrame();
    int *piConversion = new int[iTotalNumFrames];
    unsigned int uiKeyTotal = 0;
    TSTR *strLoadedNames = new TSTR[iTotalNumFrames];
    
    pkFlipper = new NiFlipController;

    NiTimeController::CycleType eCycleType = NiTimeController::CLAMP;
    switch (iOOB)
    {
        case END_PINGPONG:
            eCycleType = NiTimeController::REVERSE;
            break;
        case END_HOLD:
            eCycleType = NiTimeController::CLAMP;
            break;
        case END_LOOP:
        default:
            eCycleType = NiTimeController::LOOP;
            break;
    }
    
    pkFlipper->SetCycleType(eCycleType);
    float fSecsPerFrame = GetTicksPerFrame()/(fRate * TICKSPERSECOND);

    TSTR pHashLastName = "";
    int iUnique = 0;
    int iNumFrames = 0;

    for (int i = iStart;  i <= iEnd; i++, iNumFrames++)
    {
        kBI.SetCurrentFrame(i);
        BMMRES kRes;             
        
        // IFLs are handled slightly differently than
        // AVIs or other flipbooks.
        if (bIFL)
            kRes = TheManager->LoadInto(&kBI, &pkBitMap, TRUE);
        else
            kRes = pkBitMap->GoTo(&kBI);

        if (kRes != BMMRES_SUCCESS)
            break;   // error

        BitmapInfo kSubBI = pkBitMap->Storage()->bi;

        const TCHAR* pcFilePath = NULL;
        if (BMMGetFullFilename(&kSubBI) == TRUE)
        {
            pcFilePath = kSubBI.Name();
        }

        // construct string to look up shared NiTexture
        TSTR pHashName;
        if (bIFL)
            pHashName = kSubBI.Filename();
        else
            pHashName = GetFrameFilename(kBI.Filename(), kBI.CurrentFrame());

        bool bAlreadyLoaded = false;
        for (unsigned int uiCounter = 0; uiCounter < iUnique; uiCounter++)
        {
            if (strLoadedNames[uiCounter] == pHashName)
            {
                piConversion[i] = uiCounter;
                bAlreadyLoaded = true;
                break;
            }
        }
        if (pHashName != pHashLastName)
            uiKeyTotal++;
        pHashLastName = pHashName;
        if (bAlreadyLoaded)
            continue;

        strLoadedNames[iUnique] = pHashName;
        piConversion[i] = iUnique;
        
        NiTexture* pkTex;
        int iStatus = GetTexture(pkBitMap, kBI, pcFilePath, pHashName,  
            pkTex, kPrefs, eFormat, uiSizeDivideBy, pkFilenames, 
            bSaveTexturesSeparately, bUseOrigExt, bUseOrigExtVRAM, 
            bAutoWriteTextures, bUseAlpha);
         
        if (iStatus)
            break;

        pkFlipper->AttachTexture(pkTex, iUnique);
        iUnique++;
    }

    unsigned int uiNumTextures = pkFlipper->GetTextureArraySize();
    NiStepFloatKey* pkFloatKeys = new NiStepFloatKey[uiKeyTotal + 1];
    unsigned int uiKeyCount = 0;
    if (bIFL)
    {
        for (unsigned int ui = 0; ui < iNumFrames; ui++)
        {
            if ((uiKeyCount == 0) || 
                (pkFloatKeys[uiKeyCount - 1].GetValue() != piConversion[ui])) 
            {
                pkFloatKeys[uiKeyCount].SetTime((float)ui * fSecsPerFrame);
                pkFloatKeys[uiKeyCount].SetValue((float) piConversion[ui]);
                uiKeyCount++;
            }
        }
    }
    else
    {
        for (unsigned int ui = 0; ui < uiKeyTotal; ui++)
        {
            pkFloatKeys[ui].SetTime((float)ui * fSecsPerFrame);
            pkFloatKeys[ui].SetValue((float) ui);
        }
    }

    // We have to add in one last key that forms our end point,
    // it must be a duplicate of the last texture index to ensure
    // clamping or looping works correctly
    pkFloatKeys[uiKeyTotal].SetTime((float)(iNumFrames) * fSecsPerFrame);
    pkFloatKeys[uiKeyTotal].SetValue((float) piConversion[iNumFrames - 1]);
    NiFloatInterpolator* pkInterp = new NiFloatInterpolator;
    pkInterp->SetKeys(pkFloatKeys, uiKeyTotal + 1, NiFloatKey::STEPKEY);
    pkFlipper->SetInterpolator(pkInterp);
    pkFlipper->ResetTimeExtrema();

    delete [] strLoadedNames;
    delete [] piConversion;
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
// Convert a texture map from "pkTm" into an NiTexturingProperty::Map.
// 
// A non-zero return value indicates an error.
// A return value of W3D_STAT_OK indicates successful translation.
int NiMAXTextureConverter::Convert(Texmap* pkTm, 
    NiTexturingProperty::Map*& pkMap, NiFlipController*& pkFlipper, 
    NiTexture::FormatPrefs& kPrefs, 
    unsigned int& uiFlags, unsigned int& uiWidth, 
    unsigned int& uiHeight,
    bool bIsntReflectionMap)
{
    CHECK_MEMORY();
    uiFlags = 0;
    pkFlipper = 0;
    pkMap = 0;
    uiWidth = 0;
    uiHeight = 0;

    // We only handle standard materials.
    if (!pkTm)
        return(W3D_STAT_FAILED);

    // check for vertex color map
    if (bIsntReflectionMap && 
        (pkTm->ClassID() == Class_ID(VCOL_CLASS_ID, 0) ||
         pkTm->ClassID() == PARTAGE_CLASSID))
    {
        uiFlags |= VERTCOL_MAP;
        return(W3D_STAT_OK);
    }

    // We only handle bitmap textures
    if (pkTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0))
    {
        BitmapTex* pkBm = (BitmapTex*) pkTm;

        if (!_tcscmp(pkBm->GetMapName(), _T("")))
            return(W3D_STAT_FAILED);

        return ConvertBitmapTexture(pkBm, pkMap, pkFlipper, kPrefs,
            uiFlags, uiWidth, uiHeight);
    }
    else if (pkTm->ClassID() == Class_ID(ACUBIC_CLASS_ID,0))
    {
        return ConvertReflectionMapTexture(pkTm, pkMap, pkFlipper, kPrefs,
            uiFlags, uiWidth, uiHeight);
    }
    else
    {
        return ConvertSampledTexture(pkTm, pkMap, pkFlipper, kPrefs,
            uiFlags, uiWidth, uiHeight);
    }
    
}
//---------------------------------------------------------------------------
// Convert a bitmap texture map from "pkTm" into an NiTexturingProperty::Map.
// 
// A non-zero return value indicates an error.
// A return value of W3D_STAT_OK indicates successful translation.
int NiMAXTextureConverter::ConvertBitmapTexture(BitmapTex* pkBm, 
    NiTexturingProperty::Map*& pkMap, NiFlipController*& pkFlipper, 
    NiTexture::FormatPrefs& kPrefs, 
    unsigned int& uiFlags, unsigned int& uiWidth, 
    unsigned int& uiHeight)
{
    // filter mode
    NiTexturingProperty::FilterMode eFilterMode;
    if (pkBm->GetFilterType() == FILTER_PYR)
        eFilterMode = NiTexturingProperty::FILTER_TRILERP;
    else if (pkBm->GetFilterType() == FILTER_SAT)
        eFilterMode = NiTexturingProperty::FILTER_BILERP;
    else
        eFilterMode = NiTexturingProperty::FILTER_NEAREST;

    // set up image mipmapping prefs
    // m_eAlphaFmt should have already been set by the shader.
    kPrefs.m_eMipMapped = 
        (eFilterMode == NiTexturingProperty::FILTER_TRILERP) ? 
        NiTexture::FormatPrefs::YES : NiTexture::FormatPrefs::NO;

    // figure out the clamp mode this texture uses
    int iClamp = pkBm->GetUVGen()->GetTextureTiling();
    bool bURepeat, bVRepeat;
    if ((iClamp & U_MIRROR) || (iClamp & U_WRAP))
        bURepeat = true;
    else
        bURepeat = false;
    
    if ((iClamp & V_MIRROR) || (iClamp & V_WRAP))
        bVRepeat = true;
    else
        bVRepeat = false;
    
    // clamp mode
    NiTexturingProperty::ClampMode eClampMode;
    if (bURepeat && bVRepeat)
        eClampMode = NiTexturingProperty::WRAP_S_WRAP_T;
    else if (bURepeat)
        eClampMode = NiTexturingProperty::WRAP_S_CLAMP_T;
    else if (bVRepeat)
        eClampMode = NiTexturingProperty::CLAMP_S_WRAP_T;
    else
        eClampMode = NiTexturingProperty::CLAMP_S_CLAMP_T;

    // alpha source
    bool bHasAlpha = false;
    if (pkBm->GetAlphaSource() == ALPHA_FILE)
    {
        bHasAlpha = true;
        uiFlags |= HAS_ALPHA;
    }

    // psx2 only - Image channel scaling value 0-255 (128.5 = 1).
    m_fOutputLevel = pkBm->GetTexout()->GetOutputLevel(m_kAnimStart) * 128.5f;
    if (m_fOutputLevel < 0.0f)
        m_fOutputLevel = 0.0f;
    else if (m_fOutputLevel > 255.0f)
        m_fOutputLevel = 255.0f;

    unsigned int iSource = (unsigned int)pkBm;

    // GetBitmap is where the MAX bitmap manager accumulates the list of
    // missing maps
    Bitmap* pkBitMap = pkBm->GetBitmap(m_kAnimStart);
    if (!pkBitMap)
        return(W3D_STAT_FAILED);
   
    // create flipbook controller
    float fStart = pkBm->GetStartTime() * SECONDSPERTICK;
    float fRate = pkBm->GetPlaybackRate();
    int iOOB = pkBm->GetEndCondition();

    BitmapInfo kBI;
    const char* pcMapName = pkBm->GetMapName();
    TheManager->GetImageInfo(&kBI, pcMapName);
    uiWidth = kBI.Width();
    uiHeight = kBI.Height();
    const TCHAR* pcFilePath = NULL;
    const TCHAR* pcFileName = NULL;
    if (BMMGetFullFilename(&kBI) == TRUE)
    {
        if (pcFilePath == NULL || pcFileName == NULL)
        {
            pcFilePath = kBI.Name();
            pcFileName = kBI.Filename();
        }
    }
    
    NiTexture* pkTex;
    int iStatus;

    // Handle custom attribute settings
    NiTArray<NiString>* pkFilenames = NULL;  
    bool bExternalImages = ms_bSaveTexturesSeparately; 
    bool bOriginalImages = ms_bUseOrigExt;
    bool bOriginalImagesVRAM = ms_bUseOrigExtVRAM;
    unsigned int uiSizeDivideBy = 1;
    NiPixelFormat eFormat = NiPixelFormat::RGBA;
    

    bool bAlteredByGlobals = ComputeDefaultPixelLayout(pkBm, kPrefs, 
        uiSizeDivideBy, pkFilenames, bExternalImages, 
        bOriginalImages, bOriginalImagesVRAM, 
        eFilterMode, eFormat, bHasAlpha);

    NiMAXCustAttribConverter kAttribConvert(m_kAnimStart, m_kAnimEnd);
    bool bAlteredByAttribs = kAttribConvert.ConvertTexmap(pkBm, kPrefs, 
        uiSizeDivideBy, pkFilenames, bExternalImages, 
        bOriginalImages, bOriginalImagesVRAM, 
        eFilterMode, eFormat, bHasAlpha);
    
    if (NiMAXConverter::GetViewerRun())
    {
        bExternalImages = false;
        bOriginalImages = false;
        bOriginalImagesVRAM = false;
    }

    if (kBI.NumberFrames() > 1)
    {
        iStatus = GetAnimatedTexture(pkBitMap, kBI, pkTex, kPrefs, 
            eFormat, pkFlipper, fStart, fRate, iOOB, uiSizeDivideBy, 
            pkFilenames, bExternalImages, bOriginalImages, bOriginalImagesVRAM, 
            true, bHasAlpha);
        
        if (iStatus)
            return iStatus;    
        assert(pkFlipper);
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
        {
            pkMap = new NiTexturingProperty::BumpMap(pkFlipper->GetTextureAt(0), iSource, eClampMode,
                eFilterMode);
        }
        else
        {
            pkMap = new NiTexturingProperty::Map(pkFlipper->GetTextureAt(0), iSource, eClampMode,
                eFilterMode);
        }
    
    }
    else
    {
        iStatus = GetTexture(pkBitMap, kBI, pcFilePath, pcFileName, pkTex, kPrefs, 
            eFormat, uiSizeDivideBy, pkFilenames, bExternalImages, 
            bOriginalImages, bOriginalImagesVRAM, true, bHasAlpha);
        
        if (iStatus)
            return iStatus;    

        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
        {
            pkMap = new NiTexturingProperty::BumpMap(pkTex, iSource, eClampMode,
                eFilterMode);
        }
        else
        {
            pkMap = new NiTexturingProperty::Map(pkTex, iSource, eClampMode,
                eFilterMode);
        }
    }

    if (!pkMap)
        return(W3D_STAT_NO_MEMORY);

    CHECK_MEMORY();
    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
int NiMAXTextureConverter::ConvertSampledTexture(Texmap* pkTm, 
    NiTexturingProperty::Map*& pkMap, NiFlipController*& pkFlipper, 
    NiTexture::FormatPrefs& kPrefs, 
    unsigned int& uiFlags, unsigned int& uiWidth, 
    unsigned int& uiHeight)
{
    uiWidth = 256;
    uiHeight = 256;

    BitmapInfo kInfo;
    kInfo.SetType(BMM_TRUE_32);
    kInfo.SetFlags(MAP_HAS_ALPHA);
    kInfo.SetCustomFlag(0);
    kInfo.SetWidth(uiWidth);
    kInfo.SetHeight(uiHeight);
    Bitmap * pkBitMap = TheManager->Create(&kInfo);

    if (pkBitMap)
    {
        GetCOREInterface()->RenderTexmap(pkTm, pkBitMap);
        // filter mode
        NiTexturingProperty::FilterMode eFilterMode = 
            eFilterMode = NiTexturingProperty::FILTER_TRILERP;

        // set up image mipmapping prefs
        // m_eAlphaFmt should have already been set by the shader.
        kPrefs.m_eMipMapped = 
            (eFilterMode == NiTexturingProperty::FILTER_TRILERP) ? 
            NiTexture::FormatPrefs::YES : NiTexture::FormatPrefs::NO;

        UVGen * pkUVs = pkTm->GetTheUVGen();
        int iClamp = U_WRAP|V_WRAP;
        if (pkUVs)
            iClamp = pkUVs->GetTextureTiling();
        bool bURepeat = true;
        bool bVRepeat = true;

        if ((iClamp & U_MIRROR) || (iClamp & U_WRAP))
            bURepeat = true;
        else
            bURepeat = false;
    
        if ((iClamp & V_MIRROR) || (iClamp & V_WRAP))
            bVRepeat = true;
        else
            bVRepeat = false;

        // clamp mode
        NiTexturingProperty::ClampMode eClampMode;
        // figure out the clamp mode this texture uses
    
        if (bURepeat && bVRepeat)
            eClampMode = NiTexturingProperty::WRAP_S_WRAP_T;
        else if (bURepeat)
            eClampMode = NiTexturingProperty::WRAP_S_CLAMP_T;
        else if (bVRepeat)
            eClampMode = NiTexturingProperty::CLAMP_S_WRAP_T;
        else
            eClampMode = NiTexturingProperty::CLAMP_S_CLAMP_T;

        unsigned int iSource = (unsigned int)pkTm;

        // Handle custom attribute settings
        NiTArray<NiString>* pkFilenames = NULL;  
        bool bExternalImages = ms_bSaveTexturesSeparately; 
        bool bOriginalImages = false;
        bool bOriginalImagesVRAM = false;
        unsigned int uiSizeDivideBy = 1;
        NiPixelFormat eFormat = NiPixelFormat::RGB;

        bool bAlteredByGlobals = ComputeDefaultPixelLayout(pkTm, kPrefs, uiSizeDivideBy, 
            pkFilenames, bExternalImages, bOriginalImages, bOriginalImagesVRAM,
            eFilterMode, eFormat, true);

        NiMAXCustAttribConverter kAttribConvert(m_kAnimStart, m_kAnimEnd);
        bool bAlteredByAttribs = kAttribConvert.ConvertTexmap(pkTm, kPrefs, uiSizeDivideBy, 
            pkFilenames, bExternalImages, bOriginalImages, bOriginalImagesVRAM,
            eFilterMode, eFormat, true);

        char acMapPath[1024];
        char acMapName[1024];
        sprintf(acMapName,"%s_%lx_Sampled.nif", pkTm->GetName(), iSource);
        sprintf(acMapPath,"%s_%lx_Sampled.nif", pkTm->GetName(), iSource);
        NiTexture* pkTex;
        int iStatus;

        iStatus = GetTexture(pkBitMap, kInfo, acMapPath, acMapName, pkTex, kPrefs, 
            eFormat, uiSizeDivideBy, pkFilenames,
            bExternalImages, false, false, true, true);

        if (iStatus)
            return iStatus;    

        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
        {
            pkMap = new NiTexturingProperty::BumpMap(pkTex, iSource, eClampMode,
                eFilterMode);
        }
        else
        {
            pkMap = new NiTexturingProperty::Map(pkTex, iSource, eClampMode,
                eFilterMode);
        }
    

        pkBitMap->DeleteThis();
        if (!pkMap)
            return(W3D_STAT_NO_MEMORY);

        return (W3D_STAT_OK);
    }
    else
    {
        return(W3D_STAT_FAILED);
    }

}

// Define the indices for the max cube map
#define MAX_CUBE_UP     0
#define MAX_CUBE_DN     1
#define MAX_CUBE_LF     2
#define MAX_CUBE_RT     3
#define MAX_CUBE_FR     4
#define MAX_CUBE_BK     5

// Determine the relationship between max cube maps and 
// Gamebryo cube maps.
#define CUBE_X_POS      MAX_CUBE_RT 
#define CUBE_X_NEG      MAX_CUBE_LF 

#define CUBE_Y_POS      MAX_CUBE_BK
#define CUBE_Y_NEG      MAX_CUBE_FR

#define CUBE_Z_POS      MAX_CUBE_UP
#define CUBE_Z_NEG      MAX_CUBE_DN

//---------------------------------------------------------------------------
int NiMAXTextureConverter::ConvertReflectionMapTexture(Texmap* pkTm, 
    NiTexturingProperty::Map*& pkMap, NiFlipController*& pkFlipper, 
    NiTexture::FormatPrefs& kPrefs, 
    unsigned int& uiFlags, unsigned int& uiWidth, 
    unsigned int& uiHeight)
{

    ACubic* pkCubicMap = (ACubic*) pkTm;
    NiTArray<NiString>* pkFilenames = NULL;  
    bool bExternalImages = ms_bSaveTexturesSeparately; 
    bool bOriginalImages = ms_bUseOrigExt;
    bool bOriginalImagesVRAM = ms_bUseOrigExtVRAM;
    unsigned int uiSizeDivideBy = 1;
    NiPixelFormat kFormat = NiPixelFormat::RGB;
    // filter mode
    NiTexturingProperty::FilterMode eFilterMode = 
        eFilterMode = NiTexturingProperty::FILTER_TRILERP;

    bool bAlteredByGlobals = ComputeDefaultPixelLayout(pkTm, kPrefs, uiSizeDivideBy, 
        pkFilenames, bExternalImages, bOriginalImages, bOriginalImagesVRAM,
        eFilterMode, kFormat, true);

    NiMAXCustAttribConverter kAttribConvert(m_kAnimStart, m_kAnimEnd);
    bool bAlteredByAttribs = kAttribConvert.ConvertTexmap(pkTm, kPrefs, uiSizeDivideBy, 
        pkFilenames, bExternalImages, bOriginalImages, bOriginalImagesVRAM,
        eFilterMode, kFormat, true);

    // Cube maps should never be palettized unless all the cube map faces are
    // palettized at the same time, since they all need to share the same palette.
    // Therefore, if the requested format is palettized, disable it.
    if (kFormat.GetPalettized())
    {
        // Replacement will be in the original texture format.
        // If that's palettized, then the cube map will fail to load
        // on platforms that support palettized textures and cube maps
        kFormat = NiPixelFormat::RGBA32;
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;

        NILOGWARNING("Attempting to create a palettized cube map!\n"
            "This is not valid; cube map will be not have its "
            "format converted.");
    }

    if (NiMAXConverter::GetViewerRun())
    {
        bExternalImages = false;
        bOriginalImages = false;
    }

    IParamBlock2* plock = pkCubicMap->GetParamBlock(0);
    if (plock)
    {

        TCHAR * pcCubeMaps[6];
        NiPixelDataPtr aspCubeMapPixelData[6];
        NiString astrCubeMapFilenames[6];
        
        int iSource =   plock->GetInt(acubic_source, 0);
        int iSize =     plock->GetInt(acubic_size, 0);
        float fBlur =     plock->GetFloat(acubic_blur, 0);
        float fBlurOffset = plock->GetFloat(acubic_bluroffset, 0);
        float fNear =     plock->GetFloat(acubic_near, 0);
        float fFar =      plock->GetFloat(acubic_far, 0);
        int iUseAtmospheric = plock->GetInt(acubic_useatmospheric, 0);
        int iApplyBlur = plock->GetInt(acubic_applyblur, 0);
        int iFrameType = plock->GetInt(acubic_frametype, 0);
        int iNthFrame = plock->GetInt(acubic_nthframe, 0);

        TCHAR * up = plock->GetStr(acubic_bitmap_names, 0, 0); 
        TCHAR * down = plock->GetStr(acubic_bitmap_names, 0, 1); 
        TCHAR * left = plock->GetStr(acubic_bitmap_names, 0, 2); 
        TCHAR * right = plock->GetStr(acubic_bitmap_names, 0, 3); 
        TCHAR * front = plock->GetStr(acubic_bitmap_names, 0, 4); 
        TCHAR * back = plock->GetStr(acubic_bitmap_names, 0, 5); 
    
        pcCubeMaps[0] = up;
        pcCubeMaps[1] = down;
        pcCubeMaps[2] = left;
        pcCubeMaps[3] = right;
        pcCubeMaps[4] = front;
        pcCubeMaps[5] = back;

        if (iSource != 1)
        {
            NILOGWARNING("Attempting to sample a reflection map.\n"
                "Max will not properly sample this type. Try using "
                "the \"From File\" option instead\n");

            return ConvertSampledTexture(pkTm, pkMap, pkFlipper, 
                kPrefs, uiFlags, uiWidth, uiHeight);
        }

        NiPixelFormat kUnifiedFormat;
        unsigned int uiUnifiedWidth = 0;
        unsigned int uiUnifiedHeight = 0;
        NiImageConverter* pkImageConverter = NiImageConverter::GetImageConverter();

        for (unsigned int ui = 0; ui < 6; ui++)
        {
            uiWidth = 256;
            uiHeight = 256;

            BitmapInfo kInfo;
            kInfo.SetType(BMM_TRUE_32);
            kInfo.SetFlags(MAP_HAS_ALPHA);
            kInfo.SetCustomFlag(0);
            kInfo.SetWidth(uiWidth);
            kInfo.SetHeight(uiHeight);
            BMMRES kRes = TheManager->GetImageInfo(&kInfo, pcCubeMaps[ui]);
            
            if (kRes != BMMRES_SUCCESS)
                return(W3D_STAT_FAILED);

            const char* pcMapName = pcCubeMaps[ui];
            NiTexture* pkTex;
            Bitmap* pkBitMap = NULL;

            const char* pcFilePath = NULL;
            if (BMMGetFullFilename(&kInfo) == TRUE)
            {
                pcFilePath = kInfo.Name();
            }

            int iStatus = GetTexture(pkBitMap, kInfo, pcFilePath, pcMapName,  
                pkTex, kPrefs, kFormat, uiSizeDivideBy, pkFilenames, 
                bExternalImages, bOriginalImagesVRAM, bOriginalImages, 
                true, false);

            NiTexturePtr spTex = pkTex; //Let everything clean up once we're done

            if (iStatus != W3D_STAT_OK)
                return(iStatus);
            
            if (pkTex != NULL && !bExternalImages && 
                NiIsKindOf(NiSourceTexture, pkTex))
            {   // External texture version
                aspCubeMapPixelData[ui] = 
                    ((NiSourceTexture*)pkTex)->GetSourcePixelData();
                assert(aspCubeMapPixelData[ui] != NULL);
                astrCubeMapFilenames[ui] = 
                    ((NiSourceTexture*)pkTex)->GetFilename();
                assert(astrCubeMapFilenames[ui] != NULL);
            }
            else if(pkTex != NULL && bExternalImages && NiIsKindOf(NiSourceTexture, pkTex))
            {   //Internal texture version
                astrCubeMapFilenames[ui] = ((NiSourceTexture*)pkTex)->GetFilename();
                assert(astrCubeMapFilenames[ui] != NULL);
            }
            else
            {
                return (W3D_STAT_FAILED);
            }

            // Make sure that the images all match width/height/pixel format
            // Otherwise fail the export.
            if (ui == 0)
            {
                bool bMipmap;
                if (!pkImageConverter->ReadImageFileInfo(pcFilePath, 
                    kUnifiedFormat, bMipmap, uiUnifiedWidth, 
                    uiUnifiedHeight))
                {
                    if (aspCubeMapPixelData[ui] == NULL)
                    {
                        NiString strMessage = "Cannot export the Reflection Map texture \"";
                        strMessage += pcFilePath;
                        strMessage += "\"";
                        NILOGWARNING((const char*)strMessage);
                
                        return (W3D_STAT_FAILED);
                    }
                    else
                    {
                        kUnifiedFormat = aspCubeMapPixelData[ui]->GetPixelFormat();
                        uiUnifiedWidth = aspCubeMapPixelData[ui]->GetWidth();
                        uiUnifiedHeight = aspCubeMapPixelData[ui]->GetHeight();
                    }
                }
                
            }
            else
            {
                NiPixelFormat kThisFormat;
                unsigned int uiThisWidth, uiThisHeight;
                bool bMipmap;
                if (!pkImageConverter->ReadImageFileInfo(pcFilePath, 
                    kThisFormat, bMipmap, uiThisWidth, 
                    uiThisHeight))
                {
                    if (aspCubeMapPixelData[ui] == NULL)
                    {
                        NiString strMessage = "Cannot export the Reflection Map texture \"";
                        strMessage += pcFilePath;
                        strMessage += "\"";
                        NILOGWARNING((const char*)strMessage);
                
                        return (W3D_STAT_FAILED);
                    }
                    else
                    {
                        kThisFormat = aspCubeMapPixelData[ui]->GetPixelFormat();
                        uiThisWidth = aspCubeMapPixelData[ui]->GetWidth();
                        uiThisHeight = aspCubeMapPixelData[ui]->GetHeight();
                    }
                }

                NiString strMessage = "Cannot export the Reflection Map texture \"";
                strMessage += pcFilePath;
                strMessage += "\" because\n";
                
                if (kThisFormat != kUnifiedFormat)
                {
                    strMessage += "the pixel format doesn't match the other maps in the cube map.";
                    NILOGWARNING((const char*)strMessage);
                    return (W3D_STAT_FAILED);
                }

                if (uiThisWidth != uiUnifiedWidth)
                {
                    strMessage += "the width doesn't match the other maps in the cube map.";
                    NILOGWARNING((const char*)strMessage);
                    return (W3D_STAT_FAILED);
                }

                if (uiThisHeight != uiUnifiedHeight)
                {
                    strMessage += "the height doesn't match the other maps in the cube map.";
                    NILOGWARNING((const char*)strMessage);
                    return (W3D_STAT_FAILED);
                }
            }
        }

        NiSourceCubeMap* pkSrcCubeMap = NULL;

        // For both image types, in order to convert into DX space, we must 
        // change the order in which we pass in the images. Instead of XXYYZZ, 
        // the format will be XXZZYY We will later have to pair this with a 
        // projective texture transform.
        if (bExternalImages)
        {
            NiString kKeyString(astrCubeMapFilenames[CUBE_X_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_X_NEG]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Z_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Z_NEG]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Y_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Y_NEG]);

            void *pvUnused = 0;
            pkSrcCubeMap = ms_kCubeHTab.NameRetrieve((const char*) kKeyString, 
                pvUnused);
            if (!pkSrcCubeMap)
            {
                pkSrcCubeMap = NiSourceCubeMap::Create(
                    astrCubeMapFilenames[CUBE_X_POS], 
                    astrCubeMapFilenames[CUBE_X_NEG], 
                    astrCubeMapFilenames[CUBE_Z_POS],
                    astrCubeMapFilenames[CUBE_Z_NEG], 
                    astrCubeMapFilenames[CUBE_Y_POS], 
                    astrCubeMapFilenames[CUBE_Y_NEG], 
                    NULL);
                ms_kCubeHTab.NameInsert((const char*) kKeyString, pvUnused, 
                    pkSrcCubeMap);
            }
        }
        else
        {
            NiString kKeyString(astrCubeMapFilenames[CUBE_X_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_X_NEG]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Z_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Z_NEG]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Y_POS]);
            kKeyString.Concatenate(astrCubeMapFilenames[CUBE_Y_NEG]);

            void *pvUnused = 0;
            pkSrcCubeMap = ms_kCubeHTab.NameRetrieve((const char*)kKeyString, 
                pvUnused);
            if (!pkSrcCubeMap)
            {
                pkSrcCubeMap = NiSourceCubeMap::Create(
                    aspCubeMapPixelData[CUBE_X_POS], 
                    aspCubeMapPixelData[CUBE_X_NEG], 
                    aspCubeMapPixelData[CUBE_Z_POS],
                    aspCubeMapPixelData[CUBE_Z_NEG],
                    aspCubeMapPixelData[CUBE_Y_POS], 
                    aspCubeMapPixelData[CUBE_Y_NEG],
                    NULL);
                ms_kCubeHTab.NameInsert((const char*) kKeyString, pvUnused,
                    pkSrcCubeMap);
            }
        }

        if (pkSrcCubeMap != NULL)
        {
            pkMap = new NiTexturingProperty::Map;
            pkMap->SetTexture(pkSrcCubeMap);
            NiTextureEffect::CoordGenType eCoordGenMethod;

            // We have to know how to set up the texture effect later...
            if (iUseAtmospheric == FALSE)
                eCoordGenMethod = NiTextureEffect::DIFFUSE_CUBE_MAP;
            else
                eCoordGenMethod = NiTextureEffect::SPECULAR_CUBE_MAP;

            NiIntegerExtraData* pkCoordGenED = 
                new NiIntegerExtraData((int) eCoordGenMethod); 
            pkCoordGenED->SetName(NI_TEXTURE_COORD_GEN_KEY);
            pkSrcCubeMap->AddExtraData("TextureCoordGen", pkCoordGenED);
            pkSrcCubeMap->SetCurrentCubeFace(NiSourceCubeMap::FACE_POS_X);
            return(W3D_STAT_OK);
        }
        else
        {
            return(W3D_STAT_FAILED);
        }
    }
    else
    {
        return(W3D_STAT_FAILED);
    }
}
//---------------------------------------------------------------------------
void NiMAXTextureConverter::Init()
{
    CHECK_MEMORY();
    assert(ms_kTexHTab.GetNumHashed() == 0);
    assert(ms_kCubeHTab.GetNumHashed() == 0);

    NiDevImageQuantizer* pkCompress = NiDevImageQuantizer::Create();
    assert(pkCompress);

    if (pkCompress)
    {
        NiOutputDebugString("Runtime-compressor created\n");
        NiImageConverter::SetImageConverter(pkCompress);
        ms_bDevImageQuantizerFound = true;
    }
    else
    {
        NILOGERROR("Cannot create runtime compressor\n");
        NiImageConverter::SetImageConverter(new NiDevImageConverter);
        ms_bDevImageQuantizerFound = false;
    }

    // Begin accumulating a list of files that didn't load,
    // and don't put up load errors in the meantime.
    TheManager->BeginSavingLoadErrorFiles();  
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXTextureConverter::Shutdown()
{

    CHECK_MEMORY();
    // Get list of names of files not found
    NameTab& kFileList = TheManager->GetLoadErrorFileList();
    if (kFileList.Count() > 0)
    {
        char* pcFileList = new char[kFileList.Count() * MAX_PATH];
        pcFileList[0] = 0;
        for (int i = 0; i< kFileList.Count(); i++)
        {
            strcat(pcFileList, (char *)kFileList[i]);
            strcat(pcFileList, "\n");
        }
        MessageBox(GetActiveWindow(), pcFileList, "Missing Map Files", 
            MB_OK | MB_ICONEXCLAMATION);
        delete[] pcFileList;
    }

    TheManager->EndSavingLoadErrorFiles();  
    CHECK_MEMORY();

    ms_kTexHTab.Reset();
    ms_kCubeHTab.Reset();
    ms_bSaveTexturesSeparately = true;
}
//---------------------------------------------------------------------------
void NiMAXTextureConverter::SetPerTextureOverride(bool override)
{
    ms_bPerTextureOverride = override;
}
//---------------------------------------------------------------------------
bool NiMAXTextureConverter::GetPerTextureOverride()
{
    return ms_bPerTextureOverride;
}
//---------------------------------------------------------------------------

void NiMAXTextureConverter::SetLocalPixelLayout(NiTexture::FormatPrefs::PixelLayout ePixelLayout)
{
    ms_eLocalPixelLayout = ePixelLayout;
}
//---------------------------------------------------------------------------

NiTexture::FormatPrefs::PixelLayout NiMAXTextureConverter::GetLocalPixelLayout()
{
    return ms_eLocalPixelLayout;
}
//---------------------------------------------------------------------------
bool NiMAXTextureConverter::FormatSupportsAlpha(NiPixelFormat eFormat)
{
    switch(eFormat.GetFormat())
    {
        case NiPixelFormat::RGBA:
        case NiPixelFormat::PALALPHA:
        case NiPixelFormat::COMPRESS1:
        case NiPixelFormat::COMPRESS3:
        case NiPixelFormat::COMPRESS5:
            return true;
        default:
        case NiPixelFormat::RGB:
        case NiPixelFormat::PAL:
        case NiPixelFormat::RGB24NONINTERLEAVED:
        case NiPixelFormat::BUMP:
        case NiPixelFormat::BUMPLUMA:
            return false;
    }
}
//---------------------------------------------------------------------------
bool NiMAXTextureConverter::ComputeDefaultPixelLayout(Texmap* pkTm, 
        NiTexture::FormatPrefs& kPrefs, unsigned int& uiSizeDivideBy, 
        NiTArray<NiString>*& pkFilenames, 
        bool& bExternalImages, bool& bOriginalImages, bool& bOriginalImagesVRAM,
        NiTexturingProperty::FilterMode& eFilterMode, 
        NiPixelFormat& ePixelFormat, bool bImageHasAlpha)
{
    if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
        return false;

    NiTexture::FormatPrefs::PixelLayout eLocalPixLayout = GetLocalPixelLayout();
    NiTexture::FormatPrefs::PixelLayout eGlobalPixLayout = GetPixelLayout();

    NiTexture::FormatPrefs::PixelLayout eSelectedLayout;
    if (GetPerTextureOverride())
        eSelectedLayout = eGlobalPixLayout;
    else
        eSelectedLayout = eLocalPixLayout;

    kPrefs.m_ePixelLayout = eSelectedLayout;
    if (eSelectedLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        return false;
    }
    else if (eSelectedLayout == NiTexture::FormatPrefs::PALETTIZED_8)
    {
        if (bImageHasAlpha)
            ePixelFormat = NiPixelFormat::PALA8;
        else
            ePixelFormat = NiPixelFormat::PAL8;
        return true;
    }
    else if (eSelectedLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        if (bImageHasAlpha)
            ePixelFormat = NiPixelFormat::RGBA16;
        else
            ePixelFormat = NiPixelFormat::RGBA16;
        return true;
    }
    else if (eSelectedLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
    {
        if (bImageHasAlpha)
            ePixelFormat = NiPixelFormat::RGB24;
        else
            ePixelFormat = NiPixelFormat::RGBA32;
        return  true;
    }
    else if (eSelectedLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (bImageHasAlpha)
            ePixelFormat = NiPixelFormat::COMPRESS1;
        else
            ePixelFormat = NiPixelFormat::COMPRESS1;
        return  true;
    }
    else if (eSelectedLayout == NiTexture::FormatPrefs::PALETTIZED_4)
    {
        if (bImageHasAlpha)
            ePixelFormat = NiPixelFormat::PALA4;
        else
            ePixelFormat = NiPixelFormat::PAL4;
        return  true;
    }
    
    return false;
}
