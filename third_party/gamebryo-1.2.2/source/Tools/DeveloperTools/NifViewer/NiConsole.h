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

#ifndef NICONSOLE_H
#define NICONSOLE_H

#include <NiColor.h>

class NiRenderer;
class NiTexture;
class NiScreenTexture;

class NiConsole
{
public:
    NiConsole(NiTexture* pkSourceTexture,
        unsigned int uiCharacterWidth, unsigned int uiCharacterHeight,
        unsigned int uiColumns, unsigned int uiPosX, unsigned int uiPosY,
        int iFirstCharacter, int iLastCharacter);
    ~NiConsole();

    void SetColor(const NiColorA& kColor);
    void GetColor(NiColorA& kColor) const;
    void AddString(unsigned int uiX, unsigned int uiY, const char* pcString);
    void AddRectangle(int iX, int iY, unsigned int uiWidth,
        unsigned int uiHeight, const NiColorA& kColor);
    void AddLine(int iX, int iY, unsigned int uiWidth, const NiColorA& kColor);
            
    void Clear();
    void Render(NiRenderer* pkRenderer);
                 
protected:
    NiScreenTexture* m_pkScreenTexture;
    unsigned int m_auiCharacterSize[2];
    unsigned int m_auiOrigin[2];
    unsigned int m_uiColumns;
    int m_iFirstCharacter;
    int m_iLastCharacter;
    NiColorA m_kColor;
};

//---------------------------------------------------------------------------
inline void NiConsole::SetColor(const NiColorA& kColor)
{
    m_kColor = kColor;
}

//---------------------------------------------------------------------------
inline void NiConsole::GetColor(NiColorA& kColor) const
{
    kColor = m_kColor;
}

#endif  // NICONSOLE_H
