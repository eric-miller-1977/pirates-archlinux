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

#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include "NiString.h"
#include <NiPoint3.h>
#include <NiColor.h>

static const unsigned int INVALID_INDEX = (unsigned int) -1;

//---------------------------------------------------------------------------
bool IsTrue(NiString strStr)
{
    bool b = false;
    if (strStr.ToBool(b))
        return b;

    assert(strStr.ToBool(b));
    return false;
}
//---------------------------------------------------------------------------
NiStringBuffer::NiStringBuffer(const char* pcString)
{
    m_ulThreadOwner = GetCurrentThreadId();
    if (pcString == NULL)
        pcString = "\0";

    unsigned int uiBuffSize = strlen(pcString);
    
    m_uiStrLength = uiBuffSize;
    m_uiBuffSize = GetBestBufferSize(uiBuffSize);
    m_pcString = new char[m_uiBuffSize];
    strcpy(m_pcString, pcString);
}
//---------------------------------------------------------------------------
NiStringBuffer::NiStringBuffer(char ch)
{
    m_ulThreadOwner = GetCurrentThreadId();
    unsigned int uiBuffSize = 1;
    
    m_uiStrLength = uiBuffSize;
    m_uiBuffSize = GetBestBufferSize(uiBuffSize);
    m_pcString = new char[m_uiBuffSize];
    m_pcString[0] = ch;
    m_pcString[1] = '\0';
}
//---------------------------------------------------------------------------
NiStringBuffer::NiStringBuffer(NiStringBuffer& kBuffer)
{
    m_ulThreadOwner = GetCurrentThreadId();
    m_uiBuffSize = GetBestBufferSize(kBuffer.m_uiBuffSize);
    m_uiStrLength = kBuffer.m_uiStrLength;
    m_pcString = new char[m_uiBuffSize];
    strcpy(m_pcString, kBuffer.m_pcString);
}
//---------------------------------------------------------------------------
NiStringBuffer::NiStringBuffer(unsigned int uiBuffSize)
{
    m_ulThreadOwner = GetCurrentThreadId();
    char* pcString = "\0";
    m_uiStrLength = 0;
    m_uiBuffSize = GetBestBufferSize(uiBuffSize);
    m_pcString = new char[m_uiBuffSize];
    strcpy(m_pcString, pcString);    
}
//---------------------------------------------------------------------------
NiStringBuffer::NiStringBuffer(unsigned int uiBuffSize, const char* pcString)
{
    m_ulThreadOwner = GetCurrentThreadId();
    m_uiStrLength = 0;
    m_uiStrLength = strlen(pcString);
    if(m_uiStrLength > uiBuffSize)
        uiBuffSize = m_uiStrLength;

    m_uiBuffSize = GetBestBufferSize(uiBuffSize);
    m_pcString = new char[m_uiBuffSize];
    strcpy(m_pcString, pcString);    
}
//---------------------------------------------------------------------------
NiStringBuffer::~NiStringBuffer()
{
    delete [] m_pcString;
}
//---------------------------------------------------------------------------

void NiStringBuffer::ThreadSafetyCheck()
{
    assert(GetCurrentThreadId() == m_ulThreadOwner);  
}
//---------------------------------------------------------------------------
unsigned int NiStringBuffer::GetBestBufferSize(unsigned int uiReqSize)
{
    if (uiReqSize < 32)
        return 32;
    else if (uiReqSize < 64)
        return 64;
    else if (uiReqSize < 128)
        return 128;
    else if (uiReqSize < 255)
        return 255;
    else if (uiReqSize < 512)
        return 512;
    else if (uiReqSize < 1024)
        return 1024;
    else 
        return uiReqSize + 1;
}

//---------------------------------------------------------------------------
void NiStringBuffer::CalcLength()
{
    this->m_uiStrLength = strlen(this->m_pcString);
    assert(m_uiStrLength <= m_uiBuffSize);
}
//---------------------------------------------------------------------------
void NiString::CopyOnWrite(bool bForceCopy)
{
    m_spBuffer->ThreadSafetyCheck();
    if(m_spBuffer->GetRefCount() > 1 || bForceCopy)
    {
        SetBuffer( new NiStringBuffer(m_spBuffer->m_pcString));
    }
}
//---------------------------------------------------------------------------
NiString::NiString(NiStringBuffer* pkBuffer)
{
    if (pkBuffer)
    {
        if (pkBuffer->m_ulThreadOwner == GetCurrentThreadId())
            m_spBuffer = pkBuffer;
        else
            m_spBuffer = new NiStringBuffer(pkBuffer->m_pcString);
    }
    else
    {
        m_spBuffer = new NiStringBuffer("\0");
    }
    m_pcStr = m_spBuffer->m_pcString;
}

//---------------------------------------------------------------------------
NiString::NiString(char ch)
{
    m_spBuffer = new NiStringBuffer(ch);
    m_pcStr = m_spBuffer->m_pcString;
}
//---------------------------------------------------------------------------
NiString::NiString(int iBuffLength)
{ 
    unsigned int uiBuffLength = 0;
    if (iBuffLength > 0)
        uiBuffLength = (unsigned int) iBuffLength;

    m_spBuffer = new NiStringBuffer(uiBuffLength);
    m_pcStr = m_spBuffer->m_pcString;
}

//---------------------------------------------------------------------------
NiString::NiString(const char* pcStr)
{ 
    m_spBuffer = new NiStringBuffer(pcStr);
    m_pcStr = m_spBuffer->m_pcString;
}
//---------------------------------------------------------------------------
NiString::NiString(const NiString& kString)
{
    m_spBuffer = kString.m_spBuffer;
    m_pcStr = m_spBuffer->m_pcString;
}
//---------------------------------------------------------------------------
NiString::~NiString()
{
    m_spBuffer = 0;
    m_pcStr = 0;
}

//---------------------------------------------------------------------------
/// Gets the length of the string
unsigned int NiString::Length() const
{
    m_spBuffer->ThreadSafetyCheck();
    return m_spBuffer->m_uiStrLength;
}

//---------------------------------------------------------------------------
/// Tests whether a NiString object contains no characters.
bool NiString::IsEmpty() const
{ 
    m_spBuffer->ThreadSafetyCheck();
    return m_spBuffer->m_uiStrLength == 0;
}

//---------------------------------------------------------------------------
/// Forces a string to have 0 length. 
void NiString::Empty()
{
    m_spBuffer->ThreadSafetyCheck();
    SetBuffer( new NiStringBuffer(m_spBuffer->m_uiBuffSize));
} 

//---------------------------------------------------------------------------
/// Returns the character at a given position. 
char NiString::GetAt(unsigned int ui) const
{
    m_spBuffer->ThreadSafetyCheck();
    char c;
    if (ui >= m_spBuffer->m_uiStrLength)
        c = '\0';
    else
        c = m_spBuffer->m_pcString[ui];
    return c;
}

//---------------------------------------------------------------------------
/// Sets a character at a given position
void NiString::SetAt(unsigned int ui, char c)
{
    CopyOnWrite();
    if (ui >= m_spBuffer->m_uiStrLength)
        return;
    else
        m_spBuffer->m_pcString[ui] = c;
}

/// Compare with another string
//---------------------------------------------------------------------------
int NiString::Compare(const char* pcString) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (pcString == NULL)
        return strcmp(m_spBuffer->m_pcString, "\0"); 
    return strcmp(m_spBuffer->m_pcString, pcString);
}
//---------------------------------------------------------------------------
int NiString::CompareNoCase(const char* pcString) const
{
    m_spBuffer->ThreadSafetyCheck();
    if (pcString == NULL)
        return strcmp(m_spBuffer->m_pcString, "\0"); 
    return stricmp(m_spBuffer->m_pcString, pcString);
}

//---------------------------------------------------------------------------
bool NiString::Equals(const char* pcStr) const
{
    if (strlen(pcStr) != m_spBuffer->m_uiStrLength)
        return false;

    return Compare(pcStr) == 0;
}

//---------------------------------------------------------------------------
bool NiString::EqualsNoCase(const char* pcStr) const
{
    if (strlen(pcStr) != m_spBuffer->m_uiStrLength)
        return false;
    return CompareNoCase(pcStr) == 0;
}
//---------------------------------------------------------------------------
/// Get a separate copy of a substring
NiString NiString::GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (uiBegin < uiEnd && uiBegin < m_spBuffer->m_uiStrLength && 
        uiEnd <= m_spBuffer->m_uiStrLength)
    {
        NiString kString((int)(uiEnd - uiBegin + 2));
        strncpy(kString.m_spBuffer->m_pcString, m_spBuffer->m_pcString + uiBegin, 
            uiEnd - uiBegin);
        kString.m_spBuffer->m_pcString[uiEnd - uiBegin] = '\0';
        kString.m_spBuffer->CalcLength();
        return kString;
    }
    else
    {
        return NiString("\0");
    }

}

//---------------------------------------------------------------------------
NiString NiString::GetSubstring(unsigned int uiBegin, const char* pcDelimiters)
    const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (uiBegin < m_spBuffer->m_uiStrLength)
    {
        char* pcStr = strpbrk(m_spBuffer->m_pcString + uiBegin, pcDelimiters);
        if (pcStr == NULL)
            return NiString("\0");
        else
            return GetSubstring(uiBegin, pcStr - m_spBuffer->m_pcString);
    }
    else
    {
        return NiString("\0");
    }
}

/// Find a substring within this string and return its index
//---------------------------------------------------------------------------
unsigned int NiString::Find(char c, unsigned int uiStart) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (uiStart >= m_spBuffer->m_uiStrLength)
        return INVALID_INDEX;

    char* pcStr = strchr(m_spBuffer->m_pcString + uiStart, c);
    if (pcStr == NULL)
        return INVALID_INDEX;
    
    int iReturn = pcStr - m_spBuffer->m_pcString;
    if (iReturn < 0)
        return INVALID_INDEX;
    else
        return (unsigned int) iReturn;
}
//---------------------------------------------------------------------------
unsigned int NiString::Find(const char* pcStr, unsigned int uiStart) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (uiStart >= m_spBuffer->m_uiStrLength)
        return INVALID_INDEX;
    if (pcStr == NULL || pcStr == '\0')
        return INVALID_INDEX;
    char* pcSubStr = strstr(m_spBuffer->m_pcString + uiStart, pcStr);
    if (pcSubStr == NULL)
        return INVALID_INDEX;

    int iReturn = pcSubStr - m_spBuffer->m_pcString;
    if (iReturn < 0)
        return INVALID_INDEX;
    else
        return (unsigned int) iReturn;
}
//---------------------------------------------------------------------------
unsigned int NiString::FindReverse(char c) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    char* pcStr = strrchr(m_spBuffer->m_pcString, c);
    if (pcStr == NULL)
        return INVALID_INDEX;
    else if (c == '\0')
        return INVALID_INDEX;
    int iReturn = pcStr - m_spBuffer->m_pcString;
    if (iReturn < 0)
        return INVALID_INDEX;
    else
        return (unsigned int) iReturn;
}
//---------------------------------------------------------------------------
unsigned int NiString::FindOneOf(const char* pcStr, unsigned int uiIndex) const
{ 
    m_spBuffer->ThreadSafetyCheck();
    if (pcStr == NULL || pcStr == '\0')
        return INVALID_INDEX;
    char* pcSubStr = strpbrk(m_spBuffer->m_pcString + uiIndex, pcStr);
    if (pcSubStr == NULL)
        return INVALID_INDEX;
    int iReturn = pcSubStr - m_spBuffer->m_pcString;
    if (iReturn < 0)
        return INVALID_INDEX;
    else
        return (unsigned int) iReturn;
}
//---------------------------------------------------------------------------
/// Convert the string to uppercase internally
void NiString::ToUpper()
{ 
    CopyOnWrite();
    _strupr(m_spBuffer->m_pcString);
}
//---------------------------------------------------------------------------
/// Convert the string to lowercase internally
void NiString::ToLower()
{
    CopyOnWrite();
    _strlwr(m_spBuffer->m_pcString);
}
//---------------------------------------------------------------------------
/// Reverse the string internally
void NiString::Reverse()
{ 
    CopyOnWrite();
    _strrev(m_spBuffer->m_pcString);
}

//---------------------------------------------------------------------------
/// Trim this character from the beginning of the string
void NiString::TrimLeft(char c)
{ 
    if ( c == '\0')
        return;

    CopyOnWrite();
    unsigned int uiTrimCount = 0;
    bool bContinue = true;
    for(unsigned int ui = 0; ui < m_spBuffer->m_uiStrLength && bContinue; ui++)
    {
        if (m_spBuffer->m_pcString[ui] == c)
            uiTrimCount++;
        else
            bContinue = false;
    }

    if (uiTrimCount > 0)
    {
        memmove(m_spBuffer->m_pcString , m_spBuffer->m_pcString + uiTrimCount, 
            m_spBuffer->m_uiStrLength - uiTrimCount + 1);
        m_spBuffer->CalcLength();
    }
}
//---------------------------------------------------------------------------
/// Trim this character from the end of the string
void NiString::TrimRight(char c)
{ 
    if ( c == '\0')
        return;
    
    CopyOnWrite();
    unsigned int uiTrimCount = 0;
    bool bContinue = true;
    for(int i = m_spBuffer->m_uiStrLength - 1; i >= 0 && bContinue; i--)
    {
        if (m_spBuffer->m_pcString[i] == c)
            uiTrimCount++;
        else
            bContinue = false;
    }

    if (uiTrimCount > 0)
    {
        char* pcStr = m_spBuffer->m_pcString + m_spBuffer->m_uiStrLength - 
            uiTrimCount;
        pcStr[0] = '\0';
        m_spBuffer->CalcLength();
    }
}

//---------------------------------------------------------------------------
/// Get the char* buffer used by this string
NiStringBufferPtr NiString::GetBuffer()
{ 
    return m_spBuffer;
}

//---------------------------------------------------------------------------
/// Add the char* to the end of this string
void NiString::Concatenate(const char* pcStr)
{ 
    if (pcStr == NULL)
        return;

    NiStringBufferPtr kPtr = 0;
    unsigned int uiLen = strlen(pcStr);
    if (uiLen > 0)
    {
        if (pcStr == m_spBuffer->m_pcString)
        {
            kPtr = m_spBuffer;
            CopyOnWrite(true);
        }
        else
        {
            CopyOnWrite(false);
        }

        unsigned int uiTotalNeeded = m_spBuffer->m_uiStrLength + uiLen + 2;
        if (uiTotalNeeded >= m_spBuffer->m_uiBuffSize)
        {
            NiStringBufferPtr spBuffer = new NiStringBuffer(uiTotalNeeded, 
                m_spBuffer->m_pcString);
            char* pcDest = spBuffer->m_pcString + m_spBuffer->m_uiStrLength;
            strcpy(pcDest, pcStr);
            spBuffer->CalcLength();
            SetBuffer( spBuffer);
        }
        else
        {
            strcpy(m_spBuffer->m_pcString + m_spBuffer->m_uiStrLength, pcStr);
            m_spBuffer->CalcLength();
        }
    }
}
//---------------------------------------------------------------------------
/// Add the char* to the end of this string
void NiString::Concatenate(char ch)
{ 
    CopyOnWrite();
    if (m_spBuffer->m_uiStrLength + 2 > m_spBuffer->m_uiBuffSize)
    {
        SetBuffer(new NiStringBuffer(m_spBuffer->m_uiBuffSize + 1, 
            m_spBuffer->m_pcString));
    }

    m_spBuffer->m_pcString[m_spBuffer->m_uiStrLength] = ch;
    m_spBuffer->m_pcString[m_spBuffer->m_uiStrLength+1] = '\0';
    m_spBuffer->CalcLength();

}
//---------------------------------------------------------------------------
char* ConsumeWhitespace(const char* pcStr, unsigned int uiLength)
{
    bool bContinue = true;
    unsigned int uiIdx = 0;
    for(uiIdx = 0; uiIdx < uiLength && bContinue; uiIdx++)
    {
        if (pcStr[uiIdx] != '\t' &&
            pcStr[uiIdx] != ' ')
            bContinue = false;
    }
    return (char*)pcStr + uiIdx - 1;
}
//---------------------------------------------------------------------------
/// Convert the string into a boolean. true if successful, false if not.
bool NiString::ToBool(bool& b)
{ 
    m_spBuffer->ThreadSafetyCheck();

    char* pcStr = ConsumeWhitespace(m_spBuffer->m_pcString, 
        m_spBuffer->m_uiStrLength);

    if (strlen(pcStr) < 4)
    {
        return false;
    }
    else if(strnicmp(pcStr, "true", 4) == 0)
    {
        b = true;
        return true;
    }
    else if(strnicmp(pcStr, "false", 4) == 0)
    {
        b = false;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
/// Convert the string into a float. true if successful, false if not.
bool NiString::ToFloat(float& f)
{ 
    m_spBuffer->ThreadSafetyCheck();
    f = (float) atof(m_spBuffer->m_pcString);
    if (f == 0)
    {
        if (FindOneOf("-0") != INVALID_INDEX)
            return true;
        else
            return false;
    }
    return true;
}
//---------------------------------------------------------------------------
/// Convert the string into an int. true if successful, false if not.
bool NiString::ToInt(int& i)
{ 
    m_spBuffer->ThreadSafetyCheck();
    i = atoi(m_spBuffer->m_pcString);
    if (i == 0)
    {
        if (FindOneOf("-0") != INVALID_INDEX)
            return true;
        else
            return false;
    }
    return true;
}


//---------------------------------------------------------------------------
/// Convert the string into an NiPoint3. true if successful, false if not.
bool NiString::ToPoint3(NiPoint3& kPoint)
{ 
    m_spBuffer->ThreadSafetyCheck();

    const char acSeps [] = " \t(,)";
    NiStringBufferPtr spTemp = new NiStringBuffer(m_spBuffer->m_pcString);
    NiString kString(strtok(spTemp->m_pcString, acSeps));
    if (!kString.ToFloat(kPoint.x))
        return false;

    NiString kString2(strtok(NULL, acSeps));
    if (!kString2.ToFloat(kPoint.y))
        return false;

    NiString kString3(strtok(NULL, acSeps));
    if (!kString3.ToFloat(kPoint.z))
        return false;

    return true;
}
//---------------------------------------------------------------------------
/// Convert the string into an NiColor. true if successful, false if not.
bool NiString::ToRGB(NiColor& kColor)
{ 
    m_spBuffer->ThreadSafetyCheck();
    const char acSeps [] = " \t(,)";
 
    NiStringBufferPtr spTemp = new NiStringBuffer(m_spBuffer->m_pcString);
    NiString kColorString(strtok(spTemp->m_pcString, acSeps));
    if (!kColorString.Equals("#RGB"))
        return false;

    NiString kString(strtok(NULL, acSeps));
    if (!kString.ToFloat(kColor.r))
        return false;

    if (kColor.r < 0.0f || kColor.r > 1.0f)
        return false;

    NiString kString2(strtok(NULL, acSeps));
    if (!kString2.ToFloat(kColor.g))
        return false;

    if (kColor.g < 0.0f || kColor.g > 1.0f)
        return false;

    NiString kString3(strtok(NULL, acSeps));
    if (!kString3.ToFloat(kColor.b))
        return false;

    if (kColor.b < 0.0f || kColor.b > 1.0f)
        return false;

    return true;
}
//---------------------------------------------------------------------------
/// Convert the string into an NiColorA. true if successful, false if not.
bool NiString::ToRGBA(NiColorA& kColor)
{ 
    m_spBuffer->ThreadSafetyCheck();
    const char acSeps [] = " \t(,)";
    NiStringBufferPtr spTemp = new NiStringBuffer(m_spBuffer->m_pcString);
    
    NiString kColorString(strtok(spTemp->m_pcString, acSeps));
    if (!kColorString.Equals("#RGBA"))
        return false;

    NiString kString(strtok(NULL, acSeps));
    if (!kString.ToFloat(kColor.r))
        return false;

    if (kColor.r < 0.0f || kColor.r > 1.0f)
        return false;

    NiString kString2(strtok(NULL, acSeps));
    if (!kString2.ToFloat(kColor.g))
        return false;

    if (kColor.g < 0.0f || kColor.g > 1.0f)
        return false;

    NiString kString3(strtok(NULL, acSeps));
    if (!kString3.ToFloat(kColor.b))
        return false;

    if (kColor.b < 0.0f || kColor.b > 1.0f)
        return false;

    NiString kString4(strtok(NULL, acSeps));
    if (!kString4.ToFloat(kColor.a))
        return false;

    if (kColor.a < 0.0f || kColor.a > 1.0f)
        return false;

    return true;
}

/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromBool(bool b)
{ 
    if (b)
        return NiString("TRUE");
    else
        return NiString("FALSE");
}
/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromFloat(float f)
{ 
    char acString[50];
    sprintf(acString, "%f", f);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromInt(int i)
{ 
    char acString[32];
    sprintf(acString, "%d", i);
    return NiString(acString);
}
/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromPoint3(NiPoint3& kPt)
{ 
    char acString[128];
    sprintf(acString, "(%f, %f, %f)", kPt.x, kPt.y, kPt.z);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromRGB(NiColor& kColor)
{
    char acString[128];
    sprintf(acString, "#RGB(%f, %f, %f)", kColor.r , kColor.g , 
        kColor.b);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
/// Returns the NiString representation of this object.
//---------------------------------------------------------------------------
NiString NiString::FromRGBA(NiColorA& kColor)
{ 
    char acString[160];
    sprintf(acString, "#RGBA(%f, %f, %f, %f)", kColor.r, kColor.g, 
        kColor.b, kColor.a);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
/// Returns the NiString representation of this object.

//---------------------------------------------------------------------------
NiString::operator const char*() const
{
    return m_spBuffer->m_pcString;
}

//---------------------------------------------------------------------------
void NiString::Format(const char* pcFormatString ...)
{
    NiStringBufferPtr me = m_spBuffer;
    CopyOnWrite(true);
    va_list argList;
    va_start(argList, pcFormatString);
    SetBuffer( vformat(pcFormatString, argList));
    va_end(argList);
}

//---------------------------------------------------------------------------
NiStringBufferPtr NiString::vformat(const char *fmt, va_list argPtr) 
{
    NiStringBufferPtr spBuffer = m_spBuffer;
    int numChars = _vsnprintf(spBuffer->m_pcString, spBuffer->m_uiBuffSize -1, 
        fmt, argPtr);

    while (numChars < 0 || 
        (unsigned int) numChars == spBuffer->m_uiBuffSize -1)
    {
        spBuffer = new NiStringBuffer(spBuffer->m_uiBuffSize * 2);
        numChars = _vsnprintf(spBuffer->m_pcString, spBuffer->m_uiBuffSize -1, 
            fmt, argPtr);
    }

    spBuffer->m_uiStrLength = strlen(spBuffer->m_pcString);
    assert(spBuffer->m_uiStrLength < spBuffer->m_uiBuffSize);
    return spBuffer;

}
//---------------------------------------------------------------------------

void NiString::SetBuffer(NiStringBuffer* pkBuffer)
{
    assert(pkBuffer);
    if (!pkBuffer)
        return;

    m_spBuffer = pkBuffer;
    m_pcStr = m_spBuffer->m_pcString;
}
//---------------------------------------------------------------------------
NiString& NiString::operator=(NiString& stringSrc)
{
    SetBuffer(new NiStringBuffer(stringSrc.m_spBuffer->m_pcString));
    return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator=(const char* lpsz)
{
    SetBuffer(new NiStringBuffer(lpsz));
    return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator+=(char ch)
{
     CopyOnWrite();
     Concatenate(ch);
     return *this;
}

//---------------------------------------------------------------------------
NiString& NiString::operator+=(NiString& stringSrc)
{
     CopyOnWrite();
     Concatenate(stringSrc);
     return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator+=(char* lpsz)
{
     CopyOnWrite();
     Concatenate(lpsz);
     return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator+=(const char* pcString)
{
    CopyOnWrite();
    Concatenate(pcString);
    return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator=(char ch)
{ 
    SetBuffer(new NiStringBuffer(ch));
    return *this;
}
//---------------------------------------------------------------------------
NiString& NiString::operator=(char* lpsz)
{
    SetBuffer(new NiStringBuffer(lpsz));
    return *this;
}
//---------------------------------------------------------------------------
NiString  operator+(const NiString& string, char ch)
{
   NiString kString(string);
   kString.Concatenate(ch);
   return kString;
}
//---------------------------------------------------------------------------
NiString  operator+(char ch, const NiString& string)
{ 
   NiString kString(ch);
   kString.Concatenate(string);
   return kString;
}

//---------------------------------------------------------------------------
/*char NiString::operator[](int nIndex) const
{
    m_spBuffer->ThreadSafetyCheck();
    char c;
    if (ui >= m_spBuffer->m_uiStrLength)
        c = '\0';
    else
        c = m_spBuffer->m_pcString[ui];
    return c;
}*/
//---------------------------------------------------------------------------
bool  operator==(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) == 0; 
}
//---------------------------------------------------------------------------
bool  operator==(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) == 0; 
}
//---------------------------------------------------------------------------
bool  operator==(const char* s1, const NiString& s2)
{ 
    return s2.Compare(s1) == 0; 
}
//---------------------------------------------------------------------------
bool  operator!=(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) != 0; 
}
//---------------------------------------------------------------------------
bool  operator!=(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) != 0; 
}
//---------------------------------------------------------------------------
bool  operator!=(const char* s1, const NiString& s2)
{ 
    return s2.Compare(s1) != 0; 
}

//---------------------------------------------------------------------------
bool  operator<(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) < 0; 
}
//---------------------------------------------------------------------------
bool  operator<(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) < 0; 
}
//---------------------------------------------------------------------------
bool  operator<(const char* s1, const NiString& s2)
{ 
    return s2.Compare(s1) > 0; 
}
//---------------------------------------------------------------------------
bool  operator>(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) > 0; 
}
//---------------------------------------------------------------------------
bool  operator>(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) > 0; 
}
//---------------------------------------------------------------------------
bool  operator>(const char* s1, const NiString& s2)
{ 
    return s2.Compare(s1) < 0; 
}
//---------------------------------------------------------------------------
bool  operator<=(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) <= 0; 
}
//---------------------------------------------------------------------------
bool  operator<=(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) <= 0; 
}
//---------------------------------------------------------------------------
bool  operator<=(const char* s1, const NiString& s2)
{
    return s2.Compare(s1) >= 0; 
}
//---------------------------------------------------------------------------
bool  operator>=(const NiString& s1, const NiString& s2)
{ 
    return s1.Compare(s2) >= 0; 
}
//---------------------------------------------------------------------------
bool  operator>=(const NiString& s1, const char* s2)
{ 
    return s1.Compare(s2) >= 0; 
}
//---------------------------------------------------------------------------
bool  operator>=(const char* s1, const NiString& s2)
{ 
    return s2.Compare(s1) <= 0; 
}
//---------------------------------------------------------------------------
NiString  operator+(const NiString& string1,
            const NiString& string2)
{
    NiString kString(string1);
    kString.Concatenate(string2);
    return kString;
}
//---------------------------------------------------------------------------
NiString  operator+(const NiString& string1,
            char* pcStr)
{
    NiString kString(string1);
    kString.Concatenate(pcStr);
    return kString;
}
//---------------------------------------------------------------------------
NiString  operator+(char* pcStr, const NiString& string1)
{
    NiString kString(pcStr);
    kString.Concatenate(string1);
    return kString;
}

//---------------------------------------------------------------------------
char* NiString::MakeExternalCopy()
{
    char* pcStr = new char[Length()+1];
    strcpy(pcStr, m_spBuffer->m_pcString);
    return pcStr;
}
//---------------------------------------------------------------------------
/// Extracts the middle part of a string 
NiString NiString::Mid(unsigned int uiBegin, unsigned int nCount) const
{
    m_spBuffer->ThreadSafetyCheck();
    unsigned int uiEnd = uiBegin + nCount;
    if (uiEnd > m_spBuffer->m_uiStrLength)
        uiEnd = m_spBuffer->m_uiStrLength;
    if (uiBegin < uiEnd && uiBegin < m_spBuffer->m_uiStrLength && 
        uiEnd <= m_spBuffer->m_uiStrLength)
    {
        NiString kString((int)(uiEnd - uiBegin + 2));
        strncpy(kString.m_spBuffer->m_pcString, m_spBuffer->m_pcString + uiBegin, 
            uiEnd - uiBegin);
        kString.m_spBuffer->m_pcString[uiEnd - uiBegin] = '\0';
        kString.m_spBuffer->CalcLength();
        return kString;
    }
    else
    {
        return NiString("\0");
    }
}

//---------------------------------------------------------------------------
/// Extracts the left part of a string 
NiString NiString::Left( unsigned int nCount ) const
{
    unsigned int uiBegin = 0;
    m_spBuffer->ThreadSafetyCheck();
    unsigned int uiEnd = uiBegin + nCount;
    if (uiEnd > m_spBuffer->m_uiStrLength)
        uiEnd = m_spBuffer->m_uiStrLength;
    if (uiBegin < uiEnd && uiBegin < m_spBuffer->m_uiStrLength && 
        uiEnd <= m_spBuffer->m_uiStrLength)
    {
        NiString kString((int)(uiEnd - uiBegin + 2));
        strncpy(kString.m_spBuffer->m_pcString, m_spBuffer->m_pcString + uiBegin, 
            uiEnd - uiBegin);
        kString.m_spBuffer->m_pcString[uiEnd - uiBegin] = '\0';
        kString.m_spBuffer->CalcLength();
        return kString;
    }
    else
    {
        return NiString("\0");
    }
}

//---------------------------------------------------------------------------
/// Extracts the right part of a string
NiString NiString::Right( unsigned int nCount ) const
{
    m_spBuffer->ThreadSafetyCheck();
    unsigned int uiEnd = m_spBuffer->m_uiStrLength;
    int iBegin = uiEnd - nCount;
    unsigned int uiBegin = 0;

    if (iBegin > 0)
        uiBegin = (unsigned int) iBegin;

    if (uiEnd > m_spBuffer->m_uiStrLength)
        uiEnd = m_spBuffer->m_uiStrLength;
    if (uiBegin < uiEnd && uiBegin < m_spBuffer->m_uiStrLength && 
        uiEnd <= m_spBuffer->m_uiStrLength)
    {
        NiString kString((int)(uiEnd - uiBegin + 2));
        strncpy(kString.m_spBuffer->m_pcString, m_spBuffer->m_pcString + uiBegin, 
            uiEnd - uiBegin);
        kString.m_spBuffer->m_pcString[uiEnd - uiBegin] = '\0';
        kString.m_spBuffer->CalcLength();
        return kString;
    }
    else
    {
        return NiString("\0");
    }
}

//---------------------------------------------------------------------------
/// Replace all exact matches of pcWhatToReplace in this string with
/// pcReplaceWith
void NiString::Replace(const char* pcWhatToReplace , 
                           const char* pcReplaceWith)
{
    if (pcWhatToReplace == NULL || pcReplaceWith == NULL)
        return;

    unsigned int uiWhatToReplaceLength = strlen(pcWhatToReplace);
    unsigned int uiReplaceWithLength = strlen(pcReplaceWith);
    unsigned int uiOccuranceCount = 0;
    unsigned int uiOriginalLength = m_spBuffer->m_uiStrLength;

    unsigned int ui = 0;
    for (; ui < uiOriginalLength && ui != INVALID_INDEX;)
    {
        ui = Find(pcWhatToReplace, ui);
        if (ui != INVALID_INDEX)
        {
            uiOccuranceCount++;
            ui += uiWhatToReplaceLength;
        }
    }

    if (uiOccuranceCount == 0)
        return;

    unsigned int uiNumCharsToReplace = uiOccuranceCount * uiWhatToReplaceLength;
    unsigned int uiNumCharsNeededToReplace = uiOccuranceCount * uiReplaceWithLength;
    unsigned int uiSizeNeeded = uiOriginalLength - uiNumCharsToReplace + 
            uiNumCharsNeededToReplace;
    int iDifference = uiWhatToReplaceLength - uiReplaceWithLength;

    if (uiSizeNeeded + 2 < m_spBuffer->m_uiBuffSize)
        CopyOnWrite();
    else
        SetBuffer(new NiStringBuffer(uiSizeNeeded + 2, m_spBuffer->m_pcString));

    for (ui = 0; ui < uiSizeNeeded && uiOccuranceCount > 0; uiOccuranceCount--)
    {
        //void *memmove( void *dest, const void *src, size_t count );
        char* pcStart = strstr(m_spBuffer->m_pcString + ui, pcWhatToReplace);
        assert(pcStart != NULL);
        char* pcEnd = pcStart + uiReplaceWithLength;
        memmove(pcStart + uiReplaceWithLength, pcStart + uiWhatToReplaceLength, 
            strlen(pcStart + uiWhatToReplaceLength) + 1);
        memcpy(pcStart, pcReplaceWith, uiReplaceWithLength);
        ui = pcEnd - m_spBuffer->m_pcString;
    }

    m_spBuffer->CalcLength();
}
