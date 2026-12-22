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

#include "DynamicTexture.h"

void DynamicTexture::UpdateNoiseImage()
{
    const unsigned int uiSize = 64;

    if (!m_spRaw)
    {
// Use BGRX on Win32 and Xbox for now.
#if defined(WIN32) || defined(_XBOX)
        // 32-bit XRGB format that needs no conversion on Win32
        NiPixelFormat kFormat(0x00ff0000, 0x0000ff00, 0x000000ff, 
            0x00000000, 32);
#else
        // Generic RGBA 32-bit format.
        NiPixelFormat kFormat = NiPixelFormat::RGBA32;
#endif

        m_spRaw = new NiPixelData(uiSize, uiSize, kFormat);
    }

    unsigned char* pPtr = m_spRaw->GetPixels();

    for (unsigned int y = 0; y < uiSize; y++)
    {
        for (unsigned int x = 0; x < uiSize; x++)
        {
            float fVal =  
                m_kPerlin.PerlinNoise2D(x * m_fScale, y * m_fScale, m_fSlide, 
                    m_fPersist, m_uiOctaves);

            unsigned char ucVal = (unsigned char)(fVal*255.0f);

// Use BGRX on Win32 and Xbox for now.
#if defined(WIN32) || defined(_XBOX)
            // fade between white and blue
            pPtr[0] = 255;                  // B
            pPtr[1] = 127 + (ucVal>>1);     // G
            pPtr[2] = ucVal;                // R
            pPtr[3] = 0;                    // X
#else
            // fade between white and blue
            pPtr[0] = ucVal;                // R
            pPtr[1] = 127 + (ucVal>>1);     // G
            pPtr[2] = 255;                  // B
            pPtr[3] = 255;                  // A
#endif

            pPtr += 4;
        }
    }

    if (!m_spIm)
    {
        NiTexture::FormatPrefs kPrefs;
        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
        kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;

        // Try to get a format that matches the source for top speed
        m_spIm = NiSourceTexture::Create(m_spRaw, kPrefs);

        // Must mark the texture as a dynamic image - by default, source
        // textures are static (for highest performance)
        if (m_spIm)
            m_spIm->SetStatic(false);
    }
    else
    {
        m_spRaw->MarkAsChanged();
    }
}
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new DynamicTexture;
}
//---------------------------------------------------------------------------
DynamicTexture::DynamicTexture()
:   NiApplication("Image Test",640,480)
{
    m_uiOctaves = 4;
    m_fScale = 0.25f;
    m_fPersist = 0.65f;
    m_fSlide = 0.0f;
}
//---------------------------------------------------------------------------
void DynamicTexture::CreatePolygon()
{
    NiPoint3 pPts[4] = {NiPoint3(0.1f, 0.9f, 0.0f),
                        NiPoint3(0.1f, 0.1f, 0.0f),
                        NiPoint3(0.9f, 0.1f, 0.0f),
                        NiPoint3(0.9f, 0.9f, 0.0f)};
    NiPoint2 pTUVs[4] = {NiPoint2(0.05f, 0.05f),
                         NiPoint2(0.05f, 0.95f),
                         NiPoint2(0.95f, 0.95f),
                         NiPoint2(0.95f, 0.05f) };

    m_spScreenPoly = new NiScreenPolygon(4,pPts,pTUVs,0);

    NiTexturingPropertyPtr spText = new NiTexturingProperty;
    spText->SetBaseTexture(m_spIm);
    spText->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    spText->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spScreenPoly->AttachProperty(spText);

    NiDitherPropertyPtr spDither = new NiDitherProperty;
    spDither->SetDithering(true);
    m_spScreenPoly->AttachProperty(spDither);
}
//---------------------------------------------------------------------------
bool DynamicTexture::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool DynamicTexture::CreateScene()
{
    if(!NiApplication::CreateScene())
        return false;

    UpdateNoiseImage();
    CreatePolygon(); 

    m_spScreenSpaceCamera->AttachScreenPoly(m_spScreenPoly);

    return true;
}
//---------------------------------------------------------------------------
void DynamicTexture::Terminate()
{
    m_spScreenPoly = 0;
    m_spRaw = 0;
    m_spIm = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void DynamicTexture::ProcessInput()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_O))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
                pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
            {
                m_uiOctaves++;
                UpdateNoiseImage();
            }
            else
            {
                if (m_uiOctaves > 0)
                    m_uiOctaves--;
                UpdateNoiseImage();
            }
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_P))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
                pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
            {
                m_fPersist *= 1.1f;
                UpdateNoiseImage();
            }
            else
            {
                m_fPersist /= 1.1f;
                UpdateNoiseImage();
            }
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
                pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
            {
                m_fScale *= 2.0f;
                UpdateNoiseImage();
            }
            else
            {
                m_fScale *= 0.5f;
                UpdateNoiseImage();
            }
        }

        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }
    }



    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
        {
            if (m_uiOctaves > 0)
                m_uiOctaves--;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        {
            m_uiOctaves++;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
        {
            m_fPersist /= 1.1f;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            m_fPersist *= 1.1f;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
        {
            m_fScale *= 0.5f;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
        {
            m_fScale *= 2.0f;
            UpdateNoiseImage();
        }

        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            QuitApplication();
        }
    }
}
//---------------------------------------------------------------------------
void DynamicTexture::OnIdle()
{
    m_fSlide += 0.0005f;
    UpdateNoiseImage();
    NiApplication::OnIdle();
}
//---------------------------------------------------------------------------


