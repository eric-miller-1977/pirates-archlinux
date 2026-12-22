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

#include "NiCommand.h"

#include <conio.h>
#include <iostream>

#include "NiMain.h"
#include "NiDevImageConverter.h"
#include "NiPNGReader.h"
#include "Png.h"

//---------------------------------------------------------------------------
static void MatchPalUserErrorCB(png_structp png_ptr, png_const_charp error_msg)
{
    return;
}

//---------------------------------------------------------------------------
static void MatchPalUserWarningCB(png_structp png_ptr,
    png_const_charp warning_msg)
{
    return;
}

//---------------------------------------------------------------------------
void MatchPalFlushCB(png_structp png_ptr, png_bytep data, png_uint_32 length)
{
    return;
}

//---------------------------------------------------------------------------
void MatchPalWriteCB(png_structp png_ptr, png_bytep data, png_uint_32 length)
{
    void* pvWriteIO = png_get_io_ptr(png_ptr);

    NiFile* pkFile = (NiFile*) pvWriteIO;

    pkFile->Write(data, length);
}

//---------------------------------------------------------------------------
void ShowUsage()
{
    std::cerr <<
        "Usage: " << std::endl <<
        "NiMatchPal -in <srcfile> -pal <palfile> -out <dstfile>" <<
        std::endl <<
        "where:" <<
        std::endl <<
        "     <srcfile> - a 32-bit file to be converted to 8-bit." <<
        std::endl <<
        "     <palfile> - an 8-bit file that contains the palette to match." <<
        std::endl <<
        "     <dstfile> - the name of the 8-bit output file." <<
        std::endl <<
        "NOTE: Only PNG output supported at this time." <<
        std::endl;
}

//---------------------------------------------------------------------------
unsigned char FindBestEntry(NiPalette* pkPal, unsigned char ucR,
    unsigned char ucG, unsigned char ucB, unsigned char ucA)
{
    NiPalette::PaletteEntry* pkEntries = pkPal->GetEntries();
    int iLowest = 10000;
    unsigned char ucIndex = 0;

    for (int i = 0; i < 256; i++)
    {
        int iRDiff = pkEntries[i].m_ucRed - ucR;
        int iGDiff = pkEntries[i].m_ucGreen - ucG;
        int iBDiff = pkEntries[i].m_ucBlue - ucB;
        int iADiff = pkEntries[i].m_ucAlpha - ucA;

        if (iRDiff < 0)
            iRDiff = -iRDiff;

        if (iGDiff < 0)
            iGDiff = -iGDiff;

        if (iBDiff < 0)
            iBDiff = -iBDiff;

        if (iADiff < 0)
            iADiff = -iADiff;

        int iCurrCost = iRDiff + iGDiff + iBDiff + iADiff;

        if (iCurrCost < iLowest)
        {
            iLowest = iCurrCost;
            ucIndex = (unsigned char)i;
        }

        if (iCurrCost == 0)
            break;
    }

    return ucIndex;
}
//---------------------------------------------------------------------------
bool WritePNG(const char* pcName, unsigned char* pucNewPix, NiPalette* pkPal, 
    int iWidth, int iHeight)
{
    NiFile kIst(pcName, NiFile::OpenMode::WRITE_ONLY);

    png_structp pPng = NULL;
    png_infop pInfo = NULL;
    png_colorp palette = NULL;

    int iDummy;
    pPng = png_create_write_struct(PNG_LIBPNG_VER_STRING, &iDummy,
        MatchPalUserErrorCB, MatchPalUserWarningCB);

    if (pPng == NULL)
        return false;

    pInfo = png_create_info_struct(pPng);

    if (pInfo == NULL)
    {
        png_destroy_read_struct(&pPng, NULL, NULL);
        return false;
    }

    if (setjmp(png_jmpbuf((pPng))))
    {
        png_destroy_read_struct(&pPng, &pInfo, (png_infopp) NULL);
        return false;
    }

    png_set_write_fn(pPng, (void *) &kIst, (png_rw_ptr) MatchPalWriteCB,
        (png_flush_ptr) MatchPalFlushCB);

    int iBitDepth = 8;
    png_set_IHDR(pPng, pInfo, iWidth, iHeight, iBitDepth,
       PNG_COLOR_TYPE_PALETTE, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE,
       PNG_FILTER_TYPE_BASE);

    palette = (png_colorp) png_malloc(pPng, PNG_MAX_PALETTE_LENGTH *
        sizeof(png_color));
    
    // copy into palette
    NiPalette::PaletteEntry* pkEntries = pkPal->GetEntries();
    int i = 0;
    for (; i < 256; i++)
    {
        palette[i].red = pkEntries[i].m_ucRed;
        palette[i].green = pkEntries[i].m_ucGreen;
        palette[i].blue = pkEntries[i].m_ucBlue;
    }
    png_set_PLTE(pPng, pInfo, palette, PNG_MAX_PALETTE_LENGTH);
    
    // Add the alpha in
    png_bytep trans = new unsigned char[256];
    int num_trans = 256;
    png_color_16p trans_values;
    for (i = 0; i < 256; i++)
    {
        trans[i] = pkEntries[i].m_ucAlpha;
    }
    png_set_tRNS(pPng, pInfo, trans, num_trans, trans_values);
    
    // Set the gama - just a guess.
    png_set_gAMA(pPng, pInfo, 0.45454f);
    
    png_bytep* row_pointers;
    row_pointers = new png_bytep[iHeight];
    for (int k = 0; k < iHeight; k++)
    {
        row_pointers[k] = pucNewPix + k * iWidth;
    }
    png_set_rows(pPng, pInfo, row_pointers);
    
    png_write_png(pPng, pInfo, NULL, NULL);
    
    png_free(pPng, palette);
    palette = NULL;
    
    png_free(pPng, trans);
    trans = NULL;
    /* clean up after the write, and free any memory allocated */
    png_destroy_write_struct(&pPng, &pInfo);
    
    return true;
}

//---------------------------------------------------------------------------
int Run(NiCommand* pkCommand)
{
    // The rund down:
    // Read in 1st file using readers
    // Ensure that it is 32 bit.
    // Read in 2nd file using readers
    // Ensure that it is palettized.
    // 
    // Make WxH palettized pixel data
    // Copy 2nd file palette
    //
    // For each pixel in 1st file, map to a palette entry and store
    // entry into location of new file.
    //
    // Finally, save Pixel Data out as PNG format 8-bit palettized with alpha.

    char acErrMsg[_MAX_PATH + 80];
    NiDevImageConverter* pkDevConverter = NULL;
    NiPixelData* pk32BitPixels = NULL;
    NiPixelData* pkPalPixels = NULL;
    NiPixelData* pkNewPixels = NULL;
    NiPixelData* pkRGBAPixels = NULL;
    NiPixelData* pkPalettizePixels = NULL;
    NiPixelFormat kDesiredFmt = NiPixelFormat::PALA8;
    int uiBits = 8;
    NiPixelFormat::Format k32BitFmt;
    NiPixelFormat::Format kPalFmt;
    int i32NumBits = 0;
    int iPalBits = 0;
    unsigned char* puc32Pix = NULL;
    unsigned char* pucNewPix = NULL;
    NiPalette* pkPal = NULL;
    int iImageSize,i;
    bool bResult;
    
    if (pkCommand->Boolean("?") || pkCommand->Boolean("help"))
    {
        ShowUsage();
        return 0;
    }

     //  Grab the in and out files.
    char acInFile[_MAX_PATH];
    char acOutFile[_MAX_PATH];
    char acPalFile[_MAX_PATH];

    if (pkCommand->String("in", acInFile) == 0)
    {
        ShowUsage();
        return -1;
    }
    
    if (pkCommand->String("pal", acPalFile) == 0)
    {
        ShowUsage();
        return -1;
    }
    
    if (pkCommand->String("out", acOutFile) == 0)
    {
        ShowUsage();
        return -1;
    }
    
    // Now we are ready to go...
    NiSourceTexture::SetUsePreloading(true);
    pkDevConverter = new NiDevImageConverter;
    assert(pkDevConverter != NULL);
    
    // 1. Create the converter
    NiImageConverter::SetImageConverter(pkDevConverter);
    pkDevConverter->AddReader(new NiPNGReader);
    
    // Load the 32-bit image that will get converted
    pk32BitPixels = pkDevConverter->ReadImageFile(acInFile, NULL);
    if (pk32BitPixels == NULL)
    {
        sprintf(acErrMsg, "Could not open file %s.", acInFile);
        goto CONVERSION_ERROR;
    }

    k32BitFmt = pk32BitPixels->GetPixelFormat().GetFormat();
    i32NumBits = pk32BitPixels->GetPixelFormat().GetBitsPerPixel();
    if (k32BitFmt != NiPixelFormat::RGBA || i32NumBits != 32)
    {
        sprintf(acErrMsg, "%s is not a 32-bit RGBA image.", acInFile);
        goto CONVERSION_ERROR;
    }

    // Load the 8-bit image whose palette we'll use.
    pkPalPixels = pkDevConverter->ReadImageFile(acPalFile, NULL);
    if (pkPalPixels == NULL)
    {
        sprintf(acErrMsg, "Could not open file %s.", acPalFile);
        goto CONVERSION_ERROR;
    }

    kPalFmt = pkPalPixels->GetPixelFormat().GetFormat();
    iPalBits = pkPalPixels->GetPixelFormat().GetBitsPerPixel();
    if (kPalFmt != NiPixelFormat::PALALPHA || iPalBits != 8)
    {
        sprintf(acErrMsg, "%s is not an 8-bit PALALPHA image.", acPalFile);
        goto CONVERSION_ERROR;
    }

    // Create the new 8-bit pal pixel data.
    pkNewPixels = new NiPixelData(pk32BitPixels->GetWidth(),
        pk32BitPixels->GetHeight(), kDesiredFmt,
        pk32BitPixels->GetNumMipmapLevels());

    // Grab the palette from the 8bit image.
    // Grab the pixels from the 32bit image.
    // For each pixel, find closest palette entry
    // and set the value in the new pixel data.

    puc32Pix = pk32BitPixels->GetPixels();
    pkPal = pkPalPixels->GetPalette();
    pkNewPixels->SetPalette(pkPal);
    pucNewPix = pkNewPixels->GetPixels();

    iImageSize = pk32BitPixels->GetWidth() * pk32BitPixels->GetHeight();
    for (i = 0; i < iImageSize; i++)
    {
        // puc32Pix
        unsigned char r,g,b,a;
        r = *puc32Pix++;
        g = *puc32Pix++;
        b = *puc32Pix++;
        a = *puc32Pix++;

        unsigned char ucEntry = FindBestEntry(pkPal, r, g, b, a);

        *pucNewPix++ = ucEntry;
    }

    // Get the beginning again.
    pucNewPix = pkNewPixels->GetPixels();

    // Save PNG File.    
    bResult = WritePNG(acOutFile, pucNewPix, pkPal, pk32BitPixels->GetWidth(),
        pk32BitPixels->GetHeight());

    std::cerr << "Done" << std::endl;

    return 0;

CONVERSION_ERROR:
    std::cerr << "Error: " << acErrMsg << std::endl;

    delete[] pk32BitPixels;
    delete[] pkRGBAPixels;
    delete[] pkPalettizePixels;
    return -1;
}

//---------------------------------------------------------------------------
int main(int argc, char *argv[])
{
    NiInit();
    NiCommand kCommand(argc, argv);
    int iStatus = Run(&kCommand);
    NiShutdown();
    return iStatus;
}