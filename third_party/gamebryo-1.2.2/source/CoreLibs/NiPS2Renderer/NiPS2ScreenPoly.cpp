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

#include "NiPS2Renderer.h"

#include "NiPS2DmaTag.h"
#include "NiPS2GifTag.h"
#include "NiPS2Macros.h"
#include "NiPS2TextureData.h"

#include <libgraph.h>
#include <NiPoint2.h>
#include <NiScreenPolygon.h>
#include <NiScreenTexture.h>

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderScreenPoly(NiScreenPolygon* pkPoly)
{
    unsigned int uiVerts = pkPoly->GetVertexCount();
    assert(uiVerts > 0);
    const NiPoint2 *pkTexture = pkPoly->GetTextures();

    m_uiRegIndex = 0;
    ApplyProperties(false);
    m_kArgs.m_bTexture &= (pkTexture != NULL);

    unsigned int uiRegs = 1;
    unsigned long ulRegDesc = SCE_GS_XYZF2;

    float fColorScale = m_kArgs.m_bTexture ? 128.0f : 255.0f;
    const NiColorA *pkColor = pkPoly->GetColors();
    bool bPackColor = (pkColor != NULL);
    if (bPackColor) 
    {
        ulRegDesc = (ulRegDesc << 4) | SCE_GS_RGBAQ;
        uiRegs++;
    }
    else
    {
        AddReg(GetEmit(fColorScale), SCE_GS_RGBAQ);
    }

    if (m_kArgs.m_bTexture)
    {
        // If texture is set to use smart mipmapping, an uninitialized or
        // dangling NiGeometry pointer will be dereferenced by the code that
        // decides what mip levels are needed.

        assert(!m_pkCurrProp->GetTexturing()->GetBaseMap()->GetSmartMip() &&
            "Smart mipmapping not supported for NiScreenPolygon textures");

        ulRegDesc = (ulRegDesc << 4) | SCE_GS_ST;
        uiRegs++;
    }

    // The PRIM field of the Giftag is ignored in REGLIST mode, so add
    // specification of PRIM register to apply packet.

    unsigned long ulPrim = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1,
        m_kArgs.m_bTexture, 0, m_bAlphaBlend, 0, 0, 0, 0);
    AddReg(ulPrim, SCE_GS_PRIM);

    m_kVifDma.OpenTag(m_uiRegIndex + 2);
    m_kVifDma.OpenGifADPacket();
    if (m_bTexChange)
    {
        m_kVifDma.SaveFlushPointer();
    }
    m_kVifDma.AddQuads(m_auqGSRegs, m_uiRegIndex);
    m_kVifDma.CloseGifADPacket(m_uiFlush);
    m_uiFlush = NiPS2VifCode::Flush();

    unsigned int uiTotalRegs = uiVerts * uiRegs;
    unsigned int uiRegQWC = (uiTotalRegs + 1) / 2;
    bool bPack = (pkPoly->GetRevisionID() != 0);
    unsigned char& ucIndex = pkPoly->GetRendererIndex();

    assert((pkPoly->GetRevisionID() == 0 ||
        pkPoly->GetRendererData(ucIndex).m_uiStamp != m_uiBuildFrame) &&
        "Can not render an object, change it, then render it again in "
        "same frame.");

    ucIndex ^= bPack;

    NiScreenPolygon::PS2Data& kData = pkPoly->GetRendererData(ucIndex);

    // To make sure a texture transfer gets started before the VIF processes
    // the following FLUSHA command, make sure primitive contains at least 24
    // quadwords after the vifcode that initiates the texture tranfer. The GIF
    // AD packet can have as little as 2 quadwords after that vifcode, so make
    // sure at least more 22 quadwords of data follow. 22 + 1 = 23. (+1 for the
    // DMA tag, which doesn't count towards the 22 quadwords of data).
    enum 
    { 
        MIN_QUADS = 23 
    };

    if (kData.m_puqData == NULL)
    {
        unsigned int uiQuads = NiMax(2 + uiRegQWC, MIN_QUADS);
        unsigned int uiLines = (uiQuads + 3) / 4;
        kData.m_puqData = (u_long128*)
            NiPS2Allocator::GetAllocator()->MemAlign(64, 64 * uiLines);
        FlushCache(WRITEBACK_DCACHE);
        bPack = true;
    }

    m_kVifDma.CloseCallTag(kData.m_puqData);

    if (bPack)
    {
        pkPoly->ClearRevisionID();
        u_long128* puqData = Uncached(kData.m_puqData);

        unsigned int uiQWC = NiMax(1 + uiRegQWC, MIN_QUADS - 1);
        puqData[0] = NiQuad(NiPS2VifCode::Direct(1 + uiRegQWC), 
            NiPS2VifCode::Nop(),
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::RET));
        puqData[1] = NiPS2GifTag(1, uiVerts, SCE_GIF_REGLIST, uiRegs,
            ulRegDesc);
        
        unsigned long* pulReg = (unsigned long*) &puqData[2];
        // Use int for fast float->fixed conversion
        int iWidth = m_kRenderData.GetWidth();
        int iHeight = m_kRenderData.GetHeight();
        
        float afOffset[2], afScale[2];
        afOffset[0] = 16.0f * (m_kPort.m_left * iWidth +
            (int) m_auiOffset[0]);
        afOffset[1] = 16.0f * ((1.0f - m_kPort.m_bottom) * iHeight +
            (int) m_auiOffset[1]);
        afScale[0] = 16.0f * (m_kPort.m_right - m_kPort.m_left) * iWidth;
        afScale[1] = 16.0f * (m_kPort.m_bottom - m_kPort.m_top) * iHeight;

        const NiPoint3 *pkVertex = pkPoly->GetVertices();

        for (unsigned int i = 0; i < uiVerts; i++)
        {
            if (m_kArgs.m_bTexture)
            {
                union
                {
                    float m_afTex[2];
                    unsigned long m_ulST;
                } u;

                u.m_afTex[0] = pkTexture->x;
                u.m_afTex[1] = pkTexture->y;

                *pulReg++ = u.m_ulST;
                pkTexture++;
            }
            
            if (bPackColor)
            {
                *pulReg++ =  SCE_GS_SET_RGBAQ(
                    (int) (pkColor->r * fColorScale),
                    (int) (pkColor->g * fColorScale),
                    (int) (pkColor->b * fColorScale),
                    (int) (pkColor->a * 128.0f), 0x3f800000);
                pkColor++;
            }
            
            *pulReg++ = SCE_GS_SET_XYZF2(
                (int) (afOffset[0] + pkVertex->x * afScale[0]),
                (int) (afOffset[1] + pkVertex->y * afScale[1]),
                m_kRenderData.ScreenZ(pkVertex->z), 0);
            
            pkVertex++;
        }

        // Bump pulReg up to quadword address:
        u_long128* puqQuad = (u_long128*) 
            ((unsigned int) pulReg + ((unsigned int) pulReg & 0xf));
        u_long128* puqPadEnd = &puqData[MIN_QUADS];

        // Add vifnop padding
        while (puqQuad < puqPadEnd)
        {
            *puqQuad++ = 0;
        }
    }

    kData.m_uiStamp = m_uiBuildFrame;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeScreenPolygon(NiScreenPolygon* pkPoly)
{
    for (unsigned int i = 0; i < 2; i++)
    {
        NiScreenPolygon::PS2Data& kData = pkPoly->GetRendererData(i);
        Purge(kData.m_puqData, kData.m_uiStamp);
        kData.m_puqData = NULL;
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderScreenTexture(NiScreenTexture* pkScreenTexture)
{
    m_uiRegIndex = 0;

    NiTexturingProperty* pkTexProp = pkScreenTexture->GetTexturingProperty();
    NiTexture* pkTexture = pkTexProp->GetBaseTexture();
    assert(pkTexture != NULL);

    PrepareTexture(pkTexture, pkTexProp->GetApplyMode(),
        pkTexProp->GetBaseMap()->GetClampMode(),
        NiTexturingProperty::FILTER_NEAREST, 0, 0, false);

    m_pkPrevTexProp = NULL;

    const unsigned long ulAlpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    AddReg(ulAlpha, SCE_GS_ALPHA_1);

    // disable z write:
    const unsigned long ulZBuf = SCE_GS_SET_ZBUF(0, 0, 1);
    AddReg(ulZBuf, SCE_GS_ZBUF_1);

    // disable all tests:
    const unsigned long ulTest =
        SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    AddReg(ulTest, SCE_GS_TEST_1);

    m_pkPrevAlpha = NULL;
    m_pkPrevZ = NULL;

    unsigned long ulScissor = SCE_GS_SET_SCISSOR(0,
        m_kRenderData.GetWidth() - 1, 0, m_kRenderData.GetHeight() - 1);
    AddReg(ulScissor, SCE_GS_SCISSOR_1);

    const unsigned long ulPrim = 
        SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 1, 1, 0, 1, 0, 1, 0, 0);

    // The PRIM field of the Giftag is ignored in REGLIST mode, so add
    // specification of PRIM register to apply packet.

    AddReg(ulPrim, SCE_GS_PRIM);
    m_kVifDma.OpenTag(m_uiRegIndex + 2);
    m_kVifDma.OpenGifADPacket();
    if (m_bTexChange)
    {
        m_kVifDma.SaveFlushPointer();
    }
    m_kVifDma.AddQuads(m_auqGSRegs, m_uiRegIndex);
    m_kVifDma.CloseGifADPacket(m_uiFlush);
    m_uiFlush = NiPS2VifCode::Flush();

    unsigned int uiRects = pkScreenTexture->GetNumScreenRects();
    unsigned int uiRegQWC = (5 * uiRects + 1) / 2;
    bool bPack = (pkScreenTexture->GetRevisionID() != 0);
    unsigned char& ucIndex = pkScreenTexture->GetRendererIndex();

    assert((pkScreenTexture->GetRevisionID() == 0 ||
        pkScreenTexture->GetRendererData(ucIndex).m_uiStamp !=
        m_uiBuildFrame) &&
        "Can not render an object, change it, then render it again in "
        "same frame.");

    ucIndex ^= bPack;

    NiScreenTexture::PS2Data& kData =
        pkScreenTexture->GetRendererData(ucIndex);

    // To make sure a texture transfer gets started before the VIF processes
    // the following FLUSHA command, make sure primitive contains at least 24
    // quadwords after the vifcode that initiates the texture tranfer. The GIF
    // AD packet can have as little as 3 quadwords after that vifcode, so make
    // sure at least more 21 quadwords of data follow. 21 + 1 = 22. (+1 for the
    // DMA tag, which doesn't count towards the 21 quadwords of data).
    enum
    {
        MIN_QUADS = 22
    };
    
    if (kData.m_puqData == NULL || kData.m_uiRects < uiRects)
    {
        Purge(kData.m_puqData, kData.m_uiStamp);
        unsigned int uiQuads = NiMax(2 + uiRegQWC, MIN_QUADS);
        unsigned int uiLines = (uiQuads + 3) / 4;
        kData.m_puqData = (u_long128*)
            NiPS2Allocator::GetAllocator()->MemAlign(64, 64 * uiLines);
        FlushCache(WRITEBACK_DCACHE);
        kData.m_uiRects = uiRects;
        bPack = true;
    }

    m_kVifDma.CloseCallTag(kData.m_puqData);

    if (bPack)
    {
        pkScreenTexture->ClearRevisionID();

        u_long128* puqData = Uncached(kData.m_puqData);
        unsigned int uiQWC = NiMax(1 + uiRegQWC, MIN_QUADS - 1);
        puqData[0] = NiQuad(NiPS2VifCode::Direct(1 + uiRegQWC),
            NiPS2VifCode::Nop(),
            NiPS2DmaTag(uiQWC, NiPS2DmaTag::RET));
        
        const unsigned long ulRegDesc = 
            (SCE_GS_RGBAQ) |
            (SCE_GS_UV << 4) |
            (SCE_GS_XYZF2 << 8) |
            (SCE_GS_UV << 12) |
            (SCE_GS_XYZF2 << 16);
        
        puqData[1] = NiPS2GifTag(1, uiRects, SCE_GIF_REGLIST, 5, ulRegDesc);
        unsigned long* pulReg = (unsigned long*) &puqData[2];
        
        for (unsigned int i = 0; i < uiRects; i++)
        {
            const NiScreenTexture::ScreenRect& kRect =
                pkScreenTexture->GetScreenRect(i);
            
            pulReg[0] = SCE_GS_SET_RGBAQ(
                (int) (kRect.m_kColor.r * 128.0f),
                (int) (kRect.m_kColor.g * 128.0f),
                (int) (kRect.m_kColor.b * 128.0f),
                (int) (kRect.m_kColor.a * 128.0f),
                0);
            
            pulReg[1] = SCE_GS_SET_UV(
                kRect.m_usTexLeft << 4,
                kRect.m_usTexTop << 4);

            int iX, iY;

            iX = kRect.m_sPixLeft;
            if (iX < 0)
            {
                iX += m_kRenderData.GetWidth();
            }

            iY = kRect.m_sPixTop;
            if (iY < 0)
            {
                iY += m_kRenderData.GetHeight();
            }

            // Convert to "primitive coodinate system".
            // Rather than subtracting half a pixel, subtract one-fourth (4),
            // so that the y value will map to the same pixel regardless of the
            // XYOFFSET register, which can vary by half a pixel per frame,
            // whereas m_auiOffset does not change.

            iX = (m_auiOffset[0] + iX << 4) - 4;
            iY = (m_auiOffset[1] + iY << 4) - 4;

            pulReg[2] = SCE_GS_SET_XYZF2(iX, iY, 0, 0);
            
            pulReg[3] = SCE_GS_SET_UV(
                kRect.m_usTexLeft + kRect.m_usPixWidth << 4,
                kRect.m_usTexTop + kRect.m_usPixHeight << 4);
            
            pulReg[4] = SCE_GS_SET_XYZF2(
                iX + (kRect.m_usPixWidth << 4),
                iY + (kRect.m_usPixHeight << 4),
                0, 0);
            
            pulReg += 5;
        }

        // Bump pulReg up to quadword address:
        u_long128* puqQuad = (u_long128*) 
            ((unsigned int) pulReg + ((unsigned int) pulReg & 0xf));
        u_long128* puqPadEnd = &puqData[MIN_QUADS];

        // Add vifnop padding
        while (puqQuad < puqPadEnd)
        {
            *puqQuad++ = 0;
        }
    }

    kData.m_uiStamp = m_uiBuildFrame;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeScreenTextureRendererData(
    NiScreenTexture* pkScreenTexture)
{
    for (unsigned int i = 0; i < 2; i++)
    {
        NiScreenTexture::PS2Data& kData = pkScreenTexture->GetRendererData(i);
        Purge(kData.m_puqData, kData.m_uiStamp);
        kData.m_puqData = NULL;
    }
}