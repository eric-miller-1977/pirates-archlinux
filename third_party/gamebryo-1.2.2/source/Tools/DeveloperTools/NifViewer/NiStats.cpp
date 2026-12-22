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

#include "NiStats.h"
#include "NiConsole.h"

#ifdef PS2
#include <NiPS2Renderer.h>
#endif

#include <NiTriBasedGeom.h>

//---------------------------------------------------------------------------
NiStats::NiStats(NiRenderer* pkRenderer, NiTexture* pkTexture,
    unsigned int uiCharacterWidth, unsigned int uiCharacterHeight,
    unsigned int uiColumns)
{
    unsigned int uiScreenHeight = pkRenderer->GetBackbufferHeight();

#if !defined(NIPROFILE)
    m_uiBoxHeight = 1;
    m_uiBoxWidth = 10;
#elif defined(PS2)
    m_uiBoxWidth = 62;
    m_uiBoxHeight = 7;
#else
    m_uiBoxWidth = 27;
    m_uiBoxHeight = 3;
#endif

    // uiPadY should be approximately the number of lines that get chopped off
    // the bottom of the display.
#if defined(PS2)
    const unsigned int uiPadY = 8;
#else
    const unsigned int uiPadY = 32;
#endif

    const unsigned int uiPosX = 50;
    unsigned int uiPosY = uiScreenHeight - uiCharacterHeight * m_uiBoxHeight -
        uiPadY;

    m_pkConsole = new NiConsole(pkTexture, uiCharacterWidth,
        uiCharacterHeight, uiColumns, uiPosX, uiPosY, '!', 'z');
}

//---------------------------------------------------------------------------
NiStats::~NiStats()
{
    delete m_pkConsole;
}

//---------------------------------------------------------------------------
void NiStats::Draw(NiRenderer* pkRenderer)
{
    m_pkConsole->Clear();

    NiColorA kColor(0.0f, 0.0f, 0.0f, 0.25f);

    m_pkConsole->AddRectangle(-1, 0, m_uiBoxWidth, m_uiBoxHeight, kColor);

    char acString[128];
    unsigned int uiRow = 0;
    unsigned int uiCol = 0;

    static float sfLastTime = 0.0f;
    float fTime = NiGetCurrentTimeInSec();
    int iFPS = (int) (1.0f / (fTime - sfLastTime) + 0.5f);
    sfLastTime = fTime;

#if defined(NIPROFILE) && defined(PS2)
    static unsigned int suiLastTime = 0;
    unsigned int uiTime = NiGetPerformanceCounter();
    unsigned int uiCycles = uiTime - suiLastTime;
    sprintf(acString, "Frame cycles: %d (%d fps)", uiCycles, iFPS);
    suiLastTime = uiTime;
#else
    sprintf(acString, "FPS: %d", iFPS);
#endif

    m_pkConsole->AddString(uiCol, uiRow++, acString);

#ifdef NIPROFILE
    unsigned int uiObjects, uiTriangles, uiVertices;

    NiTriBasedGeom::GetStatistics(uiObjects, uiTriangles, uiVertices);
    NiTriBasedGeom::ClearStatistics();

    sprintf(acString, "Total objects: %d", uiObjects);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    sprintf(acString, "Total triangles: %d", uiTriangles);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

#if defined(PS2)
    sprintf(acString, "Total vertices: %d", uiVertices);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    NiPS2Renderer* pkPS2 = (NiPS2Renderer*) pkRenderer;
    pkPS2->GetClipStatistics(uiObjects, uiTriangles, uiVertices);
    pkPS2->ResetClipStatistics();

    sprintf(acString, "Clipped objects: %d", uiObjects);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    sprintf(acString, "Clipped triangles: %d", uiTriangles);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    sprintf(acString, "Clipped vertices: %d", uiVertices);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    uiRow = 0;
    uiCol = 32;

    sprintf(acString, "EE Core cycles: %d", pkPS2->GetFrameTimeEE());
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    sprintf(acString, "VIF1/VU1/GS cycles: %d", pkPS2->GetFrameTimeVU1());
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    unsigned int uiDummy, uiTextureBytes;
    pkPS2->GetTextureStats(uiDummy, uiDummy, uiDummy, uiDummy, uiDummy,
        uiTextureBytes);

    m_pkConsole->AddString(uiCol, uiRow++, "Texture:");

    unsigned int uiTransfers = pkPS2->GetTextureTransferCount();
    sprintf(acString, "   # of xfers: %d", uiTransfers);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    unsigned int uiUnique = pkPS2->GetTextureTransferCountUnique();
    sprintf(acString, "   # of unique xfers: %d", uiUnique);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    sprintf(acString, "   Volume: %dKB", uiTextureBytes / 1024);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    unsigned int uiPurges = pkPS2->GetTexturePurgeCount();
    sprintf(acString, "   Purges: %d", uiPurges);
    m_pkConsole->AddString(uiCol, uiRow++, acString);

    pkPS2->ResetTextureStats();
#endif // PS2

#endif // NIPROFILE

    m_pkConsole->Render(pkRenderer);
}
