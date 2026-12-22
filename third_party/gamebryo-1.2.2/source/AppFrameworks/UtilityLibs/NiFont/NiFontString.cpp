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

#include "NiFontString.h"
#include "NiFont.h"

//---------------------------------------------------------------------------
NiImplementRootRTTI(NiFontString);
//---------------------------------------------------------------------------
char NiFontString::ms_acWorkingString[NI_MAX_PATH] = { 0 };
//---------------------------------------------------------------------------
NiFontString::NiFontString(NiFont* pkFont, 
    unsigned int uiFlags, unsigned int uiMaxStringLen, 
    const char* pcString, const NiColorA& kColor) :
    m_spFont(pkFont), 
    m_uiMaxStringLen(uiMaxStringLen), m_kColor(kColor), 
    m_uiStringCount(0), m_fStringWidth(0.0f), m_fStringHeight(0.0f), 
    m_puiStringLens(0), m_puiStringSizes(0), m_ppcStrings(0)
{
    m_uiFlags = 0;
    m_pcString = 0;
    m_uiStringLen = 0;

    SetText(pcString, uiFlags);
    m_kColor = kColor;
}
//---------------------------------------------------------------------------
NiFontString::~NiFontString()
{
    delete[] m_pcString;
}
//---------------------------------------------------------------------------
void NiFontString::SetText(const char* pcText, unsigned int uiFlags)
{
    if (uiFlags != 0xffffffff)
        m_uiFlags = uiFlags;

    unsigned int uiNewLen = m_uiStringLen;
    if (pcText)
        uiNewLen = strlen(pcText) + 1;

    if (m_pcString)
    {
        if (strcmp(m_pcString, pcText))
        {
            //  Check the length
            if (m_uiMaxStringLen > uiNewLen)
            {
                //  Just copy it in...
                strcpy(m_pcString, pcText);
                m_uiStringLen = uiNewLen;
                m_bModified = true;
            }
            else
            {
                //  We need to free it and re-create it...
                ShutdownString();
                m_uiMaxStringLen = uiNewLen + 1;
            }
        }
        else
        {
            //  They're the same! Do nothing...
            return;
        }
    }

    if (m_pcString == 0)
    {
        m_uiStringLen = uiNewLen;

        // Make Sure the maximum length is at least the new string length
        m_uiMaxStringLen = NiMax((int)m_uiMaxStringLen, (int)uiNewLen);

        m_pcString = new char[m_uiMaxStringLen];
        if (pcText)
            strcpy(m_pcString, pcText);
        m_bModified = true;
    }

    SplitString();
}
//---------------------------------------------------------------------------
void NiFontString::SetColor(const NiColorA& kColor)
{
    if (m_kColor != kColor)
    {
        m_kColor = kColor;
        m_bModified = true;
    }
}
//---------------------------------------------------------------------------
void NiFontString::SplitString()
{
    if (m_pcString == 0)
        return;

    //  Examine the string to see if there are any '\n' instances.
    unsigned int uiIndex = 0;
    unsigned int uiIndexNew = 0;
    unsigned int uiNewLineCount = 0;

    uiNewLineCount = 1;
    while (m_pcString[uiIndex] != 0)
    {
        if (m_pcString[uiIndex] == '\n')
            uiNewLineCount++;
        uiIndex++;
    }

    //  Now, determine the max width
    float fTemp = 0.0f;
    m_uiStringCount = uiNewLineCount;
    if (m_uiStringCount == 1)
    {
        m_spFont->GetTextExtent(m_pcString, m_fStringWidth, m_fStringHeight);
    }
    else
    {
        //  Need to check each 'string'
        uiNewLineCount = 0;
        uiIndex = 0;
        uiIndexNew = 0;
        float fNewW = 0.0f;
        m_fStringWidth = 0.0f;
        m_fStringHeight = 0.0f;
        
        while (uiIndex <= m_uiStringLen)
        {
            if ((m_pcString[uiIndex] == '\n') ||
                (m_pcString[uiIndex] == 0))
            {
                ms_acWorkingString[uiIndexNew] = 0;
                m_spFont->GetTextExtent(ms_acWorkingString, fNewW, fTemp);
                if (m_fStringWidth < fNewW)
                    m_fStringWidth = fNewW;
                m_fStringHeight += (float)(m_spFont->GetCharHeight());
                uiIndexNew = 0;
            }
            else
            {
                ms_acWorkingString[uiIndexNew++] = m_pcString[uiIndex];
            }
            uiIndex++;
        }
    }
}
//---------------------------------------------------------------------------
void NiFontString::ShutdownString()
{
    delete[] m_pcString;
    m_pcString = 0;
    m_uiStringLen = 0;
}
//---------------------------------------------------------------------------
