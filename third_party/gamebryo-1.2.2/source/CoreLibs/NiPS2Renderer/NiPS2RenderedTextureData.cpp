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

#include "NiPS2RenderedTextureData.h"

#include "NiPS2Renderer.h"
#include "NiPS2SourceTextureData.h"
#include "NiPS2VramManager.h"

#include <NiSystem.h>
#include <NiRenderedTexture.h>

//---------------------------------------------------------------------------
NiPS2RenderedTextureData* NiPS2RenderedTextureData::Create(
    NiRenderedTexture* pkTexture)
{
    return new NiPS2RenderedTextureData(pkTexture);
}
//---------------------------------------------------------------------------
NiPS2RenderedTextureData::
    NiPS2RenderedTextureData(NiRenderedTexture* pkTexture) :
    NiPS2TextureData((NiTexture*)pkTexture)
{
    // Determine an appropriate pixel format and format for that
    m_kPixelFormat = 
        FindMatchingPixelFormat(m_pkTexture->GetFormatPreferences());
    Format();

    m_pkTexture->SetRendererData(this);
}
//----------------------------------------------------------------------------
NiPS2RenderedTextureData::~NiPS2RenderedTextureData()
{
    // Must remain in derived classes
    NiPS2Renderer::RemoveTextureData(this);
}
//---------------------------------------------------------------------------
void NiPS2RenderedTextureData::RemoveFromVRAM(NiPS2VramManager* pkVramMgr)
{
    pkVramMgr->RemoveVramData(&m_kTxfrData);
}
//----------------------------------------------------------------------------
const NiPixelFormat& NiPS2RenderedTextureData::
    FindMatchingPixelFormat(const NiTexture::FormatPrefs& kPrefs) 
{
    // Framebuffer configurations can be either 32, 24 or 16 bit --
    // Classify source data's alpha 
    bool bAlpha = (kPrefs.m_eAlphaFmt != NiTexture::FormatPrefs::NONE);

    if (bAlpha)
    {
        if (kPrefs.m_ePixelLayout == 
            NiTexture::FormatPrefs::TRUE_COLOR_32)
        {
            return NiPixelFormat::RGBA32;
        }
        else if (kPrefs.m_ePixelLayout == 
            NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            return NiPS2SourceTextureData::RGBA5551;
        }
        else 
        {
            return NiPixelFormat::RGBA32;
        }
    }
    else
    {
        if (kPrefs.m_ePixelLayout == 
            NiTexture::FormatPrefs::TRUE_COLOR_32)
        {
            return NiPixelFormat::RGB24;
        }
        else if (kPrefs.m_ePixelLayout == 
            NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            return NiPS2SourceTextureData::RGB555;
        }
        else
        {
            return NiPixelFormat::RGB24;
        }
    }
}
//----------------------------------------------------------------------------
void NiPS2RenderedTextureData::Format()
{
    const NiPixelFormat& kPixelFormat = *GetPixelFormat();
    NiPS2VramSrcTxfr::Format kGSFormat(kPixelFormat);
    m_ucPSM = kGSFormat.m_uiApplyPSM;
    unsigned int uiAlphaBits = kPixelFormat.GetBits(NiPixelFormat::ALPHA);
    m_ucTCC = (uiAlphaBits != 0);

    m_kTxfrData.Fill(NULL, GetWidth(), GetHeight(),
        kPixelFormat.GetBitsPerPixel(), kGSFormat);

    FormatBase();
}
//---------------------------------------------------------------------------
unsigned int NiPS2RenderedTextureData::ApplyTextureModes(
    NiTexturingProperty::ApplyMode eApplyMode, u_long128* puqRegData,
    int iL, int iK)
{
    unsigned long ulReg;

    unsigned char ucFilter = (m_ucFilterFlag > SCE_GS_LINEAR) ?
        SCE_GS_LINEAR : m_ucFilterFlag;
    unsigned char ucMag = (ucFilter > 0) ? 1 : 0;
    ulReg = SCE_GS_SET_TEX1(0, 0, ucMag, ucFilter, 0, 0, 0);
    puqRegData[0] = NiPS2ADRegister(ulReg, SCE_GS_TEX1_1);
     
    // set texture information register TEX0_1 
    // texture base point, buffer width, format, texture width,
    // texture height, texture color component, texture function,
    // and clut related items (all zeros)
    unsigned char ucTFX = GetSceTexFunc(eApplyMode);

    ulReg = SCE_GS_SET_TEX0(m_kTxfrData.GetAddress(), 
        m_kTxfrData.GetBufferWidth(), m_ucPSM, 
        m_uiLogWidth, m_uiLogHeight, m_ucTCC, ucTFX, 0, 0, 0, 0, 0);
    puqRegData[1] = NiPS2ADRegister(ulReg, SCE_GS_TEX0_1);

    return 2;
}
//---------------------------------------------------------------------------
void NiPS2RenderedTextureData::SetAsTarget(NiPS2VramManager* pkMgr,
    unsigned int uiZBPSM, unsigned int& uiAddress, unsigned int& uiFBW,
    unsigned int& uiFBPSM)
{
    if (m_kTxfrData.GetAddress() == 0)
    {
        // Rendered textures are always packed at the head of VRAM.
        // To do this all existing VRAM (other than other rendered
        // textures) is cleared.
        pkMgr->RemoveAllUnlocked();
        pkMgr->FindMemLocation(&m_kTxfrData);
        assert(m_kTxfrData.GetAddress() != 0);

        // Permanently lock in memory -- 
        // persists until texture is destroyed
        m_kTxfrData.SetAppLock();

        // End-of-frame code in texture manager marks all rendered textures as
        // used, but we need to do so here as well so the texture manager does
        // not evict a rendered texture on the frame when it is first used.
        m_kTxfrData.SetStamp();
    }

    if (m_ucPSM & 0x2) // 16-bit?
    {
        // Make sure format chosen for this texture is compatible with
        // Z buffer format.

        m_ucPSM = 
            (uiZBPSM == SCE_GS_PSMZ16) ? SCE_GS_PSMCT16 : SCE_GS_PSMCT16S;
    }

    // Set frame buffer pointer, width and format to image's values
    uiAddress = m_kTxfrData.GetAddress();
    uiFBW = m_kTxfrData.GetBufferWidth();
    uiFBPSM = m_ucPSM;
}
//---------------------------------------------------------------------------
