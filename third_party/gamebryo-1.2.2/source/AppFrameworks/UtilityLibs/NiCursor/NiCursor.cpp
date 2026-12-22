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
// Precompiled Header
#include "NiCursorPCH.h"

#include "NiCursor.h"

#include <NiSourceTexture.h>

//---------------------------------------------------------------------------
NiImplementRootRTTI(NiCursor);
//---------------------------------------------------------------------------
NiCursor* NiCursor::Create(NiRenderer* pkRenderer, 
    NiRect<int>& kRect, unsigned int uiFlags, 
    unsigned int uiHotSpotX, unsigned int uiHotSpotY, 
    const char* pacImageFile)
{
    NiCursor* pkCursor = new NiCursor(pkRenderer);
    if (!pkCursor)
        return 0;

    pkCursor->SetFlags(uiFlags);
    // Set the hotspot
    pkCursor->SetHotSpot(uiHotSpotX, uiHotSpotY);
    pkCursor->SetRect(kRect);

    // Set the image
    if (!pkCursor->SetImage(pacImageFile))
    {
        delete pkCursor;
        return 0;
    }

    return pkCursor;
}
//---------------------------------------------------------------------------
NiCursor::NiCursor(NiRenderer* pkRenderer) :
    m_spRenderer(pkRenderer), 
    m_spScreenSpaceCamera(0), 
    m_uiFlags(0), 
    m_uiHotSpotX(0), 
    m_uiHotSpotY(0), 
    m_spImage(0), 
    m_spScreenGeom(0), 
    m_iScreenSpaceX(0), 
    m_iScreenSpaceY(0), 
    m_iShowCount(0), 
    m_bSystemCursorShowing(false)
{
    m_kRect.m_left = 0;
    m_kRect.m_top = 0;
    m_kRect.m_right = 0;
    m_kRect.m_bottom = 0;

    m_spScreenSpaceCamera = new NiScreenSpaceCamera();
    assert(m_spScreenSpaceCamera);
    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);
}
//---------------------------------------------------------------------------
NiCursor::~NiCursor()
{
    m_spImage = 0;
    m_spScreenGeom = 0;
    m_spScreenSpaceCamera = 0;
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
int NiCursor::Show(bool bShow)
{
    if (bShow)
        m_iShowCount++;
    else
        m_iShowCount--;

    if (m_iShowCount > 0)
        m_spScreenSpaceCamera->AttachScreenGeometry(m_spScreenGeom);
    else
        m_spScreenSpaceCamera->DetachScreenGeometry(m_spScreenGeom);

    m_spScreenSpaceCamera->GetScene()->Update(0.0f);

    return m_iShowCount;
}
//---------------------------------------------------------------------------
bool NiCursor::SetPosition(float fTime, int iScreenSpaceX, int iScreenSpaceY)
{
    bool bChanged = false;

    if (m_iScreenSpaceX != iScreenSpaceX)
    {
        if ((iScreenSpaceX >= m_kRect.m_left) &&
            (iScreenSpaceX < m_kRect.m_right))
        {
            m_iScreenSpaceX = iScreenSpaceX;
            bChanged = true;
        }
    }

    if (m_iScreenSpaceY != iScreenSpaceY)
    {
        if ((iScreenSpaceY >= m_kRect.m_top) &&
            (iScreenSpaceY < m_kRect.m_bottom))
        {
            m_iScreenSpaceY = iScreenSpaceY;
            bChanged = true;
        }
    }

    if (bChanged)
        UpdateScreenGeometry();

    return bChanged;
}
//---------------------------------------------------------------------------
bool NiCursor::Move(float fTime, int iDeltaX, int iDeltaY)
{
    bool bChanged = false;

    if (iDeltaX < 0)
    {
        if ((m_iScreenSpaceX + iDeltaX) >= m_kRect.m_left)
        {
            m_iScreenSpaceX += iDeltaX;
            bChanged = true;
        }
    }
    else
    if (iDeltaX > 0)
    {
        if ((m_iScreenSpaceX + iDeltaX) < m_kRect.m_right)
        {
            m_iScreenSpaceX += iDeltaX;
            bChanged = true;
        }
    }

    if (iDeltaY < 0)
    {
        if ((m_iScreenSpaceY + iDeltaY) >= m_kRect.m_top)
        {
            m_iScreenSpaceY += iDeltaY;
            bChanged = true;
        }
    }
    else
    if (iDeltaY > 0)
    {
        if ((m_iScreenSpaceY + iDeltaY) < m_kRect.m_bottom)
        {
            m_iScreenSpaceY += iDeltaY;
            bChanged = true;
        }
    }

    if (bChanged)
        UpdateScreenGeometry();

    return bChanged;
}
//---------------------------------------------------------------------------
void NiCursor::Draw(NiCamera* pkCamera)
{
    // BeginPaint/EndPaint??
    m_spScreenSpaceCamera->Click();
}
//---------------------------------------------------------------------------
bool NiCursor::SetImage(const char* pacImageFile)
{
    // Create the texture. It must be A8R8G8B8 format on PC.
    NiTexture::FormatPrefs kPrefs;

#if defined(WIN32) || defined(_XBOX) || defined(NGC)
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::BINARY;
#else   //#if defined(WIN32) || defined(_XBOX) || defined(NGC)
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PALETTIZED_4;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::BINARY;
#endif  //#if defined(WIN32) || defined(_XBOX) || defined(NGC)

    NiSourceTexture* pkSource = NiSourceTexture::Create(pacImageFile, 
        kPrefs);
    if (!pkSource)
        return false;
    m_spImage = pkSource;

    if (!m_spTextureProp)
    {
        m_spTextureProp = new NiTexturingProperty;
        if (!m_spTextureProp)
            return false;
    }

    m_spTextureProp->SetBaseTexture(pkSource);
    m_spTextureProp->SetBaseFilterMode(NiTexturingProperty::FILTER_NEAREST);
    m_spTextureProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);

    if (!m_spScreenGeom)
    {
        if (!m_spAlphaProp)
        {
            m_spAlphaProp = new NiAlphaProperty();
            assert(m_spAlphaProp);
            m_spAlphaProp->SetAlphaBlending(true);
        }

        // Setup the screen geometry
        // By default, we will assume the whole texture is used.
        NiPoint2* pkTUVs = new NiPoint2[4];
        pkTUVs[0] = NiPoint2(0.0f, 0.0f);
        pkTUVs[1] = NiPoint2(0.0f, 1.0f);
        pkTUVs[2] = NiPoint2(1.0f, 1.0f);
        pkTUVs[3] = NiPoint2(1.0f, 0.0f);

        // We assume a 32x32 cursor, offset for the hot spot
        float fLeft = -((float)m_uiHotSpotX);
        float fTop = -((float)m_uiHotSpotY);
        float fRight = fLeft + 32.0f;
        float fBottom = fTop + 32.0f;

        NiPoint2* pkPts = new NiPoint2[4];
        pkPts[0] = NiPoint2(fLeft,  fTop);
        pkPts[1] = NiPoint2(fLeft,  fBottom);
        pkPts[2] = NiPoint2(fRight, fBottom);
        pkPts[3] = NiPoint2(fRight, fTop);

        // Create the screen geometry
        m_spScreenGeom = new NiScreenGeometry(new NiScreenGeometryData);
        if (!m_spScreenGeom)
            return false;

        // Cursor images are pixel accurate
        m_spScreenGeom->SetPixelAccurate(true);
        m_spScreenGeom->AddScreenElement(4, pkPts, 0, pkTUVs, 1);

        // Add the correct properties
        m_spScreenGeom->AttachProperty(m_spTextureProp);
        m_spScreenGeom->AttachProperty(m_spAlphaProp);
        m_spScreenGeom->UpdateGeometryData();

        m_spScreenGeom->SetTranslate(
            (float)(m_iScreenSpaceX), (float)(m_iScreenSpaceX), 0.5f);
    }

    // By default, the draw width and height are the image w/h
    m_uiDrawWidth = pkSource->GetWidth();
    m_uiDrawHeight = pkSource->GetHeight();

    m_spScreenGeom->Update(0.0f);
    m_spScreenGeom->UpdateProperties();

    return true;
}
//---------------------------------------------------------------------------
bool NiCursor::UpdateScreenGeometry()
{
    if (!m_spScreenGeom)
        return false;

    m_spScreenGeom->SetTranslate(
        (float)(m_iScreenSpaceX), (float)(m_iScreenSpaceY), 0.5f);
    m_spScreenGeom->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void NiCursor::GetViewerStrings(NiTArray<char*>* pStrings)
{
    pStrings->Add(NiGetViewerString(NiCursor::m_RTTI.GetName()));
    pStrings->Add(NiGetViewerString("m_uiFlags", m_uiFlags));
    pStrings->Add(NiGetViewerString("m_uiHotSpotX", m_uiHotSpotX));
    pStrings->Add(NiGetViewerString("m_uiHotSpotY", m_uiHotSpotY));
    m_spImage->GetViewerStrings(pStrings);
    m_spScreenGeom->GetViewerStrings(pStrings);
}
//---------------------------------------------------------------------------
