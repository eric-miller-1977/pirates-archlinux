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


//---------------------------------------------------------------------------
inline bool NiPS2Renderer::Get2CircuitBlend()
{
    return m_b2CircuitBlend;
}

//---------------------------------------------------------------------------
inline bool NiPS2Renderer::BackBufferIs24Bit() const
{
    return m_b24BitRGB;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::AddReg(unsigned long ulVal, unsigned long ulAddr)
{
    assert(m_uiRegIndex < MAX_GS_REGS);
    m_auqGSRegs[m_uiRegIndex++] = NiPS2ADRegister(ulVal, ulAddr);
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::SetVSync(bool bVSync)
{
    m_bVSync = bVSync;
}

//---------------------------------------------------------------------------
inline bool NiPS2Renderer::GetVSync() const
{
    return m_bVSync;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetBackBufferPageAddress() const
{
    return m_auiOrigFBP[m_uiBackBuffer];
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferPageAddress() const
{
    return m_auiOrigFBP[m_uiBackBuffer ^ 1];
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetBackBufferPageWidth() const
{
    return m_uiOrigFBW;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferPageWidth() const
{
    return m_kFront.m_uiWidth >> 6;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetBackBufferPixelStorageFormat() const
{
    return m_uiOrigFBPSM;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferPixelStorageFormat() const
{
    return m_kFront.m_uiFBPSM;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetTextureTransferCount() const
{
    return m_uiTextureTransferCount;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetTextureTransferCountUnique() const
{
    return m_uiTextureTransferCountUnique;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetTexturePurgeCount() const
{
    return m_uiTexturePurges;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrameTimeEE() const
{
    return m_uiFrameTimeEE;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrameTimeVU1() const
{
    return m_uiFrameTimeVU1;
}

//---------------------------------------------------------------------------
inline bool NiPS2Renderer::VU1Busy()
{
    unsigned int uiVpuStat;

    asm __volatile__("cfc2 %0, $vi29": "=r" (uiVpuStat));

    return (uiVpuStat & 0x100) != 0;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::FlipDisplay()
{
    unsigned int uiFrontBuffer = m_uiBackBuffer ^ 1;
    DPUT_GS_DISPFB1(m_aaulDispFB[uiFrontBuffer][0]);
    DPUT_GS_DISPFB2(m_aaulDispFB[uiFrontBuffer][1]);
}

//---------------------------------------------------------------------------
inline bool NiPS2Renderer::GetFrameMode() const
{
    return m_bFrame;
}

//---------------------------------------------------------------------------
inline unsigned long NiPS2Renderer::GetDitherMatrix() const
{
    return m_ulDither;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::SetDitherMatrix(unsigned long ulDither)
{
    m_ulDither = ulDither;
}

//---------------------------------------------------------------------------
inline bool NiPS2Renderer::GetFrontBufferDither() const
{
    return m_kFront.m_bDither;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::SetFrontBufferDither(bool bDither)
{
    m_kFront.m_bDither = bDither;
    FillSwapSpriteSetup();
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferFilter() const
{
    return m_kFront.m_uiFilter;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::SetFrontBufferFilter(unsigned int uiFilter)
{
    m_kFront.m_uiFilter = uiFilter;
    FillSwapSpriteSetup();
}

//---------------------------------------------------------------------------
inline float NiPS2Renderer::GetFrontBufferAlphaBlur() const
{
    return m_kFront.m_fAlphaBlur;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::SetFrontBufferAlphaBlur(float fAlphaBlur)
{
    m_kFront.m_fAlphaBlur = fAlphaBlur;
    FillSwapSpriteSetup();
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferWidth()
{
    return m_kFront.m_uiWidth;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2Renderer::GetFrontBufferHeight()
{
    return m_kFront.m_uiHeight;
}

#ifdef NIPROFILE
//---------------------------------------------------------------------------
inline void NiPS2Renderer::GetClipStatistics(unsigned int& uiObjects,
    unsigned int& uiTriangles, unsigned int& uiVertices) const
{
    uiObjects = m_uiClippedObjects;
    uiTriangles = m_uiClippedTriangles;
    uiVertices = m_uiClippedVertices;
}

//---------------------------------------------------------------------------
inline void NiPS2Renderer::ResetClipStatistics()
{
    m_uiClippedObjects =
    m_uiClippedTriangles =
    m_uiClippedVertices = 0;
}
#endif // NIPROFILE