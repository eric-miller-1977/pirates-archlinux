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

#include "Compressor.h"
#include "NiScreenText.h"
#include "NiCompressingConverter.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new Compressor;
}
//---------------------------------------------------------------------------
Compressor::Compressor()
:   NiApplication("Compressor",640,480),
    m_uiMaxIndex(0), m_uiIndex(0), m_pkText(NULL)
{
}
//---------------------------------------------------------------------------
void Compressor::CreateBackdrop()
{
    NiPoint3 pPts[4] =
    {
        NiPoint3(1.0f, 0.1f, 0.75f),
        NiPoint3(1.0f, 1.0f, 0.75f),
        NiPoint3(0.0f, 1.0f, 0.75f),
        NiPoint3(0.0f, 0.1f, 0.75f)
    };
    NiPoint2 pTUVs[4] = 
    {
        NiPoint2(20.0f, 15.0f),
        NiPoint2(20.0f, 0.0f),
        NiPoint2(0.0f, 0.0f),
        NiPoint2(0.0f, 15.0f)
    };

    m_spBackdrop = new NiScreenPolygon(4,pPts,pTUVs,0);

    NiTexturingPropertyPtr spText 
        = new NiTexturingProperty(ConvertMediaFilename("Backdrop.BMP"));
    spText->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    spText->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    spText->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
    m_spBackdrop->AttachProperty(spText);
}
//---------------------------------------------------------------------------
void Compressor::CreatePolygonGrid()
{
    NiPoint3 pPts[4];
    NiPoint2 pTUVs[4] = 
    {
        NiPoint2(1.0f, 1.0f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f),
        NiPoint2(0.0f, 1.0f)
    };

    unsigned int i,j;
    const unsigned int uiRows = 2;
    const unsigned int uiCols = 3;

    const float fYSep = 1.0f / 
        ((1.0f + uiRows) * (1.0f + uiRows) * (1.0f + uiRows));
    const float fYSize = (1.0f / uiRows - fYSep * (1.0f + uiRows) / uiRows) * 0.9f;

    const float fXSep = 1.0f / 
        ((1.0f + uiCols) * (1.0f + uiCols) * (1.0f + uiCols));
    const float fXSize = 1.0f / uiCols  - fXSep * (1.0f + uiCols) / uiCols;

    for (j = 0; j < uiRows; j++)
    {
        float fMinY = fYSep + (fYSep + fYSize) * j;
        float fMaxY = fMinY + fYSize;

        for (i = 0; i < uiCols; i++)
        {
            float fMinX = fXSep + (fXSep + fXSize) * i;
            float fMaxX = fMinX + fXSize;

            pPts[0] = NiPoint3(fMaxX, 1.0f - fMaxY, 0.5f);
            pPts[1] = NiPoint3(fMaxX, 1.0f - fMinY, 0.5f);
            pPts[2] = NiPoint3(fMinX, 1.0f - fMinY, 0.5f);
            pPts[3] = NiPoint3(fMinX, 1.0f - fMaxY, 0.5f);
            
            NiScreenPolygonPtr spPoly = new NiScreenPolygon(4,pPts,pTUVs,0);

            NiTexturingPropertyPtr spText = new NiTexturingProperty;
            spText->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
            spText->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
            spText->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            spPoly->AttachProperty(spText);

            NiVertexColorPropertyPtr spVC = new NiVertexColorProperty;
            spVC->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
            spVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
            spPoly->AttachProperty(spVC);

            NiMaterialPropertyPtr spMat = new NiMaterialProperty;
            spMat->SetEmittance(NiColor::WHITE);
            spMat->SetAlpha(1.0f);
            spPoly->AttachProperty(spMat);

            NiAlphaPropertyPtr spAlpha = new NiAlphaProperty;
            spAlpha->SetAlphaBlending(true);
            spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            spPoly->AttachProperty(spAlpha);

            m_aspGrid[j * uiCols + i] = spPoly;
        }
    }
}
//---------------------------------------------------------------------------
void Compressor::AddOfflineCompressedScreens()
{
    NiSourceTexture::SetUsePreloading(true);
    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    m_apcCaption[m_uiMaxIndex] = "Pre-compressed";
    m_uiScreenImageCount[m_uiMaxIndex] = 6;
    m_aaspScreens[m_uiMaxIndex][0] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress1.DDS"));
    m_aaspScreens[m_uiMaxIndex][1] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress3.DDS"));
    m_aaspScreens[m_uiMaxIndex][2] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress5.DDS"));
    m_aaspScreens[m_uiMaxIndex][3] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress1.DDS"));
    m_aaspScreens[m_uiMaxIndex][4] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress3.DDS"));
    m_aaspScreens[m_uiMaxIndex][5] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress5.DDS"));
    m_uiMaxIndex++;
}
//---------------------------------------------------------------------------
void Compressor::AddOfflineForceCompressedScreens()
{
    NiSourceTexture::SetUsePreloading(true);
    NiImageConverter::SetImageConverter(new NiImageConverter);

    m_apcCaption[m_uiMaxIndex] = "Pre-compressed (forced format)";
    m_uiScreenImageCount[m_uiMaxIndex] = 6;
    m_aaspScreens[m_uiMaxIndex][0] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress1.NIF"));
    m_aaspScreens[m_uiMaxIndex][1] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress3.NIF"));
    m_aaspScreens[m_uiMaxIndex][2] = NiSourceTexture::Create(
        ConvertMediaFilename("WideCompress5.NIF"));
    m_aaspScreens[m_uiMaxIndex][3] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress1.NIF"));
    m_aaspScreens[m_uiMaxIndex][4] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress3.NIF"));
    m_aaspScreens[m_uiMaxIndex][5] = NiSourceTexture::Create(
        ConvertMediaFilename("TallCompress5.NIF"));
    m_uiMaxIndex++;
}
//---------------------------------------------------------------------------
void Compressor::AddSourceRGBAScreens()
{
    NiSourceTexture::SetUsePreloading(true);
    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    m_apcCaption[m_uiMaxIndex] = "Source RGB(A) Images";

    m_uiScreenImageCount[m_uiMaxIndex] = 6;
    m_aaspScreens[m_uiMaxIndex][0] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide8BMP.BMP"));
    m_aaspScreens[m_uiMaxIndex][1] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide24TGA.TGA"));
    m_aaspScreens[m_uiMaxIndex][2] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide32TGA.TGA"));
    m_aaspScreens[m_uiMaxIndex][3] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall8BMP.BMP"));
    m_aaspScreens[m_uiMaxIndex][4] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall24TGA.TGA"));
    m_aaspScreens[m_uiMaxIndex][5] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall32TGA.TGA"));
    m_uiMaxIndex++;    
}
//---------------------------------------------------------------------------
void Compressor::AddRuntimeCompressedScreens()
{
    NiTexture::FormatPrefs kCompressed;
    
    kCompressed.m_ePixelLayout = NiTexture::FormatPrefs::COMPRESSED;

    NiSourceTexture::SetUsePreloading(true);

    NiCompressingConverter* pkCompress = NiCompressingConverter::Create();

    if (pkCompress)
    {
        m_apcCaption[m_uiMaxIndex] = "Runtime-compressed";
        NiImageConverter::SetImageConverter(pkCompress);
    }
    else
    {
        m_apcCaption[m_uiMaxIndex] = "Cannot create runtime compressor";
        NiImageConverter::SetImageConverter(new NiDevImageConverter);
    }

    m_uiScreenImageCount[m_uiMaxIndex] = 6;
    m_aaspScreens[m_uiMaxIndex][0] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide8BMP.BMP"), kCompressed);
    m_aaspScreens[m_uiMaxIndex][1] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide24TGA.TGA"), kCompressed);
    m_aaspScreens[m_uiMaxIndex][2] = NiSourceTexture::Create(
        ConvertMediaFilename("Wide32TGA.TGA"), kCompressed);
    m_aaspScreens[m_uiMaxIndex][3] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall8BMP.BMP"), kCompressed);
    m_aaspScreens[m_uiMaxIndex][4] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall24TGA.TGA"), kCompressed);
    m_aaspScreens[m_uiMaxIndex][5] = NiSourceTexture::Create(
        ConvertMediaFilename("Tall32TGA.TGA"), kCompressed);
    m_uiMaxIndex++;
}
//---------------------------------------------------------------------------
bool Compressor::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool Compressor::CreateScene ()
{
    if(!NiApplication::CreateScene())
        return false;

    CreateBackdrop();

    m_pkText = new NiScreenText(64, m_spCamera);
    m_pkText->SetTextSize(32);
    m_pkText->SetMaxLineLength(32);
    m_pkText->SetString("Test Mode Caption Text");
    m_pkText->SetTextOrigin(NiPoint2(0.0f, 0.035f));

    m_spScene->AttachChild(m_pkText->GetRepresentation());

    CreatePolygonGrid();

    AddOfflineCompressedScreens();
    AddOfflineForceCompressedScreens();
    AddSourceRGBAScreens();
    AddRuntimeCompressedScreens();

    NextFrame();

    // propagate transforms downwards, calculate bounds upwards
    m_spScene->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void Compressor::NextFrame()
{
    m_spScreenSpaceCamera->GetScreenPolyArray().RemoveAll();

    m_spScreenSpaceCamera->AttachScreenPoly(m_spBackdrop);

    unsigned int i;
    for (i = 0; i < m_uiScreenImageCount[m_uiIndex]; i++)
    {
        if (m_aaspScreens[m_uiIndex][i])
        {
            NiScreenPolygon* pkPoly = m_aspGrid[i];

            pkPoly->GetPropertyState()->GetTexturing()->SetBaseTexture(
                m_aaspScreens[m_uiIndex][i]);

            m_spScreenSpaceCamera->AttachScreenPoly(pkPoly);
        }
    }

    m_pkText->SetString(m_apcCaption[m_uiIndex]);

    m_uiIndex++;

    if (m_uiIndex >= m_uiMaxIndex)
        m_uiIndex = 0;
}
//---------------------------------------------------------------------------
void Compressor::ProcessInput()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_N))
        {
            NextFrame();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }
    }


    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            QuitApplication();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
        {
            NextFrame();
        }
    }
}
//---------------------------------------------------------------------------
void Compressor::Terminate()
{
    delete m_pkText;

    m_spScreenSpaceCamera->GetScreenPolyArray().RemoveAll();

    unsigned int i, j;
    for (j = 0; j < m_uiMaxIndex; j++)
    {
        for (i = 0; i < m_uiScreenImageCount[j]; i++)
            m_aaspScreens[j][i] = 0;
    }

    for (i = 0; i < 6; i++)
        m_aspGrid[i] = 0;
    
    m_spBackdrop = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
