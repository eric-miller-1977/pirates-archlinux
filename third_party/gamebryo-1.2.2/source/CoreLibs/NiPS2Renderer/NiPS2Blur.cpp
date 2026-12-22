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

void NiPS2Renderer::RenderBlur(const NiRect<float> *pkRect, float fAlpha, 
    unsigned int uiEnlargeU, unsigned int uiEnlargeV)
{
    // Implement the technique used in Mark Breugelmans'
    // Anti-Aliasing/Motion Blur Sample.

    unsigned long ulReg;
    NiRect<float> kFill;

    if (pkRect == NULL)
    {
        kFill.m_left = 0.0f;
        kFill.m_right = 1.0f;
        kFill.m_bottom = 0.0f;
        kFill.m_top = 1.0f;
        pkRect = &kFill;
    }

    m_kVifDma.OpenTag(14);
    m_kVifDma.OpenGifADPacket();

    unsigned long ulScissor = GetScissor(*pkRect);
    m_kVifDma.AddADQuad(ulScissor, SCE_GS_SCISSOR_1);

    // Disable Z buffer writes.
    ulReg = SCE_GS_SET_ZBUF(0, 0, 1);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_ZBUF_1);
    m_pkPrevZ = NULL;

    // Sony says never set ZTE to 0, so disable depth test by setting depth
    // test to SCE_GS_ALWAYS.
    ulReg = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_TEST_1);
    m_pkPrevAlpha = NULL;

    fAlpha = NiMin(fAlpha, 1.0f);
    fAlpha = NiMax(fAlpha, 0.0f);
    int iAlpha = (int) (fAlpha * 128.0f);
    ulReg = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD,
        SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CD, iAlpha);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_ALPHA_1);

    ulReg = SCE_GS_SET_TEX0(GetFrontBufferPageAddress() << 5, 
        GetFrontBufferPageWidth(), GetFrontBufferPixelStorageFormat(), 10, 10,
        0, SCE_GS_DECAL, 0, 0, 0, 0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_TEX0_1);

    unsigned int uiFilter = (uiEnlargeU + uiEnlargeV == 0) ?
        SCE_GS_NEAREST : SCE_GS_LINEAR;
    ulReg = SCE_GS_SET_TEX1(1, 0, uiFilter, uiFilter, 0, 0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_TEX1_1);
    m_pkPrevTexProp = NULL;

    ulReg = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_PRIM);

    // The offsets applied to vertex positions and texture coordinates here
    // are the result of trial and error. Other values cause the blurred
    // image to drift. The drifting is only noticeable with alpha values close
    // to 1.0, since the blurred image persists longer in those cases.

    enum
    {
        UVOFFSET = 5
    };

    ulReg = SCE_GS_SET_UV((uiEnlargeU << 4) + UVOFFSET,
        (uiEnlargeV << 4) + UVOFFSET);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_UV);

    unsigned int uiOffsetY = (m_aulXYOffset[m_ucField] >> 32) & 0xf;

    int iX = (m_auiOffset[0] << 4) - 4;
    int iY = (m_auiOffset[1] << 4) - 4 + uiOffsetY;
    
    ulReg = SCE_GS_SET_XYZF2(iX, iY, 0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_XYZF2);
    
    ulReg = SCE_GS_SET_UV(
        (GetFrontBufferWidth() - uiEnlargeU << 4) + UVOFFSET,
        (GetFrontBufferHeight() - uiEnlargeV << 4) + UVOFFSET);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_UV);
    
    ulReg = SCE_GS_SET_XYZF2(
        iX + ((GetBackbufferWidth()) << 4),
        iY + ((GetBackbufferHeight()) << 4),
        0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_XYZF2);
    
    // restore scissor
    m_kVifDma.AddADQuad(m_ulScissor, SCE_GS_SCISSOR_1);

    m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
    m_kVifDma.CloseCntTag();
}