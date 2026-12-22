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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiDX8PixelFormat.h"

//---------------------------------------------------------------------------
D3DFORMAT NiDX8PixelFormat::DetermineD3DFormat(const NiPixelFormat& kDesc)
{
    D3DFORMAT eD3DFmt = D3DFMT_UNKNOWN;
    Format eFormat = kDesc.GetFormat();
    unsigned char ucBPP = kDesc.GetBitsPerPixel();

    switch (eFormat)
    {
    case RGB:
        switch (ucBPP)
        {
        case 8:
            if (kDesc.GetMask(RED) == 0xE0)
                eD3DFmt = D3DFMT_R3G3B2;
            else if (kDesc.GetMask(RED) == 0x00)
                eD3DFmt = D3DFMT_L8;
            break;
        case 16:
            if (kDesc.GetMask(RED) == 0xF800)
                eD3DFmt = D3DFMT_R5G6B5;
            else if (kDesc.GetMask(RED) == 0x7C00)
                eD3DFmt = D3DFMT_X1R5G5B5;
            else if (kDesc.GetMask(RED) == 0x0F00)
                eD3DFmt = D3DFMT_X4R4G4B4;
            break;
        case 24:
            eD3DFmt = D3DFMT_R8G8B8;
            break;
        case 32:
            if (kDesc.GetMask(RED) == 0x00FF0000)
                eD3DFmt = D3DFMT_X8R8G8B8;
            else if (kDesc.GetMask(RED) == 0xFFFF0000)
                eD3DFmt = D3DFMT_G16R16;

            break;
        default:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        }
        break;
    case RGBA:
        switch (ucBPP)
        {
        case 8:
            if (kDesc.GetMask(BUMP_L) == 0)
                eD3DFmt = D3DFMT_A8;
            else if (kDesc.GetMask(BUMP_L) == 0x0F)
                eD3DFmt = D3DFMT_A4L4;
            break;
        case 16:
            if (kDesc.GetMask(RED) == 0x7C00)
                eD3DFmt = D3DFMT_A1R5G5B5;
            else if (kDesc.GetMask(RED) == 0x0F00)
                eD3DFmt = D3DFMT_A4R4G4B4;
            else if (kDesc.GetMask(RED) == 0x00E0)
                eD3DFmt = D3DFMT_A8R3G3B2;
            else if (kDesc.GetMask(RED) == 0)
                eD3DFmt = D3DFMT_A8L8;
            break;
        case 24:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        case 32:
            if (kDesc.GetMask(RED) == 0x00FF0000)
                eD3DFmt = D3DFMT_A8R8G8B8;
            else if (kDesc.GetMask(RED) == 0x000003FF)
                eD3DFmt = D3DFMT_A2B10G10R10;
            break;
        default:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        }
        break;
    case PAL:
        //  Make sure there is a palette
        if (kDesc.GetPalettized() == false)
        {
            NiOutputDebugString("NiDX8PixelFormat> PAL type w/ "
                "unpalettized format!");
        }
        eD3DFmt = D3DFMT_P8;
        break;
    case PALALPHA:
        eD3DFmt = D3DFMT_UNKNOWN;
        break;
    case COMPRESS1:
        eD3DFmt = D3DFMT_DXT1;
        break;
    case COMPRESS3:
        eD3DFmt = D3DFMT_DXT3;
        break;
    case COMPRESS5:
        eD3DFmt = D3DFMT_DXT5;
        break;
    case BUMP:
        eD3DFmt = D3DFMT_V8U8;
        break;
    case BUMPLUMA:
        if (ucBPP == 16)
            eD3DFmt = D3DFMT_L6V5U5;
        else if (ucBPP == 32)
            eD3DFmt = D3DFMT_X8L8V8U8;
        break;
    case RENDERERSPECIFIC:
        eD3DFmt = (D3DFORMAT)kDesc.GetMask(RED);
        break;
    }

    return eD3DFmt;
}
//---------------------------------------------------------------------------
void NiDX8PixelFormat::InitFromD3DFormat(D3DFORMAT eD3DFmt)
{
    m_eD3DFmt = eD3DFmt;
    m_uiExtra = 0;
    switch (eD3DFmt)
    {
        case D3DFMT_R8G8B8:
            InitRGBA(0x00FF0000, 0x0000FF00, 0x000000FF, 0, 24);
            break;
        case D3DFMT_A8R8G8B8:
            InitRGBA(0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000, 32);
            break;
        case D3DFMT_X8R8G8B8:
            InitRGBA(0x00FF0000, 0x0000FF00, 0x000000FF, 0, 32);
            break;
        case D3DFMT_R5G6B5:
            InitRGBA(0xF800, 0x07E0, 0x001F, 0, 16);
            break;
        case D3DFMT_X1R5G5B5:
            InitRGBA(0x7C00, 0x03E0, 0x001F, 0, 16);
            break;
        case D3DFMT_A1R5G5B5:
            InitRGBA(0x7C00, 0x03E0, 0x001F, 0x8000, 16);
            break;
        case D3DFMT_A4R4G4B4:
            InitRGBA(0x0F00, 0x00F0, 0x000F, 0xF000, 16);
            break;
        case D3DFMT_A8:
            InitRGBA(0, 0, 0, 0xFF, 8);
            break;
        case D3DFMT_R3G3B2:
            InitRGBA(0xE0, 0x1C, 0x03, 0, 8);
            break;
        case D3DFMT_A8R3G3B2:
            InitRGBA(0x00E0, 0x001C, 0x0003, 0xFF00, 16);
            break;
        case D3DFMT_X4R4G4B4:
            InitRGBA(0x0F00, 0x00F0, 0x000F, 0, 16);
            break;
        case D3DFMT_A2B10G10R10:
            InitRGBA(0x000003FF, 0x000FFC00, 0x3FF00000, 0xC0000000, 32);
            break;
        case D3DFMT_G16R16:
            InitRGBA(0xFFFF0000, 0x0000FFFF, 0, 0, 32);
            break;
        case D3DFMT_A8P8:
            InitFromFormatEnum(RENDERERSPECIFIC, 16);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_P8:
            InitPalettized(false);
            break;
        case D3DFMT_L8:
            InitRGBA(0, 0, 0xFF, 0, 8);
            break;
        case D3DFMT_A8L8:
            InitRGBA(0, 0, 0x00FF, 0xFF00, 16);
            break;
        case D3DFMT_A4L4:
            InitRGBA(0, 0, 0x0F, 0xF0, 8);
            break;
        case D3DFMT_V8U8:
            InitBump(0x00FF, 0xFF00, 0x0000, 16);
            break;
        case D3DFMT_Q8W8V8U8:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_V16U16:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_W11V11U10:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_L6V5U5:
            InitBump(0x001F, 0x03E0, 0xFC00, 16);
            break;
        case D3DFMT_X8L8V8U8:
            InitBump(0x000000FF, 0x0000FF00, 0x00FF0000, 32);
            break;
        case D3DFMT_A2W10V10U10:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_DXT1:
            InitFromFormatEnum(COMPRESS1);
            m_eSwizzle = SWIZZLE_NONE;
            break;
        case D3DFMT_DXT3:
            InitFromFormatEnum(COMPRESS3);
            m_eSwizzle = SWIZZLE_NONE;
            break;
        case D3DFMT_DXT5:
            InitFromFormatEnum(COMPRESS5);
            m_eSwizzle = SWIZZLE_NONE;
            break;
        case D3DFMT_D16_LOCKABLE:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_D32:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_D15S1:
            InitFromFormatEnum(RENDERERSPECIFIC, 16);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_D24S8:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_D24X8:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_D24X4S4:
            InitFromFormatEnum(RENDERERSPECIFIC, 32);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
        case D3DFMT_DXT2:
        case D3DFMT_DXT4:
        case D3DFMT_UYVY:
        case D3DFMT_YUY2:
        default:
            InitFromFormatEnum(RENDERERSPECIFIC);
            m_eSwizzle = SWIZZLE_NONE;
            m_auiColorMasks[RED] = (unsigned int)eD3DFmt;
            break;
    }
}
//---------------------------------------------------------------------------
