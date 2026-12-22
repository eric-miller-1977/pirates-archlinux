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

#include <NiCommand.h>

#include <conio.h>
#include <iostream>

#include "NiMain.h"
#include "NiDevImageQuantizer.h"

//---------------------------------------------------------------------------
void ShowUsage()
{
    std::cerr << 
        "Usage:" << std::endl <<
        "tgaquant [-noscale] [-4bit] -in <srcfile> -out <dstfile>" << std::endl <<
        "    -4bit:" << std::endl <<
        "        Create 4-bit image. (Default is 8-bit.)" << std::endl <<
        "    -noscale:" << std::endl <<
        "        Do not scale alpha by 128/255." << std::endl <<
        "    -in (required):" << std::endl <<
        "        input tga file." << std::endl <<
        "    -out (required):" << std::endl <<
        "        output tga file." << std::endl;
}

//---------------------------------------------------------------------------
#define PackPixel(val, kBits, cComp) \
    (((((unsigned long)val)>> kBits. m_uc##cComp##Q) \
    << kBits. m_uc##cComp##S) & kBits. m_ui##cComp##M)
class PixelBits
{
public:
    PixelBits() {/* */};
    PixelBits(const NiPixelFormat& kFmt);
    unsigned int m_uiRM, m_uiGM, m_uiBM, m_uiAM;
    unsigned char m_ucRS, m_ucGS, m_ucBS, m_ucAS;
    unsigned char m_ucRQ, m_ucGQ, m_ucBQ, m_ucAQ;
};
inline PixelBits::PixelBits(const NiPixelFormat& kFmt)
{
    m_uiRM = kFmt.GetMask(NiPixelFormat::RED);
    m_ucRS = kFmt.GetShift(NiPixelFormat::RED);
    m_ucRQ = 8 - kFmt.GetBits(NiPixelFormat::RED);
    m_uiGM = kFmt.GetMask(NiPixelFormat::GREEN);
    m_ucGS = kFmt.GetShift(NiPixelFormat::GREEN);
    m_ucGQ = 8 - kFmt.GetBits(NiPixelFormat::GREEN);
    m_uiBM = kFmt.GetMask(NiPixelFormat::BLUE);
    m_ucBS = kFmt.GetShift(NiPixelFormat::BLUE);
    m_ucBQ = 8 - kFmt.GetBits(NiPixelFormat::BLUE);
    m_uiAM = kFmt.GetMask(NiPixelFormat::ALPHA);
    m_ucAS = kFmt.GetShift(NiPixelFormat::ALPHA);
    m_ucAQ = 8 - kFmt.GetBits(NiPixelFormat::ALPHA);
}

//---------------------------------------------------------------------------
int WriteTGA(FILE* pkFile, NiPixelData* pkPixelData, bool bScaleAlpha)
{
    // This Targe writer is limited.
    // It works only with Palettized images.

    unsigned char ucIDLength;
    unsigned char ucCoMapType;
    unsigned char ucImgType;
    unsigned short usMinPalIndex;
    unsigned short usPalLength;
    unsigned char ucCoSize; 
    unsigned short usXOrigin;
    unsigned short usYOrigin;
    unsigned short usWidth;
    unsigned short usHeight;
    unsigned char ucPixelSize;
    unsigned char ucAttBits;
    unsigned char *pucColMap; 
    unsigned char *pucLoc;
    unsigned short us;
    long l;
    unsigned short usCoBytes;
    unsigned int uiBitsPerPixel = 
        pkPixelData->GetPixelFormat().GetBitsPerPixel();

    NiPixelFormat eFmt = pkPixelData->GetPixelFormat().GetFormat();


    ucIDLength = 0;
    ucCoMapType = 1; // This is a color mapped image
    ucImgType = 1; // Always 1 for uncompressed color-mapped image
    usMinPalIndex = 0; // Color map first entry index

    if (eFmt == NiPixelFormat::RGB || eFmt == NiPixelFormat::RGBA)
    {
        ucCoSize = uiBitsPerPixel;
    }
    else if (eFmt == NiPixelFormat::PAL)
    {
        ucCoSize = 24;
    }
    else
    {
        assert(eFmt == NiPixelFormat::PALALPHA);
        ucCoSize = 32; // Assume 8 bits per channel
    }

    usXOrigin = 0;
    usYOrigin = 0;
    usWidth = pkPixelData->GetWidth();
    usHeight = pkPixelData->GetHeight();

    switch( uiBitsPerPixel )
    {
        case 32:
            // Assume not a palettized image after all
            ucPixelSize = 32;
            usPalLength = 0;
            ucCoMapType = 0;
            ucImgType = 2;
            ucCoSize = 0;
            break;
        case 4:
            ucPixelSize = 4;
            usPalLength = 16;
            break;
        case 8:
        default:
            ucPixelSize = 8;
            usPalLength = 256;
            break;
    }

    
    ucAttBits = 8; // ? 

    fwrite(&ucIDLength, 1, sizeof(unsigned char), pkFile);
    fwrite(&ucCoMapType, 1, sizeof(unsigned char), pkFile);
    fwrite(&ucImgType, 1, sizeof(unsigned char), pkFile);
    fwrite(&usMinPalIndex, 1, sizeof(unsigned short), pkFile);
    fwrite(&usPalLength, 1, sizeof(unsigned short), pkFile);
    fwrite(&ucCoSize, 1, sizeof(unsigned char), pkFile);     
    fwrite(&usXOrigin, 1, sizeof(unsigned short), pkFile);
    fwrite(&usYOrigin, 1, sizeof(unsigned short), pkFile);
    fwrite(&usWidth, 1, sizeof(unsigned short), pkFile);
    fwrite(&usHeight, 1, sizeof(unsigned short), pkFile);
    fwrite(&ucPixelSize, 1, sizeof(unsigned char), pkFile);
    fwrite(&ucAttBits, 1, sizeof(unsigned char), pkFile);

    if (ucCoSize)
    {
        // Palettized Image

        usCoBytes = ucCoSize >> 3;

        // 4-Bit issue => usCoBytes == 0
    
        pucColMap = (unsigned char*)(malloc(sizeof(unsigned char) *
            usCoBytes * usPalLength)); 
        memset(pucColMap,0,sizeof(unsigned char) * usCoBytes * usPalLength);
        pucLoc = pucColMap;
        NiPalette::PaletteEntry* pkEntry = 
            pkPixelData->GetPalette()->GetEntries();

        if (usCoBytes == 3)
        {
            for (us=0; us<usPalLength; us++)
            {
                // b,g,r,a
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucBlue);
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucGreen);
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucRed);
            }
        }
        else
        {
            assert(usCoBytes == 4);

            for (us=0; us<usPalLength; us++)
            {
                // b,g,r,a
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucBlue);
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucGreen);
                *(pucLoc)++ = (unsigned char)(pkEntry[us].m_ucRed);
                unsigned char ucAlpha = pkEntry[us].m_ucAlpha;
                if (bScaleAlpha)
                {
                    ucAlpha = (unsigned char) (ucAlpha * 128.0f / 255.0f);
                }
                *(pucLoc)++ = ucAlpha;
            }
        }

        fwrite(pucColMap, usPalLength, usCoBytes * sizeof(unsigned char),
            pkFile);
    }

    // create the w*h image index the palette

    // Save Image in reverse
    l = usHeight -1;
    unsigned char* pucPixels = pkPixelData->GetPixels( 0 );

    if (uiBitsPerPixel == 32)
    {
        do
        {
            int w = 0;

            do
            {
                unsigned int uiPixel[2];

                unsigned char* pkPixelLoc =
                    pucPixels + l * (usWidth << 2) + w;
                unsigned char ucR = *(pkPixelLoc + 2);
                unsigned char ucG = *(pkPixelLoc + 1);
                unsigned char ucB = *(pkPixelLoc + 0);
                unsigned char ucA = *(pkPixelLoc + 3);

                const NiPixelFormat& kSrcFmt = pkPixelData->GetPixelFormat();
                NiPixelFormat::Format eSrcFmt = kSrcFmt.GetFormat();
                PixelBits kSrcBits(kSrcFmt);


                uiPixel[1] = (unsigned int)(
                    PackPixel(ucR, kSrcBits, R) |
                    PackPixel(ucG, kSrcBits, G) |
                    PackPixel(ucB, kSrcBits, B) |
                    PackPixel(ucA, kSrcBits, A));
                
                // Now for the other pixel
                w += 4;
                pkPixelLoc = pucPixels + l * (usWidth << 2) + w;

                ucR = *(pkPixelLoc + 2);
                ucG = *(pkPixelLoc + 1);
                ucB = *(pkPixelLoc + 0);
                ucA = *(pkPixelLoc + 3);
                uiPixel[0] = (unsigned int)(
                    PackPixel(ucR, kSrcBits, R) |
                    PackPixel(ucG, kSrcBits, G) |
                    PackPixel(ucB, kSrcBits, B) |
                    PackPixel(ucA, kSrcBits, A));

                fwrite(&uiPixel,sizeof(unsigned int), 2, pkFile);
  
                w += 4;
            } while (w < usWidth<<2);
            l--;
        } while (l >= 0);
    }
    else if (uiBitsPerPixel == 8)
    {
        do
        {
            fwrite(pucPixels + (l*usWidth), usWidth, 
                sizeof(unsigned char), pkFile);
            l--;
        } while (l >= 0);
    }
    else
    {
        // This must be 4 bit; the only other supported case.
        // We make sure we divid the width in half to reflect the 2 pixels 
        // per byte
        do
        {
            fwrite(pucPixels + (l*usWidth>>1), usWidth>>1,
                sizeof(unsigned char), pkFile);
            l--;
        } while (l >= 0);
    }

    return 1;
}

//---------------------------------------------------------------------------
int Run(NiCommand* pkCommand)
{
    char acErrMsg[80];
    FILE* pkFile = NULL;
    NiDevImageQuantizer* pkQuantConverter = NULL;
    NiPixelData* pkPixels = NULL;
    NiPixelData* pkRGBAPixels = NULL;
    NiPixelData* pkPalettizePixels = NULL;
    NiPixelFormat kDesiredFmt = NiPixelFormat::PALA8;
    int uiBits = 8;
    NiPixelData* pBlowUpPixels = NULL;

    if (pkCommand->Boolean("?") || pkCommand->Boolean("help"))
    {
        ShowUsage();
        return 0;
    }

     //  Grab the in and out files.
    char acInFile[_MAX_PATH];
    char acOutFile[_MAX_PATH];
    bool bScaleAlpha = true;
    
    if (pkCommand->String("in", acInFile) == 0 ||
        pkCommand->String("out", acOutFile) == 0)
    {
        ShowUsage();
        return -1;
    }

    if (pkCommand->Boolean("noscale"))
    {
        bScaleAlpha = false;
    }

    // Now we are ready to go...
    NiSourceTexture::SetUsePreloading(true);
    pkQuantConverter = NiDevImageQuantizer::Create();

    // Create the NiQuantConverter
    if (pkQuantConverter)
    {
        NiImageConverter::SetImageConverter(pkQuantConverter);

        if (pkCommand->Boolean("4bit"))
        {
            pkQuantConverter->SetNumberOfColorBits(uiBits = 4);
        }
    }
    else
    {
        strcpy(acErrMsg,"Could not create NiQuantConverter.");
        goto CONVERSION_ERROR;
    }
    
    // Load the Images Pixel Data
    pkPixels = pkQuantConverter->ReadImageFile(
        acInFile, NULL);

    if (pkPixels == NULL)
    {
        strcpy(acErrMsg,"Could not grab source pixel representation.");
        goto CONVERSION_ERROR;
    }

    // Convert image to RGBA32 format.
    // It may be possible to do conversion directly to PALA8
    // This will pick up the scenerios where we can not.
    if (pkQuantConverter->CanConvertPixelData(
        pkPixels->GetPixelFormat(), NiPixelFormat::RGBA32) == false)
    {
        strcpy(acErrMsg,"Could not convert image to intermediate format.");
        goto CONVERSION_ERROR;
    }

    pkRGBAPixels = new NiPixelData(
        pkPixels->GetWidth(), pkPixels->GetHeight(), NiPixelFormat::RGBA32,
        pkPixels->GetNumMipmapLevels());

    if (pkRGBAPixels == NULL)
    {
        strcpy(acErrMsg,"Couldn't allocate memory for intermediate pixels.");
        goto CONVERSION_ERROR;
    }

    if (pkQuantConverter->ConvertPixelDataFormat(
        *pkRGBAPixels, *pkPixels, -1) == false)
    {
        strcpy(acErrMsg,"Error converting image to intermediate format.");
        goto CONVERSION_ERROR;
    }

    //
    // Convert RGBA32 representation to PAL4, PALA4, PAL8, or PALA8

    if (uiBits == 4)
    {
        kDesiredFmt = NiPixelFormat::PALA4; 
    }

    if (pkQuantConverter->CanConvertPixelData(pkRGBAPixels->GetPixelFormat(),
        kDesiredFmt) == false)
    {
        strcpy(acErrMsg,"Could not convert image to PALA format.");
        goto CONVERSION_ERROR;
    }

    pkPalettizePixels = new NiPixelData(pkPixels->GetWidth(), 
        pkPixels->GetHeight(), kDesiredFmt,
        pkPixels->GetNumMipmapLevels());

    if (pkPalettizePixels == NULL)
    {
        strcpy(acErrMsg,"Could not allocate memory for palettized pixels.");
        goto CONVERSION_ERROR;
    }

    if (pkQuantConverter->ConvertPixelDataFormat(
        *pkPalettizePixels, *pkRGBAPixels, -1) == false)
    {
        strcpy(acErrMsg,"Error converting image to PALA format.");
        goto CONVERSION_ERROR;
    }

#if 0    
    // CODE TO WRITE OUT AS 32 BIT TGA

    kDesiredFmt = NiPixelFormat::RGBA32; 
    pBlowUpPixels = new NiPixelData(pkPixels->GetWidth(), 
        pkPixels->GetHeight(), kDesiredFmt,
        pkPixels->GetNumMipmapLevels());

    if (pkQuantConverter->ConvertPixelDataFormat(
        *pBlowUpPixels, *pkPalettizePixels, -1) == false)
    {
        strcpy(acErrMsg,"Error converting image to PALA format.");
        goto CONVERSION_ERROR;
    }


    pkFile = fopen(acOutFile,"wb");
    
    if (pkFile == NULL || 
        WriteTGA(pkFile, pBlowUpPixels, bScaleAlpha) == false)
    {
        strcpy(acErrMsg,"Could not save converted Image.");
        goto CONVERSION_ERROR;
    }   
    fclose(pkFile);
#endif

    // Save Palettized TGA

    pkFile = fopen(acOutFile,"wb");
    
    if (pkFile == NULL || 
        WriteTGA(pkFile, pkPalettizePixels, bScaleAlpha) == false)
    {
        strcpy(acErrMsg,"Could not save converted Image.");
        goto CONVERSION_ERROR;
    }
    
    fclose(pkFile);

    std::cerr << std::endl;
    std::cerr << "tgaquant Success" << std::endl;

    return 0;

CONVERSION_ERROR:
    std::cerr << std::endl;
    std::cerr << acErrMsg << std::endl;
    
    //delete pkQuantConverter;
    
    delete [] pkPixels;
    delete [] pkRGBAPixels;
    delete [] pkPalettizePixels;
    if (pkFile)
        fclose(pkFile);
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