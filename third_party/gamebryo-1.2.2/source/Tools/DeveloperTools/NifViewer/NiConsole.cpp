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

#include "NiConsole.h"
#include <NiScreenTexture.h>

//---------------------------------------------------------------------------
NiConsole::NiConsole(NiTexture* pkSourceTexture,
    unsigned int uiCharacterWidth, unsigned int uiCharacterHeight,
    unsigned int uiColumns, unsigned int uiPosX, unsigned int uiPosY,
    int iFirstCharacter, int iLastCharacter)
    : m_kColor(NiColorA::WHITE)
{
    m_auiCharacterSize[0] = uiCharacterWidth;
    m_auiCharacterSize[1] = uiCharacterHeight;
    m_uiColumns = uiColumns;
    m_auiOrigin[0] = uiPosX;
    m_auiOrigin[1] = uiPosY;
    m_iFirstCharacter = iFirstCharacter;
    m_iLastCharacter = iLastCharacter;
    m_pkScreenTexture = new NiScreenTexture(pkSourceTexture);
    m_pkScreenTexture->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
}

//---------------------------------------------------------------------------
NiConsole::~NiConsole()
{
    delete m_pkScreenTexture;
}

//---------------------------------------------------------------------------
void NiConsole::AddString(unsigned int uiX, unsigned int uiY, 
    const char* pcString)
{
    short sPixLeft = m_auiOrigin[0] + uiX * m_auiCharacterSize[0];
    short sPixTop = m_auiOrigin[1] + uiY * m_auiCharacterSize[1];
    int iChar;

    while ((iChar = *pcString) != 0)
    {
        if (iChar >= m_iFirstCharacter && iChar <= m_iLastCharacter)
        {
            iChar -= m_iFirstCharacter;

            unsigned short usTexTop = (iChar / m_uiColumns) *
                m_auiCharacterSize[1];
            unsigned short usTexLeft = (iChar % m_uiColumns) *
                m_auiCharacterSize[0];

            m_pkScreenTexture->AddNewScreenRect(sPixTop, sPixLeft,
                m_auiCharacterSize[0], m_auiCharacterSize[1],
                usTexTop, usTexLeft, m_kColor);
        }

        sPixLeft += m_auiCharacterSize[0];
        pcString++;
    }

    m_pkScreenTexture->MarkAsChanged(NiScreenTexture::EVERYTHING_MASK);
}

//---------------------------------------------------------------------------
void NiConsole::AddRectangle(int iX, int iY, unsigned int uiWidth,
    unsigned int uiHeight, const NiColorA& kColor)
{
    short sPixLeft = m_auiOrigin[0] + iX * m_auiCharacterSize[0];
    short sPixTop = m_auiOrigin[1] + iY * m_auiCharacterSize[1];
    unsigned int uiPixelWidth = uiWidth * m_auiCharacterSize[0];
    unsigned int uiPixelHeight = uiHeight * m_auiCharacterSize[1];

    NiTexture* pkTexture = m_pkScreenTexture->GetTexture();

    // Font texture has an opaque white pixel in its bottom right corner. 
    // This function creates a rectangle that uses only that pixel. (The
    // texture coordinates are clamped, not wrapped.)

    m_pkScreenTexture->AddNewScreenRect(sPixTop, sPixLeft, uiPixelWidth,
        uiPixelHeight, pkTexture->GetHeight() - 1, pkTexture->GetWidth() - 1,
        kColor);

    m_pkScreenTexture->MarkAsChanged(NiScreenTexture::EVERYTHING_MASK);
}

//---------------------------------------------------------------------------
void NiConsole::AddLine(int iX, int iY, unsigned int uiWidth,
    const NiColorA& kColor)
{
    short sPixLeft = m_auiOrigin[0] + iX * m_auiCharacterSize[0];
    short sPixTop = m_auiOrigin[1] + iY * m_auiCharacterSize[1];
    unsigned int uiPixelWidth = uiWidth * m_auiCharacterSize[0];
    const unsigned int uiPixelHeight = 1;

    NiTexture* pkTexture = m_pkScreenTexture->GetTexture();

    // Font texture has an opaque white pixel in its bottom right corner. 
    // This function creates a 1-pixel high rectangle that uses only that
    // pixel. (The texture coordinates are clamped, not wrapped.)

    m_pkScreenTexture->AddNewScreenRect(sPixTop, sPixLeft, uiPixelWidth,
        uiPixelHeight, pkTexture->GetHeight() - 1, pkTexture->GetWidth() - 1,
        kColor);

    m_pkScreenTexture->MarkAsChanged(NiScreenTexture::EVERYTHING_MASK);
}

//---------------------------------------------------------------------------
void NiConsole::Clear()
{
    m_pkScreenTexture->RemoveAllScreenRects();
    m_pkScreenTexture->MarkAsChanged(NiScreenTexture::RECTANGLE_COUNT_MASK);
}

//---------------------------------------------------------------------------
void NiConsole::Render(NiRenderer* pkRenderer)
{
    m_pkScreenTexture->Draw(pkRenderer);
}
