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

#ifndef NISTATS_H
#define NISTATS_H

class NiConsole;
class NiRenderer;
class NiTexture;

class NiStats
{
public:
    NiStats(NiRenderer* pkRenderer, NiTexture* pkTexture,
        unsigned int uiCharacterWidth, unsigned int uiCharacterHeight,
        unsigned int uiColumns);
    ~NiStats();

    void Draw(NiRenderer* pkRenderer);

protected:
    NiConsole* m_pkConsole;
    unsigned int m_uiBoxHeight;
    unsigned int m_uiBoxWidth;
};

#endif // NISTATS_H