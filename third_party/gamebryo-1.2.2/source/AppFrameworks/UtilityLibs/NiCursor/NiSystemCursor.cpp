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

#include "NiSystemCursor.h"

//---------------------------------------------------------------------------
NiImplementRTTI(NiSystemCursor, NiCursor);
//---------------------------------------------------------------------------
NiSystemCursorPtr NiSystemCursor::ms_spSystemCursor = 0;
NiSystemCursor::SystemCursorInfo NiSystemCursor::ms_akInfo[SYSTEM_COUNT] = 
{
    { BULLSEYE,     15, 16,   0,   0 },
    { CLOSEHAND,    15, 15,  32,   0 },
    { CROSS,        15, 15,  64,   0 },
    { CROSSHAIR,    16, 15,  96,   0 },
    { DIAG_RESIZE,  15, 15, 128,   0 },
    { HAND,         11,  5, 160,   0 },
    { HORZ_RESIZE,  15, 15, 192,   0 },
    { HOURGLASS,    15, 15, 224,   0 },
    { IBEAM,        15, 15,   0,  32 },
    { MAGNIFY,      13, 14,  32,  32 },
    { MOVE,         15, 15,  64,  32 },
    { PEN,           5,  3,  96,  32 },
    { QUESTION,      8,  6, 128,  32 },
    { STANDARD,     10,  6, 160,  32 },
    { STOP,         15, 15, 192,  32 },
    { UNAVAILABLE,   4,  2, 224,  32 },
    { VERT_RESIZE,  15, 15,   0,  64 },
    { WAIT,          4,  1,  32,  64 }
};
//---------------------------------------------------------------------------
NiSystemCursor::~NiSystemCursor()
{
    //** Nothing yet... **//
}
//---------------------------------------------------------------------------
NiCursor* NiSystemCursor::Create(NiRenderer* pkRenderer, 
    NiRect<int>& kRect, unsigned int uiFlags, SystemCursor eType)
{
    if (ms_spSystemCursor)
    {
        assert(!"SystemCursor already created!");
        return ms_spSystemCursor;
    }

    NiCursor* pkCursor = 0;

    NiSystemCursor* pkSysCursor = new NiSystemCursor(pkRenderer);
    if (pkSysCursor)
    {
        pkSysCursor->SetFlags(uiFlags);
        pkSysCursor->SetRect(kRect);

        // Set the image
#if defined(_XBOX)
        if (!pkSysCursor->SetImage("D:/Data/SystemCursors.tga"))
#else   //#if defined(_XBOX)
        if (!pkSysCursor->SetImage("../../Data/SystemCursors.tga"))
#endif  //#if defined(_XBOX)
        {
            delete pkSysCursor;
            return 0;
        }

        pkSysCursor->m_uiDrawWidth = 32;
        pkSysCursor->m_uiDrawHeight = 32;
        pkSysCursor->SetType(STANDARD);

        pkSysCursor->ResetScreenGeometry();

        ms_spSystemCursor = pkSysCursor;
        pkCursor = (NiCursor*)pkSysCursor;
    }

    return pkCursor;
}
//---------------------------------------------------------------------------
void NiSystemCursor::Shutdown()
{
    ms_spSystemCursor = 0;
}
//---------------------------------------------------------------------------
NiSystemCursor* NiSystemCursor::GetCursor(SystemCursor eType)
{
    if (ms_spSystemCursor)
    {
        ms_spSystemCursor->SetType(eType);
        return ms_spSystemCursor;
    }
    return 0;
}
//---------------------------------------------------------------------------
NiSystemCursor::SystemCursor NiSystemCursor::SetType(SystemCursor eType)
{
    if (m_eType == eType)
        return m_eType;

    SystemCursor eOldType = m_eType;

    m_eType = eType;

    m_uiCurrentOffsetTop = ms_akInfo[eType].m_uiTextureOffsetTop;
    m_uiCurrentOffsetLeft = ms_akInfo[eType].m_uiTextureOffsetLeft;
    SetHotSpot(ms_akInfo[eType].m_uiHotSpotX, ms_akInfo[eType].m_uiHotSpotY);

    // Force a 'redraw'
    ResetScreenGeometry();

    return eOldType;
}
//---------------------------------------------------------------------------
bool NiSystemCursor::ResetScreenGeometry()
{
    if (!m_spScreenGeom)
        return false;

    // We need to alter the UV coordinates
    NiScreenGeometryData::ScreenElement* pkElement = 
        m_spScreenGeom->GetScreenElement(0);
    if (!pkElement)
        return false;

    // Adjust for hot-spot changes
    float fLeft = -((float)m_uiHotSpotX);
    float fTop = -((float)m_uiHotSpotY);
    float fRight = fLeft + 32.0f;
    float fBottom = fTop + 32.0f;

    NiPoint2 akPts[4];
    akPts[0] = NiPoint2(fLeft,  fTop);
    akPts[1] = NiPoint2(fLeft,  fBottom);
    akPts[2] = NiPoint2(fRight, fBottom);
    akPts[3] = NiPoint2(fRight, fTop);

    pkElement->SetVertex(0, akPts[0]);
    pkElement->SetVertex(1, akPts[1]);
    pkElement->SetVertex(2, akPts[2]);
    pkElement->SetVertex(3, akPts[3]);

    // Calculate the proper UV set
    unsigned int uiTextureWidth = m_spImage->GetWidth();
    unsigned int uiTextureHeight = m_spImage->GetHeight();

    fLeft = (float)m_uiCurrentOffsetLeft / (float)uiTextureWidth;
    fTop = (float)m_uiCurrentOffsetTop / (float)uiTextureHeight;
    fRight = fLeft + 32.0f / (float)uiTextureWidth;
    fBottom = fTop + 32.0f / (float)uiTextureHeight;

    NiPoint2 akTUVs[4];
    akTUVs[0] = NiPoint2(fLeft,  fTop);
    akTUVs[1] = NiPoint2(fLeft,  fBottom);
    akTUVs[2] = NiPoint2(fRight, fBottom);
    akTUVs[3] = NiPoint2(fRight, fTop);

    pkElement->SetTextureCoord(0, 0, akTUVs[0]);
    pkElement->SetTextureCoord(0, 1, akTUVs[1]);
    pkElement->SetTextureCoord(0, 2, akTUVs[2]);
    pkElement->SetTextureCoord(0, 3, akTUVs[3]);

    NiGeometryData* pkGeomData = m_spScreenGeom->GetModelData();
    pkGeomData->MarkAsChanged(NiGeometryData::VERTEX_MASK | 
        NiGeometryData::TEXTURE_MASK);

    m_spScreenGeom->UpdateGeometryData();

    return true;
}
//---------------------------------------------------------------------------
void NiSystemCursor::GetViewerStrings(NiTArray<char*>* pStrings)
{
    pStrings->Add(NiGetViewerString(NiSystemCursor::m_RTTI.GetName()));
//    pStrings->Add(
    NiCursor::GetViewerStrings(pStrings);
}
//---------------------------------------------------------------------------
