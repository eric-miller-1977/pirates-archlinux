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
#include "NiApplicationPCH.h"

#include "NiFrameRate.h"
#include <NiAlphaProperty.h>
#include <NiPixelData.h>
#include <NiPixelFormat.h>
#include <NiScreenGeometry.h>
#include <NiScreenSpaceCamera.h>
#include <NiSystem.h>
#include <NiTexturingProperty.h>
#include <NiVertexColorProperty.h>

//---------------------------------------------------------------------------
unsigned short NiFrameRate::ms_aausNumberBits[NUM_NUMS][DIGIT_HEIGHT] = 
{
    { 0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
      0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xe7, 0x7e, 0x3c }, // 0
    { 0x18, 0x38, 0x78, 0x18, 0x18, 0x18, 0x18, 0x18,
      0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3c }, // 1
    { 0x3c, 0x7e, 0xe7, 0xc3, 0x83, 0x03, 0x03, 0x03,
      0x06, 0x0e, 0x1c, 0x38, 0x70, 0xe0, 0xff, 0xff }, // 2
    { 0x3c, 0x7e, 0xe7, 0xc3, 0x03, 0x03, 0x06, 0x1c, 
      0x1c, 0x06, 0x03, 0x03, 0xc3, 0xe7, 0x7e, 0x3c }, // 3
    { 0x0e, 0x1e, 0x1e, 0x36, 0x36, 0x66, 0x66, 0xc6, 
      0xc6, 0xff, 0xff, 0x06, 0x06, 0x06, 0x06, 0x0f }, // 4
    { 0xff, 0xff, 0xc0, 0xc0, 0xc0, 0xc0, 0xfc, 0xfe, 
      0xc7, 0x03, 0x03, 0x03, 0x03, 0xc7, 0xfe, 0x7c }, // 5
    { 0x3c, 0x7e, 0xe7, 0xc3, 0xc0, 0xc0, 0xc0, 0xc0,
      0xfc, 0xfe, 0xe7, 0xc3, 0xc3, 0xe7, 0x7e, 0x3c }, // 6
    { 0xff, 0xff, 0xc3, 0x03, 0x06, 0x06, 0x0c, 0x0c,
      0x18, 0x18, 0x30, 0x30, 0x60, 0x60, 0xc0, 0xc0 }, // 7
    { 0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0x66, 0x3c,
      0x3c, 0x66, 0xc3, 0xc3, 0xc3, 0xe7, 0x7e, 0x3c }, // 8
    { 0x3c, 0x7e, 0xc7, 0xc3, 0xc3, 0xc3, 0xe7, 0x7f,
      0x3b, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03 },  // 9
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }  // blank
};
//---------------------------------------------------------------------------
NiFrameRate::NiFrameRate() :
    m_puiHisto(NULL),
    m_pkCamera(NULL),
    m_fDigitHeight(0.0f),
    m_usDigitSpacing(3),
#if defined(_XBOX) || defined(NGC)
    m_fXLocation(32.0f),
    m_fYLocation(32.0f)
#elif defined(PS2)
    m_fXLocation(8.0f),
    m_fYLocation(16.0f)
#elif defined(WIN32) && !defined(_XBOX)
    m_fXLocation(8.0f),
    m_fYLocation(8.0f)
#endif
{
    Init(false, 0);

    m_spMatProp = new NiMaterialProperty;
    m_spMatProp->SetEmittance(NiColor::WHITE);
    m_spMatProp->SetAlpha(1.0f);
}
//---------------------------------------------------------------------------
NiFrameRate::~NiFrameRate()
{
    Shutdown();

    DeleteScreenGeometry();
}
//---------------------------------------------------------------------------
void NiFrameRate::Init(bool bDisplayFrameRate, unsigned int uiHistoSize)
{
    if (m_bDisplayFrameRate)
        DeleteScreenGeometry();

    if (bDisplayFrameRate)
        SetupScreenGeometry();

    delete[] m_puiHisto;
    m_uiHistoSize = uiHistoSize;
    if (m_uiHistoSize)
    {
        m_puiHisto = new unsigned int[m_uiHistoSize];
        if (m_puiHisto == NULL)
            m_uiHistoSize = 0;
        else
            memset(m_puiHisto, 0, m_uiHistoSize * sizeof(int));
    }
    else
    {
        m_puiHisto = NULL;
    }

    m_bDisplayFrameRate = bDisplayFrameRate;
    m_uiNumSamples = 0;
    m_fSummedSamples = 0;
    m_fSumOfSquares = 0;
    m_bFirstSample = true;
    m_fStartTime = 0;
    m_fLastTime = 0;
    m_uiCurInsertionPoint = 0;
    m_uiLastFrameRate = ~0;
    m_uiFrameRate = 0;

    m_fMin = 100000.0f;
    m_fMax = -100000.0f;
}
//---------------------------------------------------------------------------
void NiFrameRate::Shutdown()
{
    if (m_bDisplayFrameRate)
        DeleteScreenGeometry();

    delete[] m_puiHisto;
}
//---------------------------------------------------------------------------
void NiFrameRate::AddToCamera(NiScreenSpaceCamera* pkCam)
{
    if (pkCam == NULL)
    {
        NiOutputDebugString("NiFrameRate::AddToCamera: No valid camera!  "
            "Make sure one has been created by overriding "
            "NiApplication::CreateScreenSpaceCamera\n");
        return;
    }

    if (m_bDisplayFrameRate && m_pkCamera != pkCam)
    {
        if (m_pkCamera)
        {
            m_pkCamera->DetachScreenGeometry(m_spScreenGeometry);
            m_pkCamera->GetScene()->Update(0.0f);
        }

        pkCam->AttachScreenGeometry(m_spScreenGeometry);
        pkCam->GetScene()->Update(0.0f);
        m_pkCamera = pkCam;
    }
}
//---------------------------------------------------------------------------
void NiFrameRate::RemoveFromCamera(NiScreenSpaceCamera* pkCam)
{
    assert (pkCam);
    if (m_bDisplayFrameRate)
    {
        assert (m_pkCamera == pkCam);
        pkCam->DetachScreenGeometry(m_spScreenGeometry);
        pkCam->GetScene()->Update(0.0f);
        m_pkCamera = 0;
    }
}
//---------------------------------------------------------------------------
void NiFrameRate::SetupScreenGeometry()
{
    // Find texture size - lowest power-of-two greater than or equal to size
    unsigned int uiTextureWidth = 1;
    while (uiTextureWidth < DIGIT_WIDTH)
        uiTextureWidth <<= 1;
    unsigned int uiTextureHeight = 1;
    while (uiTextureHeight < DIGIT_HEIGHT * NUM_NUMS)
        uiTextureHeight <<= 1;

    m_fDigitHeight = (float)DIGIT_HEIGHT / (float)uiTextureHeight;

    NiPixelData* pkPixelData = new NiPixelData(uiTextureWidth, 
        uiTextureHeight, NiPixelFormat::RGBA32);
    assert(pkPixelData);

    unsigned int i = 0;
    for (; i < DIGIT_HEIGHT * NUM_NUMS; i++)
    {
        unsigned short usDataBits = 
            ms_aausNumberBits[i / DIGIT_HEIGHT][i % DIGIT_HEIGHT];
        unsigned short usSeekBit = 0x80;
        unsigned int j = 0;
        for (; j < DIGIT_WIDTH; j++)
        {
            unsigned char* pucTmp = (*pkPixelData)(j, i);

            if (usDataBits & usSeekBit)
            {
#ifdef PS2
                pucTmp[0] = pucTmp[1] = pucTmp[2] = 255;
                pucTmp[3] = 128;
#else
                pucTmp[0] = pucTmp[1] = pucTmp[2] = pucTmp[3] = 255;
#endif
            }
            else
            {
                pucTmp[0] = pucTmp[1] = pucTmp[2] = pucTmp[3] = 0;
            }

            usSeekBit >>= 1;
        }
        for (; j < uiTextureWidth; j++)
        {
            unsigned char* pucTmp = (*pkPixelData)(j, i);
            pucTmp[0] = pucTmp[1] = pucTmp[2] = pucTmp[3] = 0;
        }
    }
    if (i < uiTextureHeight)
    {
        unsigned char* pucTmp = (*pkPixelData)(0, i);
        memset(pucTmp, 0, uiTextureWidth * (uiTextureHeight - i) * 4);
    }

    // Create NiScreenGeometryData
    NiScreenGeometryData* pkScreenGeomData = new NiScreenGeometryData;
    pkScreenGeomData->SetPixelAccurate(true);

    for (i = 0; i < NUM_DIGITS; i++)
    {
        NiPoint2* pkTexCoords = new NiPoint2[4];
        memset(pkTexCoords, 0, 4 * sizeof(*pkTexCoords));

        pkScreenGeomData->AddScreenElementRect(
            (float)((DIGIT_WIDTH + m_usDigitSpacing) * i), 0.0f, 
            (float)DIGIT_WIDTH, (float)DIGIT_HEIGHT, NULL, pkTexCoords, 1);
    }

    pkScreenGeomData->UpdateGeometryData();

    m_spScreenGeometry = new NiScreenGeometry(pkScreenGeomData);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty(pkPixelData);
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexProp->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
#if defined(NGC)
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
#else
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_NEAREST);
#endif
    m_spScreenGeometry->AttachProperty(pkTexProp);

    NiVertexColorProperty* pkVCProp = new NiVertexColorProperty;
    pkVCProp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkVCProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    m_spScreenGeometry->AttachProperty(pkVCProp);

    NiAlphaProperty* pkAlphaProp = new NiAlphaProperty;
    pkAlphaProp->SetAlphaBlending(true);
    pkAlphaProp->SetAlphaTesting(false);
    pkAlphaProp->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    pkAlphaProp->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    m_spScreenGeometry->AttachProperty(pkAlphaProp);

    m_spScreenGeometry->AttachProperty(m_spMatProp);
}
//---------------------------------------------------------------------------
void NiFrameRate::DeleteScreenGeometry()
{
    if (m_pkCamera)
    {
        m_pkCamera->DetachScreenGeometry(m_spScreenGeometry);
        m_pkCamera->GetScene()->Update(0.0f);
        m_pkCamera = 0;
    }

    m_spScreenGeometry = 0;
}
//---------------------------------------------------------------------------
void NiFrameRate::TakeSample()
{
    float fTime;
    float fDeltaTime;

    fTime = NiGetCurrentTimeInSec();

    if (m_bFirstSample)
    {
        m_bFirstSample = false;
        m_fLastTime = m_fStartTime = fTime;
        return;
    }

    m_uiNumSamples++;

    m_afRunningSamples[m_uiCurInsertionPoint] = fTime;
    m_uiCurInsertionPoint = (m_uiCurInsertionPoint + 1) % WINDOW;

    if (m_uiNumSamples >= WINDOW)
    {
        m_uiFrameRate = (int) (((WINDOW - 1.0f) /
            (fTime - m_afRunningSamples[m_uiCurInsertionPoint])) + 0.5f);
    }

    fDeltaTime = fTime - m_fLastTime;
    m_fSummedSamples += fDeltaTime;
    m_fSumOfSquares += fDeltaTime * fDeltaTime;

    m_fLastTime = fTime;

    if (fDeltaTime < m_fMin)
        m_fMin = fDeltaTime;
    if (fDeltaTime > m_fMax)
        m_fMax = fDeltaTime;

    if (m_puiHisto)
    {
        // Cast to int when converting from float to fixed to avoid software
        // conversion on PS2:
        unsigned int uiIndex = (int) (1.0f / fDeltaTime);
        if (uiIndex >= m_uiHistoSize)
            uiIndex = m_uiHistoSize - 1;
        if (uiIndex < 0)
            uiIndex = 0;
        m_puiHisto[uiIndex]++;
    }
}
//---------------------------------------------------------------------------
void NiFrameRate::GetStats(float& fAvg, float& fStdDev, float& fMin,
    float& fMax, unsigned int* puiHisto)
{
    float fAvgFPerS;
    float fDeltaFPerS;

    fAvg = fStdDev = 0;

    if (m_uiNumSamples == 0)
        return;

    fAvgFPerS = m_uiNumSamples / (m_fLastTime - m_fStartTime);
    fDeltaFPerS = 0;

    // compute the standard deviation
    if (m_uiNumSamples > 1)
    {
        float fAvgSPerF;
        float fDeltaSPerF;

        fAvgSPerF = 1.0f / fAvgFPerS;

        fDeltaSPerF = (m_uiNumSamples * m_fSumOfSquares) - 
            (m_fSummedSamples * m_fSummedSamples);
        fDeltaSPerF /= m_uiNumSamples * (m_uiNumSamples - 1);
        fDeltaSPerF = NiSqrt(fDeltaSPerF);

        fDeltaFPerS = (2.0f * fDeltaSPerF) /
            ((fAvgSPerF - fDeltaSPerF) * (fAvgSPerF + fDeltaSPerF));
    }

    fAvg = fAvgFPerS;
    fStdDev = fDeltaFPerS;
    fMin = 1.0f / m_fMax;
    fMax = 1.0f / m_fMin;

    if (puiHisto)
        memcpy(puiHisto, m_puiHisto, m_uiHistoSize * sizeof(unsigned int));
}
//---------------------------------------------------------------------------
void NiFrameRate::Update()
{
    if (!m_bDisplayFrameRate || !m_pkCamera || 
        m_uiLastFrameRate == m_uiFrameRate)
    {
        return;
    }

    assert (m_spScreenGeometry);

    m_uiLastFrameRate = m_uiFrameRate;
    unsigned int uiTempFrameRate = m_uiFrameRate;
    unsigned int auiNums[NUM_DIGITS];
    unsigned int i = NUM_DIGITS;
    while (i--)
    {
        auiNums[i] = uiTempFrameRate % 10;
        uiTempFrameRate /= 10;
    }

    bool bFirstDigit = false;
    for (i = 0; i < NUM_DIGITS; i++)
    {
        // Update screen elements
        NiScreenGeometryData::ScreenElement* pkElement = 
            m_spScreenGeometry->GetScreenElement(i);

        unsigned int uiDigit = auiNums[i];
        if (uiDigit == 0 && bFirstDigit == false)
            uiDigit = 10;
        else
            bFirstDigit = true;

        float fTop = (float)uiDigit * m_fDigitHeight;
        float fBottom = fTop + (float)m_fDigitHeight;

        pkElement->SetTextureCoord(0, 0, NiPoint2(0.0f, fTop));
        pkElement->SetTextureCoord(0, 1, NiPoint2(0.0f, fBottom));
        pkElement->SetTextureCoord(0, 2, NiPoint2(1.0f, fBottom));
        pkElement->SetTextureCoord(0, 3, NiPoint2(1.0f, fTop));
    }

    m_spScreenGeometry->UpdateGeometryData();
    m_spScreenGeometry->GetModelData()->MarkAsChanged(
        NiScreenGeometryData::TEXTURE_MASK);
    
    m_spScreenGeometry->SetTranslate(m_fXLocation, m_fYLocation, 0.0f);
    m_spScreenGeometry->Update(0.0f);

    return;
}
//---------------------------------------------------------------------------
