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

#ifndef NISCREENTEXT_H
#define NISCREENTEXT_H

#include <NiPoint2.h>
#include <NiPoint3.h>

NiSmartPointer(NiCamera);
NiSmartPointer(NiTexturingProperty);
NiSmartPointer(NiTriShapeDynamicData);
NiSmartPointer(NiTriShape);

class NiScreenText
{
public:
    NiScreenText(unsigned int uiMaxChars, NiCamera* pkCamera);
    ~NiScreenText();

    // Will truncate the string to the pre-set max number of characters
    void SetString(const char* pcString);
    const char* GetString();

    // Should be attached to a parent that is in world-space.  The transform
    // update functions assume that the representative object is in world
    // space when they update the local transforms to put the object on the
    // screen
    NiTriShape* GetRepresentation();

    // Must be called whenever the camera is transformed, after Update is
    // called on the camera
    void OrientForCamera();

    // Works in screen polygon coords: <0-1, 0-1> to set the position of the
    // lower-left edge of the text
    void SetTextOrigin(const NiPoint2& kOrigin);
    const NiPoint2& GetTextOrigin(const NiPoint2& kOrigin);

    // Sets the character size on screen, where the units are in characters
    // per screen width.  The larger this number is, the smaller the text
    void SetTextSize(unsigned int uiColumns);
    unsigned int GetTextSize();
    
    // Sets the line length for word wrapping  This should always be less 
    // than the text size, or else truncation will occur.
    void SetMaxLineLength(unsigned int uiColumns);
    unsigned int GetMaxLineLength();

    // Will not append beyond the pre-set max number of characters
    void AppendCharacter(char cChar);
    void DeleteLastCharacter();

protected:
    void UpdateText();

    NiCameraPtr m_spCamera;
    NiTriShapePtr m_spShape;
    NiTriShapeDynamicDataPtr m_spGeomData;

    NiPoint2 m_kTextOrigin;
    NiPoint3 m_kYBasis;
    NiPoint3 m_kZBasis;
    
    char* m_pcString;
    unsigned int m_uiMaxChars;
    unsigned int m_uiNumChars;
    unsigned int m_uiMaxCols;
    unsigned int m_uiTextSizeCols;

    float m_fCurrentCameraAspect; // w/h in world space

    static const NiPoint2 ms_kTUVBase;
    static const NiPoint2 ms_kTUVUSpacing;
    static const NiPoint2 ms_kTUVVSpacing;
    static const NiPoint2 ms_kTUVUSize;
    static const NiPoint2 ms_kTUVVSize;
    static NiTexturingPropertyPtr ms_spTextTexture;
    static const char* ms_pcTextImage;
    static const unsigned int ms_uiASCIIMin;
    static const unsigned int ms_uiASCIIMax;
    static const unsigned int ms_uiASCIICols;
    static NiPoint2* ms_pkMinCharUV;
    static NiPoint2* ms_pkMaxCharUV;

    static int ms_iCount;
};
//---------------------------------------------------------------------------
inline void NiScreenText::SetString(const char* pcString)
{
    unsigned int uiNewLength = strlen(pcString);

    m_uiNumChars = uiNewLength;

    memcpy(m_pcString, pcString, uiNewLength + 1);

    UpdateText();
}
//---------------------------------------------------------------------------
inline const char* NiScreenText::GetString()
{
    return m_pcString;
}
//---------------------------------------------------------------------------
inline NiTriShape* NiScreenText::GetRepresentation()
{
    return m_spShape;
}
//---------------------------------------------------------------------------
inline void NiScreenText::SetTextOrigin(const NiPoint2& kOrigin)
{
    if (m_kTextOrigin != kOrigin)
    {
        m_kTextOrigin = kOrigin;

        UpdateText();
    }
}
//---------------------------------------------------------------------------
inline const NiPoint2& NiScreenText::GetTextOrigin(const NiPoint2& kOrigin)
{
    return m_kTextOrigin;
}
//---------------------------------------------------------------------------
inline void NiScreenText::SetTextSize(unsigned int uiColumns)
{
    if (m_uiTextSizeCols != uiColumns)
    {
        m_uiTextSizeCols = uiColumns;
        UpdateText();
    }
}
//---------------------------------------------------------------------------
inline unsigned int NiScreenText::GetTextSize()
{
    return m_uiTextSizeCols;
}
//---------------------------------------------------------------------------
inline void NiScreenText::SetMaxLineLength(unsigned int uiColumns)
{
    if (m_uiMaxCols != uiColumns)
    {
        m_uiMaxCols = uiColumns;
        UpdateText();
    }
}
//---------------------------------------------------------------------------
inline unsigned int NiScreenText::GetMaxLineLength()
{
    return m_uiMaxCols;
}
//---------------------------------------------------------------------------
#endif
