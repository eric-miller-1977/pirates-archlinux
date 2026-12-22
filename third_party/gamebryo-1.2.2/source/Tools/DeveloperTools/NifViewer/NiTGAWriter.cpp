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

#include "NiTGAWriter.h"

#include <NiBinaryStream.h>
#include <NiPixelData.h>

//---------------------------------------------------------------------------
bool NiTGAWriter::Dump(const NiPixelData* pkPixelData,
    NiBinaryStream& kStream)
{
    const NiPixelFormat &kFormat = pkPixelData->GetPixelFormat();
    unsigned int uiBitsPerPixel = kFormat.GetBitsPerPixel();

    if (uiBitsPerPixel != 32 && uiBitsPerPixel != 24 && uiBitsPerPixel != 16)
        return false;

    unsigned char ucIDLen = 0;
    kStream.Write(&ucIDLen, 1);

    unsigned char ucColorMapType = 0;
    kStream.Write(&ucColorMapType, 1);

    unsigned char ucImageType = 2;
    kStream.Write(&ucImageType, 1);

    unsigned char aucColorMap[5];
    kStream.Write(aucColorMap, 5);

    unsigned short usX = 0;
    kStream.Write(&usX, 2);

    unsigned short usY = 0;
    kStream.Write(&usY, 2);

    unsigned short usWidth = pkPixelData->GetWidth();
    kStream.Write(&usWidth, 2);

    unsigned short usHeight = pkPixelData->GetHeight();
    kStream.Write(&usHeight, 2);

    unsigned char ucPixelSize;
    unsigned char ucImageDescriptor;

    if (uiBitsPerPixel == 32)
    {
        ucPixelSize = 32;
        ucImageDescriptor = 0x28;
    }
    else if (uiBitsPerPixel == 24)
    {
        ucPixelSize = 24;
        ucImageDescriptor = 0x20;
    }
    else
    {
        assert(uiBitsPerPixel == 16);
        ucPixelSize = 16;
        ucImageDescriptor = 0x21;
    }

    kStream.Write(&ucPixelSize, 1);
    kStream.Write(&ucImageDescriptor, 1);

    const unsigned char* pucPixels = pkPixelData->GetPixels();
    unsigned int uiPixels = usHeight * usWidth;
    unsigned char aucShift[4];

    aucShift[0] = kFormat.GetShift(NiPixelFormat::RED);
    aucShift[1] = kFormat.GetShift(NiPixelFormat::GREEN);
    aucShift[2] = kFormat.GetShift(NiPixelFormat::BLUE);
    aucShift[3] = kFormat.GetShift(NiPixelFormat::ALPHA);

    if (ucPixelSize == 16)
    {
        assert(pkPixelData->GetPixelStride() == 2);
        unsigned char aucBits[4];
        aucBits[0] = kFormat.GetBits(NiPixelFormat::RED);
        aucBits[1] = kFormat.GetBits(NiPixelFormat::GREEN);
        aucBits[2] = kFormat.GetBits(NiPixelFormat::BLUE);
        aucBits[3] = kFormat.GetBits(NiPixelFormat::ALPHA);

        for (unsigned int i = 0; i < uiPixels; i++)
        {
            unsigned short usPixel = pucPixels[0] | (pucPixels[1] << 8);
            pucPixels += 2;

            // Zeroes are shifted into 5-bit RGB values if the pixel data has
            // less than 5 bits.

            unsigned char aucColor[4];

            aucColor[0] = ((usPixel & kFormat.GetMask(NiPixelFormat::BLUE)) >>
                aucShift[2]) << (5 - aucBits[2]);
            aucColor[1] = ((usPixel & kFormat.GetMask(NiPixelFormat::GREEN)) >>
                aucShift[1]) << (5 - aucBits[1]);
            aucColor[2] = ((usPixel & kFormat.GetMask(NiPixelFormat::RED)) >>
                aucShift[0]) << (5 - aucBits[0]);

            // 1-bit alpha
            aucColor[3] = ((usPixel & kFormat.GetMask(NiPixelFormat::ALPHA)) >>
                aucShift[3]) >> (aucBits[3] - 1);

            unsigned char aucByte[2];

            aucByte[0] = aucColor[0] | aucColor[1] << 5; // gggbbbbb
            aucByte[1] = aucColor[3] << 7 | aucColor[2] << 2 |
                aucColor[1] >> 3; // arrrrrgg

            kStream.Write(aucByte, 2);
        }
    }
    else
    {
        unsigned int uiStride = pkPixelData->GetPixelStride();
        assert(kFormat.GetBits(NiPixelFormat::RED) == 8);
        assert(kFormat.GetBits(NiPixelFormat::GREEN) == 8);
        assert(kFormat.GetBits(NiPixelFormat::BLUE) == 8);
        assert((ucPixelSize == 24 &&
            kFormat.GetBits(NiPixelFormat::ALPHA) == 0) ||
            ucPixelSize == 32);
        bool bWriteAlpha = 
            (ucPixelSize == 32 && kFormat.GetBits(NiPixelFormat::ALPHA) == 8);

        for (unsigned int i = 0; i < uiPixels; i++)
        {
            unsigned int uiPixel = 0, uiShift = 0;

            for (unsigned int c = 0; c < uiStride; c++)
            {
                uiPixel = uiPixel | *pucPixels++ << uiShift;
                uiShift += 8;
            }

            // Assemble bytes in order defined by TGA: BGR or BGRA

            unsigned char aucColor[4];
            unsigned int uiEl = 0;

            aucColor[uiEl++] = (uiPixel & kFormat.GetMask(NiPixelFormat::BLUE)) >>
                aucShift[2];
            aucColor[uiEl++] = (uiPixel & kFormat.GetMask(NiPixelFormat::GREEN)) >>
                aucShift[1];
            aucColor[uiEl++] = (uiPixel & kFormat.GetMask(NiPixelFormat::RED)) >>
                aucShift[0];
            
            if (ucPixelSize == 32)
            {
                if (bWriteAlpha)
                {
                    aucColor[uiEl++] = (uiPixel & kFormat.GetMask(
                        NiPixelFormat::ALPHA)) >> aucShift[3];
                }
                else
                {
                    aucColor[uiEl++] = 0xFF;
                }
            }

            kStream.Write(aucColor, uiEl);
        }
    }

    return true;
}
