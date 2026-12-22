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

#include <NiAlphaProperty.h>
#include <NiCamera.h>
#include <NiTexturingProperty.h>
#include <NiTriShape.h>
#include <NiTriShapeDynamicData.h>

#include "NiScreenText.h"
#include <NiApplication.h>

const NiPoint2 NiScreenText::ms_kTUVBase 
    = NiPoint2(2.0f / 256.0f, 9.0f / 256.0f);
const NiPoint2 NiScreenText::ms_kTUVUSpacing 
    = NiPoint2(21.0f / 256.0f, 0.0f);
const NiPoint2 NiScreenText::ms_kTUVVSpacing 
    = NiPoint2(0.0, 30.2f / 256.0f);
const NiPoint2 NiScreenText::ms_kTUVUSize 
    = NiPoint2(21.0f / 256.0f, 0.0f);
const NiPoint2 NiScreenText::ms_kTUVVSize 
    = NiPoint2(0.0, 30.2f / 256.0f);
NiTexturingPropertyPtr NiScreenText::ms_spTextTexture = NULL;

#if 0
const char* NiScreenText::ms_pcTextImage = "asciilarge.tga";
#else
const char* NiScreenText::ms_pcTextImage = "asciismall.tga";
#endif

const unsigned int NiScreenText::ms_uiASCIIMin = 33;
const unsigned int NiScreenText::ms_uiASCIIMax = 122;
const unsigned int NiScreenText::ms_uiASCIICols = 12;
NiPoint2* NiScreenText::ms_pkMinCharUV = NULL;
NiPoint2* NiScreenText::ms_pkMaxCharUV = NULL;
int NiScreenText::ms_iCount = 0;

//---------------------------------------------------------------------------
NiScreenText::NiScreenText(unsigned int uiMaxChars, NiCamera* pkCamera)
{
    ms_iCount++;

    if (!ms_pkMinCharUV)
    {
        unsigned int uiNumChars = ms_uiASCIIMax - ms_uiASCIIMin + 1;
        ms_pkMinCharUV = new NiPoint2[uiNumChars];
        ms_pkMaxCharUV = new NiPoint2[uiNumChars];
        unsigned int i;

        for (i = 0; i < uiNumChars; i++)
        {
            ms_pkMinCharUV[i] = ms_kTUVBase 
                + (float)(i % ms_uiASCIICols) * ms_kTUVUSpacing
                + (float)(i / ms_uiASCIICols) * ms_kTUVVSpacing;

            ms_pkMaxCharUV[i] = ms_pkMinCharUV[i] 
                + ms_kTUVUSize + ms_kTUVVSize;
        }
    }

    if (!ms_spTextTexture)
    {
        ms_spTextTexture = new NiTexturingProperty(
            NiApplication::ConvertMediaFilename(ms_pcTextImage));
        ms_spTextTexture->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
        ms_spTextTexture->SetBaseFilterMode(
            NiTexturingProperty::FILTER_TRILERP);
    }

    m_spCamera = pkCamera;

    m_uiMaxChars = uiMaxChars;
    
    unsigned short usVertices = m_uiMaxChars * 4;
    
    NiPoint3* pkVertex = new NiPoint3[usVertices];
    memset(pkVertex, 0, usVertices * sizeof(NiPoint3));
    
    NiPoint2* pkTexture = new NiPoint2[usVertices];
    memset(pkTexture, 0, usVertices * sizeof(NiPoint2));
    
    unsigned short usTriangles = m_uiMaxChars * 2;
    unsigned short* pTriList = new unsigned short[usTriangles * 3];

    unsigned short* pTriListTmp = pTriList;
    unsigned int i;
    unsigned short usVertBase = 0;
    for (i = 0; i < m_uiMaxChars; i++)
    {
        *(pTriListTmp++) = usVertBase;
        *(pTriListTmp++) = usVertBase + 1;
        *(pTriListTmp++) = usVertBase + 2;

        *(pTriListTmp++) = usVertBase;
        *(pTriListTmp++) = usVertBase + 2;
        *(pTriListTmp++) = usVertBase + 3;

        usVertBase += 4;
    }

    m_spGeomData = new NiTriShapeDynamicData(usVertices, pkVertex, NULL, NULL, 
        pkTexture, 1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pTriList, 
        usVertices, usTriangles);

    m_spShape = new NiTriShape(m_spGeomData);

    NiBound kSphere;
    kSphere.SetCenterAndRadius(NiPoint3::ZERO, 1.0e5f);
    m_spShape->SetModelBound(kSphere);

    m_spShape->AttachProperty(ms_spTextTexture);

    // attach properties

    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(true);
    m_spShape->AttachProperty(pkAlpha);

    m_kTextOrigin = NiPoint2(0.0f, 0.0f);
    m_kYBasis = NiPoint3(0.0f, 1.0f, 0.0);
    m_kZBasis = NiPoint3(0.0f, 0.0f, 1.0);
    
    // String is _not_ NULL terminated
    m_pcString = new char[m_uiMaxChars];

    m_pcString[0] = 'T';
    m_pcString[1] = 'E';
    m_pcString[2] = 'S';
    m_pcString[3] = 'T';
    m_pcString[4] = '\0';
    m_uiNumChars = 5;

    m_uiMaxCols = 40;
    m_uiTextSizeCols = 40;

    m_fCurrentCameraAspect = 1.0f;

    OrientForCamera();
    UpdateText();
}

//---------------------------------------------------------------------------
NiScreenText::~NiScreenText()
{
    ms_iCount--;

    if (ms_iCount < 1)
    {
        ms_spTextTexture = NULL;
        delete[] ms_pkMinCharUV;
        ms_pkMinCharUV = 0;
        delete[] ms_pkMaxCharUV;
        ms_pkMaxCharUV = 0;
    }

    delete[] m_pcString;
}
//---------------------------------------------------------------------------
void NiScreenText::OrientForCamera()
{
    const NiFrustum& kFrust = m_spCamera->GetViewFrustum();

    float fTextDepth = 1.1f * kFrust.m_fNear;

    // All camera motions except aspect ratio changes may be handled using
    // rigid transforms in the NiTriShape

    // We rotate the scene so that:
    //     Y = the camera's up vector
    //     Z = the camera's right vector
    // This is easy, as this is the rotation matrix already used by the 
    // Gamebryo camera object
    m_spShape->SetRotate(m_spCamera->GetWorldRotate());

    // We translate the object so that it is just in front of the near plane
    // and so that it origin is at the lower-left corner of the screen
    m_spShape->SetTranslate(m_spCamera->GetWorldLocation() + 
        (m_spCamera->GetWorldDirection() + 
        m_spCamera->GetWorldRightVector() * kFrust.m_fLeft +
        m_spCamera->GetWorldUpVector() * kFrust.m_fBottom) * fTextDepth);

    // We scale the object so that it fits a unit interval to the width of
    // the camera's port.  Note that we must scale this up by the extra
    // distance beyond the near plane
    float fWidthScaled = (kFrust.m_fRight - kFrust.m_fLeft) * fTextDepth;
    m_spShape->SetScale(fWidthScaled);

    float fNewAspect = (kFrust.m_fRight - kFrust.m_fLeft) /
        (kFrust.m_fTop - kFrust.m_fBottom);

    // if the aspect ratio has changed, then we must recreate the polygons,
    // since we cannot apply a non-uniform scale.
    if (fNewAspect != m_fCurrentCameraAspect)
    {
        m_fCurrentCameraAspect = fNewAspect;

        UpdateText();
    }

    m_spShape->Update(0.0f);
}
//---------------------------------------------------------------------------
void NiScreenText::UpdateText()
{
    NiPoint3* pkVerts = m_spGeomData->GetVertices();
    NiPoint2* pkTUVs = m_spGeomData->GetTextures();

    unsigned int uiNumPrintedChars = 0;
    unsigned int uiNumPrintedLines = 1;

    float fSize = 1.0f / (float)m_uiTextSizeCols;

    m_kYBasis = NiPoint3(0.0f, fSize, 0.0f);
    m_kZBasis = NiPoint3(0.0f, 0.0f, fSize);

    NiPoint3 kRowBase(0.0f, m_kTextOrigin.y / m_fCurrentCameraAspect, 
        m_kTextOrigin.x);
    NiPoint3 kCharBase = kRowBase;
    unsigned int uiCurrentColumn = 0;

    unsigned int uiVertex = 0;
    unsigned int i;
    for (i = 0; i < m_uiNumChars; i++)
    {
        char cChar = m_pcString[i];

        // if we are at the end of a line or if the char is '\n' then move
        // to the start of the next line
        if ((uiCurrentColumn >= m_uiMaxCols) || (cChar == '\n'))
        {
            uiNumPrintedLines++;
            uiCurrentColumn = 0;

            kRowBase -= m_kYBasis;
            kCharBase = kRowBase;

            // if the extra char is a '\n', skip it
            if (cChar == '\n')
                continue;
        }

        unsigned int uiChar = (unsigned int)(m_pcString[i]);

        if ((uiChar < ms_uiASCIIMin) || (uiChar > ms_uiASCIIMax))
        {
            // whitespace or unprintable character - skip
            kCharBase += m_kZBasis;
            uiCurrentColumn++;

            continue;
        }
        else
            uiChar -= ms_uiASCIIMin;

        const NiPoint2& kMin = ms_pkMinCharUV[uiChar];
        const NiPoint2& kMax = ms_pkMaxCharUV[uiChar];

        // real character - generate a polygon
        pkTUVs[uiVertex] = kMin;
        pkVerts[uiVertex++] = kCharBase;

        pkTUVs[uiVertex].x = kMin.x;
        pkTUVs[uiVertex].y = kMax.y;
        pkVerts[uiVertex++] = kCharBase - m_kYBasis;

        pkTUVs[uiVertex] = kMax;
        pkVerts[uiVertex++] = kCharBase + m_kZBasis - m_kYBasis;

        pkTUVs[uiVertex].x = kMax.x;
        pkTUVs[uiVertex].y = kMin.y;
        pkVerts[uiVertex++] = kCharBase + m_kZBasis;

        kCharBase += m_kZBasis;
        uiCurrentColumn++;
        uiNumPrintedChars++;
    }

    // Finally, loop over all vertices to offset by the number of lines
    // to slide the bottom-left corner of the text into place
    NiPoint3 kVerticalOffset = m_kYBasis * (float)uiNumPrintedLines;
    unsigned int uiNumActiveVerts = uiNumPrintedChars << 2;
    for (i = 0; i < uiNumActiveVerts; i++)
        pkVerts[i] += kVerticalOffset;

    // Mark the TriShape as modified
    m_spGeomData->SetActiveTriangleCount(uiNumPrintedChars * 2);
    m_spGeomData->SetActiveVertexCount(uiNumActiveVerts);

    m_spGeomData->MarkAsChanged(
        NiGeometryData::VERTEX_MASK | 
        NiGeometryData::TEXTURE_MASK |
        NiTriBasedGeomData::TRIANGLE_COUNT_MASK);
    m_spShape->Update(0.0f);
}
//---------------------------------------------------------------------------
void NiScreenText::AppendCharacter(char cChar)
{
    if (m_uiNumChars >= (m_uiMaxChars - 1))
        return;
    
    m_pcString[m_uiNumChars] = cChar;

    m_uiNumChars++;
    m_pcString[m_uiNumChars] = '\0';

    UpdateText();
}
//---------------------------------------------------------------------------
void NiScreenText::DeleteLastCharacter()
{
    if (!m_uiNumChars)
        return;

    m_uiNumChars--;
    m_pcString[m_uiNumChars] = '\0';

    UpdateText();
}
//---------------------------------------------------------------------------
