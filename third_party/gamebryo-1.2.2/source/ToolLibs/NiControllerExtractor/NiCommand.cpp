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

#include <NiRTLib.h>
#include "NiCommand.h"

char NiCommand::ms_acOptionNotFound[] = "option not found";
char NiCommand::ms_acArgumentRequired[] = "option requires an argument";
char NiCommand::ms_acArgumentOutOfRange[] = "argument out of range";
char NiCommand::ms_acFilenameNotFound[] = "filename not found";

//---------------------------------------------------------------------------
NiCommand::NiCommand(int iArgc, char** ppcArgv)
{
    m_iArgc = iArgc;
    m_ppcArgv = ppcArgv;
    m_pcCmdline = 0;

    Initialize();
}
//---------------------------------------------------------------------------
NiCommand::NiCommand(char* pcCmdline)
{
    typedef struct Argument
    {
        char* pcItem;
        Argument* pkNext;
    }
    Argument;

    m_iArgc = 0;
    m_ppcArgv = 0;

    if (pcCmdline == 0 || strlen(pcCmdline) == 0)
        return;

    // Build a list of pointers to the command line tokens.  A copy of the
    // input command line is used because changes are made to the command
    // line string by this class.
    m_pcCmdline = new char[strlen(pcCmdline) + 1];
    strcpy(m_pcCmdline, pcCmdline);

    // Remove any new line characters from the command line buffer.
    for (unsigned int ui = 0; ui < strlen(pcCmdline) + 1; ui++)
    {
        if (m_pcCmdline[ui] == '\r' || m_pcCmdline[ui] == '\n')
        {
            m_pcCmdline[ui] = ' ';
        }
    }

    char* pcToken = m_pcCmdline;
    Argument* pkList = 0;

    while (pcToken && *pcToken)
    {
        m_iArgc++;
        Argument* pkCurrent = new Argument;
        pkCurrent->pkNext = pkList;
        pkList = pkCurrent;

        if (pcToken[0] == '\"')
        {
            // token is quoted, strip first quote
            pkList->pcItem = ++pcToken;

            // find matching quote
            while (*pcToken != 0 && *pcToken != '\"')
                pcToken++;
        }
        else
        {
            // use the token as is
            pkList->pcItem = pcToken;
            while (*pcToken != 0 && *pcToken != ' ' && *pcToken != '\t')
                pcToken++;
        }

        // null-terminate current token
        if (*pcToken != 0)
            *pcToken++ = 0;

        // search for next token
        while (*pcToken != 0 && (*pcToken == ' ' || *pcToken == '\t'))
            pcToken++;
    }

    m_iArgc++;
    m_ppcArgv = new char*[m_iArgc];
    m_ppcArgv[0] = m_pcCmdline;
    int i = m_iArgc - 1;
    while (pkList)
    {
        m_ppcArgv[i--] = pkList->pcItem;
        
        Argument* pkSave = pkList->pkNext;
        delete pkList;
        pkList = pkSave;
    }

    Initialize();
}
//---------------------------------------------------------------------------
NiCommand::~NiCommand()
{
    delete [] m_pbUsed;

    if (m_pcCmdline)
    {
        delete [] m_ppcArgv;
        delete [] m_pcCmdline;
    }
}
//---------------------------------------------------------------------------
void NiCommand::Initialize()
{
    m_pbUsed = new bool[m_iArgc];
    memset(m_pbUsed, false, m_iArgc*sizeof(bool));

    m_fSmall = 0.0f;
    m_fLarge = 0.0f;
    m_bMinSet = false;
    m_bMaxSet = false;
    m_bInfSet = false;
    m_bSupSet = false;
}
//---------------------------------------------------------------------------
int NiCommand::ExcessArguments()
{
    if (!this)
        return 0;

    // checks to see if any command line arguments were not processed
    for (int k = 1; k < m_iArgc; k++)
    {
        if (!m_pbUsed[k])
            return k;
    }

    return 0;
}
//---------------------------------------------------------------------------
NiCommand& NiCommand::Min(float fValue)
{
    m_fSmall = fValue;
    m_bMinSet = true;
    return *this;
}
//---------------------------------------------------------------------------
NiCommand& NiCommand::Max(float fValue)
{
    m_fLarge = fValue;
    m_bMaxSet = true;
    return *this;
}
//---------------------------------------------------------------------------
NiCommand& NiCommand::Inf(float fValue)
{
    m_fSmall = fValue;
    m_bInfSet = true;
    return *this;
}
//---------------------------------------------------------------------------
NiCommand& NiCommand::Sup(float fValue)
{
    m_fLarge = fValue;
    m_bSupSet = true;
    return *this;
}
//---------------------------------------------------------------------------
int NiCommand::Boolean(char* pcName)
{
    if (!this)
        return 0;

    bool bValue = false;
    return Boolean(pcName, bValue);
}
//---------------------------------------------------------------------------
int NiCommand::Boolean(char* pcName, bool& bValue)
{
    if (!this)
        return 0;

    int iMatchFound = 0;
    bValue = false;
    for (int k = 1; k < m_iArgc; k++)
    {
        char* pcPtr = m_ppcArgv[k];
        if (!m_pbUsed[k] && pcPtr[0] == '-' && strcmp(pcName, ++pcPtr) == 0)
        {
            m_pbUsed[k] = true;
            iMatchFound = k;
            bValue = true;
            break;
        }
    }

    if (iMatchFound == 0)
        m_pcLastError = ms_acOptionNotFound;

    return iMatchFound;
}
//---------------------------------------------------------------------------
int NiCommand::Integer(char* pcName, int& iValue)
{
    if (!this)
        return 0;

    int iMatchFound = 0;
    for (int k = 1; k < m_iArgc; k++)
    {
        char* pcPtr = m_ppcArgv[k];
        if (!m_pbUsed[k] && pcPtr[0] == '-' && strcmp(pcName, ++pcPtr) == 0)
        {
            // get argument
            pcPtr = m_ppcArgv[k+1];
            if ( m_pbUsed[k+1] || (pcPtr[0] == '-' && 
                 !(pcPtr[1] >= '0' && pcPtr[1] <= '9')) )
            {
                m_pcLastError = ms_acArgumentRequired;
                return 0;
            }
            sscanf(pcPtr, "%d", &iValue);
            if ((m_bMinSet && iValue < m_fSmall) ||
                (m_bMaxSet && iValue > m_fLarge) ||
                (m_bInfSet && iValue <= m_fSmall) ||
                (m_bSupSet && iValue >= m_fLarge))
            {
                m_pcLastError = ms_acArgumentOutOfRange;
                return 0;
            }
            m_pbUsed[k] = true;
            m_pbUsed[k+1] = true;
            iMatchFound = k;
            break;
        }
    }

    m_bMinSet = false;
    m_bMaxSet = false;
    m_bInfSet = false;
    m_bSupSet = false;

    if (iMatchFound == 0)
        m_pcLastError = ms_acOptionNotFound;

    return iMatchFound;
}
//---------------------------------------------------------------------------
int NiCommand::Float(char* pcName, float& fValue)
{
    if (!this)
        return 0;

    int iMatchFound = 0;
    for (int k = 1; k < m_iArgc; k++)
    {
        char* pcPtr = m_ppcArgv[k];
        if (!m_pbUsed[k] && pcPtr[0] == '-' && strcmp(pcName, ++pcPtr) == 0)
        {
            // get argument
            pcPtr = m_ppcArgv[k + 1];
            if ( m_pbUsed[k+1] || (pcPtr[0] == '-' && 
                 !(pcPtr[1] >= '0' && pcPtr[1] <= '9')) )
            {
                m_pcLastError = ms_acArgumentRequired;
                return 0;
            }
            sscanf(pcPtr, "%f", &fValue);
            if ((m_bMinSet && fValue < m_fSmall) ||
                (m_bMaxSet && fValue > m_fLarge) ||
                (m_bInfSet && fValue <= m_fSmall) ||
                (m_bSupSet && fValue >= m_fLarge))
            {
                m_pcLastError = ms_acArgumentOutOfRange;
                return 0;
            }
            m_pbUsed[k] = true;
            m_pbUsed[k+1] = true;
            iMatchFound = k;
            break;
        }
    }

    m_bMinSet = false;
    m_bMaxSet = false;
    m_bInfSet = false;
    m_bSupSet = false;

    if (iMatchFound == 0)
        m_pcLastError = ms_acOptionNotFound;

    return iMatchFound;
}
//---------------------------------------------------------------------------
int NiCommand::String(char* pcName, char* pcValue)
{
    if (!this)
        return 0;

    int iMatchFound = 0;
    for (int k = 1; k < m_iArgc; k++)
    {
        char* pcPtr = m_ppcArgv[k];
        if (!m_pbUsed[k] && pcPtr[0] == '-' && strcmp(pcName, ++pcPtr) == 0)
        {
            // get argument
            pcPtr = m_ppcArgv[k+1];
            if (m_pbUsed[k+1] || pcPtr[0] == '-')
            {
                m_pcLastError = ms_acArgumentRequired;
                return 0;
            }
            strcpy(pcValue, pcPtr);
            m_pbUsed[k] = true;
            m_pbUsed[k+1] = true;
            iMatchFound = k;
            break;
        }
    }

    if (iMatchFound == 0)
        m_pcLastError = ms_acOptionNotFound;

    return iMatchFound;
}
//---------------------------------------------------------------------------
int NiCommand::Filename(char* pcName)
{
    if (!this)
        return 0;

    int iMatchFound = 0;
    for (int k = 1; k < m_iArgc; k++)
    {
        char* pcPtr = m_ppcArgv[k];
        if (!m_pbUsed[k] && pcPtr[0] != '-')
        {
            strcpy(pcName, pcPtr);
            m_pbUsed[k] = true;
            iMatchFound = k;
            break;
        }
    }

    if (iMatchFound == 0)
        m_pcLastError = ms_acFilenameNotFound;

    return iMatchFound;
}
//---------------------------------------------------------------------------
