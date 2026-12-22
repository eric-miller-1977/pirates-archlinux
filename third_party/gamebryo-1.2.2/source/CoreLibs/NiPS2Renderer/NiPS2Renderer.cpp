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

#include <NiCamera.h>
#include <NiDitherProperty.h>
#include <NiFogProperty.h>
#include <NiLight.h>
#include <NiLines.h>
#include <NiMaterialProperty.h>
#include <NiParticles.h>
#include <NiRenderedTexture.h>
#include <NiShadeProperty.h>
#include <NiSkinInstance.h>
#include <NiStencilProperty.h>
#include <NiSourceTexture.h>
#include <NiSystem.h>
#include <NiTextureEffect.h>
#include <NiTexturingProperty.h>
#include <NiTriShape.h>
#include <NiTriStrips.h>
#include <NiWireframeProperty.h>
#include <NiZBufferProperty.h>

#include "NiPS2BltSourceData.h"
#include "NiPS2Control.h"
#include "NiPS2Dma.h"
#include "NiPS2DmaTag.h"
#include "NiPS2Dvpasm.h"
#include "NiPS2GifTag.h"
#include "NiPS2Global.h"
#include "NiPS2Macros.h"
#include "NiPS2PackStrips.h"
#include "NiPS2PrePackedBuffers.h"
#include "NiPS2RenderedTextureData.h"
#include "NiPS2Renderer.h"
#include "NiPS2SourceTextureData.h"
#include "NiPS2ThreePassTextureData.h"
#include "NiPS2PaletteData4Bit.h"
#include "NiPS2PaletteData8Bit.h"

//---------------------------------------------------------------------------
#include <NiSystem.h>
static char NDLCopyRight[] NI_UNUSED ="Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
#include <NiVersion.h>
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiPS2);
//---------------------------------------------------------------------------

NiImplementRTTI(NiPS2Renderer, NiRenderer);

unsigned int NiPS2Renderer::ms_auiNiAlphaTestToSce[] =
{
    SCE_GS_ALPHA_ALWAYS,
    SCE_GS_ALPHA_LESS,
    SCE_GS_ALPHA_EQUAL,
    SCE_GS_ALPHA_LEQUAL,
    SCE_GS_ALPHA_GREATER,
    SCE_GS_ALPHA_NOTEQUAL,
    SCE_GS_ALPHA_GEQUAL,
    SCE_GS_ALPHA_NEVER
};

unsigned int NiPS2Renderer::ms_aauiLightAddr[][2] = 
{ 
    { AMB_ADDR, AMB_ADDR },
    { INF_ADDR, INFFAST_ADDR },
    { PNT_ADDR, PNTFAST_ADDR },
    { SPOT_ADDR, SPOTFAST_ADDR }
};

unsigned int NiPS2Renderer::ms_auiFogAddr[] = 
{
    FOGLIN_ADDR,
    FOGSQUARE_ADDR
};

#if !defined(_WIN32)

//---------------------------------------------------------------------------
NiPS2Renderer::NiPS2Renderer(unsigned int uiWidth, unsigned int uiHeight,
    unsigned int uiFBPSM, unsigned int uiZBPSM, bool bZBuffer,
    unsigned int uiMode, bool bFrame, bool b2CircuitBlend,
    unsigned int uiVifDmaSliceCount, unsigned int uiGifDmaSliceCount,
    unsigned int uiClut8MemPages, unsigned int uiClut4MemPages,
    const FrontBufferParams* pkFront) :
    m_kVifDma(uiVifDmaSliceCount),
    m_kGifDma(uiGifDmaSliceCount),
    m_kDeletedBuffers(0),
    m_kDeletedVoid(0)
{
    m_uiMode = uiMode;
    assert(m_uiMode == SCE_GS_NTSC || m_uiMode == SCE_GS_PAL);
    m_uiMaxFrameDeltaTicks =  (m_uiMode == SCE_GS_NTSC) ? 5000000 : 6000000;
    m_uiRenderFrame = m_uiBuildFrame = 0;

#ifdef _DEBUG
    EnumAssert();
    MpgAssert();
#endif

    DPUT_VIF1_FBRST(VIF1_FBRST_RST_M); // reset VIF1

    asm ("
        # enable COP2 (vu0)
        mfc0 $3, $12
        dli $2, 0x40000000
        or $3, $3, $2
        mtc0 $3, $12

        # reset VU1
        cfc2 $3, $vi28
        ori $3, $3, 0x200
        ctc2 $3, $vi28

        sync.p
    " : : : "$3", "$2");

    ResetDMA();

    DPUT_GIF_CTRL(GIF_CTRL_RST_M); // Reset GIF.
    DPUT_GIF_MODE(GIF_MODE_IMT_M); // Enable GIF IMT mode.

    m_uiSkinVerts = m_uiSkinNormals = 0;
    m_pkSkinVerts = m_pkSkinNormals = NULL;

    // Enable VIF1 interrupt handler.
    m_iVif1Hid = AddIntcHandler(INTC_VIF1, TransferTexture, -1);
    assert(m_iVif1Hid >= 0);
    EnableIntc(INTC_VIF1);

    // Enable channel 1 DMA handler
    m_iDma1Hid =
        AddDmacHandler2(DMAC_VIF1, NiPS2Renderer::Dma1Handler, 0, this);
    assert(m_iDma1Hid >= 0);
    EnableDmac(DMAC_VIF1);

    SemaParam kSema;
    kSema.initCount = 1;
    kSema.maxCount = 1;
    m_iSemaDma1 = CreateSema(&kSema);
    assert(m_iSemaDma1 != -1);

    // Disable all VIF1 interrupts except i bit interrupts:
    DPUT_VIF1_ERR(VIF1_ERR_ME0_M | VIF1_ERR_ME1_M);

    m_uiFlush = NiPS2VifCode::Flush();

    m_puqClear = NULL;
    m_puqSwapSprites = NULL;
    m_pkMemoryManager = NULL;
    SetBackgroundColor(NiColor::BLACK);
    m_bVSync = true;

    m_ulDither =
        SCE_GS_SET_DIMX(7, 0, 6, 1, 2, 5, 3, 4, 6, 1, 7, 0, 3, 4, 2, 5);
    m_ulScissor = 0;

    ConfigureVRAM(uiWidth, uiHeight, uiFBPSM, uiZBPSM, bZBuffer, bFrame,
        b2CircuitBlend, uiClut8MemPages, uiClut4MemPages, pkFront);

    ResetTextureStats();
#ifdef NIPROFILE
    ResetClipStatistics();
#endif
}

//---------------------------------------------------------------------------
NiPS2Renderer::~NiPS2Renderer()
{
    RenderWait();
    DeleteSema(m_iSemaDma1);

    NiPS2PrePackedBuffers::FreeAll();

    // Purge all textures so that, if another renderer is created, no textures
    // are marked as still being in memory:
    PurgeAllTextures(true);

    // Disable VIF1 interrupt handler.
    int iHandlers = RemoveIntcHandler(INTC_VIF1, m_iVif1Hid);
    assert(iHandlers >= 0);

    if (iHandlers == 0)
    {
        DisableIntc(INTC_VIF1);
    }

    // Disable DMA channel 1 handler.
    iHandlers = RemoveDmacHandler(DMAC_VIF1, m_iDma1Hid);
    assert(iHandlers >= 0);

    if (iHandlers == 0)
    {
        DisableDmac(DMAC_VIF1);
    }

    // Remove VSync handler:
    sceGsSyncVCallback(NULL);

    DeferredFree(true);
    m_kDeletedVoid.Realloc();

    delete m_pkMemoryManager;
    delete[] m_pkSkinVerts;
    delete[] m_pkSkinNormals;
    delete[] m_puqClear;
    delete[] m_puqSwapSprites;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ConfigureVRAM(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiFBPSM, unsigned int uiZBPSM,
    bool bZBuffer, bool bFrame, bool b2CircuitBlend,
    unsigned int uiClut8MemPages, unsigned int uiClut4MemPages,
    const FrontBufferParams* pkFront)
{
    // Wait for DMA channels to become idle so that, for example, deletion
    // and reallocation of clear sprites does not disturb in-progress DMA.
    NiPS2Dma::Wait1();
    NiPS2Dma::Wait2();

#ifdef _DEBUG
    assert(ValidFrameBufferWidth(uiWidth));
    assert(ValidBufferFormats(uiFBPSM, uiZBPSM, bZBuffer));
    assert(pkFront == NULL || ValidFrameBufferWidth(pkFront->m_uiWidth));
#endif

    m_kRenderData.Init(uiWidth, uiHeight, uiZBPSM);
    m_uiBackBuffer = 0;
    m_bFrame = bFrame;
    m_b2CircuitBlend = b2CircuitBlend;
    m_bZBuffer = bZBuffer;

    m_uiBackFBW = m_uiOrigFBW = uiWidth >> 6;
    unsigned int uiBackBufferPages = GetPagesPerBuffer(m_uiBackFBW, uiFBPSM,
        uiHeight);
    m_auiFBP[0] = m_auiOrigFBP[0] = 0;
    m_auiFBP[1] = m_auiOrigFBP[1] = uiBackBufferPages;
    m_aulFrame[0] = SCE_GS_SET_FRAME(m_auiFBP[0], m_uiBackFBW, uiFBPSM, 0);
    m_uiBackFBPSM = m_uiOrigFBPSM = uiFBPSM;
    
    unsigned int uiAvailablePage = uiBackBufferPages;

    delete[] m_puqSwapSprites;

    unsigned int uiOldFBPSM = m_kFront.m_uiFBPSM;

    if (pkFront == NULL)
    {
        m_kFront.m_uiWidth = uiWidth;
        m_kFront.m_uiHeight = uiHeight;
        m_kFront.m_uiFBPSM = uiFBPSM;
        m_uiFrontFBW = m_uiBackFBW;
        uiAvailablePage += uiBackBufferPages;
        m_aulFrame[1] = SCE_GS_SET_FRAME(m_auiFBP[1], m_uiBackFBW, uiFBPSM, 0);
        m_puqSwapSprites = NULL;
    }
    else
    {
        m_kFront = *pkFront;
        m_uiFrontFBW = pkFront->m_uiWidth >> 6;
        uiAvailablePage += GetPagesPerBuffer(m_uiFrontFBW, pkFront->m_uiFBPSM,
            pkFront->m_uiHeight);
        m_aulFrame[1] = SCE_GS_SET_FRAME(m_auiFBP[1], m_uiFrontFBW,
            pkFront->m_uiFBPSM, 0);
        CreateSwapSprites(uiWidth, uiHeight);
    }

    if (m_bZBuffer)
    {
        m_uiZPSM = uiZBPSM;
        m_uiZBP = uiAvailablePage;
        uiAvailablePage += GetPagesPerBuffer(m_uiBackFBW, m_uiZPSM, uiHeight);
    }
    else
    {
        m_uiZBP = 0;
        m_uiZPSM = 0;
    }

    m_auiOffset[0] = 2048 - uiWidth / 2;
    m_auiOffset[1] = 2048 - uiHeight / 2;
    m_aulXYOffset[1] = SCE_GS_SET_XYOFFSET(m_auiOffset[0] << 4, 
        m_auiOffset[1] << 4);
    UseHalfPixelOffset(bFrame);
    CreateClearSprites(uiWidth, uiHeight);

    // We will ignore Gamebryo's NiDitherProperty if the back buffer pixel
    // storage format contains 8 bits per color channel.
    m_b24BitRGB = (m_uiBackFBPSM == SCE_GS_PSMCT32 ||
        m_uiBackFBPSM == SCE_GS_PSMCT24);

    // Wipe out anything in the DMA buffers since they could have references
    // to swap sprite data.

    m_kVifDma.Reset();
    m_kGifDma.StartNewTransfer(false);

    // Setting sceGsResetGraph's first argument to 0 on calls after the
    // renderer's intial creation preserves GS registers. However, the flicker
    // is less severe if we do a full reset when the framebuffer pixel mode
    // changes.
    bool bFullGSReset = (m_pkMemoryManager == NULL) ||
        (uiOldFBPSM != m_kFront.m_uiFBPSM);
    
    sceGsResetGraph(!bFullGSReset, true, m_uiMode, bFrame);

    if (bFullGSReset)
    {
        unsigned long ulReg;
        m_kVifDma.OpenTag(5);
        m_kVifDma.OpenGifADPacket();
        
        ulReg = SCE_GS_SET_PRMODECONT(1);
        m_kVifDma.AddADQuad(ulReg, SCE_GS_PRMODECONT);
        
        ulReg = SCE_GS_SET_COLCLAMP(1);
        m_kVifDma.AddADQuad(ulReg, SCE_GS_COLCLAMP);
        
        m_kVifDma.CloseGifADPacket(NiPS2VifCode::Nop());
        m_kVifDma.CloseCntTag();
        
        // Set m_eClampMode to bogus value to force later initialization
        // the CLAMP register.        
        m_eClampMode = NiTexturingProperty::CLAMP_MAX_MODES;
    }

    // Initialize the VRAM manager.
    unsigned int uiTextureStartBlock = uiAvailablePage *
        NiPS2VramManager::BLOCKS_PER_PAGE;

    if (m_pkMemoryManager != NULL)
    {
        PurgeAllTextures(true);
        delete m_pkMemoryManager;
    }
    m_pkMemoryManager = new NiPS2VramManager(uiTextureStartBlock,
        uiClut8MemPages, uiClut4MemPages);
    assert(m_pkMemoryManager != NULL);
    m_pkPrevTextureData = NULL;

    // sceGsResetGraph unregisters VSync handler, so we have to re-register
    // VSync handler every time sceGsResetGraph is called.
    m_eFrameState = FRAME_IDLE;
    m_iVSyncThreadId = -1;
    sceGsSyncVCallback(VSyncHandler);

    // To avoid displaying random VRAM on screen, clear a buffer, do a swap,
    // and wait for VSync before calling ResetDisplayPosition:
    ResetDisplayFrameBuffers();
    BeginFrame();
    ClearBuffer(NULL, CLEAR_BACKBUFFER);
    
    if (m_puqSwapSprites != NULL)
    {
        // Normally, the swap sprites for one frame are prepended to the DMA
        // transfer for the next frame. For this frame, we append them to the
        // frame's own DMA transfer so that the display is cleared as soon as
        // possible.

        m_kVifDma.AddCallTag(m_puqSwapSprites);
    }

    m_bRenderToTexture = false;
    SwapBuffers();
    sceGsSyncV(0);
    ResetDisplayPosition();

    unsigned long ulPMODE = m_b2CircuitBlend ?
        SCE_GS_SET_PMODE(1, 1, 0, 1, 0, 0, 0x80) :
        SCE_GS_SET_PMODE(1, 0, 0, 1, 0, 0, 0xff);
    DPUT_GS_PMODE(ulPMODE);
    unsigned long ulSMODE2 = SCE_GS_SET_SMODE2(true, bFrame, 0);
    DPUT_GS_SMODE2(ulSMODE2);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreateClearSprites(unsigned int uiWidth, 
    unsigned int uiHeight)
{
    assert((uiWidth % 32) == 0);

    unsigned int uiSprites = uiWidth / 32;
    unsigned int uiSpriteQuads = 2 * uiSprites;
    delete[] m_puqClear;
    m_puqClear = new u_long128[2 + uiSpriteQuads];
    m_puqClear[0] = NiQuad(
        NiPS2VifCode::Direct(uiSpriteQuads + 1),
        NiPS2VifCode::Nop(),
        NiPS2DmaTag(uiSpriteQuads + 1, NiPS2DmaTag::RET));

    m_puqClear[1] = NiPS2GifTag(1, uiSpriteQuads, SCE_GIF_PACKED, 1,
        SCE_GIF_PACKED_AD);
    u_long128* puqData = &m_puqClear[2];

    unsigned int uiX = m_auiOffset[0] << 4;
    unsigned int uiYTop = m_auiOffset[1] << 4;
    unsigned int uiYBottom = (uiHeight + m_auiOffset[1]) << 4;
    for (unsigned int i = 0; i < uiSprites; i++)
    {
        unsigned long ulReg;

        ulReg = SCE_GS_SET_XYZF(uiX, uiYTop, 0, 0);
        puqData[0] = NiPS2ADRegister(ulReg, SCE_GS_XYZF2);
        uiX += (32 << 4);
        ulReg = SCE_GS_SET_XYZF(uiX, uiYBottom, 0, 0);
        puqData[1] = NiPS2ADRegister(ulReg, SCE_GS_XYZF2);
        puqData += 2;
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreateSwapSprites(unsigned int uiWidth,
    unsigned int uiHeight)
{
    unsigned int uiSprites = m_kFront.m_uiWidth / 32;
    unsigned int uiQuads = 12 + 4 * uiSprites;
    unsigned int uiLines = (uiQuads + 3) / 4;

    m_puqSwapSprites = (u_long128*) NiPS2Allocator::GetAllocator()->MemAlign(
        64, uiLines * 64);
    FlushCache(WRITEBACK_DCACHE);

    u_long128* puqData = Uncached(m_puqSwapSprites);

    puqData[0] = NiQuad(
        NiPS2VifCode::Direct(uiQuads - 1),
        NiPS2VifCode::Nop(),
        NiPS2DmaTag(uiQuads - 1, NiPS2DmaTag::RET));

    puqData[1] = NiPS2GifTag(1, uiQuads - 2, SCE_GIF_PACKED, 1,
        SCE_GIF_PACKED_AD);

    FillSwapSpriteSetup();

    puqData = &puqData[12];

    unsigned int uiX = 0;
    unsigned int uiU = 0;

    unsigned int uiYTop = 0;
    unsigned int uiYBottom = m_kFront.m_uiHeight << 4;

    unsigned int uiVTop = 0;
    unsigned int uiVBottom = uiHeight << 4;

    unsigned int uiTextureDelta = (uiWidth << 4) / uiSprites;

    for (unsigned int i = 0; i < uiSprites; i++)
    {
        unsigned long ulReg;

        ulReg = SCE_GS_SET_UV(uiU, uiVTop);
        puqData[0] = NiPS2ADRegister(ulReg, SCE_GS_UV);

        ulReg = SCE_GS_SET_XYZF(uiX, uiYTop, 0, 0);
        puqData[1] = NiPS2ADRegister(ulReg, SCE_GS_XYZF2);

        uiU += uiTextureDelta;
        ulReg = SCE_GS_SET_UV(uiU, uiVBottom);
        puqData[2] = NiPS2ADRegister(ulReg, SCE_GS_UV);

        uiX += (32 << 4);
        ulReg = SCE_GS_SET_XYZF(uiX, uiYBottom, 0, 0);
        puqData[3] = NiPS2ADRegister(ulReg, SCE_GS_XYZF2);

        puqData += 4;
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::FillSwapSpriteSetup()
{
    u_long128* puqData = Uncached(m_puqSwapSprites);

    // quad 0 and quad 1, the dmatag and giftag, are filled in by
    // CreateSwapSprites.

    puqData[2] = NiPS2ADRegister(SCE_GS_SET_XYOFFSET(1 << 3, 1 << 3),
        SCE_GS_XYOFFSET_1);

    unsigned long ulScissor = SCE_GS_SET_SCISSOR(0, m_kFront.m_uiWidth - 1,
        0, m_kFront.m_uiHeight - 1);
    puqData[3] = NiPS2ADRegister(ulScissor, SCE_GS_SCISSOR_1);

    unsigned long ulZBUF = SCE_GS_SET_ZBUF(0, 0, 1);
    puqData[4] = NiPS2ADRegister(ulZBUF, SCE_GS_ZBUF_1);

    unsigned long ulTest = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1,
        SCE_GS_ZALWAYS);
    puqData[5] = NiPS2ADRegister(ulTest, SCE_GS_TEST_1);

    float fAlpha = NiMin(m_kFront.m_fAlphaBlur, 1.0f);
    fAlpha = NiMax(fAlpha, 0.0f);
    int iAlpha = (int) (fAlpha * 128.0f);
    unsigned long ulAlpha = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CD, SCE_GS_ALPHA_CS,
        SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, iAlpha);
    puqData[6] = NiPS2ADRegister(ulAlpha, SCE_GS_ALPHA_1);

    unsigned long ulDither = SCE_GS_SET_DTHE(m_kFront.m_bDither);
    puqData[7] = NiPS2ADRegister(ulDither, SCE_GS_DTHE);

    unsigned long ulTex0 = SCE_GS_SET_TEX0(m_auiFBP[0] << 5,
        m_uiBackFBW, m_uiBackFBPSM, 10, 10, 0, SCE_GS_DECAL, 0, 0, 0, 0, 0);
    puqData[8] = NiPS2ADRegister(ulTex0, SCE_GS_TEX0_1);

    assert(m_kFront.m_uiFilter == SCE_GS_NEAREST ||
        m_kFront.m_uiFilter == SCE_GS_LINEAR);
    unsigned long ulTex1 = SCE_GS_SET_TEX1(1, 0, m_kFront.m_uiFilter,
        m_kFront.m_uiFilter, 0, 0, 0);
    puqData[9] = NiPS2ADRegister(ulTex1, SCE_GS_TEX1_1);

    puqData[10] = NiPS2ADRegister(m_aulFrame[1], SCE_GS_FRAME_1);

    bool bAlpha = (iAlpha != 0);
    unsigned long ulPrim = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0,
        bAlpha, 0, 1, 0, 0);
    puqData[11] = NiPS2ADRegister(ulPrim, SCE_GS_PRIM);
}

//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::PagePixelHeightLog(unsigned int uiFBPSM)
{
    return (uiFBPSM == SCE_GS_PSMCT16 || uiFBPSM == SCE_GS_PSMCT16S ||
        uiFBPSM == SCE_GS_PSMZ16 || uiFBPSM == SCE_GS_PSMZ16S) ? 6 : 5;
}

//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetPagesPerBuffer(unsigned int uiFBW,
    unsigned int uiFBPSM, unsigned int uiHeight)
{
    unsigned int uiPagePixelHeightLog = PagePixelHeightLog(uiFBPSM);
    unsigned int uiPagePixelHeight = 1 << uiPagePixelHeightLog;
    unsigned int uiBufferPageHeight = (uiHeight + uiPagePixelHeight - 1) >>
        uiPagePixelHeightLog;
    return uiFBW * uiBufferPageHeight;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::UseHalfPixelOffset(bool bEnable)
{
    m_aulXYOffset[0] = bEnable ?  
        SCE_GS_SET_XYOFFSET(m_auiOffset[0] << 4, 
            (m_auiOffset[1] << 4) + (1 << 3)) :
        m_aulXYOffset[1];
}

#ifndef NDEBUG
//---------------------------------------------------------------------------
void NiPS2Renderer::MpgAssert()
{
    // Preamble size must be exact since the preamble code falls thru to the
    // control code. Other sizes don't have to be exact, since code for those
    // blocks jumps back to the control code when done.

    assert(g_kPreambleMpgCode.GetNum() == PREAMBLE_SIZE);

    assert(g_kEmitLightMpgCode.GetNum() <= EMIT_SIZE);
    assert(g_kMoveAlphaMpgCode.GetNum() <= MOVEALPHA_SIZE);
    assert(g_kAmbLightMpgCode.GetNum() <= AMB_SIZE);
    assert(g_kInfLightFastMpgCode.GetNum() <= INFFAST_SIZE);
    assert(g_kInfLightMpgCode.GetNum() <= INF_SIZE);
    assert(g_kPntLightFastMpgCode.GetNum() <= PNTFAST_SIZE);
    assert(g_kPntLightMpgCode.GetNum() <= PNT_SIZE);
    assert(g_kSpotLightFastMpgCode.GetNum() <= SPOTFAST_SIZE);
    assert(g_kSpotLightMpgCode.GetNum() <= SPOT_SIZE);

    assert((&g_pkFogMpgCodes)[0]->GetNum() <= FOGLIN_SIZE);
    assert((&g_pkFogMpgCodes)[1]->GetNum() <= FOGSQUARE_SIZE);

    assert(g_kParticleMpgCode.GetNum() +
        (&g_pkWireParticleStoreMpgCodes)[0]->GetNum() <= PARTICLE_SIZE);
    assert(g_kParticleMpgCode.GetNum() +
        (&g_pkWireParticleStoreMpgCodes)[1]->GetNum() <= PARTICLE_SIZE);
    assert(g_kParticleMpgCode.GetNum() +
        (&g_pkWireParticleStoreMpgCodes)[2]->GetNum() <= PARTICLE_SIZE);
    assert(g_kParticleMpgCode.GetNum() +
        (&g_pkWireParticleStoreMpgCodes)[3]->GetNum() <= PARTICLE_SIZE);

    assert(g_kProject3MpgCode.GetNum() <= PROJECT3_SIZE);
    assert(g_kProject2MpgCode.GetNum() <= PROJECT2_SIZE);
    assert(g_kProject3FogMpgCode.GetNum() <= PROJECT3FOG_SIZE);
    assert(g_kProject3DynTexMpgCode.GetNum() <= PROJECT3DYNTEX_SIZE);
    assert(g_kProject3TexVertMpgCode.GetNum() <= PROJECT3TEXVERT_SIZE);

    assert(g_kTexTransVertMpgCode.GetNum() <= TEXTRANSVERT_SIZE);
    assert(g_kTexTransTexMpgCode.GetNum() <= TEXTRANSTEX_SIZE);
    assert(g_kSphereMapMpgCode.GetNum() <= SPHEREMAP_SIZE);
    assert(g_kSkinVertMpgCode.GetNum() <= SKINVERT_SIZE);
    assert(g_kSkinVertMpgCode.GetNum() <= SKINVERTNORM_SIZE);

    assert(g_kUncompressColorMpgCode.GetNum() <= UNCOMPRESSCOLOR_SIZE);
    assert(g_kUncompressNormalMpgCode.GetNum() <= UNCOMPRESSNORMAL_SIZE);
    assert(g_kUncompressTexMpgCode.GetNum() <= UNCOMPRESSTEX_SIZE);
    assert(g_kUncompressWeightMpgCode.GetNum() <= UNCOMPRESSWEIGHT_SIZE);

    assert(g_kLinesMpgCode.GetNum() <= LINES_SIZE);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::EnumAssert()
{
    // These assertions make sure various enumerations have not changed.

    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_ALWAYS] == 1);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_LESS] == 2);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_EQUAL] == 4);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_LESSEQUAL] == 3);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_GREATER] == 6);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_NOTEQUAL] == 7);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_GREATEREQUAL] == 5);
    assert(ms_auiNiAlphaTestToSce[NiAlphaProperty::TEST_NEVER] == 0);

    assert(ms_aauiLightAddr[NiDynamicEffect::AMBIENT_LIGHT][0] == AMB_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::AMBIENT_LIGHT][1] == AMB_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::DIR_LIGHT][0] == INF_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::DIR_LIGHT][1] == INFFAST_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::POINT_LIGHT][0] == PNT_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::POINT_LIGHT][1] == PNTFAST_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::SPOT_LIGHT][0] == SPOT_ADDR);
    assert(ms_aauiLightAddr[NiDynamicEffect::SPOT_LIGHT][1] == SPOTFAST_ADDR);

    assert(ms_auiFogAddr[NiFogProperty::FOG_Z_LINEAR] == FOGLIN_ADDR);
    assert(ms_auiFogAddr[NiFogProperty::FOG_RANGE_SQ] == FOGSQUARE_ADDR);
}
#endif // NDEBUG

//---------------------------------------------------------------------------
void NiPS2Renderer::ResetTextureStats()
{
    m_pkMemoryManager->ResetFrameStats();
    NiPS2VramBltTxfr::ResetStats();
    m_uiTextureTransferCount = m_uiTextureTransferCountUnique =
        m_uiTexturePurges = 0;
}

//---------------------------------------------------------------------------
const char* NiPS2Renderer::GetDriverInfo()
{
    return NULL;
}

//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetFlags()
{
    return
        CAPS_MIPMAP |
        CAPS_POW2_TEXT |
        CAPS_HARDWARE |
        CAPS_PALETTIZED |
        CAPS_ALPHA |
        CAPS_HARDWARESKINNING;
}

//---------------------------------------------------------------------------
const NiPixelFormat* 
NiPS2Renderer::FindClosestPixelFormat(NiTexture::FormatPrefs& kFmtPrefs)
{
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
    {
        return &NiPixelFormat::RGBA32;
    }

    bool bAlpha = (kFmtPrefs.m_eAlphaFmt != NiTexture::FormatPrefs::NONE);

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        return bAlpha ?
            &NiPS2SourceTextureData::RGBA5551 :
            &NiPS2SourceTextureData::RGB555;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8)
    {
        return bAlpha ? &NiPixelFormat::PALA8 : &NiPixelFormat::PAL8;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        return bAlpha ? &NiPixelFormat::RGBA32 : &NiPixelFormat::RGB24;
    }

    return 0;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::BeginFrame()
{
    static unsigned int suiLastTime = 0;
    unsigned int uiTime;

    asm __volatile__("mfc0 %0, $9" : "=r" (uiTime));
    unsigned int uiDelta = (uiTime > suiLastTime) ?
        (uiTime - suiLastTime) :
        (uiTime + (UINT_MAX - suiLastTime));

    suiLastTime = uiTime;

    // CSR.FIELD is updated at end of VSync. If we read it immediately after
    // VSync returns, we know it hasn't been updated yet.

    // If application is rendering at 60fps NTSC (or 50fps PAL) 
    // in frame mode, use half pixel offset.
    m_ucField = (uiDelta < m_uiMaxFrameDeltaTicks) ? 
        (((DGET_GS_CSR() >> 13) & 1) ^ 1) : 0;

    if (m_puqSwapSprites != NULL)
    {
        m_kVifDma.AddCallTag(m_puqSwapSprites);
    }

    m_kVifDma.OpenTag(7);
    m_kVifDma.OpenGifADPacket();
    m_kVifDma.SaveFlushPointer();
    m_kVifDma.AddADQuad(m_aulFrame[m_uiBackBuffer], SCE_GS_FRAME_1);
    m_kVifDma.AddADQuad(m_aulXYOffset[m_ucField], SCE_GS_XYOFFSET_1);
    m_kVifDma.AddADQuad(m_ulDither, SCE_GS_DIMX);
    m_kVifDma.AddADQuad(SCE_GS_SET_DTHE(0), SCE_GS_DTHE);
    m_kVifDma.AddADQuad(m_ulScissor, SCE_GS_SCISSOR_1);

    m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
    m_kVifDma.CloseCallTag(&g_kVifInitTag);

    m_kCode.BeginFrame();
    m_pkPrevFog = NULL;
    m_pkPrevZ = NULL;
    m_pkPrevAlpha = NULL;
    m_kArgs.m_bFog = false;
    m_pkPrevTexProp = NULL;
    m_pkDither = NULL;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderWait()
{
    // Wait for renderer's last DMA channel 1 transfer to complete by waiting
    // for interrupt handler to signal semaphore.
    WaitSema(m_iSemaDma1);

    // Waiting on the semaphore ensures that any channel 1 DMA transfer
    // started by the renderer is done. Do a Wait1 in case the app has sent
    // packets of its own to VIF1.
    NiPS2Dma::Wait1();

    // Wait until DMA channel 2 is idle in case the last thing done in the 
    // last frame was an ImageBlt.
    NiPS2Dma::Wait2();

    // Wait until VU1 is idle.
    while (VU1Busy())
    {
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SwapBuffers()
{
    if (m_bRenderToTexture)
        return;

    m_kVifDma.AddEndTag();

    FlushCache(WRITEBACK_DCACHE);

    // Record EE time prior to waiting for VU1 and waiting for VSync.
    m_uiFrameTimeEE = NiGetPerformanceCounter() - m_uiFrameTimeStart;

    RenderWait();

    if (m_bVSync)
    {
        m_iVSyncThreadId = GetThreadId();
        SleepThread();
        m_iVSyncThreadId = -1;
        // Execution will resume after VSync interrupt handler wakes up the
        // thread.
    }
    else
    {
        // If m_bSync is false, the VSync handler does not flip the display. 
        FlipDisplay();
    }

    if (m_puqSwapSprites == NULL)
    {
        m_uiBackBuffer ^= 1;
    }

    // Start EE and VU1 timers.
    m_uiFrameTimeStart = NiGetPerformanceCounter();

#if defined(_DEBUG) & defined(SN_TARGET_PS2)
    // Enable VU1 debugging
    unsigned int uiFBRST;
    asm("cfc2 %0, $vi28" : "=r" (uiFBRST));
    uiFBRST |= 0x400;
    asm __volatile__("ctc2 %0, $vi28" : : "r" (uiFBRST));
#endif
    // The magic offset of 48 here and in TransferTexture() comes from the fact
    // that the last dma tag in a texture transfer is always an end tag
    // followed by two quadwords of data. That makes the offset between the end
    // tag and the start tag for the next texture 48 bytes: 16 bytes for the
    // dma tag plus 32 bytes for the two quadwords of data.
    DPUT_D2_TADR((unsigned int) m_kGifDma.GetHead() - 48);

    m_eFrameState = FRAME_WAIT_DMA1;
    m_kVifDma.Send();

    m_pkMemoryManager->EndFrame();
    NiPS2PrePackedBuffers::EndFrame();

    m_uiRenderFrame = m_uiBuildFrame++;
    DeferredFree(false);

    m_kGifDma.StartNewTransfer(true);
    m_kRenderData.EndFrame();
    
    BeginFrame();

    if (m_pkPrevTextureData != NULL)
    {
        m_pkPrevTextureData->ClearRendLock();
        m_pkPrevTextureData = NULL;
    }
}

//---------------------------------------------------------------------------
int NiPS2Renderer::VSyncHandler(int iCa)
{
    NiPS2Renderer* pkRenderer = (NiPS2Renderer*) ms_pkRenderer;

    // If a lanuched frame has finished rendering, flip the display:
    if (pkRenderer->m_eFrameState == FRAME_WAIT_VSYNC && 
        !NiPS2Dma::Busy2() && !VU1Busy())
    {
        pkRenderer->FlipDisplay();
        pkRenderer->m_eFrameState = FRAME_IDLE;
    }

    // If the thread put itself to sleep in SwapBuffers, wake it up:
    if (pkRenderer->m_iVSyncThreadId != -1)
    {
        iWakeupThread(pkRenderer->m_iVSyncThreadId);
    }

    ExitHandler();
    return 0;
}

//---------------------------------------------------------------------------
int NiPS2Renderer::Dma1Handler(int iCh, void* pvArg, void* pvAddr)
{
    NiPS2Renderer* pkRenderer = (NiPS2Renderer*) ms_pkRenderer;

    if (pkRenderer->m_eFrameState == FRAME_WAIT_DMA1)
    {
        assert((DGET_D1_CHCR() & (0x80000000)) == 0); // check IRQ

        pkRenderer->m_uiFrameTimeVU1 = NiGetPerformanceCounter() -
            pkRenderer->m_uiFrameTimeStart;
        if (pkRenderer->m_bVSync)
        {
            pkRenderer->m_eFrameState = FRAME_WAIT_VSYNC;
        }
        iSignalSema(pkRenderer->m_iSemaDma1);
    }

    ExitHandler();
    return 0;
}

//---------------------------------------------------------------------------
int NiPS2Renderer::TransferTexture(int iCa)
{
#ifndef NDEBUG
    if ((DGET_D2_CHCR() & D_CHCR_STR_M) != 0)
    {
        scePrintf(
            "FATAL ERROR: "
            "DMA channel 2 not idle in VIF1 interrupt handler!\n"
            "VIF1_CODE=0x%x VIF1_STAT=0x%x VIF1_ERR=0x%x VIF1_MARK=%d\n", 
            DGET_VIF1_CODE(), DGET_VIF1_STAT(), DGET_VIF1_ERR(),
            DGET_VIF1_MARK());
        assert(0);
    }

    unsigned int uiStat = DGET_VIF1_STAT();

    if ((uiStat & VIF1_STAT_INT_M) == 0 ||
        (uiStat & (VIF1_STAT_ER0_M | VIF1_STAT_ER1_M)) != 0)
    {
        scePrintf("FATAL_ERROR: Bad VIF1 Interrupt. VIF1_STAT=0x%x\n",
            DGET_VIF1_STAT());
        assert(0);
    }
#endif

    // Start transferring next texture
    NiPS2Dma::ChainSend2((void*) (DGET_D2_TADR() + 48));

    // Restart VIF1
    DPUT_VIF1_FBRST(VIF1_FBRST_STC_M);

    ExitHandler();
    return 0;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::DeferredFree(bool bFreeAll)
{
    int i;

    // When an item is removed from an NiTSet, the last item fills in the
    // empty slot, so it is more convenient to iterate throught the NiTSet
    // backwards:
    for (i = m_kDeletedVoid.GetSize() - 1; i >= 0; i--)
    {
        const FreeBuffer* pkFreeBuffer = &m_kDeletedVoid.GetAt(i);
        if (bFreeAll || pkFreeBuffer->m_uiStamp != m_uiRenderFrame)
        {
            NiPS2Allocator::GetAllocator()->Free(pkFreeBuffer->m_pvFreeMem);
            m_kDeletedVoid.RemoveAt(i);
        }
    }

    for (i = m_kDeletedBuffers.GetSize() - 1; i >= 0; i--)
    {
        NiPS2PrePackedBuffers* pkBuffers = m_kDeletedBuffers.GetAt(i);

        if (bFreeAll || pkBuffers->GetStamp() != m_uiRenderFrame)
        {
            delete[] pkBuffers;
            m_kDeletedBuffers.RemoveAt(i);
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CheckFrameCompletion()
{
    if (!NiPS2Dma::Busy1())
    {
        m_uiRenderFrame = m_uiBuildFrame;
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ClearBuffer(const NiRect<float> *pkRect,
    unsigned int uiMode)
{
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

    m_kVifDma.OpenTag(10);
    m_kVifDma.OpenGifADPacket();

    unsigned long ulScissor = GetScissor(*pkRect);
    if (ulScissor != m_ulScissor)
    {
        m_kVifDma.AddADQuad(ulScissor, SCE_GS_SCISSOR_1);
    }

    bool bClearZ = ((uiMode & CLEAR_ZBUFFER) != 0);
    assert(!bClearZ || m_bZBuffer);
    ulReg = SCE_GS_SET_ZBUF(m_uiZBP, m_uiZPSM, !bClearZ);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_ZBUF_1);

    // force ZBUF register to be set next time a primitive is renderered:
    m_pkPrevZ = NULL;

    if (uiMode & CLEAR_BACKBUFFER)
    {
        // Sony says never set ZTE to 0, so disable depth test by setting depth
        // test to SCE_GS_ALWAYS.
        ulReg = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    else
    {
        // Enable alpha testing, set the alpha test method to always fail,
        // and set the AFAIL field so that the zbuffer is updated when the
        // alpha test fails.
        ulReg = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_ZB_ONLY,
            0, 0, 1, SCE_GS_ZALWAYS);
    }

    // force TEST register to be set next time a primitive is renderered:
    m_pkPrevAlpha = NULL;

    m_kVifDma.AddADQuad(ulReg, SCE_GS_TEST_1);

    ulReg = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0, 0, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_PRIM);
    m_kVifDma.AddADQuad(m_ulBackground, SCE_GS_RGBAQ);

    if (!m_bRenderToTexture)
    {
        m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
        m_kVifDma.CloseCallTag(m_puqClear);
    }
    else
    {
        unsigned int uiX, uiY;
        uiX = (int) (pkRect->m_left * m_kRenderData.GetWidth()) +
            m_auiOffset[0] << 4;
        uiY = (int) ((1.0f - pkRect->m_bottom) * m_kRenderData.GetHeight()) +
            m_auiOffset[1] << 4;
        ulReg = SCE_GS_SET_XYZF(uiX, uiY, 0, 0);
        m_kVifDma.AddADQuad(ulReg, SCE_GS_XYZF2);

        uiX = (int) (pkRect->m_right * m_kRenderData.GetWidth()) +
            m_auiOffset[0] << 4;
        uiY = (int) ((1.0f - pkRect->m_top) * m_kRenderData.GetHeight()) +
            m_auiOffset[1] << 4;
        ulReg = SCE_GS_SET_XYZF(uiX, uiY, 0, 0);
        m_kVifDma.AddADQuad(ulReg, SCE_GS_XYZF2);
        m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
        m_kVifDma.CloseCntTag();
    }

    if (m_ulScissor != ulScissor)
    {
        ApplyScissor();
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SetBackgroundColor(const NiColor &kColor)
{
    m_ulBackground = SCE_GS_SET_RGBAQ(
        (int) (kColor.r * 255.0f),
        (int) (kColor.g * 255.0f), 
        (int) (kColor.b * 255.0f), 0x80, 0);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SetBackgroundColor(const NiColorA& kColor)
{
    m_ulBackground = SCE_GS_SET_RGBAQ(
        (int) (kColor.r * 255.0f),
        (int) (kColor.g * 255.0f), 
        (int) (kColor.b * 255.0f),
        (int) (kColor.a * 128.0f), 0);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::GetBackgroundColor(NiColorA& kColor)
{
    kColor.r = ((int) (m_ulBackground       & 0xff)) * (1.0f / 255.0f);
    kColor.g = ((int) (m_ulBackground >> 8  & 0xff)) * (1.0f / 255.0f);
    kColor.b = ((int) (m_ulBackground >> 16 & 0xff)) * (1.0f / 255.0f);
    kColor.a = ((int) (m_ulBackground >> 24 & 0xff)) * (1.0f / 128.0f);
}

//---------------------------------------------------------------------------
unsigned long NiPS2Renderer::GetEmit(float fScale) const
{
    // When converting from float to fixed, it is important to convert to int,
    // not unsigned int. There is no hardware instruction to convert to
    // unsigned int, so such conversions get done in software.

    int aiScaledColor[4];
    NiColorA kEmit;
    
    m_kRenderData.GetDefaultColor(kEmit);

    aiScaledColor[0] = (int) (fScale * kEmit.r);
    aiScaledColor[1] = (int) (fScale * kEmit.g);
    aiScaledColor[2] = (int) (fScale * kEmit.b);
    aiScaledColor[3] = (int) (128.0f * kEmit.a);

    unsigned long ulEmit = SCE_GS_SET_RGBAQ(aiScaledColor[0], 
        aiScaledColor[1], aiScaledColor[2], aiScaledColor[3], 0x3f800000);

    return ulEmit;
}

//---------------------------------------------------------------------------
unsigned long NiPS2Renderer::GetScissor(const NiRect<float>& kPort)
{
    assert(kPort.m_left <= kPort.m_right);
    assert(kPort.m_bottom <= kPort.m_top);

    unsigned int auiScissor[4];

    float fW = (int) m_kRenderData.GetWidth();
    auiScissor[0] = (int) (kPort.m_left * fW);
    auiScissor[1] = (int) (kPort.m_right * fW) - 1;

    float fH = (int) m_kRenderData.GetHeight();
    auiScissor[2] = (int) ((1.0f - kPort.m_top) * fH);
    auiScissor[3] = (int) ((1.0f - kPort.m_bottom) * fH) - 1;
    unsigned long ulScissor = SCE_GS_SET_SCISSOR(auiScissor[0], auiScissor[1],
        auiScissor[2], auiScissor[3]);
    return ulScissor;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyScissor()
{
    m_kVifDma.OpenTag(3);
    m_kVifDma.OpenGifADPacket();
    m_kVifDma.AddADQuad(m_ulScissor, SCE_GS_SCISSOR_1);
    m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
    m_kVifDma.CloseCntTag();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::MakeFrustumMatrix(const NiMatrix4& kWorldToCameraT,
    float fXRatio, float fYRatio, const NiFrustum& kFrustum,
    NiMatrix4& kFrustumMatrix)
{
    NiPoint4 akPlane[4];

    // Calculate each plane in camera space

    float fCenterRange, fHalfRange;

    fCenterRange = 0.5f * (kFrustum.m_fRight + kFrustum.m_fLeft);
    fHalfRange = 0.5f * (kFrustum.m_fRight - kFrustum.m_fLeft) * fXRatio;
    float fLeft = fCenterRange - fHalfRange;
    float fRight = fCenterRange + fHalfRange;

    fCenterRange = 0.5f * (kFrustum.m_fTop + kFrustum.m_fBottom);
    fHalfRange = 0.5f * (kFrustum.m_fTop - kFrustum.m_fBottom) * fYRatio;
    float fBottom = fCenterRange - fHalfRange;
    float fTop = fCenterRange + fHalfRange;

    if (kFrustum.m_bOrtho)
    {
        akPlane[0].Set(1.0f, 0.0f, 0.0f, -fLeft);
        akPlane[1].Set(-1.0f, 0.0f, 0.0f, fRight);
        akPlane[2].Set(0.0f, 1.0f, 0.0f, -fBottom);
        akPlane[3].Set(0.0f, -1.0f, 0.0f, fTop);
    }
    else
    {
        float fInvDenom;

        fInvDenom = 1.0f / NiSqrt(1.0f + fLeft * fLeft);
        akPlane[0].SetVector(fInvDenom, 0.0f, fLeft * fInvDenom);
        
        fInvDenom = -1.0f / NiSqrt(1.0f + fRight * fRight);
        akPlane[1].SetVector(fInvDenom, 0.0f, fRight * fInvDenom);
        
        fInvDenom = 1.0f / NiSqrt(1.0f + fBottom * fBottom);
        akPlane[2].SetVector(0.0f, fInvDenom, fBottom * fInvDenom);

        fInvDenom = -1.0f / NiSqrt(1.0f + fTop * fTop);
        akPlane[3].SetVector(0.0f, fInvDenom, fTop * fInvDenom);        
    }

    // k is a temporary matrix in which each world-space plane is stored as a
    // column.
    NiMatrix4 k;

    // Transform planes from camera space to world space by using the transpose
    // of the inverse of the matrix that transforms vertices from camera to
    // world space (i.e. the transpose of the matrix that transforms vertices
    // from world to camera space).
    for (unsigned int i = 0; i < 4; i++)
    {
        k.m_akCols[i] = kWorldToCameraT * akPlane[i];
    }

    // Transpose matrix so that each plane is stored as a row. Then we can
    // calculate the distance from a vertex to all 4 planes with a single
    // matrix * vertex multiplication.

    k.Transpose(kFrustumMatrix);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SetCameraData(const NiPoint3& kWorldLoc,
    const NiPoint3& kWorldDir, const NiPoint3& kWorldUp,
    const NiPoint3& kWorldRight, const NiFrustum& kFrustum, 
    const NiRect<float>& kPort)
{
    m_kRenderData.SetCamera(kWorldRight, kWorldUp, -kWorldDir, kWorldLoc,
        kFrustum, kPort);

    // Calculate world-space clipping planes.
    // For Left, Right, Top, and Bottom, these are guard-band planes that are
    // looser than the actual frustum planes.

    // For each clipping plane, first calculate a camera-space plane.
    // That plane is transformed to world space by multiplying it by the
    // transpose of the world-to-camera matrix. Each of the world-space
    // planes is then stored as a row in a matrix so that
    // we can quickly calculate the distance of a single point to multiple
    // planes at once.

    NiMatrix4 kWorldToCameraT;

    m_kRenderData.GetWorldToCamera().Transpose(kWorldToCameraT);
    float afGuard[2];
    m_kRenderData.GetGuardRatio(afGuard);
    MakeFrustumMatrix(kWorldToCameraT, afGuard[0], afGuard[1],
        kFrustum, m_kGuardFrustumMatrix);
    MakeFrustumMatrix(kWorldToCameraT, 1.0f, 1.0f, kFrustum,
        m_kCameraFrustumMatrix);

    NiMatrix4 k;
    NiPoint4 kPlane;

    kPlane.Set(0.0f, 0.0f, -1.0f, kFrustum.m_fNear);
    k.m_akCols[0] = kWorldToCameraT * kPlane;
    kPlane.Set(0.0f, 0.0f, 1.0f, kFrustum.m_fFar);
    k.m_akCols[1] = kWorldToCameraT * kPlane;

    // No need to set rows 2 and 3. They won't be used.

    k.Transpose(m_kNearFarMatrix);

    unsigned long ulScissor = GetScissor(kPort);
    if (ulScissor != m_ulScissor)
    {
        m_ulScissor = ulScissor;
        ApplyScissor();
    }
    
    m_kPort = kPort;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreateLightFogMPG()
{
    if (m_kArgs.m_eSourceVertexMode == 
        NiVertexColorProperty::SOURCE_EMISSIVE &&
        m_pkBuffers->GetVertexFormat().HasColors())
    {
        m_kControl.AddCall(EMIT_ADDR);
    }

    if (m_kArgs.m_eLightingMode == NiVertexColorProperty::LIGHTING_E_A_D)
    {
        bool bUseSource = (m_kArgs.m_eSourceVertexMode == 
            NiVertexColorProperty::SOURCE_AMB_DIFF && 
            m_pkBuffers->GetVertexFormat().HasColors());
        bool bVu1 = false;

        if (m_pkCurrEffects != NULL)
        {
            m_kCode.PatchLightCode(bUseSource, m_kVifDma);
            
            NiMaterialProperty *pkMaterial = m_pkCurrProp->GetMaterial();
            unsigned int i = 0;
            NiDynEffectStateIter pIter = m_pkCurrEffects->GetLightHeadPos();
            
            while (pIter != NULL && i < NiPS2RenderData::MAX_LIGHTS)
            {
                NiLight *pkLight = m_pkCurrEffects->GetNextLight(pIter);
                
                if (pkLight->GetSwitch())
                {
                    i++;
                    NiDynamicEffect::EffectType eType =
                        pkLight->GetEffectType();
                    bool bFast = !bUseSource;
                    
                    if (eType != NiDynamicEffect::AMBIENT_LIGHT || !bFast)
                    {
                        bFast &= m_kRenderData.AddLightData(pkLight,
                            pkMaterial, m_kArgs.m_eSourceVertexMode, eType);
                        m_kControl.AddCall(ms_aauiLightAddr[eType][bFast]);
                        bVu1 = true;
                    }
                    
                    if (bFast)
                    {
                        NiColor kColor = pkLight->GetDimmer() *
                            pkLight->GetAmbientColor() *
                            pkMaterial->GetAmbientColor();
                        m_kRenderData.AddDefaultColor(kColor);
                    }
                }
            }
        }

        if (bUseSource && !bVu1)
        {
            // When source vertex mode is SOURCE_AMB_DIFF and the lighting
            // mode is LIGHTING_E_A_D, the VU1 code for each type of light is
            // responsible for copying the vertex alpha into the lighting
            // resuls alpha. If no VU1 light code is run on the object, we
            // need to run VU1 code that copies the alpha.

            m_kControl.AddCall(MOVEALPHA_ADDR);
        }
    }

    if (m_kArgs.m_bFog)
    {
        const NiFogProperty* pkFog = m_pkCurrProp->GetFog();
        m_kControl.AddCall(ms_auiFogAddr[pkFog->GetFogFunction()]);
        m_kRenderData.AddFogData(pkFog);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::AddTextureEffectMPG()
{
    unsigned int uiAddr = 
        (m_kArgs.m_pkTextureEffect->GetTextureCoordGen() == 
        NiTextureEffect::SPHERE_MAP) ? SPHEREMAP_ADDR : TEXTRANSVERT_ADDR;
    m_kControl.AddCall(uiAddr);
    m_kRenderData.AddTextureTransform(m_kArgs.m_pkTextureEffect);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::AddProjectMPG()
{
    unsigned int uiProjectAddr;

    if (m_kArgs.m_pkTextureEffect != NULL && 
        m_kArgs.m_pkTextureEffect->GetTextureCoordGen() == 
        NiTextureEffect::WORLD_PERSPECTIVE)
    {
        uiProjectAddr = PROJECT3DYNTEX_ADDR;
    }
    else if (m_kArgs.m_bFog)
    {
        m_kCode.PatchProjectFogCode(m_kArgs.m_bTexture, m_kVifDma);
        uiProjectAddr = PROJECT3FOG_ADDR;
    }
    else if (m_kArgs.m_eApply == NiTexturingProperty::APPLY_REPLACE)
    {
        uiProjectAddr = PROJECT3TEXVERT_ADDR;
    }
    else if (m_kArgs.m_bTexture)
    {
        uiProjectAddr = PROJECT3_ADDR;
    }
    else
    {
        uiProjectAddr = PROJECT2_ADDR;
    }
    m_kControl.AddCall(uiProjectAddr);
    m_kRenderData.AddProjectData();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreateStripsMPG(bool bLightFog)
{
    m_kCode.BeginPrimitive(m_kArgs.m_bClip, m_kVifDma);
    m_kControl.Reset();
    m_kRenderData.Reset();

    const NiPS2VertexFormat& kFormat = m_pkBuffers->GetVertexFormat();

    if (kFormat.HasCompressedAny())
    {
        if (kFormat.HasCompressedColors())
        {
            m_kControl.AddCall(UNCOMPRESSCOLOR_ADDR);
        }

        if (kFormat.HasCompressedNormals())
        {
            m_kControl.AddCall(UNCOMPRESSNORMAL_ADDR);
        }
        
        if (kFormat.HasCompressedTextureCoords())
        {
            m_kControl.AddCall(UNCOMPRESSTEX_ADDR);
        }

        if (kFormat.HasCompressedWeights())
        {
            m_kControl.AddCall(UNCOMPRESSWEIGHT_ADDR);
        }
    }

    if (kFormat.HasWeights())
    {
        bool bDeformNormals = (kFormat.HasNormals() &&
            (m_kArgs.m_eApply != NiTexturingProperty::APPLY_REPLACE ||
            m_kArgs.m_pkTextureEffect != NULL &&
            m_kArgs.m_pkTextureEffect->GetTextureCoordGen() == 
            NiTextureEffect::SPHERE_MAP));

        unsigned int uiAddr;

        if (bDeformNormals)
        {
            m_kCode.PatchSkinCode(kFormat.HasCompressedNormals(), m_kVifDma);
            uiAddr = SKINVERTNORM_ADDR;
        }
        else
        {
            uiAddr = SKINVERT_ADDR;
        }
        
        m_kControl.AddCall(uiAddr);
    }

    if (m_pkTextureTransform != NULL)
    {
        m_kRenderData.AddTextureTransform(m_pkTextureTransform);
        m_kControl.AddCall(TEXTRANSTEX_ADDR);
    }

    if (bLightFog)
    {
        CreateLightFogMPG();
    }
    else if (m_kArgs.m_pkTextureEffect != NULL)
    {
        // It is safe to put this in the "else" case of the above condition
        // because dynamic effects always set bLightFog to false.
        AddTextureEffectMPG();
    }

    if (m_kArgs.m_bClip)
    {
        m_kRenderData.IncDataAddr(CLIP_BUFFER_SIZE);
        m_kCode.AddClipStripsCode(m_kArgs.m_bTexture,
            m_kArgs.m_pkTextureEffect, m_kVifDma);
        m_kControl.AddCall(CLIP_ADDR);
        m_kRenderData.AddClipData(m_kArgs.m_ulPrim);
    }
    else
    {
        AddProjectMPG();
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreatePointMPG(float fWorldSize)
{
    m_kCode.BeginPrimitive(false, m_kVifDma);
    m_kControl.Reset();
    m_kRenderData.Reset();

    if (m_kArgs.m_bTexture)
    {
        NiPS2TextureData* pkTextureData = m_pkPrevTextureData;
        assert(pkTextureData);
        assert(pkTextureData->GetWidth() > 0);
        assert(pkTextureData->GetHeight() > 0);
        m_kRenderData.AddParticleData(pkTextureData->GetWidth(), 
            pkTextureData->GetHeight(), fWorldSize, 128.0f);
    }
    else
    {
        m_kRenderData.AddParticleData(0, 0, fWorldSize, 255.0f);
    }
    m_kControl.AddCall(PARTICLE_ADDR);
    m_kCode.AddParticleCode(m_bWireframe, m_kArgs.m_uiPatchIndex, m_kVifDma);

    CalcPointPacketSize();
    m_kArgs.m_uiKickOffset = 2 + m_kArgs.m_uiQuadsPerVert *
        m_kArgs.m_uiVertsPerPacket;
    m_kRenderData.Finish();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CalcTrianglePacketSize(NiPS2TransferArgs& kArgs,
    const NiPS2VertexFormat& kFormat, bool bClip,
    unsigned int uiRenderDataSpace)
{
    unsigned int uiQuadsPerVert = 3 +
        kFormat.HasNormals() +
        kFormat.HasColors() +
        kFormat.HasWeights();

    kArgs.m_uiBase = uiRenderDataSpace;
    kArgs.m_uiVUBufferSize = 1024 - kArgs.m_uiBase;

    if (bClip)
    {
        // When clipping, each buffer has separate space for unpacking and
        // for kicking, so we only need to divide VU memory into 2 buffers.

        enum { VUCLIP_BUFFERS = 2 };
        kArgs.m_uiVUBuffers = VUCLIP_BUFFERS;
        kArgs.m_uiVUBufferSize = 
            (kArgs.m_uiVUBufferSize - CLIP_BUFFER_SIZE) / VUCLIP_BUFFERS;

        // Subtract 3 for the 2 quadwords of data that are unpacked
        // before the vertex data, plus 1 for the additional giftag in
        // the kick buffer.

        unsigned int uiVertexSpace = kArgs.m_uiVUBufferSize - 3;

        // Calculate verts per packet such that kick buffer can hold same
        // number of vertices as input buffer.
        
        kArgs.m_uiVertsPerPacket =
            uiVertexSpace / (uiQuadsPerVert + 3);

        kArgs.m_uiKickOffset = 
            2 + kArgs.m_uiVertsPerPacket * uiQuadsPerVert;
    }
    else
    {
        // In fast path mode, there is no kick buffer. Vertex data is
        // processed in place, so we triple buffer. Divide the VU memory
        // into thirds, then subtract two for the two quadwords of data that
        // are unpacked before the vertex data,

        enum { VUFAST_BUFFERS = 3 };
        kArgs.m_uiVUBuffers = VUFAST_BUFFERS;
        kArgs.m_uiVUBufferSize /= VUFAST_BUFFERS;

        // Subtract 2 for the 2 quadwords of data that are unpacked
        // before the vertex data.

        unsigned int uiVertexSpace = kArgs.m_uiVUBufferSize - 2;
        kArgs.m_uiVertsPerPacket = uiVertexSpace / uiQuadsPerVert;
    }

    kArgs.m_uiVertsPerPacket = NiMin(kArgs.m_uiVertsPerPacket, 
        NiPS2VifCode::MAX_QUADS_PER_UNPACK);

    // Make verts per packet a multiple of 4 to facilitate sharing of
    // prepacked vertex buffers regardless of clipping requirements.
    kArgs.m_uiVertsPerPacket &= ~3;

    kArgs.m_uiVUBufferAddr = kArgs.m_uiBase;
    kArgs.m_uiVUBuffer = 0;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CalcPointTransferArgs(bool bPackRGBA)
{
    if (bPackRGBA)
    {
        m_kArgs.m_uiQuadsPerVert = 3;
        m_kArgs.m_uiInterleavedParams = 2;

        if (m_kArgs.m_bTexture)
        {
            if (m_bWireframe)
            {
                m_kArgs.m_uiGifRegsPerVert = 11;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_RGBAQ) |
                    ((unsigned long) SCE_GS_UV << 4) | 
                    ((unsigned long) SCE_GS_XYZF2 << 8) | 
                    ((unsigned long) SCE_GS_UV << 12) |
                    ((unsigned long) SCE_GS_XYZF2 << 16) |
                    ((unsigned long) SCE_GS_UV << 20) | 
                    ((unsigned long) SCE_GS_XYZF2 << 24) | 
                    ((unsigned long) SCE_GS_UV << 28) | 
                    ((unsigned long) SCE_GS_XYZF2 << 32) | 
                    ((unsigned long) SCE_GS_UV << 36) | 
                    ((unsigned long) SCE_GS_XYZF2 << 40);
            }
            else
            {
                m_kArgs.m_uiGifRegsPerVert = 5;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_RGBAQ) |
                    ((unsigned long) SCE_GS_UV << 4) | 
                    ((unsigned long) SCE_GS_XYZF2 << 8) | 
                    ((unsigned long) SCE_GS_UV << 12) |
                    ((unsigned long) SCE_GS_XYZF2 << 16);
            }
        }
        else
        {
            if (m_bWireframe)
            {
                m_kArgs.m_uiGifRegsPerVert = 6;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_RGBAQ) |
                    ((unsigned long) SCE_GS_XYZF2 << 4) | 
                    ((unsigned long) SCE_GS_XYZF2 << 8) | 
                    ((unsigned long) SCE_GS_XYZF2 << 12) | 
                    ((unsigned long) SCE_GS_XYZF2 << 16) | 
                    ((unsigned long) SCE_GS_XYZF2 << 20);
            }
            else
            {
                m_kArgs.m_uiGifRegsPerVert = 3;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_RGBAQ) |
                    ((unsigned long) SCE_GS_XYZF2 << 4) | 
                    ((unsigned long) SCE_GS_XYZF2 << 8);
            }
        }
    }
    else 
    {
        m_kArgs.m_uiQuadsPerVert = 2;
        m_kArgs.m_uiInterleavedParams = 1;

        AddReg(GetEmit(m_kArgs.m_bTexture ? 128.0f : 255.0f), SCE_GS_RGBAQ);

        if (m_kArgs.m_bTexture)
        {
            if (m_bWireframe)
            {
                m_kArgs.m_uiGifRegsPerVert = 10;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_UV) | 
                    ((unsigned long) SCE_GS_XYZF2 << 4) | 
                    ((unsigned long) SCE_GS_UV << 8) |
                    ((unsigned long) SCE_GS_XYZF2 << 12) |
                    ((unsigned long) SCE_GS_UV << 16) | 
                    ((unsigned long) SCE_GS_XYZF2 << 20) | 
                    ((unsigned long) SCE_GS_UV << 24) | 
                    ((unsigned long) SCE_GS_XYZF2 << 28) | 
                    ((unsigned long) SCE_GS_UV << 32) | 
                    ((unsigned long) SCE_GS_XYZF2 << 36);
            }
            else
            {
                m_kArgs.m_uiGifRegsPerVert = 4;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_UV) |
                    ((unsigned long) SCE_GS_XYZF2 << 4) | 
                    ((unsigned long) SCE_GS_UV << 8) |
                    ((unsigned long) SCE_GS_XYZF2 << 12);
            }
        }
        else
        {
            if (m_bWireframe)
            {
                m_kArgs.m_uiGifRegsPerVert = 5;
                m_kArgs.m_ulRegDesc = 
                    ((unsigned long) SCE_GS_XYZF2) | 
                    ((unsigned long) SCE_GS_XYZF2 << 4) | 
                    ((unsigned long) SCE_GS_XYZF2 << 8) | 
                    ((unsigned long) SCE_GS_XYZF2 << 12) | 
                    ((unsigned long) SCE_GS_XYZF2 << 16);
            }
            else
            {
                m_kArgs.m_uiGifRegsPerVert = 2;
                m_kArgs.m_ulRegDesc =
                    ((unsigned long) SCE_GS_XYZF2) | 
                    ((unsigned long) SCE_GS_XYZF2 << 4);
            }
        }
    }

    m_kArgs.m_uiPatchIndex = bPackRGBA | (m_kArgs.m_bTexture << 1);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CalcPointPacketSize()
{
    m_kArgs.m_uiBase = m_kRenderData.GetDataSize();
    m_kArgs.m_uiVUBufferSize = (1024 - m_kArgs.m_uiBase) / 2;

    // uiVertexSpace is the total number of quadwords in one of the buffers
    // minus the number of quadwords used for fixed space data:
    //     2 quadwords at beginning of unpack space
    //     1 giftag in kick space

    unsigned int uiVertexSpace = m_kArgs.m_uiVUBufferSize - (2 + 1);

    // A vertex require m_kArgs.m_uiQuadsPerVert quadwords in each 
    // of the unpack buffers. A vertex requires m_kArgs.m_uiGifRegsPerVert
    // quadwords in the kick buffer. The following formula leaves
    // the kick buffer big enough to hold the same number of vertices
    // as the unpack buffer. Clipping particles does not add vertices, 
    // so there will always be enough space to transfer everything in a
    // single kick.

    m_kArgs.m_uiVertsPerPacket = uiVertexSpace / 
        (m_kArgs.m_uiQuadsPerVert + m_kArgs.m_uiGifRegsPerVert);

    // m_uiVertsPerPacket must be less than
    // NiPS2VifCode::MAX_QUADS_PER_UNPACK, but since we've divided the 1024
    // quadwords in half (for the two buffers) and then by a minimum of 4
    // (m_uiQuadsPerVert + m_uiGifRegsPerVert), we don't need to clamp to
    // NiPS2VifCode::MAX_QUADS_PER_UNPACK:

    assert(m_kArgs.m_uiVertsPerPacket <= NiPS2VifCode::MAX_QUADS_PER_UNPACK);

    // Make m_kArgs.m_uiVertsPerPacket a multiple of 4 so that all transfer
    // addresses within vertex, normal, and size arrays will be quadword 
    // aligned and most DMA sizes will be quadword multiple. The one 
    // possible (and likely) exception to the DMA size being a quadword 
    // multiple is the last transfer.

    m_kArgs.m_uiVertsPerPacket -= m_kArgs.m_uiVertsPerPacket % 4;
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::NeedClip(const NiBound &kWorldBound) const
{
    if (m_uiClipPlaneFlags == 0)
    {
        return false;
    }

    // If bound crosses the near or far camera frustum planes or one of the
    // guard band clipping planes, enable clipping. We can determine whether
    // it crosses the near and far camera frustum planes by consulting
    // m_uiClipPlaneFlags. We have to calculate ourselves whether it
    // intersects the guard band planes.

    if (m_uiClipPlaneFlags & (NiCamera::NEAR_PLANE_FLAG | 
        NiCamera::FAR_PLANE_FLAG))
    {
        return true;
    }

    NiPoint4 d;
    NiPoint4 kCenter(kWorldBound.GetCenter(), 1.0f);
    float fRadius = kWorldBound.GetRadius();

    d = m_kGuardFrustumMatrix * kCenter;
    return NiMin(NiMin(d.X(), d.Y()), NiMin(d.Z(), d.W())) < fRadius;
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::BatchCull(const NiBound &kWorldBound)
{
    // Unlike NeedClip, this function cannot use m_uiClipPlaneFlags.

    NiPoint4 d;
    NiPoint4 kCenter(kWorldBound.GetCenter(), 1.0f);
    float fRadius = kWorldBound.GetRadius();

    d = m_kNearFarMatrix * kCenter;
    float fNearFarDist = NiMin(d.X(), d.Y());

    if (fNearFarDist < -fRadius)
        return true;

    d = m_kCameraFrustumMatrix * kCenter;
    if (NiMin(NiMin(d.X(), d.Y()), NiMin(d.Z(), d.W())) < -fRadius)
        return true;

    m_kArgs.m_bClip = (fNearFarDist < fRadius);

    if (!m_kArgs.m_bClip)
    {
        d = m_kGuardFrustumMatrix * kCenter;

        m_kArgs.m_bClip = 
            (NiMin(NiMin(d.X(), d.Y()), NiMin(d.Z(), d.W())) < fRadius);
    }

    return false;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::GetSourceArrays(NiPS2SourceVertexParams& kSource,
    const NiGeometryData* pkData, const NiSkinInstance* pkSkinInstance)
{
    if (pkSkinInstance == NULL)
    {
        kSource.m_pkVert = pkData->GetVertices();
        kSource.m_pkNorm = pkData->GetNormals();
    }
    else
    {
        kSource.m_pkNorm = (pkData->GetNormals() == NULL) 
            ? NULL : m_pkSkinNormals;
        kSource.m_pkVert = m_pkSkinVerts;
    }
    
    kSource.m_pkColor = pkData->GetColors();
    kSource.m_pkTex = pkData->GetTextures();
    kSource.m_pfWeight = NULL;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SoftSkin(NiGeometryData* pkData,
    NiSkinInstance* pkSkinInstance)
{
    if (pkSkinInstance->GetFrameID() != m_uiBuildFrame)
    {
        pkData->SetConsistency(NiGeometryData::VOLATILE);
        unsigned int uiVertices = pkData->GetVertexCount();
        NiPoint3* pkSkinNormals;
        
        GrowArray(m_pkSkinVerts, m_uiSkinVerts, uiVertices);
        if (pkData->GetNormals() != NULL)
        {
            GrowArray(m_pkSkinNormals, m_uiSkinNormals, uiVertices);
            pkSkinNormals = m_pkSkinNormals;
            pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK |
                NiGeometryData::NORMAL_MASK);
        }
        else
        {
            pkSkinNormals = NULL;
            pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        }
        
        pkSkinInstance->Deform(pkData, m_pkSkinVerts, pkSkinNormals, NULL,
            NULL, sizeof(m_pkSkinVerts[0]));
        pkSkinInstance->SetFrameID(m_uiBuildFrame);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::HandleRevision(NiTriBasedGeomData* pkData,
    const NiSkinInstance* pkSkinInstance,
    const NiSkinPartition* pkSkinPartition)
{
    NiPS2PackStrips kPack;
    NiPS2SourceVertexParams kSource;
    
    if (pkSkinPartition == NULL)
    {
        GetSourceArrays(kSource, pkData, pkSkinInstance);
        kPack.Init(pkData);
        HandleRevision(pkData, kPack, m_pkBuffers, kSource);
    }
    else
    {
        GetSourceArrays(kSource, pkData, NULL);
        const NiSkinPartition::Partition* pkPartition =
            pkSkinPartition->GetPartitions();
        unsigned int uiPartitions = 
            pkSkinPartition->GetPartitionCount();
        
        for (unsigned int p = 0; p < uiPartitions; p++)
        {
            kPack.Init(pkPartition);
            kSource.m_pfWeight = pkPartition->m_pfWeights;
            kSource.m_pusVertexMap = pkPartition->m_pusVertexMap;
            HandleRevision(pkData, kPack, &m_pkBuffers[p], kSource);
            pkPartition++;
        }
    }
    
    pkData->ClearRevisionID();
}
//---------------------------------------------------------------------------
void NiPS2Renderer::HandleRevision(const NiTriBasedGeomData* pkData,
    NiPS2PackStrips& kPack, NiPS2PrePackedBuffers* pkBuffers,
    const NiPS2SourceVertexParams& kSource)
{
    // Check for things that require a call to NiGeometryData::MarkAsChanged.

    unsigned int uiRevID = pkData->GetRevisionID();
    const NiPS2VertexFormat& kFormat = pkBuffers->GetVertexFormat();

    if (kPack.GetStripLengthSum() > pkBuffers->GetMaxStripLengthSum() ||
        !kFormat.HasNormals() && pkData->GetNormals() != NULL ||
        !kFormat.HasColors() && pkData->GetColors() != NULL ||
        !kFormat.HasTextureCoords() && (pkData->GetTextureSets() > 0) ||
        pkBuffers->GetPassCount() < pkData->GetTextureSets())
    {
        pkBuffers->AllocateVertexBuffers(kPack.GetStripLengthSum(),
            pkData->GetTextureSets(), pkData->GetNormals() != NULL,
            pkData->GetColors() != NULL, kFormat.HasWeights(), 0);
        
        // pack everything:
        uiRevID = NiTriBasedGeomData::TRIANGLE_INDEX_MASK;
    }
    else if ((uiRevID & NiTriBasedGeomData::TRIANGLE_COUNT_MASK) != 0)
    {
        pkBuffers->InvalidateTags();
    }
    
    kPack.PackVertexBuffers(kSource, pkData->GetTextureSets(),
        pkData->GetVertexCount(), pkBuffers, uiRevID, 0);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::AllocatePasses(NiPS2TransferArgs& kArgs,
    NiPS2PrePackedBuffers* pkBuffers, bool bClip, unsigned int uiBase,
    const NiSkinPartition* pkSkinPartition)
{
    CalcTrianglePacketSize(kArgs, pkBuffers->GetVertexFormat(), bClip,
        uiBase);
    
    if (pkSkinPartition == NULL)
    {
        pkBuffers->AllocatePasses(bClip, uiBase, kArgs.m_uiVertsPerPacket);
    }
    else
    {
        unsigned int uiPartitions = 
            pkSkinPartition->GetPartitionCount();
        for (unsigned int p = 0; p < uiPartitions; p++)
        {
            pkBuffers[p].AllocatePasses(bClip, uiBase,
                kArgs.m_uiVertsPerPacket);
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PackTags(NiPS2PrePackedBuffers* pkBuffers,
    const NiTriBasedGeomData* pkData, const NiSkinPartition* pkSkinPartition)
{
    CalcTrianglePacketSize(m_kArgs, pkBuffers->GetVertexFormat(),
        m_kArgs.m_bClip, pkBuffers->GetBase(m_kArgs.m_bClip));
    pkBuffers->ValidateTags(m_kArgs.m_bClip);
    NiPS2PackStrips kPack;
    
    if (pkSkinPartition == NULL)
    {
        kPack.Init(pkData);
        for (unsigned int t = 0; t < pkBuffers->GetPassCount(); t++)
        {
            RenderStripsInner(pkBuffers, kPack, t);
        }
    }
    else
    {
        unsigned int uiPartitions = 
            pkSkinPartition->GetPartitionCount();
        const NiSkinPartition::Partition* pkPartition =
            pkSkinPartition->GetPartitions();
        
        for (unsigned int t = 0; t < pkBuffers->GetPassCount(); t++)
        {
            // The iteration over the partitions must be inside the iteration
            // over the textures because of our hard-coded double/triple 
            // (noclip/clip) buffer usage of VU1 memory.
            for (unsigned int p = 0; p < uiPartitions; p++)
            {
                kPack.Init(&pkPartition[p]);
                RenderStripsInner(&pkBuffers[p], kPack, t);
            }
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderStrips(NiTriBasedGeom* pkGeom)
{
    m_pkGeom = pkGeom;
    m_uiRegIndex = 0;
    NiSkinPartition* pkSkinPartition;
    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*) pkGeom->GetModelData();
    unsigned int uiRevID = pkData->GetRevisionID();
    NiSkinInstance* pkSkinInstance = pkGeom->GetSkinInstance();

    if (pkSkinInstance == NULL)
    {
        pkSkinPartition = NULL;
        m_pkBuffers = pkData->GetRendererData(
            pkData->GetRendererIndex() ^= (uiRevID != 0));
    }
    else if ((pkSkinPartition = pkSkinInstance->GetSkinPartition()) == NULL)
    {
        SoftSkin(pkData, pkSkinInstance);
        uiRevID = pkData->GetRevisionID();
        m_pkBuffers = pkData->GetRendererData(
            pkData->GetRendererIndex() ^= (uiRevID != 0));
    }
    else
    {
        m_kRenderData.SetResetAddr(VU1_BONE_MATRIX_QUADS);
        m_pkBuffers = pkSkinPartition->GetRendererData(
            pkSkinPartition->GetRendererIndex() ^= (uiRevID != 0));
    }
    
    if (m_pkBuffers == NULL)
    {
        m_pkBuffers = PrecacheGeometry(pkData, pkSkinInstance, 0);
    }

    m_pkBuffers->SetStamp(m_uiBuildFrame);
    m_pkBuffers->GetPass(0, m_kArgs.m_bClip)->GetTexRangeInv(m_kTexRangeInv);
    ApplyProperties(true);

#ifdef NIPROFILE
    if (m_kArgs.m_bClip)
    {
        unsigned short usStrips;
        const unsigned short* pusStripLengths;
        const unsigned short* pusTriList;
        unsigned int uiStripLengthSum;

        pkData->GetStripData(usStrips, pusStripLengths, pusTriList,
            uiStripLengthSum);

        m_uiClippedObjects++;
        m_uiClippedTriangles += uiStripLengthSum - 2 * usStrips;
        m_uiClippedVertices += uiStripLengthSum;
    }
#endif

    m_kArgs.m_ulPrim = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP,
        m_pkCurrProp->GetShade()->GetSmooth(), 
        m_kArgs.m_bTexture & m_pkBuffers->GetVertexFormat().HasTextureCoords(),
        m_kArgs.m_bFog, m_bAlphaBlend, m_bWireframe, 0, 0, 0);
    
    // GS Prim register is set in AD packet instead of being set in the giftag
    // so that we can reuse the same prepacked buffers for multiple passes
    // and allow the different passes to have different PRIM settings.
    // Specifically, the TME and ABE bits might not be the same for all
    // passes.

    AddReg(m_kArgs.m_ulPrim, SCE_GS_PRIM);
    CreateStripsMPG(true);
    m_kRenderData.Finish();
    CopyDmaSetup();

    if (uiRevID != 0)
    {
        HandleRevision(pkData, pkSkinInstance, pkSkinPartition);
    }

    unsigned int uiRenderDataSpace = m_kRenderData.GetDataAddr() +
        m_kRenderData.GetDataSize();

    // If we are going to do any dynamic multitexture rendering
    // passes, make sure there is enough space in the renderdata for the
    // arguments. No such precautions are necessary for static multitextures
    // because the renderdata for a static multitexture pass is a subset of
    // the renderdata for the base pass. Dynamic multitextures have extra
    // renderdata not required by the base pass.

    if (m_kArgs.m_bDynamicMultiPass)
    {
        uiRenderDataSpace += NiPS2RenderData::TEXTURE_XFORM_SIZE;
    }
    
    // Check if there is enough space for renderdata:    
    if (!m_pkBuffers->Matches(m_kArgs.m_bClip, uiRenderDataSpace))
    {
        AllocatePasses(m_kArgs, m_pkBuffers, m_kArgs.m_bClip,
            uiRenderDataSpace, pkSkinPartition);
    }

    if (!m_pkBuffers->TagsAreValid(m_kArgs.m_bClip))
    {
        PackTags(m_pkBuffers, pkData, pkSkinPartition);
    }

    if (pkSkinPartition == NULL)
    {
        NiPS2PrePackedPass* pkPass = m_pkBuffers->GetPass(0, m_kArgs.m_bClip);
        m_kVifDma.AddCallTag(pkPass->GetDmaData());

        if (m_kArgs.m_bMultiPassRequired)
        {
            MultiPassRender(pkData, NULL);
        }
    }
    else
    {
        bool bOddFrame = m_uiBuildFrame & 1;

        if (pkSkinInstance->GetFrameID() != m_uiBuildFrame)
        {
            pkSkinInstance->CalculateTransforms(bOddFrame);
            pkSkinInstance->SetFrameID(m_uiBuildFrame);
        }

        RenderPartitions(pkSkinInstance);

        if (m_kArgs.m_bMultiPassRequired)
        {
            MultiPassRender(pkData, pkSkinInstance);
        }
        
        m_kRenderData.SetResetAddr(0);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderPartitions(const NiSkinInstance* pkSkinInstance)
{
    bool bOddFrame = m_uiBuildFrame & 1;
    
    const NiSkinPartition* pkSkinPartition = 
        pkSkinInstance->GetSkinPartition();
    unsigned int uiPartitions = 
        pkSkinPartition->GetPartitionCount();
    const NiSkinPartition::Partition* pkPartition =
        pkSkinPartition->GetPartitions();
    unsigned int uiBones = pkSkinInstance->GetSkinData()->GetBoneCount();
    
    const NiMatrix4* pkBoneMatrices = 
        &pkSkinInstance->m_pkBoneMatrices[bOddFrame * uiBones];

    // The 4 matrices for even partitions are at address
    // m_kRenderData.GetDataAddr() - 32.
    // The 4 matrices for odd partitions are at that address plus 16.
    unsigned int uiBoneMatrixAddr = m_kRenderData.GetDataAddr() - 32;
    
    for (unsigned int p = 0; p < uiPartitions; p++)
    {
        unsigned int uiUnpackAddr = uiBoneMatrixAddr + ((p & 1) << 4);

        const unsigned int uiUnpack = NiPS2VifCode::Unpack(
            0, 4, NiPS2VifCode::V4_32, false, true);
        u_long128* puqBoneMatrixTags = m_kVifDma.Reserve(5);

        *puqBoneMatrixTags++ = NiQuad(
            NiPS2VifCode::Offset(0),
            NiPS2VifCode::Base(uiUnpackAddr),
            NiPS2DmaTag(0, NiPS2DmaTag::CNT));
        
        for (unsigned int b = 0; b < 4; b++)
        {
            const NiMatrix4* pkMatrix =
                &pkBoneMatrices[pkPartition->m_pusBones[b]];
            
            *puqBoneMatrixTags++ = NiQuad(
                uiUnpack | (4 * b), NiPS2VifCode::Nop(),
                NiPS2DmaTag(4, NiPS2DmaTag::REF, pkMatrix));
        }
        
        NiPS2PrePackedPass* pkPass =
            m_pkBuffers[p].GetPass(0, m_kArgs.m_bClip);
        m_kVifDma.AddCallTag(pkPass->GetDmaData());
        
        pkPartition++;
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderTristrips(NiTriStrips* pkStrips)
{
    assert(pkStrips->GetActiveTriangleCount() > 0);

    m_kRenderData.SetModelTransform(pkStrips->GetWorldTransform());
    m_kArgs.m_bClip = NeedClip(pkStrips->GetWorldBound());
    RenderStrips(pkStrips);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderShape(NiTriShape* pkShape)
{
    assert(pkShape->GetActiveTriangleCount() > 0);

    m_kRenderData.SetModelTransform(pkShape->GetWorldTransform());
    m_kArgs.m_bClip = NeedClip(pkShape->GetWorldBound());
    RenderStrips(pkShape);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::BatchRenderStrips(NiTriStrips* pkStrips)
{
    assert(pkStrips->GetActiveTriangleCount() > 0);

    m_kRenderData.SetModelTransform(pkStrips->GetWorldTransform());
    if (!BatchCull(pkStrips->GetWorldBound()))
    {
        RenderStrips(pkStrips);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::BatchRenderShape(NiTriShape* pkShape)
{
    assert(pkShape->GetActiveTriangleCount() > 0);

    m_kRenderData.SetModelTransform(pkShape->GetWorldTransform());
    if (!BatchCull(pkShape->GetWorldBound()))
    {
        RenderStrips(pkShape);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CopyDmaSetup()
{
    m_kControl.Finish();

    unsigned int uiControlSize = m_kControl.GetDmaSize();

    unsigned int uiQuads = 
        uiControlSize +
        m_uiRegIndex + 2 +
        m_kRenderData.GetDmaSize();

    m_kVifDma.OpenTag(uiQuads);
    if (uiControlSize > 1)
    {
        m_kVifDma.AddQuads(m_kControl.GetDmaData(), uiControlSize);
    }
    m_kVifDma.OpenGifADPacket();
    if (m_bTexChange)
    {
        m_kVifDma.SaveFlushPointer();
    }
    m_kVifDma.AddQuads(m_auqGSRegs, m_uiRegIndex);
    m_kVifDma.CloseGifADPacket(m_uiFlush);
    m_kVifDma.AddQuads(m_kRenderData.GetDmaData(), m_kRenderData.GetDmaSize());
    m_kVifDma.CloseCntTag();

    m_uiFlush = NiPS2VifCode::Flush();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderStripsInner(NiPS2PrePackedBuffers* pkBuffers,
    NiPS2PackStrips& kPack, unsigned int uiTexture)
{
    NiPS2PrePackedPass* pkPass = pkBuffers->GetPass(uiTexture,
        m_kArgs.m_bClip);

    u_long128* puqPacket = Uncached(pkPass->GetDmaData());

    NiPS2PackedVertexParams kPacked;
    pkBuffers->GetPackedArrays(kPacked, uiTexture);
    unsigned int uiStrips = kPack.GetStripCount();
    const unsigned short *pStripLengths = kPack.GetStripLengths();
    unsigned int uiStripLen = *pStripLengths;
    pStripLengths += kPack.GetStripLengthIncrement();
    unsigned int uiCompletedStrips = 0;
    unsigned int uiStripIndex = 0;
    unsigned int uiSkipVerts = 0;
    const unsigned long ulRegDesc =
        SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8);
#ifdef _DEBUG
    unsigned int uiTotalStripLen = uiStripLen;
    assert(uiTotalStripLen <= kPack.GetStripLengthSum());
#endif

    while (uiCompletedStrips < uiStrips)
    {
        // The setting of RegDesc and KickVerts is only used by the clipping
        // code, but it isn't worth making the assignments conditional.

        // The register descriptor forms the upper 64 bits of a giftag. We
        // never use any of the upper 32 of those 64 bits when rendering
        // triangles. So we stuff skipverts into that unused word of the
        // giftag.
        m_kArgs.m_ulRegDesc = 
            ((unsigned long) uiSkipVerts << 32) | ulRegDesc;
        uiSkipVerts = 0;
        unsigned int uiPackedVerts = 0;
        unsigned int uiRetransferVerts = 0;

        while (uiPackedVerts < m_kArgs.m_uiVertsPerPacket && 
            uiCompletedStrips < uiStrips)
        {
            if (uiPackedVerts + uiStripLen <= m_kArgs.m_uiVertsPerPacket)
            {
                // Add the entire strip to current packet.

                uiPackedVerts += uiStripLen;

                if (++uiCompletedStrips != uiStrips)
                {
                    uiStripLen = *pStripLengths;
                    pStripLengths += kPack.GetStripLengthIncrement();
#ifdef _DEBUG
                    uiTotalStripLen += uiStripLen;
                    assert(uiTotalStripLen <= kPack.GetStripLengthSum());
#endif
                }

                uiStripIndex = 0;
            }
            else
            {
                // Add as much of current strip as possible to current packet.
                // When clipping, splitting a strip requires that the last 
                // 2 vertices be repeated as the first 2 vertices of the 
                // next packet.

                unsigned int uiPackVerts = 
                    m_kArgs.m_uiVertsPerPacket - uiPackedVerts;
                uiPackedVerts = m_kArgs.m_uiVertsPerPacket;
                uiStripLen -= uiPackVerts;
                uiStripIndex += uiPackVerts;
                
                if (m_kArgs.m_bClip)
                {
                    // If clipped strip is split, 4 vertices will be repeated
                    // in the next packet (4 is the smallest number that 
                    // guarantees all packed buffers will start on a quadword
                    // boundary.) uiSkipVerts is set to the number of vertices
                    // that should be ignored by the clipping code. It will be
                    // 3 or 2.

                    uiSkipVerts = 3 - (uiStripIndex > 1);
                    uiRetransferVerts = 4;
                    uiStripLen += 4;
                }

                break;
            }
        }

        puqPacket = NiPS2PrePackedPass::PrepareTriangles(puqPacket,
            uiPackedVerts, kPacked, &m_kArgs);

        kPacked.BumpPackedArrays(uiPackedVerts - uiRetransferVerts);

        if (++m_kArgs.m_uiVUBuffer == m_kArgs.m_uiVUBuffers)
        {
            m_kArgs.m_uiVUBufferAddr = m_kArgs.m_uiBase;
            m_kArgs.m_uiVUBuffer = 0;
        }
        else
        {
            m_kArgs.m_uiVUBufferAddr += m_kArgs.m_uiVUBufferSize;
        }
    }

    NiPS2PrePackedPass::SetRet(puqPacket);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderPoints(NiParticles* pkParticles)
{
    m_pkGeom = pkParticles;
    m_kTexRangeInv = NiPoint2(1.0f, 1.0f);
    NiParticlesData* pkData = (NiParticlesData*) pkParticles->GetModelData();
    unsigned int uiRemainingVerts = pkData->GetActiveVertexCount();
    if (uiRemainingVerts == 0)
        return;

    m_kRenderData.SetModelTransform(pkParticles->GetWorldTransform());
    m_uiRegIndex = 0;
    ApplyProperties(false);

    bool bPackRGBA = (pkData->GetColors() != NULL) &&
        (m_kArgs.m_eSourceVertexMode != NiVertexColorProperty::SOURCE_IGNORE);

    CalcPointTransferArgs(bPackRGBA);

    float fSize = pkData->GetRadii()[0] * m_kRenderData.GetWorldScale();
    CreatePointMPG(fSize);
    unsigned long ulPrimType = (m_bWireframe ? 
        SCE_GS_PRIM_LINESTRIP : SCE_GS_PRIM_SPRITE);
    m_kArgs.m_ulPrim = SCE_GS_SET_PRIM(ulPrimType, m_kArgs.m_bTexture, 
        m_kArgs.m_bTexture, 0, m_bAlphaBlend, 0, 1, 0, 0);

    CopyDmaSetup();

    unsigned int uiIndex = 0, uiPacketVerts;     
    const NiPoint3 *pkVert = pkData->GetVertices();
    const NiColorA *pkColor = pkData->GetColors();
    const float *pfSize = pkData->GetSizes();
    unsigned int uiVUBuffer = 0;
    unsigned int uiVUBufferAddr = m_kArgs.m_uiBase;
    unsigned int uiPacketSize = 
        NiPS2PrePackedPass::GetPointPacketSize(bPackRGBA);
    u_long128* puqPacket;

    while (uiRemainingVerts > 0)
    {
        uiPacketVerts = (uiRemainingVerts > m_kArgs.m_uiVertsPerPacket) ?
            m_kArgs.m_uiVertsPerPacket : uiRemainingVerts;

        puqPacket = m_kVifDma.Reserve(uiPacketSize);

#ifdef _DEBUG
        u_long128* puqStart = puqPacket;
#endif

        puqPacket = NiPS2PrePackedPass::PreparePoints(puqPacket, uiPacketVerts,
            &pkVert[uiIndex], bPackRGBA ? &pkColor[uiIndex] : NULL,
            &pfSize[uiIndex], &m_kArgs, uiVUBufferAddr);

#ifdef _DEBUG
        assert(puqPacket - puqStart == (int) uiPacketSize);
#endif
        
        uiIndex += uiPacketVerts;
        uiRemainingVerts -= uiPacketVerts;

        if (++uiVUBuffer == 2)
        {
            uiVUBufferAddr = m_kArgs.m_uiBase;
            uiVUBuffer = 0;
        }
        else
        {
            uiVUBufferAddr += m_kArgs.m_uiVUBufferSize;
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::RenderLines(NiLines* pkLines)
{
    m_pkGeom = pkLines;
    m_kArgs.m_bClip = NeedClip(pkLines->GetWorldBound());

    NiLinesData* pkData = (NiLinesData*) pkLines->GetModelData();
    unsigned int uiRemainingVerts = pkData->GetActiveVertexCount();
    if (uiRemainingVerts == 0)
        return;

    m_kRenderData.SetModelTransform(pkLines->GetWorldTransform());
    m_uiRegIndex = 0;
    ApplyProperties(false);

    const NiColorA* pkColor;
    const NiPoint2* pkTex;
    
    if (m_kArgs.m_bTexture)
    {
        // If texture is set to use smart mipmapping, an uninitialized value
        // in m_kTexRangeInv will be dereferenced by the code that
        // decides what mip levels are needed.

        assert(!m_pkCurrProp->GetTexturing()->GetBaseMap()->GetSmartMip() &&
            "Smart mipmapping not supported for NiLines textures");

        pkTex = pkData->GetTextures();
        m_kArgs.m_bTexture &= (pkTex != NULL);
    }
    else
    {
        pkTex = NULL;
    }

    bool bPackRGBA =
        (pkColor = pkData->GetColors()) != NULL &&
        (m_kArgs.m_eSourceVertexMode != NiVertexColorProperty::SOURCE_IGNORE);

    m_kArgs.m_ulRegDesc = SCE_GS_ST | (SCE_GS_XYZF2 << 8);

    float fColorScale = m_kArgs.m_bTexture ? 128.0f : 255.0f; 

    if (bPackRGBA)
    {
        m_kArgs.m_ulRegDesc |= (SCE_GS_RGBAQ << 4);
    }
    else
    {
        pkColor = NULL;
        m_kArgs.m_ulRegDesc |= (0xf << 4); // nop
        AddReg(GetEmit(fColorScale), SCE_GS_RGBAQ);
    }

    CreateLinesMPG(fColorScale);
    unsigned long ulPrim = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1,
        m_kArgs.m_bTexture, 0, m_bAlphaBlend, 0, 0, 0, 0);
    AddReg(ulPrim, SCE_GS_PRIM);

    // ugliness here. We need to mask the vertices when thay are unpacked
    // to prevent the flags from being clobbered. We know the DMA tag created
    // by CopyDmaSetup will have 2 vifnops in its upper long, so save a pointer
    // to the quad that will contain that dma tag, and then stuff the words
    // to set the VIF1 MASK register into the upper long of that quad.
    unsigned long* pulTag = (unsigned long*) m_kVifDma.GetData();

    CopyDmaSetup();

    const unsigned long ulMask = (0xc0L << 32) | NiPS2VifCode::StMask();
    pulTag[1] = ulMask;

    enum
    {
        LINE_BASE = 10,
        LINE_VU_BUFFER_SIZE = 341,
        // Make verts-per-packet a multiple of 16 to keep flags pointer
        // quadword-aligned over multiple packets
        LINE_VERTS_PER_PACKET = 112,
        LINE_VU_BUFFERS = 3
    };

    assert(m_kRenderData.GetDataSize() <= LINE_BASE);

    const NiPoint3* pkVert = pkData->GetVertices();
    const NiBool* pbFlags = pkData->GetFlags();
    unsigned int uiPacketSize = NiPS2PrePackedPass::GetLinesPacketSize(
        bPackRGBA, pkTex != NULL);
    unsigned int uiVUBuffer = 0;
    unsigned int uiVUBufferAddr = LINE_BASE;

    do
    {
        unsigned int uiPacketVerts = NiMin(uiRemainingVerts,
            LINE_VERTS_PER_PACKET);

        u_long128* puqPacket = m_kVifDma.Reserve(uiPacketSize);

#ifdef _DEBUG
        u_long128* puqStart = puqPacket;
#endif

        puqPacket = NiPS2PrePackedPass::PrepareLines(puqPacket, uiPacketVerts,
            pkVert, pkColor, pkTex, pbFlags, &m_kArgs, uiVUBufferAddr);

#ifdef _DEBUG
        assert(puqPacket - puqStart == (int) uiPacketSize);
#endif
        pkVert += uiPacketVerts;
        pbFlags += uiPacketVerts;

        if (pkTex != NULL)
        {
            pkTex += uiPacketVerts;
        }

        if (pkColor != NULL)
        {
            pkColor += uiPacketVerts;
        }

        uiRemainingVerts -= uiPacketVerts;

        if (++uiVUBuffer == LINE_VU_BUFFERS)
        {
            uiVUBufferAddr = LINE_BASE;
            uiVUBuffer = 0;
        }
        else
        {
            uiVUBufferAddr += LINE_VU_BUFFER_SIZE;
        }
    } while (uiRemainingVerts > 0);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::CreateLinesMPG(float fColorScale)
{
    m_kRenderData.Reset();
    m_kRenderData.AddLinesData(fColorScale, m_kArgs.m_bClip);
    m_kRenderData.Finish();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::MultiPassRender(const NiTriBasedGeomData* pkData,
    const NiSkinInstance* pkSkinInstance)
{
    const NiTexturingProperty::Map* pkDark;
    const NiTexturingProperty::Map* pkDetail;
    const NiTexturingProperty::Map* pkGlow;
    unsigned int uiDecals;

    NiDynEffectStateIter pLightIter;
    NiDynEffectStateIter pShadowIter;
    NiTextureEffect* pkEnvTE;
    NiTextureEffect* pkFogTE;

    // Enable texture and alpha. Disable fog.
    m_kArgs.m_ulPrim |= SCE_GS_SET_PRIM(0, 0, 1, 0, 1, 0, 0, 0, 0);
    m_kArgs.m_ulPrim &= ~GS_PRIM_FGE_M;

    NiTexturingProperty* pkTexProp = m_pkCurrProp->GetTexturing();

    assert(pkTexProp != NULL);
    pkDark = pkTexProp->GetDarkMap();
    pkDetail = pkTexProp->GetDetailMap();
    uiDecals = pkTexProp->GetDecalMapCount();
    pkGlow = pkTexProp->GetGlowMap();

    if (m_pkCurrEffects)
    {
        pLightIter = m_pkCurrEffects->GetProjLightHeadPos();
        pShadowIter = m_pkCurrEffects->GetProjShadowHeadPos();
        pkEnvTE = m_pkCurrEffects->GetEnvironmentMap();
        pkFogTE = m_pkCurrEffects->GetFogMap();
    }
    else
    {
        pLightIter = NULL;
        pShadowIter = NULL;
        pkEnvTE = NULL;
        pkFogTE = NULL;
    }

    bool bFog = m_kArgs.m_bFog;
    m_kArgs.m_bFog = false;

    //
    // Blend modes:
    // DARK, LIGHT, DETAIL, SHADOW maps same as ZERO & SRCALPHA
    // DECAL, FOG maps same as SRCALPHA & INVSRCALPHA
    // GLOW, ENV maps same as ONE & ONE
    // 
    // Pipeline:
    // Base (*) Dark (*) Lights (*) Detail (blend) Decals (*) 
    //     Shadow (+) Env (+) Glow (blend) Fog
    // 

    // Dark
    bool bHasTextureCoords = m_pkBuffers->GetVertexFormat().HasTextureCoords();

    if (pkDark && pkDark->GetTexture() && bHasTextureCoords) 
    {
        // Cv = (Cd - 0) * As + 0
        //    = Cd * As
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);

        StaticPassSetup(pkDark, NiTexturingProperty::APPLY_REPLACE,
            ulAlpha);
        DoSinglePass(pkData, pkSkinInstance, true,
            (NiPS2TextureData*) pkDark->GetTexture()->GetRendererData(),
            false);
    }

    // Lights
    if (pLightIter)
    {
        // Cv = (Cd - 0) * As + 0 
        //    = Cd * As
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);

        do
        {
            NiTextureEffect* pkTE;
            
            pkTE = m_pkCurrEffects->GetNextProjLight(pLightIter);

            if (pkTE->GetSwitch() && pkTE->GetEffectTexture())
            {
                DynamicPassSetup(pkTE, ulAlpha);
                DoSinglePass(pkData, pkSkinInstance, true,
                    (NiPS2TextureData*) pkTE->GetEffectTexture()->
                    GetRendererData(), false);
            }
        } while (pLightIter);
    }

    // Detail
    if (pkDetail && pkDetail->GetTexture() && bHasTextureCoords)
    {
        // Cv = (Cd - 0) * As + 0
        //    = Cd * As
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
        StaticPassSetup(pkDetail, NiTexturingProperty::APPLY_REPLACE,
            ulAlpha);
        DoSinglePass(pkData, pkSkinInstance, true,
            (NiPS2TextureData*) pkDetail->GetTexture()->GetRendererData(),
            false);
    }

    // Decals
    if (uiDecals > 0 && bHasTextureCoords)
    {
        // Cv = (Cs - Cd) * As + Cd
        //    = Cs * As + Cd * (1 - As)
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);

        m_kArgs.m_bFog = bFog;
        m_kArgs.m_ulPrim |= (bFog << GS_PRIM_FGE_O);
        
        unsigned int uiArrayCount = pkTexProp->GetDecalArrayCount();
        unsigned int i = 0;
        do
        {
            const NiTexturingProperty::Map* pkDecal = 
                pkTexProp->GetDecalMap(i);
            
            if (pkDecal && pkDecal->GetTexture())
            {
                StaticPassSetup(pkDecal, m_kArgs.m_eApply, ulAlpha);
                DoSinglePass(pkData, pkSkinInstance, false, 
                    (NiPS2TextureData*) pkDecal->GetTexture()->
                    GetRendererData(), true);
            }
            i++;
        }
        while (i < uiArrayCount);

        m_kArgs.m_ulPrim &= ~GS_PRIM_FGE_M;
        m_kArgs.m_bFog = false;
    }

    // Shadows
    if (pShadowIter)
    {
        // Cv = (Cd - 0) * As + 0
        //    = Cd * As
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);

        do
        {
            NiTextureEffect* pkTE;
            
            pkTE = m_pkCurrEffects->GetNextProjShadow(pShadowIter);

            if (pkTE->GetSwitch() && pkTE->GetEffectTexture())
            {
                DynamicPassSetup(pkTE, ulAlpha);
                DoSinglePass(pkData, pkSkinInstance, false,
                    (NiPS2TextureData*) pkTE->GetEffectTexture()->
                    GetRendererData(),
                    false);
            }
        }
        while (pShadowIter);
    }

    // Environment
    if (pkEnvTE && pkEnvTE->GetSwitch() && pkEnvTE->GetEffectTexture() &&
        m_pkBuffers->GetVertexFormat().HasNormals() &&
        pkEnvTE->GetTextureCoordGen() <= NiTextureEffect::SPHERE_MAP)
    {
        assert(NiTextureEffect::SPECULAR_CUBE_MAP >
            NiTextureEffect::SPHERE_MAP);
        assert(NiTextureEffect::DIFFUSE_CUBE_MAP >
            NiTextureEffect::SPHERE_MAP);

        unsigned long ulAlpha;
        const NiTexturingProperty::Map* pkGloss = pkTexProp->GetGlossMap();

        if (pkGloss && pkGloss->GetTexture() && bHasTextureCoords)
        {
            // Render alpha channel of gloss map into alpha channel of frame
            // buffer. Leave frame buffer RGB unchanged.
            ulAlpha = SCE_GS_SET_ALPHA(0, 0, 0, 1, 0);
            StaticPassSetup(pkGloss, NiTexturingProperty::APPLY_REPLACE,
                ulAlpha);
            DoSinglePass(pkData, pkSkinInstance, false,
                (NiPS2TextureData*) pkGloss->GetTexture()->GetRendererData(),
                false);

            // environment map alpha mode: Cv = (Cs - 0) * Ad >> 7 + Cd
            // i.e. add environment blended with gloss alpha.
            ulAlpha = SCE_GS_SET_ALPHA(0, 2, 1, 1, 0);
        }
        else
        {
            // environment map alpha mode: Cv = (Cs - 0) * 128 >> 7 + Cd
            // i.e. simply add the environment map.
            ulAlpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, 128);
        }        

        DynamicPassSetup(pkEnvTE, ulAlpha);
        DoSinglePass(pkData, pkSkinInstance, false,
            (NiPS2TextureData*) pkEnvTE->GetEffectTexture()->GetRendererData(),
            false);
    }

    // Glow
    if (pkGlow && pkGlow->GetTexture() && bHasTextureCoords)
    {
        // Cv = (Cs - 0) * 1.0 + Cd
        //    = Cs + Cd
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, 128);
        StaticPassSetup(pkGlow, NiTexturingProperty::APPLY_REPLACE,
            ulAlpha);
        DoSinglePass(pkData, pkSkinInstance, false,
            (NiPS2TextureData*) pkGlow->GetTexture()->GetRendererData(),
            false);
    }

    // Fog
    if (pkFogTE && pkFogTE->GetSwitch() && pkFogTE->GetEffectTexture())
    {
        // Cv = (Cs - Cd) * As + Cd
        //    = Cs * As + Cd * (1 - As)
        unsigned long ulAlpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        DynamicPassSetup(pkFogTE, ulAlpha);
        DoSinglePass(pkData, pkSkinInstance, false,
            (NiPS2TextureData*) pkFogTE->GetEffectTexture()->GetRendererData(),
            false);
    }

    m_pkPrevAlpha = NULL;
    m_pkPrevTexProp = NULL;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::DoSinglePass(const NiTriBasedGeomData* pkData,
    const NiSkinInstance* pkSkinInstance, bool bRGBPassValid,
    NiPS2TextureData* pkTD, bool bLightFog)
{
    // Setting of PRIM is not needed here for 3pass mode, since it is set for
    // every pass, but it is harmless and probably not worth making it
    // conditional.

    AddReg(m_kArgs.m_ulPrim, SCE_GS_PRIM);
    CreateStripsMPG(bLightFog);

    m_kRenderData.Finish();
    CopyDmaSetup();

    bool bDoRGB = bRGBPassValid && pkTD->GetIsThreePass();

    if (!bDoRGB)
    {
        if (pkSkinInstance == NULL)
        {
            m_kVifDma.AddCallTag(m_pkPass->GetDmaData());
        }
        else
        {
            RenderPartitions(pkSkinInstance);
        }
    }
    else
    {
        NiPS2ThreePassTextureData* pk3TD = (NiPS2ThreePassTextureData*)pkTD;
        unsigned int uiFBMask = 0xff;
        unsigned long ulReg;

        for (unsigned int i = 0; i < 3; i++)
        {
            m_kVifDma.OpenTag(8);
            m_kVifDma.OpenGifADPacket();
            m_kVifDma.AddADQuad(m_kArgs.m_ulPrim, SCE_GS_PRIM);

            // Set FRAME to mask appropriate channels
            ulReg = SCE_GS_SET_FRAME(m_auiFBP[m_uiBackBuffer], m_uiBackFBW,
                m_uiBackFBPSM, ~uiFBMask);
            m_kVifDma.AddADQuad(ulReg, SCE_GS_FRAME_1);

            unsigned int uiRegIndex = pk3TD->SetTEXRegisters(
                m_kVifDma.GetData(), i);
            m_kVifDma.Skip(uiRegIndex);
            m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
            m_kVifDma.CloseCntTag();

            if (pkSkinInstance == NULL)
            {
                m_kVifDma.AddCallTag(m_pkPass->GetDmaData());
            }
            else
            {
                RenderPartitions(pkSkinInstance);
            }
            uiFBMask <<= 8;
        }           

        // Reset FRAME
        m_kVifDma.OpenTag(3);
        m_kVifDma.OpenGifADPacket();
        m_kVifDma.AddADQuad(m_aulFrame[m_uiBackBuffer], SCE_GS_FRAME_1);
        m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
        m_kVifDma.CloseCntTag();
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::StaticPassSetup(const NiTexturingProperty::Map *pkMap,
    NiTexturingProperty::ApplyMode eApply, unsigned long ulAlpha)
{
    m_uiRegIndex = 0;
    AddReg(ulAlpha, SCE_GS_ALPHA_1);

    NiTexture *pkTexture = (NiTexture*) pkMap->GetTexture();
    assert(pkTexture);

    // If this assertion fails, application must have appended a texture set
    // and then failed to call PurgeGeometryData.
    assert(pkMap->GetTextureIndex() < m_pkBuffers->GetPassCount());

    m_pkPass = m_pkBuffers->GetPass(pkMap->GetTextureIndex(), m_kArgs.m_bClip);
    m_pkPass->GetTexRangeInv(m_kTexRangeInv);
    m_pkTextureTransform = pkMap->GetTextureTransform();

    PrepareTexture(pkTexture, eApply, pkMap->GetClampMode(), 
        pkMap->GetFilterMode(), pkMap->GetL(), pkMap->GetK(),
        pkMap->GetSmartMip());

    m_kArgs.m_pkTextureEffect = NULL;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::DynamicPassSetup(NiTextureEffect* pkEffect, 
    unsigned long ulAlpha)
{
    m_uiRegIndex = 0;
    AddReg(ulAlpha, SCE_GS_ALPHA_1);

    NiTexture* pkTexture = (NiTexture*) pkEffect->GetEffectTexture();
    assert(pkTexture);

    m_pkPass = m_pkBuffers->GetPass(0, m_kArgs.m_bClip);
    m_pkTextureTransform = NULL;

    PrepareTexture(pkTexture, NiTexturingProperty::APPLY_REPLACE, 
        pkEffect->GetTextureClamp(), pkEffect->GetTextureFilter(), 
        pkEffect->GetL(), pkEffect->GetK(), false);

    m_kArgs.m_pkTextureEffect = pkEffect;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyProperties(bool bTriangles)
{
    m_bTexChange = false;
    NiVertexColorProperty *pkVertexColor;
    pkVertexColor = m_pkCurrProp->GetVertexColor();
    m_kArgs.m_eSourceVertexMode = pkVertexColor->GetSourceMode();
    m_kArgs.m_eLightingMode = pkVertexColor->GetLightingMode();

    NiMaterialProperty* pkMat = m_pkCurrProp->GetMaterial();
    if (m_kArgs.m_eSourceVertexMode == NiVertexColorProperty::SOURCE_EMISSIVE)
    {
        m_kRenderData.SetDefaultColor(NiColor::BLACK, pkMat->GetAlpha());
    }
    else
    {
        m_kRenderData.SetDefaultColor(pkMat->GetEmittance(),
            pkMat->GetAlpha());
    }

    NiTexturingProperty* pkTexProp = m_pkCurrProp->GetTexturing();
    NiTexture* pkTexture = pkTexProp->GetBaseTexture();

    m_kArgs.m_bTexture = (pkTexture != NULL);

    if (m_kArgs.m_bTexture)
    {
        // Don't light if apply mode ignores fragment color
        if (pkTexProp->GetApplyMode() == NiTexturingProperty::APPLY_REPLACE)
        {
            m_kArgs.m_eLightingMode = NiVertexColorProperty::LIGHTING_E;
            m_kArgs.m_eSourceVertexMode = NiVertexColorProperty::SOURCE_IGNORE;
        }

        NiTexturingProperty::Map* pkMap = pkTexProp->GetBaseMap();
        assert(pkMap != NULL);
        bool bSmartMip = pkMap->GetSmartMip();

        if (pkTexProp != m_pkPrevTexProp || bSmartMip)
        {
            m_pkTextureTransform = pkMap->GetTextureTransform();
            PrepareTexture(pkTexture, pkTexProp->GetApplyMode(), 
                pkMap->GetClampMode(), pkMap->GetFilterMode(), 
                pkMap->GetL(), pkMap->GetK(), bSmartMip);
            m_pkPrevTexProp = pkTexProp;
        }
    }
    else
    {
        m_kArgs.m_eApply = NiTexturingProperty::APPLY_MAX_MODES;
        m_pkTextureTransform = NULL;
    }

    const NiFogProperty* pkFog = m_pkCurrProp->GetFog();
    if (pkFog != m_pkPrevFog)
    {
        m_pkPrevFog = pkFog;
        m_kArgs.m_bFog = pkFog->GetFog();

        if (m_kArgs.m_bFog)
        {
            NiColor kColor = pkFog->GetFogColor();
            unsigned long ulFogColor = SCE_GS_SET_FOGCOL(
                (int) (kColor.r * 255.0f),
                (int) (kColor.g * 255.0f),
                (int) (kColor.b * 255.0f));
            AddReg(ulFogColor, SCE_GS_FOGCOL);
        }
    }

    const NiZBufferProperty* pkZBuffer = m_pkCurrProp->GetZBuffer();

    if (pkZBuffer != m_pkPrevZ)
    {
        ApplyZBuffer(pkZBuffer);
        // force TEST set:
        m_pkPrevAlpha = NULL;
    }

    m_bWireframe = m_pkCurrProp->GetWireframe()->GetWireframe();

    if (m_bWireframe && bTriangles)
    {
        ApplyWireTriangles(pkZBuffer);
        m_kArgs.m_bDynamicMultiPass =
        m_kArgs.m_bMultiPassRequired = false;
    }
    else
    {
        const NiAlphaProperty *pkAlpha = m_pkCurrProp->GetAlpha();
        
        if (pkAlpha != m_pkPrevAlpha)
        {
            ApplyTest(pkZBuffer, pkAlpha);
            
            // Apply alpha

            m_bAlphaBlend = pkAlpha->GetAlphaBlending();
            
            if (m_bAlphaBlend)
            {
                unsigned long ulAlpha = pkAlpha->GetGSAlpha();
                AddReg(ulAlpha, SCE_GS_ALPHA_1);
            }
        }

        m_kArgs.m_bDynamicMultiPass = m_pkCurrEffects != NULL &&
            m_pkCurrEffects->IsMultiTexture();
        
        m_kArgs.m_bMultiPassRequired = m_kArgs.m_bDynamicMultiPass |
            pkTexProp->IsMultiTexture();
    }

    if (!m_b24BitRGB)
    {
        const NiDitherProperty* pkDither = m_pkCurrProp->GetDither();
        if (pkDither != m_pkDither)
        {
            ApplyDither(pkDither);
        }
    }

    m_kArgs.m_pkTextureEffect = 0;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyZBuffer(const NiZBufferProperty* pkZBuffer)
{
    assert(m_bZBuffer || !pkZBuffer->GetZBufferWrite());

    unsigned long ulReg = SCE_GS_SET_ZBUF(
        m_uiZBP, m_uiZPSM, !pkZBuffer->GetZBufferWrite());
    AddReg(ulReg, SCE_GS_ZBUF_1);
    m_pkPrevZ = pkZBuffer;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyTest(const NiZBufferProperty* pkZBuffer,
    const NiAlphaProperty* pkAlpha)
{
    int iAlphaRef = (int) (pkAlpha->GetTestRef() * (128.0f / 255.0f));
    
    assert(m_bZBuffer || !pkZBuffer->GetZBufferTest());
    unsigned long ulTest = SCE_GS_SET_TEST(pkAlpha->GetAlphaTesting(),
        ms_auiNiAlphaTestToSce[pkAlpha->GetTestMode()], iAlphaRef,
        SCE_GS_AFAIL_KEEP, 0, 0, 1,
        pkZBuffer->GetZBufferTest() ? SCE_GS_ZGEQUAL : SCE_GS_ZALWAYS);
    AddReg(ulTest, SCE_GS_TEST_1);
    m_pkPrevAlpha = pkAlpha;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyWireTriangles(const NiZBufferProperty* pkZBuffer)
{
    // To draw wire triangles, we will set PRIM.ABE to 0 and PRIM.AA1 to 1. 
    // That causes the pixel coverage to be used as a pixel's alpha value.
    // Interior pixels have a coverage of 0x80. Edge pixels have a coverage
    // less than 0x80, so setting the alpha test so that only pixels with
    // alpha not equal to 0x80 pass causes triangles to be drawn in wireframe.

    unsigned long ulTest = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NOTEQUAL, 0x80,
        SCE_GS_AFAIL_KEEP, 0, 0, 1,
        pkZBuffer->GetZBufferTest() ? SCE_GS_ZGEQUAL : SCE_GS_ZALWAYS);

    AddReg(ulTest, SCE_GS_TEST_1);
    m_pkPrevAlpha = NULL;
    m_bAlphaBlend = false;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ApplyDither(const NiDitherProperty *pkDither)
{
    bool bDither = pkDither->GetDithering();
    unsigned long ulReg = SCE_GS_SET_DTHE(bDither);
    AddReg(ulReg, SCE_GS_DTHE); 
    m_pkDither = pkDither;
}

//---------------------------------------------------------------------------
NiPS2PrePackedBuffers* NiPS2Renderer::PrecacheGeometry(
    NiTriBasedGeomData* pkData, NiSkinInstance* pkSkinInstance,
    unsigned int uiPrecacheFlags)
{
    NiPS2SourceVertexParams kSource;
    NiSkinPartition* pkSkinPartition = NULL;
    unsigned int uiTextures = pkData->GetTextureSets();
    NiPS2PackStrips kPack;
    unsigned int uiBase = DEFAULT_RENDERDATA_QUADS;
    unsigned int uiBuffers;
    NiPS2PrePackedBuffers* pkBuffers;
    NiPS2PrePackedBuffers* pkOther;
    unsigned int uiCompressFlags;

    if (pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        uiCompressFlags = pkData->GetCompressFlags();
    }
    else
    {
        // Ignore compression flags if data is not static.
        uiCompressFlags = 0;
    }

    if (pkSkinInstance == NULL || 
        (pkSkinPartition = pkSkinInstance->GetSkinPartition()) == NULL)
    {
        GetSourceArrays(kSource, pkData, pkSkinInstance);

        pkBuffers = new NiPS2PrePackedBuffers[1];
        assert(pkBuffers != NULL);

        kPack.Init(pkData);
        pkBuffers->AllocateVertexBuffers(kPack.GetStripLengthSum(),
            uiTextures, kSource.m_pkNorm != NULL, kSource.m_pkColor != NULL,
            false, uiCompressFlags);

        kPack.PackVertexBuffers(kSource, uiTextures, pkData->GetVertexCount(),
            pkBuffers, NiTriBasedGeomData::TRIANGLE_INDEX_MASK,
            uiPrecacheFlags);

        pkOther = pkData->GetRendererData(pkData->GetRendererIndex() ^ 1);
        pkData->SetRendererData(pkBuffers, pkData->GetRendererIndex());
        uiBuffers = 1;
    }
    else
    {
        GetSourceArrays(kSource, pkData, NULL);
        unsigned int uiPartitions = pkSkinPartition->GetPartitionCount();
        pkBuffers = new NiPS2PrePackedBuffers[uiPartitions];
        assert(pkBuffers != NULL);

        pkOther = pkSkinPartition->GetRendererData(
            pkData->GetRendererIndex() ^ 1);

        for (unsigned int p = 0; p < uiPartitions; p++)
        {
            const NiSkinPartition::Partition* pkPartition =
                &pkSkinPartition->GetPartitions()[p];
            kSource.m_pfWeight = pkPartition->m_pfWeights;
            kSource.m_pusVertexMap = pkPartition->m_pusVertexMap;
            kPack.Init(pkPartition);
            pkBuffers[p].AllocateVertexBuffers(kPack.GetStripLengthSum(),
                uiTextures, pkData->GetNormals() != NULL,
                pkData->GetColors() != NULL, true, uiCompressFlags);

            kPack.PackVertexBuffers(kSource, uiTextures,
                pkData->GetVertexCount(), &pkBuffers[p],
                NiTriBasedGeomData::TRIANGLE_INDEX_MASK,
                uiPrecacheFlags);
        }

        pkSkinPartition->SetRendererData(pkBuffers,
            pkSkinPartition->GetRendererIndex());

        uiBase += VU1_BONE_MATRIX_QUADS;
        uiBuffers = uiPartitions;
    }

    NiPS2TransferArgs kArgs;

    AllocatePasses(kArgs, pkBuffers, false, uiBase, pkSkinPartition);
    AllocatePasses(kArgs, pkBuffers, true, uiBase + CLIP_BUFFER_SIZE,
        pkSkinPartition);

    // Must wait until passes have been allocated before copying texture
    // ranges.

    if (pkOther != NULL)
    {
        for (unsigned int i = 0; i < uiBuffers; i++)
        {
            pkBuffers[i].CopyTextureRange(&pkOther[i]);
        }
    }

    pkData->ClearRevisionID();

    return pkBuffers;
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::PrecacheGeometry(NiGeometry* pkGeometry,
    unsigned int uiFlags, void* pvExtraData, unsigned int uiBonesPerPartition,
    unsigned int uiBonesPerVertex)
{
    NiTriBasedGeomData* pkData = 
        (NiTriBasedGeomData*) pkGeometry->GetModelData();

    bool bStrips, bShape;

    bStrips = NiIsKindOf(NiTriStripsData, pkData);
    bShape = NiIsKindOf(NiTriShapeData, pkData);

    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    NiSkinPartition* pkSkinPartition = NULL;

    if ((!bStrips && !bShape) ||
        (pkSkinInstance != NULL && 
        (pkSkinPartition = pkSkinInstance->GetSkinPartition()) == NULL))
    {
        return false;
    }

    NiPS2PrePackedBuffers* pkBuffers;

    if (pkSkinPartition == NULL)
    {
        pkBuffers = pkData->GetRendererData(pkData->GetRendererIndex());
    }
    else
    {
        pkBuffers = pkSkinPartition->GetRendererData(
            pkSkinPartition->GetRendererIndex());
    }

    if (pkBuffers == NULL)
    {
        PrecacheGeometry(pkData, pkSkinInstance, uiFlags);
    }

    unsigned int uiKeepFlags = pkData->GetKeepFlags();

    if (pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        NiPoint3* pkVert = (uiKeepFlags & NiGeometryData::KEEP_XYZ) ?
            pkData->GetVertices() : NULL;
        NiPoint3* pkNorm = (uiKeepFlags & NiGeometryData::KEEP_NORM) ?
            pkData->GetNormals() : NULL;
        NiColorA* pkColor = (uiKeepFlags & NiGeometryData::KEEP_COLOR) ?
            pkData->GetColors() : NULL;
        NiPoint2* pkTex;
        unsigned int uiTextureSets;

        if (uiKeepFlags & NiGeometryData::KEEP_UV)
        {
            pkTex = pkData->GetTextures();
            uiTextureSets = pkData->GetTextureSets();
        }
        else
        {
            pkTex = NULL;
            uiTextureSets = 0;
        }

        pkData->Replace(pkData->GetVertexCount(), pkVert, pkNorm, pkColor,
            pkTex, uiTextureSets, pkData->GetNormalBinormalTangentMethod());

        if ((uiKeepFlags & NiGeometryData::KEEP_INDICES) == 0)
        {
            if (bStrips)
            {
                NiTriStripsData* pkStripsData = (NiTriStripsData*) pkData;
                pkStripsData->Replace(pkStripsData->GetStripCount(),
                    pkStripsData->GetStripLengths(), NULL);
            }
            else
            {
                NiTriShapeData* pkShapeData = (NiTriShapeData*) pkData;
                pkShapeData->Replace(pkData->GetTriangleCount(), NULL);
            }
        }

        if (pkSkinInstance != NULL)
        {            
            pkSkinInstance->InitializeBones();
                
            if ((uiKeepFlags & NiGeometryData::KEEP_BONEDATA) == 0)
            {
                pkSkinInstance->GetSkinData()->FreeBoneVertData();
                NiSkinPartition* pkSkinPartition =
                    pkSkinInstance->GetSkinPartition();
                if (pkSkinPartition != NULL)
                {
                    unsigned int uiPartitions =
                        pkSkinPartition->GetPartitionCount();
                    NiSkinPartition::Partition* pkPartition =
                        pkSkinPartition->GetPartitions();
                    for (unsigned int p = 0; p < uiPartitions; p++)
                    {
                        pkPartition->PostPrecache();
                    }
                }
            }
        }
    }

    return true;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ComputeTextureRange(NiGeometry* pkGeom)
{
    NiSkinInstance* pkSkinInstance = pkGeom->GetSkinInstance();
    NiSkinPartition* pkSkinPartition;

    if (pkSkinInstance == NULL)
    {
        pkSkinPartition = NULL;
    }
    else
    {
        pkSkinPartition = pkSkinInstance->GetSkinPartition();
    }

    NiGeometryData* pkData = pkGeom->GetModelData();
    
    for (unsigned int i = 0; i < 2; i++)
    {
        NiPS2PrePackedBuffers* pkBuffers = pkData->GetRendererData(i);

        if (pkBuffers != NULL)
        {
            if (pkSkinPartition == NULL)
            {
                pkBuffers->ComputeTextureRange();
            }
            else
            {
                unsigned int uiPartitions = 
                    pkSkinPartition->GetPartitionCount();
                
                for (unsigned int p = 0; p < uiPartitions; p++)
                {
                    pkBuffers[p].ComputeTextureRange();
                }
            }
        }
    }
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::PrecacheTexture(NiTexture* pkTexture, bool bForceLoad, 
    bool bLocked)
{
    return false;
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::PurgeAllTextures(bool bPurgeLocked)
{
    m_pkMemoryManager->RemoveAll();
    m_pkPrevTextureData = 0;
    return true;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeEffect(NiDynamicEffect* pLight)
{
}

//---------------------------------------------------------------------------
bool NiPS2Renderer::PurgeTexture(NiTexture* pkTexture)
{
    NiPS2TextureData* pkData = 
        (NiPS2TextureData*) pkTexture->GetRendererData();
    if (pkData)
    {
        PurgeTextureData(pkData);
        return true;
    }

    return false;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeSkinInstance(NiSkinInstance* pkSkinInstance)
{
    if (pkSkinInstance->m_pkBoneMatrices != NULL)
    {
        unsigned int uiStamp = pkSkinInstance->GetFrameID();
        Purge((u_long128*) pkSkinInstance->m_pkBoneMatrices, uiStamp);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::Purge(u_long128 *pvFreeMem, unsigned int uiStamp)
{
    if (pvFreeMem == NULL)
        return;

    CheckFrameCompletion();

    if (uiStamp != m_uiRenderFrame && uiStamp != m_uiBuildFrame)
    {
        NiPS2Allocator::GetAllocator()->Free(pvFreeMem);
    }
    else
    {
        FreeBuffer kFreeBuffer;
        
        kFreeBuffer.m_uiStamp = uiStamp;
        kFreeBuffer.m_pvFreeMem = pvFreeMem;
        m_kDeletedVoid.Add(kFreeBuffer);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeSkinPartitionRendererData(
    NiSkinPartition* pkSkinPartition)
{
    for (unsigned int i = 0; i < 2; i++)
    {
        Purge(pkSkinPartition->GetRendererData(i));
        pkSkinPartition->SetRendererData(NULL, i);
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::PurgeGeometryData(NiGeometryData *pkData)
{
    for (unsigned int i = 0; i < 2; i++)
    {
        Purge(pkData->GetRendererData(i));
        pkData->SetRendererData(NULL, i);
    }
}

//----------------------------------------------------------------------------
void NiPS2Renderer::Purge(NiPS2PrePackedBuffers *pkBuffers)
{
    CheckFrameCompletion();

    if (pkBuffers != NULL)
    {
        unsigned int uiStamp = pkBuffers->GetStamp();
        
        if (uiStamp != m_uiRenderFrame && uiStamp != m_uiBuildFrame)
        {
            delete[] pkBuffers;
        }
        else
        {
            m_kDeletedBuffers.Add(pkBuffers);
        }
    }
}

//----------------------------------------------------------------------------
void NiPS2Renderer::PurgeTextureData(NiPS2TextureData* pkTextureData)
{
    pkTextureData->RemoveFromVRAM(m_pkMemoryManager);
    if (m_pkPrevTextureData == pkTextureData)
    {
        m_pkPrevTextureData = NULL;
    }
}
//---------------------------------------------------------------------------
void NiPS2Renderer::RemoveTextureData(NiPS2TextureData* pkTextureData)
{
    if (ms_pkRenderer != NULL)
    {
        ((NiPS2Renderer*) ms_pkRenderer)->PurgeTextureData(pkTextureData);
    }
}
//---------------------------------------------------------------------------
void NiPS2Renderer::RemoveClut(NiPS2VramSrcTxfr* pkData)
{
    if (ms_pkRenderer != NULL)
    {
        ((NiPS2Renderer*) ms_pkRenderer)->m_pkMemoryManager->RemoveClut4(
            pkData);
        ((NiPS2Renderer*) ms_pkRenderer)->m_pkMemoryManager->RemoveClut8(
            pkData);
    }
}
//---------------------------------------------------------------------------
bool NiPS2Renderer::GetTextureMemoryStats(unsigned int& uiTotal,
    unsigned int& uiAvail)
{
    uiTotal = m_pkMemoryManager->GetTotalBlocks();
    uiAvail = m_pkMemoryManager->GetBlocksFree();

    return true;
}
//---------------------------------------------------------------------------
bool NiPS2Renderer::GetTextureStats(unsigned int& uiLoadedTextures, 
    unsigned int& uiUsedTextures, unsigned int& uiStateChanges,
    unsigned int& uiNewTextures, unsigned int& uiEvictedTextures,
    unsigned int& uiBytesTransferred)
{
    uiLoadedTextures = m_pkMemoryManager->GetInventorySize();
    uiUsedTextures = 0;
    uiStateChanges = 0;
    NiPS2VramBltTxfr::GetStats(uiNewTextures, uiBytesTransferred);
    uiEvictedTextures = m_pkMemoryManager->GetNumDataRemoved();

    return true;
}
//---------------------------------------------------------------------------
bool NiPS2Renderer::SetMipmapSkipLevel(unsigned int uiSkip)
{
    return false;
}
//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetMipmapSkipLevel()
{
    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetBackbufferWidth()
{
    return m_kRenderData.GetOrigWidth();
}
//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetBackbufferHeight()
{
    return m_kRenderData.GetOrigHeight();
}
//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetBackbufferBitsPerPixel()
{
    if (m_uiBackFBPSM == SCE_GS_PSMCT32)
    {
        return 32;
    }
    else if (m_uiBackFBPSM == SCE_GS_PSMCT24)
    {
        return 24;
    }
    else
    {
        assert(m_uiBackFBPSM == SCE_GS_PSMCT16S ||
            m_uiBackFBPSM == SCE_GS_PSMCT16);
        return 16;
    }
}
//---------------------------------------------------------------------------
void NiPS2Renderer::ImageBlt(NiBltSource* pkBlt, 
    const NiRect<unsigned int>* pkSrc, unsigned int uiDestX, 
    unsigned int uiDestY)
{
    assert(pkBlt);
    NiPS2BltSourceData* pkBltData = 
        (NiPS2BltSourceData*)pkBlt->GetRendererData();
    assert(pkBltData);

#ifdef _DEBUG
    // Source parameter (pkSrc) only supported for dimensions of same 
    // size as incoming image with starting point at image origin
    if (pkSrc)
    {
        assert(pkSrc->m_left == 0);
        assert(pkSrc->m_top == 0);
        assert(pkSrc->m_bottom + 1 == pkBltData->GetHeight());
        assert(pkSrc->m_right + 1 == pkBltData->GetWidth());
    }
#endif

    m_kVifDma.RequestBlt();
    m_uiFlush = NiPS2VifCode::FlushA();
    pkBltData->DoBlt(m_kGifDma, uiDestX, uiDestY, m_auiFBP[m_uiBackBuffer],
        m_uiBackFBW);
    m_kGifDma.EndTransfer();
}
//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetMAGH(unsigned int uiWidth)
{
    if (uiWidth >= 640)
        return 3;
    else if (uiWidth >= 512)
        return 4;
    else if (uiWidth >= 448)
        return 5;
    else if (uiWidth >= 384)
        return 6;
    else if (uiWidth >= 320)
        return 7;
    else if (uiWidth >= 256)
        return 9;
    else if (uiWidth >= 192)
        return 11;
    else 
        return 15;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ResetDMA()
{
    DPUT_D_STAT(0xe3ff);
    DPUT_D0_CHCR(0);
    DPUT_D0_QWC(0);
    DPUT_D1_CHCR(0);
    DPUT_D1_QWC(0);
    DPUT_D2_CHCR(0);
    DPUT_D2_QWC(0);
    DPUT_D3_CHCR(0);
    DPUT_D3_QWC(0);
    DPUT_D4_CHCR(0);
    DPUT_D4_QWC(0);
    DPUT_D8_CHCR(0);
    DPUT_D8_QWC(0);
    DPUT_D9_CHCR(0);
    DPUT_D9_QWC(0);

    DPUT_D_CTRL(D_CTRL_DMAE_M);    // enable DMA
}

//---------------------------------------------------------------------------
void NiPS2Renderer::Set2CircuitBlend(bool b2Circuit)
{
    if (b2Circuit)
    {
        if (!m_b2CircuitBlend)
        {
            unsigned long ulReg = SCE_GS_SET_PMODE(1, 1, 0, 1, 0, 0, 0x80);
            DPUT_GS_PMODE(ulReg);
            m_b2CircuitBlend = true;
            ResetDisplayPosition();
        }
    }
    else
    {
        if (m_b2CircuitBlend)
        {
            unsigned long ulReg = SCE_GS_SET_PMODE(1, 0, 0, 1, 0, 0, 0xff);
            DPUT_GS_PMODE(ulReg);
            m_b2CircuitBlend = false;
            ResetDisplayPosition();
        }
    }
}

//---------------------------------------------------------------------------
void NiPS2Renderer::GetDisplayFrameBuffers(unsigned int& uiFBP0,
    unsigned int& uiFBP1) const
{
    uiFBP0 = (m_aaulDispFB[0][0] >> GS_DISPFB1_FBP_O) & GS_DISPFB1_FBP_M;
    uiFBP1 = (m_aaulDispFB[1][0] >> GS_DISPFB1_FBP_O) & GS_DISPFB1_FBP_M;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SetDisplayFrameBuffers(unsigned int uiFBP0,
    unsigned int uiFBP1)
{
    m_aaulDispFB[0][0] = 
        SCE_GS_SET_DISPFB(uiFBP0, m_uiFrontFBW, m_kFront.m_uiFBPSM, 0, 0);
    m_aaulDispFB[0][1] = 
        SCE_GS_SET_DISPFB(uiFBP0, m_uiFrontFBW, m_kFront.m_uiFBPSM, 0, 1);

    m_aaulDispFB[1][0] = 
        SCE_GS_SET_DISPFB(uiFBP1, m_uiFrontFBW, m_kFront.m_uiFBPSM, 0, 0);
    m_aaulDispFB[1][1] = 
        SCE_GS_SET_DISPFB(uiFBP1, m_uiFrontFBW, m_kFront.m_uiFBPSM, 0, 1);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ResetDisplayFrameBuffers()
{
    SetDisplayFrameBuffers(m_auiFBP[0], m_auiFBP[1]);
}

//---------------------------------------------------------------------------
unsigned int NiPS2Renderer::GetTextureStartPage() const
{
    return m_pkMemoryManager->GetStartPage();
}

//---------------------------------------------------------------------------
void NiPS2Renderer::GetDisplayPosition(unsigned short& usDX,
    unsigned short& usDY)
{
    usDX = m_ulDisplay & 0xfff;
    usDY = (m_ulDisplay >> 12) & 0x7ff;
}

//---------------------------------------------------------------------------
void NiPS2Renderer::SetDisplayPosition(unsigned short usDX,
    unsigned short usDY)
{
    m_ulDisplay = (m_ulDisplay & ~0x7fffff) |
        ((usDY & 0x7ff) << 12) |
        (usDX & 0xfff);
    DPUT_GS_DISPLAY1(m_ulDisplay);
    DPUT_GS_DISPLAY2(m_ulDisplay);
}

//---------------------------------------------------------------------------
void NiPS2Renderer::ResetDisplayPosition()
{
    unsigned int uiDX, uiDY, uiMAGH, uiMAGV, uiDW, uiDH, uiOffset;
    unsigned int uiMaxHeight;

    if (m_uiMode == SCE_GS_NTSC)
    {
        uiDX = 0x27c;
        uiDY = 50;
        uiMaxHeight = 448;
    }
    else
    {
        uiDX = 0x290;
        uiDY = 72;
        uiMaxHeight = 512;
    }

    if (!m_bFrame || m_b2CircuitBlend)
        uiOffset = (uiMaxHeight - m_kFront.m_uiHeight) >> 1;
    else
        uiOffset = (uiMaxHeight / 2 - m_kFront.m_uiHeight);
    uiDY += uiOffset;
    uiMAGH = GetMAGH(m_kFront.m_uiWidth);
    uiMAGV = 0;
    uiDW = 0x9ff;
    uiDH = m_b2CircuitBlend ? m_kFront.m_uiHeight - 1 : m_kFront.m_uiHeight;

    if (m_bFrame)
        uiDH *= 2;
    uiDH--;

    m_ulDisplay = 
        ((unsigned long) uiDX << 0) |
        ((unsigned long) uiDY << 12) |
        ((unsigned long) uiMAGH << 23) |
        ((unsigned long) uiMAGV << 27) |
        ((unsigned long) uiDW << 32) |
        ((unsigned long) uiDH << 44);

    DPUT_GS_DISPLAY1(m_ulDisplay);
    DPUT_GS_DISPLAY2(m_ulDisplay);
}
//---------------------------------------------------------------------------
void NiPS2Renderer::PrepareTexture(NiTexture* pkTexture,
    NiTexturingProperty::ApplyMode eApply, 
    NiTexturingProperty::ClampMode eClamp, 
    NiTexturingProperty::FilterMode eFilter, 
    int iL, int iK, bool bSmartMip)
{
    NiPS2TextureData* pkTextureData = 
        (NiPS2TextureData*) pkTexture->GetRendererData();      
            
    if (pkTextureData == NULL)
    {
        // Image wasn't preloaded, so create renderer specific data
        assert(NiIsKindOf(NiSourceTexture, pkTexture));
        NiSourceTexture* pkSource = (NiSourceTexture*) pkTexture;
        bool bSrcCreate = CreateSourceTextureRendererData(pkSource);
        assert(bSrcCreate);
        pkTextureData = (NiPS2TextureData*) pkTexture->GetRendererData();
        assert(pkTextureData);  
        if (pkTextureData == NULL)
            return;
    }

    if (m_eClampMode != eClamp)
    {
        ApplyClamp(eClamp);
    }

    // Set the filter flag; it is examined later during mipmap testing
    pkTextureData->SetFilterFlag(eFilter);

    bool bSource = pkTextureData->IsSource();

    if (bSource)
    {
        // Get the texture into VRAM.

        NiPS2SourceTextureData* pkSrcTexData = (NiPS2SourceTextureData*)
            pkTextureData;

        unsigned int uiMipSkip = 
            (bSmartMip && eFilter > NiTexturingProperty::FILTER_BILERP) ?
            CalcMipSkip(pkTextureData) : 0;

        if (m_pkPrevTextureData != pkSrcTexData || 
            pkSrcTexData->CompareMipLevel(uiMipSkip))
        {
            m_bTexChange = true;
            NiSourceTexture* pkSrc = (NiSourceTexture*) pkTexture;
            NiPixelData* pkSrcPixData = pkSrc->GetSourcePixelData();
            NiPixelData* pkRendPixData = pkSrcTexData->GetPixelData();

            // Check if palette renderer data needs to be created
            NiPalette* pkRendPalette = pkRendPixData->GetPalette();
            NiPS2PaletteData* pkPalData;
            
            if (pkRendPalette != NULL)
            {
                pkPalData = (NiPS2PaletteData*) pkRendPalette->
                    GetRendererData();
                if (pkPalData == NULL)
                {
                    pkPalData = new NiPS2PaletteData8Bit(pkRendPalette);
                }
            }

            if (!pkSrc->GetStatic() && pkSrcPixData != NULL)
            {
                if (!pkSrcTexData->CompareRevisionIDs(pkSrcPixData))
                {
                    PurgeTextureData(pkTextureData);
                }
                
                NiPalette* pkSrcPalette = pkSrcPixData->GetPalette();
                if (pkPalData != NULL && pkSrcPalette != NULL)
                {
                    pkPalData->CompareRevisionIDs(pkSrcPalette);
                }
            }
            
            bool bPurge;
            if (pkSrcTexData->AddToVRAM(m_pkMemoryManager, m_kGifDma, bPurge,
                uiMipSkip))
            {
                if (bPurge)
                {
                    // If the VRAM manager had to do a purge, it is not safe to
                    // parallelize the transfer of this texture with the 
                    // rendering of the previous object, since this texture
                    // might clobber the previous object's texture. Calling
                    // InsertPurgeStall will delay the start of the transfer
                    // of this texture until the previous object has been
                    // rendered.
                    m_kVifDma.InsertPurgeStall();
                    m_uiTexturePurges++;
                }
                
                m_kVifDma.RequestInterrupt();
                m_uiFlush = NiPS2VifCode::FlushA();
                m_uiTextureTransferCount++;
                
                if (pkSrcTexData->GetStamp() != m_uiBuildFrame)
                {
                    pkSrcTexData->SetStamp(m_uiBuildFrame);
                    m_uiTextureTransferCountUnique++;
                }
            }
            
            // Unlock previous image, set current image as previous,

            if (m_pkPrevTextureData != NULL)
            {
                m_pkPrevTextureData->ClearRendLock();
            }

            m_pkPrevTextureData = pkSrcTexData;
        }
    }

    m_kArgs.m_eApply = eApply;
    m_uiRegIndex += pkTextureData->ApplyTextureModes(eApply,
        &m_auqGSRegs[m_uiRegIndex], iL, iK);
    assert(m_uiRegIndex < MAX_GS_REGS);    
}

//----------------------------------------------------------------------------
unsigned int NiPS2Renderer::CalcMipSkip(const NiPS2TextureData* pkTextureData)
{
    // Calculate the number of images in the texture's mipmap that can be 
    // skipped while keeping the texel to pixel ratio above 1.0.

    // skip = log(texels / pixels)
    //      = log(texture size / (pixels * texture range))
    //      = log(texture size) - log(pixels * texture range)

#ifdef _DEBUG
    static bool sbWarn = true;

    if (sbWarn && m_kTexRangeInv == NiPoint2(FLT_MAX, FLT_MAX))
    {
        sbWarn = false;
        puts("WARNING: Using smart mip with uninitialized texture range.\n");
    }
#endif

    float fPixels = m_kRenderData.CalcScreenPixels(m_pkGeom->GetWorldBound());

    float fPixelsU = fPixels * m_kTexRangeInv.x;
    int iPixelsULog = NiFastLog((int) fPixelsU);
    int iUSkip = pkTextureData->GetWidthLog() - iPixelsULog;

    float fPixelsV = fPixels * m_kTexRangeInv.y;
    int iPixelsVLog = NiFastLog((int) fPixelsV);
    int iVSkip = pkTextureData->GetHeightLog() - iPixelsVLog;

    // NiFastLog rounds the number of pixels down to a power of 2, whereas we 
    // wanted to round up so that we err on the side of caution. Account for
    // that by subtracting 1 here. This amounts to rounding down and adding 1,
    // which is not always the same as rounding up, but it's close enough for
    // our purposes.

    int iSkip = NiMin(iUSkip, iVSkip) - 1;
    return NiMax(0, iSkip);
}

//----------------------------------------------------------------------------
void NiPS2Renderer::ApplyClamp(NiTexturingProperty::ClampMode eClamp)
{
    unsigned int uiWMS, uiWMT;
    
    uiWMS = (eClamp == NiTexturingProperty::WRAP_S_CLAMP_T || 
        eClamp == NiTexturingProperty::WRAP_S_WRAP_T)
        ? SCE_GS_REPEAT : SCE_GS_CLAMP;
    
    uiWMT = eClamp == NiTexturingProperty::CLAMP_S_WRAP_T ||
        eClamp == NiTexturingProperty::WRAP_S_WRAP_T
        ? SCE_GS_REPEAT : SCE_GS_CLAMP;
    
    unsigned long ulReg = SCE_GS_SET_CLAMP(uiWMS, uiWMT, 0, 0, 0, 0);
    AddReg(ulReg, SCE_GS_CLAMP_1);
    m_eClampMode = eClamp;
}

//----------------------------------------------------------------------------
bool NiPS2Renderer::CreateSourceTextureRendererData(
    NiSourceTexture* pkTexture)
{
    NiPS2TextureData* pkData =
        (NiPS2TextureData*) pkTexture->GetRendererData();

    if (pkData == NULL)
    {
        pkData = NiPS2SourceTextureData::Create(pkTexture);
    }

    return pkData != NULL;
}
//----------------------------------------------------------------------------
bool NiPS2Renderer::CreateRenderedTextureRendererData(
    NiRenderedTexture* pkTexture)
{
    NiPS2RenderedTextureData* pkRenderedData = 
        NiPS2RenderedTextureData::Create(pkTexture);

    return pkRenderedData != NULL;
}
//----------------------------------------------------------------------------
void NiPS2Renderer::CreatePaletteRendererData(NiPalette* pkPalette)
{
    assert(pkPalette);

    NiPS2PaletteData* pkPalData;
     
    switch (pkPalette->GetNumEntries())
    {
        case 16:
            pkPalData = new NiPS2PaletteData4Bit(pkPalette);
            break;
        case 256:
            pkPalData = new NiPS2PaletteData8Bit(pkPalette);
            break;
        default:
            assert(0);
            break;            
    }

    assert(pkPalData);
}
//----------------------------------------------------------------------------
bool NiPS2Renderer::CreateBltSourceRendererData(NiBltSource* pkBlt)
{
    NiPS2BltSourceData* pkBltData = new NiPS2BltSourceData(pkBlt, this);

    return pkBltData != NULL;
}
//----------------------------------------------------------------------------
bool NiPS2Renderer::SetRenderTarget(NiRenderedTexture* pkTexture)
{
    bool bHalfPixelOffset;

    m_bRenderToTexture = (pkTexture != NULL);
    if (m_bRenderToTexture)
    {
        NiPS2RenderedTextureData* pkTextureData = 
            (NiPS2RenderedTextureData*)pkTexture->GetRendererData();

        if (!pkTextureData)
            return false;

        // Set data as render target
        unsigned int uiAddress;
        pkTextureData->SetAsTarget(m_pkMemoryManager, m_uiZPSM, uiAddress,
            m_uiBackFBW, m_uiBackFBPSM);
        m_auiFBP[0] = m_auiFBP[1] = uiAddress / 32;

        //  Set render data to image width and height
        m_kRenderData.SetFrameSize(pkTexture->GetWidth(),
            pkTexture->GetHeight());
        bHalfPixelOffset = false;
    }
    else
    {
        // Reset fbp, fbw, and fbpsm
        m_auiFBP[0] = m_auiOrigFBP[0];
        m_auiFBP[1] = m_auiOrigFBP[1];
        m_uiBackFBW = m_uiOrigFBW;
        m_uiBackFBPSM = m_uiOrigFBPSM;

        // Reset render data width and height
        m_kRenderData.RestoreFrameSize();
        bHalfPixelOffset = m_bFrame;
    }

    unsigned long ulReg;

    m_kVifDma.OpenTag(4);
    m_kVifDma.OpenGifADPacket();

    // FRAME
    ulReg = SCE_GS_SET_FRAME(m_auiFBP[m_uiBackBuffer], m_uiBackFBW,
        m_uiBackFBPSM, 0);
    m_kVifDma.AddADQuad(ulReg, SCE_GS_FRAME_1);
    // XYOFFSET
    m_auiOffset[0] = 2048 - m_kRenderData.GetWidth() / 2;
    m_auiOffset[1] = 2048 - m_kRenderData.GetHeight() / 2;
    m_aulXYOffset[1] = SCE_GS_SET_XYOFFSET(m_auiOffset[0] << 4, 
        m_auiOffset[1] << 4);
    UseHalfPixelOffset(bHalfPixelOffset);
    m_kVifDma.AddADQuad(m_aulXYOffset[m_ucField], SCE_GS_XYOFFSET_1);
    m_kVifDma.CloseGifADPacket(NiPS2VifCode::Flush());
    m_kVifDma.CloseCntTag();

    m_b24BitRGB = (m_uiBackFBPSM == SCE_GS_PSMCT32 ||
        m_uiBackFBPSM == SCE_GS_PSMCT24);
    m_pkDither = NULL;

    return true;
}

#endif // !defined(_WIN32)
