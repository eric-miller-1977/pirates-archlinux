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
#include "NiFontPCH.h"

#include "NiString2D.h"
#include "NiFont.h"

#include <NiScreenTexture.h>
#include <NiAlphaProperty.h>
#include <NiTexturingProperty.h>
#include <NiVertexColorProperty.h>
#include <NiZBufferProperty.h>
#include <NiPoint3.h>
#include <NiPoint2.h>

//---------------------------------------------------------------------------
NiString2D::NiString2D(NiFont* pkFont, 
    unsigned int uiFlags, unsigned int uiMaxStringLen, const char* pcString, 
    const NiColorA& kColor, unsigned int uiX, unsigned int uiY) :
    NiFontString(pkFont, uiFlags, uiMaxStringLen, pcString, kColor)
{
    SetPosition(uiX, uiY);
    CreateScreenTexture();
}
//---------------------------------------------------------------------------
NiString2D::~NiString2D()
{
}
//---------------------------------------------------------------------------
void NiString2D::sprintf(const char* pcFormatString, ...)
{
    char acMessage[2048];

    va_list args;
    va_start(args, pcFormatString);
    vsprintf(acMessage, pcFormatString, args);
    va_end(args);

    // We duplicate the currently set flags
    SetText(acMessage, m_uiFlags);
}
//---------------------------------------------------------------------------
unsigned int NiString2D::SetLimitWidth(unsigned int uiWidth)
{
    unsigned int uiOld = m_uiLimitWidth;
    m_uiLimitWidth = uiWidth;

    if (uiOld != uiWidth)
        m_bModified = true;

    return uiOld;
}
//---------------------------------------------------------------------------
void NiString2D::Draw(NiRenderer* pkRenderer)
{
    if (m_spScreenTexture == 0)
        CreateScreenTexture();
    else if (m_bModified)
        UpdateScreenTexture();

    pkRenderer->RenderScreenTexture(m_spScreenTexture);
}
//---------------------------------------------------------------------------
void NiString2D::GetTextExtent(float& fWidth, float& fHeight)
{
    assert(m_spFont);

    // These values should have been updated in NiFontString::SplitText 
    // function. This is done internally!
    fWidth  = m_fStringWidth;
    fHeight = m_fStringHeight;
}
//---------------------------------------------------------------------------
void NiString2D::CreateScreenTexture()
{
    // We will use m_uiMaxStringLen to determine the number of rectangles and
    // vertices we will use. This will allow users to set the max length, and
    // not have to toss the ScreenTexture and re-create it everytime the set
    // their text a little longer than it was previously.
    // By modifying the rectangle count on the ScreenTexture, we can cheat
    // w.r.t. the number of rectangles drawn.
    // So, the true rectangle count will reflect the max length of the string,
    // and the currently set rectangle count will reflect the actual text
    // length.
    
    if (m_uiStringLen > 0)
    {        
        m_spScreenTexture = new NiScreenTexture(m_spFont->GetTexture());
        if (m_spScreenTexture)
        {
            m_spScreenTexture->SetApplyMode(
                NiTexturingProperty::APPLY_MODULATE);
            UpdateScreenTexture();
        }
    }
    else
    {
        m_spScreenTexture = 0;
    }
}
//---------------------------------------------------------------------------
void NiString2D::UpdateScreenTexture()
{
    if (!m_bModified)
        return;

    assert(m_spScreenTexture);

    // Clear the 'string'
    m_spScreenTexture->RemoveAllScreenRects();

    NiColorA kColor = NiColorA::WHITE;
    if (m_uiFlags & COLORED)
        kColor = m_kColor;

    // Fill in the data
    char ch;
    unsigned int ui;
    const float* pfUVSets;
    short sW, sH;
    unsigned short usTexLeft, usTexTop;

    unsigned int uiTotalHeight = m_spFont->GetCharHeight() *
        m_uiStringCount;

    // Setup the starting position of the string
    short sStartX = (short)m_uiX;
    short sCurrY = (short)m_uiY;

    // Check if it should be centered...
    if (m_uiFlags & CENTERED)
    {
        // Need to center the string about the starting point...
        sStartX = (short)(m_uiX  - (int)m_fStringWidth / 2);
        sCurrY  = (short)(m_uiY - uiTotalHeight / 2);
    }
    short sCurrX = sStartX;

    sH = (short)(m_spFont->GetCharHeight());

    for (ui = 0; ui < m_uiStringLen; ui++)
    {
        ch = m_pcString[ui];

        // Check for end of string.
        if (ch == 0)
            break;

        // Check for new-line.
        if (ch == '\n')
        {
            // Just advance to the 'next line'
            sCurrX = sStartX;
            sCurrY += sH;
            continue;
        }

        pfUVSets = m_spFont->GetCharUVPair(ch);
        assert(pfUVSets);

        sW = (short)((pfUVSets[2] - pfUVSets[0]) * 
            m_spFont->GetTextureWidth());

        // Determine the texture position
        usTexLeft = 
            (unsigned short)(pfUVSets[0] * m_spFont->GetTextureWidth());
        usTexTop = 
            (unsigned short)(pfUVSets[1] * m_spFont->GetTextureHeight());

        m_spScreenTexture->AddNewScreenRect(sCurrY, sCurrX, sW, sH, 
            usTexTop, usTexLeft, kColor);

        sCurrX += sW;
    }

    m_spScreenTexture->MarkAsChanged(NiScreenTexture::EVERYTHING_MASK);

    m_bModified = false;
}
//---------------------------------------------------------------------------
