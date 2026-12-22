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

#include "NiPS2ThreePassTextureData.h"
#include "NiPS2PaletteData.h"
#include "NiPS2Renderer.h"
#include "NiPS2VramManager.h"

#include <libgraph.h>
#include <NiImageConverter.h>
#include <NiSourceTexture.h>

unsigned int NiPS2ThreePassTextureData::ms_uiObjects = 0;
NiPalette* NiPS2ThreePassTextureData::ms_pkRampPalette = NULL;

//---------------------------------------------------------------------------
NiPS2ThreePassTextureData::NiPS2ThreePassTextureData(
    NiSourceTexture* pkTexture) :
    NiPS2SourceTextureData(pkTexture)
{
    m_ucIsThreePass = 1;

    if (ms_uiObjects++ == 0)
    {
        ms_pkRampPalette = new NiPalette(true, 256);
        NiPS2PaletteData8Bit* pkRamp = (NiPS2PaletteData8Bit*)
            ms_pkRampPalette->GetRendererData();
        pkRamp->MakeRamp();
    }
}

//---------------------------------------------------------------------------
NiPS2ThreePassTextureData::~NiPS2ThreePassTextureData()
{
    --ms_uiObjects;
}

//----------------------------------------------------------------------------
bool NiPS2ThreePassTextureData::ConvertPixelDataToFormat(NiPixelData* pkPixels)
{
    assert(pkPixels);
    NiPixelData* pkDestPixels;

    // If three pass rendering is going to be used, the incoming pixel data
    // is assumed to have already been formatted as such using
    // NiDevImageConverter::ConvertForPS2ThreePass.
    // Dynamic pixel data is also not supported with 3 pass operations.
    if (!pkPixels || 
        pkPixels->GetPixelFormat() != NiPixelFormat::RGB24NONINTERLEAVED)
    {
        return false;
    }

    pkDestPixels = pkPixels;

    m_spRendPixelData = pkDestPixels;
    Format();

    return true;
}

//----------------------------------------------------------------------------
void NiPS2ThreePassTextureData::Format()
{
    m_ucPSM = SCE_GS_PSMT8;
    const unsigned int uiBitsPerPixel = 8;

    m_aucMipOffset[0] = 24;
    m_aucMipOffset[1] = 30;
    m_aucMipOffset[2] = 31;
    m_ucTCC = 1;

    NiPS2VramSrcTxfr::Format kGSFormat(NiPixelFormat::PALA8);
    unsigned int uiWidth = m_spRendPixelData->GetWidth();
    unsigned int uiHeight = m_spRendPixelData->GetHeight();
    unsigned char ucPaletteOffset = (uiWidth > uiHeight) ? 8 : 16;
    unsigned int uiW = uiWidth;
    unsigned int uiH = uiHeight;
    unsigned int uiPixDataLevels = m_spRendPixelData->GetNumMipmapLevels();
    assert(uiPixDataLevels > 0);

    // For 3 pass need minimum size of 16x16 to ensure block alignment
    assert(m_spRendPixelData->GetWidth() >= 16);
    assert(m_spRendPixelData->GetHeight() >= 16);
    const unsigned int uiMinMipSize = 16;

    unsigned int uiDim = NiMin((int) uiWidth, (int) uiHeight);

    if (uiDim > uiMinMipSize)
    {
        m_uiNumMipMapLevels = NiMin(MAX_MIP_LEVELS, 
            1 + NiFastLog(uiDim / uiMinMipSize));
    }
    else
    {
        m_uiNumMipMapLevels = 1;
    }

    m_uiNumMipMapLevels = NiMin((int) m_uiNumMipMapLevels,
        (int) uiPixDataLevels);

    assert(m_uiNumMipMapLevels > 0);
    
    // Clean up old levels if this is a reload
    delete[] m_pkMip;
    m_pkMip = new NiPS2VramSrcTxfr[m_uiNumMipMapLevels];
    assert(m_pkMip);

    bool bFirstPacked = true;
    m_pkPackedPage = &m_pkMip[m_uiNumMipMapLevels - 1];
    m_uiFirstPacked = m_uiNumMipMapLevels;
    
    for (unsigned int i = 0; ; )
    {
        // Note that image height is multiplied by 3 for image transfer
        m_pkMip[i].Fill(m_spRendPixelData->GetPixels(i), uiW, uiH * 4,
            uiBitsPerPixel, kGSFormat);
        m_pkMip[i].m_uiImageHeight = uiH;

        if (i > 0 && bFirstPacked && m_pkMip[i].PackWithParent())
        {
            if (i > 0)
            {
                m_uiFirstPacked = i;
                m_pkPackedPage = &m_pkMip[i - 1];
            }
            bFirstPacked = false;
        }

        if (++i == m_uiNumMipMapLevels)
            break;

        uiW >>= 1;
        uiH >>= 1;
    }

    unsigned int uiPageW = 1 << kGSFormat.m_uiPageWidthLog;
    unsigned int uiPageH = 1 << kGSFormat.m_uiPageHeightLog;
    m_aucPaletteOffset[0] = NiPS2VramSrcTxfr::PagePartiallyFree(
        uiWidth, uiHeight, uiPageW, uiPageH) ? ucPaletteOffset : 0;
    m_aucPaletteOffset[1] = NiPS2VramSrcTxfr::PagePartiallyFree(
        uiW, uiH, uiPageW, uiPageH) ? ucPaletteOffset : 0;

    FormatBase();
}

//---------------------------------------------------------------------------
unsigned int NiPS2ThreePassTextureData::ApplyTextureModes(
    NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
    int iL, int iK)
{
    m_ucTFX = GetSceTexFunc(eApplyMode);
    m_iL = iL;
    m_iK = iK;
    return 0;
}

//---------------------------------------------------------------------------
unsigned int NiPS2ThreePassTextureData::SetTEXRegisters(
    u_long128* puqRegData, unsigned int uiPass)
{
    // set texture application registers
    u_long ulReg;
    unsigned int uiRegs = 0;

    if (IsMipMapped())
    {
        // prepare mipmap related registers 
        unsigned int uiMXL = m_uiNumMipMapLevels - m_uiMipSkip - 1;

        ulReg = SCE_GS_SET_TEX1(0, uiMXL, 1, m_ucFilterFlag, 0, m_iL,
            m_iK - (m_uiMipSkip << 4));

        puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX1_1);

        unsigned int uiBottom =
            NiMin((int) (m_uiMipSkip + 3), m_uiNumMipMapLevels - 1);
        unsigned int j;
        unsigned long ulMip1 = 0;

        for (j = uiBottom; j > m_uiMipSkip; j--)
        {
            NiPS2VramSrcTxfr* pkMip = &m_pkMip[j];

            unsigned long ulAddr = pkMip->GetAddress() +
                GetPassAddressOffset(pkMip, uiPass);
            ulMip1 = (ulMip1 << 20) | ulAddr |
                (pkMip->GetBufferWidth() << 14);
        }
        puqRegData[uiRegs++] = NiPS2ADRegister(ulMip1, SCE_GS_MIPTBP1_1);

        unsigned long ulMip2 = 0;
        for (j = m_uiNumMipMapLevels - 1; j > uiBottom; j--)
        {
            NiPS2VramSrcTxfr* pkMip = &m_pkMip[j];

            unsigned long ulAddr = pkMip->GetAddress() +
                GetPassAddressOffset(pkMip, uiPass);
            ulMip2 = (ulMip2 << 20) | ulAddr |
                (pkMip->GetBufferWidth() << 14);
        }
        puqRegData[uiRegs++] = NiPS2ADRegister(ulMip2, SCE_GS_MIPTBP2_1);
    }
    else
    {
        unsigned char ucFilter = (m_ucFilterFlag > SCE_GS_LINEAR) ?
            SCE_GS_LINEAR : m_ucFilterFlag;
        unsigned char ucMag = (ucFilter > 0) ? 1 : 0;
        ulReg = SCE_GS_SET_TEX1(0, 0, ucMag, ucFilter, 0, 0, 0);
        puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX1_1);
    }
    
    NiPS2VramSrcTxfr* pkBase = &m_pkMip[m_uiMipSkip];

    // set texture information register TEX0_1 
    unsigned int uiPalAddr = ((NiPS2PaletteData*) m_spRendPixelData->
        GetPalette()->GetRendererData())->GetVramTxfrData()->GetAddress();
    unsigned int uiTexAddr = pkBase->GetAddress() + 
        GetPassAddressOffset(pkBase, uiPass);
    ulReg = SCE_GS_SET_TEX0(uiTexAddr,
        pkBase->GetBufferWidth(), m_ucPSM, m_uiLogWidth - m_uiMipSkip,
        m_uiLogHeight - m_uiMipSkip, 1, m_ucTFX, uiPalAddr,
        0 /* PSMCT32 */, 0 /* CSM1 */, 0 /* CSA */, 1 /* CLD */);
    puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX0_1);

    return uiRegs;
}

//---------------------------------------------------------------------------
bool NiPS2ThreePassTextureData::FinishConstruction(NiPixelData* pkPixels)
{
    if (!NiPS2SourceTextureData::FinishConstruction(pkPixels))
        return false;

    m_spRendPixelData->SetPalette(ms_pkRampPalette);

    return true;
}
