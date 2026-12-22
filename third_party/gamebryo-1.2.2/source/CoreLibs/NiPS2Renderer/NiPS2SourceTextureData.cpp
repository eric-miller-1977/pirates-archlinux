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

#include "NiPS2SourceTextureData.h"

#include "NiPS2GifTag.h"
#include "NiPS2PaletteData.h"
#include "NiPS2Renderer.h"
#include "NiPS2ThreePassTextureData.h"
#include "NiPS2VramManager.h"

#include <libgraph.h>
#include <NiImageConverter.h>
#include <NiSourceTexture.h>
#include <NiSystem.h>

const NiPixelFormat NiPS2SourceTextureData::RGB555(
    0x0000001f, 0x000003e0, 0x00007c00, 0x00000000, 16);
const NiPixelFormat NiPS2SourceTextureData::RGBA5551(
    0x0000001f, 0x000003e0, 0x00007c00, 0x00008000, 16);

//---------------------------------------------------------------------------
NiPS2SourceTextureData* NiPS2SourceTextureData::Create(
    NiSourceTexture* pkTexture) 
{
    NiPixelDataPtr spPixels;
    spPixels = pkTexture->GetSourcePixelData();
    
    if (spPixels == NULL)
    {
        // Import file into pixel data object
        const char* pcFilename = pkTexture->GetPlatformSpecificFilename();
        spPixels = NiImageConverter::GetImageConverter()->
            ReadImageFile(pcFilename, NULL);

        if (spPixels == NULL)
        {
#ifndef NDEBUG
            char acOutstr[256];
            sprintf(acOutstr, "Error in NiPS2SourceTextureData:"
                " Unable to load texture: %s.\n", pcFilename);
            NiOutputDebugString(acOutstr);
#endif

            spPixels = GetReplacementData(pkTexture,
                NiTexture::RendererData::FILENOTFOUND);
        }
    }
    
    bool b3Pass = spPixels->GetPixelFormat().GetFormat() == 
        NiPixelFormat::RGB24NONINTERLEAVED;

    NiPS2SourceTextureData* pkTD; 
    if (b3Pass)
    {
        if (spPixels->GetWidth() < 16 || spPixels->GetHeight() < 16)
        {
#ifndef NDEBUG
            char acOut[256];
            sprintf(acOut, "NiPS2SourceTextureData: 3 Pass textures must be "
                "at least 16 x 16.\n  Request is for %d x %d -- "
                "please resize data.\n", 
                spPixels->GetWidth(), spPixels->GetHeight());
            NiOutputDebugString(acOut);
#endif
            return 0;
        }

        pkTD = new NiPS2ThreePassTextureData(pkTexture);
    }
    else
    {
        pkTD = new NiPS2SourceTextureData(pkTexture);
    }

    if (!pkTD->FinishConstruction(spPixels))
    {
        delete pkTD;
        return 0;
    }

    return pkTD;
}

//---------------------------------------------------------------------------
NiPS2SourceTextureData::NiPS2SourceTextureData(NiSourceTexture* pkTexture) :
    NiPS2TextureData((NiTexture*)pkTexture), m_pkMip(NULL),
    m_uiNumMipMapLevels(0) 
{
    SetStamp(~0);
}

//---------------------------------------------------------------------------
bool NiPS2SourceTextureData::FinishConstruction(NiPixelData* pkPixels)
{
    if (!ConvertPixelDataToFormat(pkPixels))
        return false;

    m_uiRevisionID = pkPixels ? pkPixels->GetRevisionID() : 
        m_spRendPixelData->GetRevisionID();
    m_pkTexture->SetRendererData(this);

    return true;
}

//----------------------------------------------------------------------------
NiPS2SourceTextureData::~NiPS2SourceTextureData()
{
    // Must remain in derived classes
    NiPS2Renderer::RemoveTextureData(this);

    delete[] m_pkMip;
}

//----------------------------------------------------------------------------
bool NiPS2SourceTextureData::ConvertPixelDataToFormat(NiPixelData* pkPixels)
{
    assert(pkPixels != NULL);

    const NiTexture::FormatPrefs& kPrefs = 
        m_pkTexture->GetFormatPreferences();
    
    NiPixelFormat kDestFmt;
    if (!FindMatchingPixelFormat(pkPixels, kDestFmt))
    {
        return ConvertPixelDataToFormat(GetReplacementData(m_pkTexture,
            NiTexture::RendererData::NO2DMATCH));
    }
    
    if (!NiImageConverter::GetImageConverter()->
        CanConvertPixelData(pkPixels->GetPixelFormat(), kDestFmt))
    {
        return false;
    }
    
    bool bMipMap = (kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES ||
        (kPrefs.m_eMipMapped == NiTexture::FormatPrefs::MIP_DEFAULT &&
        NiTexture::GetMipmapByDefault())) ? true : false;
    
    NiPixelData* pkDestPixels = NiImageConverter::GetImageConverter()->
        ConvertPixelData(*pkPixels, kDestFmt, pkPixels, bMipMap);

    m_spRendPixelData = pkDestPixels;
    Format();

    return true;
}

//----------------------------------------------------------------------------
bool NiPS2SourceTextureData::FindMatchingPixelFormat(
    const NiPixelData* pkSrcPixels, NiPixelFormat& kDestFmt)
{
    const NiTexture::FormatPrefs::PixelLayout eLayout = 
        ((NiSourceTexture*) m_pkTexture)->GetFormatPreferences().
        m_ePixelLayout;
    const NiPixelFormat& kSrcFmt = pkSrcPixels->GetPixelFormat();

    // Check for an exact match with pixel layout request
    if ((kSrcFmt == NiPixelFormat::RGBA32 && 
        (eLayout == NiTexture::FormatPrefs::TRUE_COLOR_32 ||
        eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)) ||
        (kSrcFmt == NiPixelFormat::RGB24 && 
        (eLayout == NiTexture::FormatPrefs::TRUE_COLOR_32 ||
        eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)) ||
        ((kSrcFmt == NiPixelFormat::PALA8 || 
        kSrcFmt == NiPixelFormat::PAL8 ||
        kSrcFmt == NiPixelFormat::PALA4 ||
        kSrcFmt == NiPixelFormat::PAL4) &&
        (eLayout == NiTexture::FormatPrefs::PALETTIZED_4 || 
         eLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
         eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)) ||
        ((kSrcFmt == NiPS2SourceTextureData::RGBA5551 ||
        kSrcFmt == NiPS2SourceTextureData::RGB555) &&
        (eLayout == NiTexture::FormatPrefs::HIGH_COLOR_16 ||
        eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)))
    {
        kDestFmt = kSrcFmt;
        return true;
    }

    // Otherwise classify source data's alpha 
    bool bAlpha;
    if (kSrcFmt == NiPixelFormat::RGBA32 ||
        kSrcFmt == NiPixelFormat::PALA8 ||
        kSrcFmt == NiPixelFormat::PALA4)
    {
        bAlpha = true;
    }
    else if (kSrcFmt == NiPixelFormat::RGB24 || kSrcFmt == NiPixelFormat::PAL8)
    {
        bAlpha = false;
    }    
    else if (kSrcFmt == NiPS2SourceTextureData::RGBA5551 ||
        kSrcFmt == NiPS2SourceTextureData::RGB555)
    {
        NiOutputDebugString("NiPS2SourceTextureData: Unable to convert source" 
            " texture from 16 bit format.\n");
        kDestFmt = kSrcFmt;
        return true;
    }
    else if (kSrcFmt.GetCompressed())
    {
        NiOutputDebugString("NiPS2SourceTextureData: Converting compressed "
            "source texture to RGBA32.\n");
        kDestFmt = NiPixelFormat::RGBA32;
        return true;
    }
    else
    {
        NiOutputDebugString("Unsupported source texture format. "
            "No conversion possible.\n");
        return false;
    }

    // Find a reasonable option for conversion
    if (bAlpha)
    {
        if (eLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
        {
            // Source format can only be PALA8, convert to RGBA32
            kDestFmt = NiPixelFormat::RGBA32;
            return true;
        }
        else if (eLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Source format can be either PALA8 or RGBA32, both of which
            // can be converted to RGB5551
            kDestFmt = NiPS2SourceTextureData::RGBA5551;
            return true;
        }
        else 
        {
            // Return RGBA32 format
            kDestFmt = NiPixelFormat::RGBA32;
            return true;
        }
    }
    else
    {
        if (eLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
        {
            // Source format can only be PAL8 or RGB24, convert to RGBA24
            kDestFmt = NiPixelFormat::RGB24;
            return true;
        }
        else if (eLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Source format can be PAL8 or RGB24, convert to RGB555
            kDestFmt = NiPS2SourceTextureData::RGB555;
            return true;
            
        }
        else
        {
            // Return RGB24 format
            kDestFmt = NiPixelFormat::RGB24;
            return true;
        }
    }
}

//----------------------------------------------------------------------------
void NiPS2SourceTextureData::Format()
{
    const NiPixelFormat& kPixelFormat = *GetPixelFormat();
    unsigned char uiBitsPerPixel = kPixelFormat.GetBitsPerPixel();
    unsigned int uiWidth = m_spRendPixelData->GetWidth();
    unsigned int uiHeight = m_spRendPixelData->GetHeight();
    unsigned char ucPaletteOffset;

    m_aucMipOffset[0] = 24;
    m_aucMipOffset[1] = 30;
    m_aucMipOffset[2] = 31;

    NiPS2VramSrcTxfr::Format kGSFormat(kPixelFormat);
    m_ucPSM = kGSFormat.m_uiApplyPSM;

    switch (uiBitsPerPixel)
    {
        case 32:
            m_ucTCC = 1;
            break;
        case 24:
            m_ucTCC = 0;
            break;
        case 16:
            m_ucTCC = kPixelFormat.GetBits(NiPixelFormat::ALPHA);
            break;
        case 8:
            m_ucTCC = kPixelFormat.GetPaletteHasAlpha();
            ucPaletteOffset = (uiWidth > uiHeight) ? 8 : 16;
            break;
        case 4:
            m_ucTCC = kPixelFormat.GetPaletteHasAlpha();
            if (uiWidth < uiHeight)
            {
                m_aucMipOffset[1] = 26;
                m_aucMipOffset[2] = 30;
                ucPaletteOffset = 8;
            }
            else
            {
                ucPaletteOffset = 16;
            }
            break;
        default:
            assert(0);
            break;
    }

    unsigned int uiW = uiWidth;
    unsigned int uiH = uiHeight;
    unsigned int uiPixDataLevels = m_spRendPixelData->GetNumMipmapLevels();
    assert(uiPixDataLevels > 0);

    // Minimum dimension of a mipmapped texture is 8 pixels
    const unsigned int uiMinMipSize = 8;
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
        m_pkMip[i].Fill(m_spRendPixelData->GetPixels(i), uiW, uiH,
            uiBitsPerPixel, kGSFormat);
        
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

    // If there are unused blocks in the GS page that stores the smallest
    // image(s) in the mip pyramid, store the palette, if there is one, in
    // those unused blocks:
    unsigned int uiPageW = 1 << kGSFormat.m_uiPageWidthLog;
    unsigned int uiPageH = 1 << kGSFormat.m_uiPageHeightLog;
    m_aucPaletteOffset[0] = NiPS2VramSrcTxfr::PagePartiallyFree(
        uiWidth, uiHeight, uiPageW, uiPageH) ? ucPaletteOffset : 0;
    m_aucPaletteOffset[1] = NiPS2VramSrcTxfr::PagePartiallyFree(
        uiW, uiH, uiPageW, uiPageH) ? ucPaletteOffset : 0;

    FormatBase();
}

//---------------------------------------------------------------------------
unsigned int NiPS2SourceTextureData::ApplyTextureModes(
    NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
    int iL, int iK)
{
    // set texture application registers

    unsigned long ulReg;
    unsigned int uiRegs = 0;

    if (IsMipMapped())
    {
        // prepare mipmap related registers 
        unsigned int uiMXL = m_uiNumMipMapLevels - m_uiMipSkip - 1;

        ulReg = SCE_GS_SET_TEX1(0, uiMXL, 1, m_ucFilterFlag, 0, iL,
            iK - (m_uiMipSkip << 4));

        puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX1_1);

        unsigned int uiBottom = 
            NiMin((int) (m_uiMipSkip + 3), m_uiNumMipMapLevels - 1);
        unsigned int j;
        unsigned long ulMip1 = 0;

        for (j = uiBottom; j > m_uiMipSkip; j--)
        {
            ulMip1 = (ulMip1 << 20) | m_pkMip[j].GetAddress() |
                (m_pkMip[j].GetBufferWidth() << 14);
        }
        puqRegData[uiRegs++] = NiPS2ADRegister(ulMip1, SCE_GS_MIPTBP1_1);

        unsigned long ulMip2 = 0;
        for (j = m_uiNumMipMapLevels - 1; j > uiBottom; j--)
        {
            ulMip2 = (ulMip2 << 20) | m_pkMip[j].GetAddress() |
                (m_pkMip[j].GetBufferWidth() << 14);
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
     
    // set texture information register TEX0_1
    unsigned char ucTFX = GetSceTexFunc(eApplyMode);
    unsigned char ucTCC = 
        (eApplyMode == NiTexturingProperty::APPLY_REPLACE) | m_ucTCC;
    const NiPixelFormat* pkFmt = GetPixelFormat();

    NiPS2VramSrcTxfr* pkBase = &m_pkMip[m_uiMipSkip];

    if (pkFmt->GetPalettized())
    {
        NiPS2VramSrcTxfr* pkPal = ((NiPS2PaletteData*) m_spRendPixelData->
            GetPalette()->GetRendererData())->GetVramTxfrData();
        unsigned int uiPalAddr = pkPal->GetAddress();
        ulReg = SCE_GS_SET_TEX0(pkBase->GetAddress(), 
            pkBase->GetBufferWidth(), m_ucPSM, m_uiLogWidth - m_uiMipSkip,
            m_uiLogHeight - m_uiMipSkip, ucTCC, ucTFX, uiPalAddr,
            0 /* PSMCT32 */, 0 /* CSM1 */, 0 /* CSA */, 1 /* CLD */);
        puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX0_1);
    }
    else
    {
        ulReg = SCE_GS_SET_TEX0(pkBase->GetAddress(), 
            pkBase->GetBufferWidth(), m_ucPSM, 
            m_uiLogWidth - m_uiMipSkip, m_uiLogHeight - m_uiMipSkip,
            ucTCC, ucTFX, 0, 0, 0, 0, 0);
        puqRegData[uiRegs++] = NiPS2ADRegister(ulReg, SCE_GS_TEX0_1);

        unsigned char uiBitsPerPixel = pkFmt->GetBitsPerPixel();
        ulReg = (uiBitsPerPixel == 16) ?
            SCE_GS_SET_TEXA(0, 0, 128) :
            SCE_GS_SET_TEXA(128, 0, 0);

        // If the TEXA quad is assigned directly to puqRegData without using
        // the temporary q (i.e. puqRegData[uiRegs++] = NiPSADRegister(...)),
        // Debug configurations of version of CodeWarrior 3.0 and later do not
        // compile it correctly. Honestly.
        u_long128 q = NiPS2ADRegister(ulReg, SCE_GS_TEXA);
        puqRegData[uiRegs++] = q;
    }

    return uiRegs;
}

//---------------------------------------------------------------------------
bool NiPS2SourceTextureData::CompareRevisionIDs(const NiPixelData* pkPixData)
{
    if (pkPixData->GetRevisionID() != m_uiRevisionID)
    {
        m_uiRevisionID = pkPixData->GetRevisionID();
        return false;
    }

    // If palettized, need to check if palette pointers have changed 
    if (pkPixData->GetPalette())
    {
        assert(m_spRendPixelData->GetPalette());

        // Check pointers
        if (m_spRendPixelData->GetPalette() != pkPixData->GetPalette())
        {
            m_spRendPixelData->SetPalette((NiPalette*)pkPixData->GetPalette());
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
bool NiPS2SourceTextureData::IsSource() const
{
    return true;
}

//---------------------------------------------------------------------------
bool NiPS2SourceTextureData::AddToVRAM(NiPS2VramManager* pkVramMgr,
    NiPS2GifDma& kGifDma, bool& bPurge, unsigned int uiMipSkip)
{
    // Why plus one: one extra for palette
    NiPS2VramSrcTxfr* akTransfers[MAX_MIP_LEVELS + 1];
    unsigned int uiTransfers = 0;
    bool bFindAll = true;
    unsigned int uiOldPackedPageAddr = m_pkPackedPage->GetAddress();
    bool bMip = IsMipMapped();
    unsigned int uiStopLevel;

    if (bMip)
    {
        uiStopLevel = m_uiFirstPacked;
        uiMipSkip = NiMin((int) uiMipSkip, m_uiNumMipMapLevels - 1);
    }
    else
    {
        assert(uiMipSkip == 0);
        uiStopLevel = 1;
    }

    if (uiMipSkip < uiStopLevel)
    {
        unsigned int i = uiMipSkip;

        do
        {
            NiPS2VramSrcTxfr* pkMipData = &m_pkMip[i];
            
            if (pkMipData->GetAddress() == 0)
            {
                akTransfers[uiTransfers++] = pkMipData;
                
                if (!pkVramMgr->FindMemLocation(pkMipData))
                {
                    bFindAll = false;
                    break;
                }            
            }
            else if (!pkMipData->InVRAM())
            {
                // Check for the case when a page was previously allocated to
                // m_pkPackedPage, but only for the purposes of allocating
                // space for the smaller images. In that case, space has
                // already been allocated, but we need to do a transfer.
                
                assert(pkMipData == m_pkPackedPage);
                
                akTransfers[uiTransfers++] = pkMipData;
            }
            
            pkVramMgr->LockAndStamp(pkMipData);
        
        } while (++i < uiStopLevel);
    }
    else if (uiOldPackedPageAddr == 0)
    {
        // Allocate a page for m_pkPackedPage, so we can use that
        // page for the smaller mip images that are packed together on the
        // unused blocks of the page allocated to m_pkPackedPage. Don't
        // need to transfer m_pkPackedPage.
        
        bFindAll = pkVramMgr->FindMemLocation(m_pkPackedPage);
    }
    
    if (!bFindAll)
    {
        pkVramMgr->RemoveAllUnlocked();        
        uiTransfers = 0;

        for (unsigned int i = uiMipSkip; i < uiStopLevel; i++)
        {
            NiPS2VramSrcTxfr* pkMipData = &m_pkMip[i];
            
            akTransfers[uiTransfers++] = pkMipData;
            pkVramMgr->FindMemLocation(pkMipData);
            
            // If this assertion fails, there is not enough VRAM to hold
            // the current texture, even after purging all other
            // non-rendered textures from VRAM.
            assert(pkMipData->GetAddress() != 0 &&
                "Mipmap too big for VRAM");

            pkVramMgr->LockAndStamp(pkMipData);
        }

        if (m_pkPackedPage->GetAddress() == 0)
        {
            pkVramMgr->FindMemLocation(m_pkPackedPage);
            assert(m_pkPackedPage->GetAddress() != 0 &&
                "Mipmap too big for VRAM");
        }
    }

    pkVramMgr->LockAndStamp(m_pkPackedPage);

    if (bMip)
    {
        // Handle mip levels that are not allocated their own GS page, but are
        // small enough to be packed into unused blocks of page allocated to
        // smallest mip level that is allocated its own page.

        unsigned int uiBase = m_pkPackedPage->GetAddress();
        unsigned int i, j;

        if (uiOldPackedPageAddr != uiBase)
        {
            for (i = m_uiFirstPacked, j = 0; i < m_uiNumMipMapLevels; i++, j++)
            {
                assert(j < 3);
                NiPS2VramSrcTxfr* pkMipData = &m_pkMip[i];
                
                if (i >= uiMipSkip)
                {                    
                    pkMipData->SetAddress(uiBase + m_aucMipOffset[j]);
                    akTransfers[uiTransfers++] = pkMipData;
                }
                else
                {
                    pkMipData->SetAddress(0);
                }
            }
        }
        else
        {
            for (i = m_uiFirstPacked, j = 0; i < m_uiNumMipMapLevels; i++, j++)
            {
                assert(j < 3);
                NiPS2VramSrcTxfr* pkMipData = &m_pkMip[i];
                
                if (i >= uiMipSkip && pkMipData->GetAddress() == 0)
                {                    
                    pkMipData->SetAddress(uiBase + m_aucMipOffset[j]);
                    akTransfers[uiTransfers++] = pkMipData;
                }
            }
        }
    }

    m_uiMipSkip = uiMipSkip;

    NiPalette* pkPal = m_spRendPixelData->GetPalette();
    if (pkPal != NULL)
    {
        NiPS2PaletteData* pkRD = (NiPS2PaletteData*) pkPal->GetRendererData();
        assert(pkRD);
        NiPS2VramSrcTxfr* pkPalData = pkRD->GetVramTxfrData();
        pkPalData->SetRendLock();
        unsigned char ucPaletteOffset = m_aucPaletteOffset[bMip];

        if (ucPaletteOffset != 0)
        {
            if (uiOldPackedPageAddr != m_pkPackedPage->GetAddress())
            {
                pkPalData->SetAddress(m_pkPackedPage->GetAddress() +
                    ucPaletteOffset);
                akTransfers[uiTransfers++] = pkPalData;
            }
        }
        else if (pkPalData->GetAddress() == 0)
        {
            if (pkPal->GetNumEntries() == 16)
            {
                pkVramMgr->FindClut4MemLocation(pkPalData);
            }
            else
            {
                pkVramMgr->FindClut8MemLocation(pkPalData);
            }

            akTransfers[uiTransfers++] = pkPalData;
        }
    }

    bPurge = !bFindAll;

    if (uiTransfers > 0)
    {
        for (unsigned int i = 0; i < uiTransfers; i++)
        {
            akTransfers[i]->Transfer(kGifDma);
        }
        
        kGifDma.EndTransfer();

        return true;
    }

    return false;
}

//---------------------------------------------------------------------------
void NiPS2SourceTextureData::ClearRendLock()
{
    for (unsigned int i = 0; i < m_uiNumMipMapLevels; i++)
    {
        m_pkMip[i].ClearRendLock();
    }

    NiPalette* pkPal = m_spRendPixelData->GetPalette();
    if (pkPal != NULL)
    {
        NiPS2PaletteData* pkRD = (NiPS2PaletteData*) pkPal->GetRendererData();
        assert(pkRD);
        NiPS2VramSrcTxfr* pkPalData = pkRD->GetVramTxfrData();
        pkPalData->ClearRendLock();
    }
}

//---------------------------------------------------------------------------
void NiPS2SourceTextureData::RemoveFromVRAM(NiPS2VramManager* pkVramMgr)
{
    for (unsigned int i = 0; i < m_uiNumMipMapLevels; i++)
    {
        pkVramMgr->RemoveVramData(&m_pkMip[i]);
    }
}
