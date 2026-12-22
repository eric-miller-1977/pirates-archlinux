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

#include <NiOS.h>
#include "NiAppWindow.h"
#include "NiApplication.h"

char NiAppWindow::ms_pWindowClassName[] = "Gamebryo Application";

//---------------------------------------------------------------------------
NiAppWindow::NiAppWindow(const char* pcWindowCaption, unsigned int uiWidth, 
    unsigned int uiHeight, unsigned int uiNumStatusPanes, 
    unsigned long ulWindowStyle)
{
    // text for window caption
    if (pcWindowCaption && pcWindowCaption[0])
    {
        m_pWindowCaption = new char[strlen(pcWindowCaption) + 1];
        strcpy(m_pWindowCaption, pcWindowCaption);
    }
    else
    {
        m_pWindowCaption = new char[strlen(ms_pWindowClassName) + 1];
        strcpy(m_pWindowCaption, ms_pWindowClassName);
    }

    // window references
    m_pWnd = 0;
    m_pRenderWnd = 0;
    m_pStatusWnd = 0;
    
    // client window dimensions
    m_uiWidth = m_uiParentWidth = uiWidth;
    m_uiHeight = m_uiParentHeight = uiHeight;

    // client window style
    m_dwWindowStyle = ulWindowStyle;

    // number of panes in status bar
    m_uiNumStatusPanes = uiNumStatusPanes;
}
//---------------------------------------------------------------------------
NiAppWindow::~NiAppWindow()
{
    delete[] m_pWindowCaption;

    m_pWnd = 0;
    m_pRenderWnd = 0;
    m_pStatusWnd = 0;
}
//---------------------------------------------------------------------------
void NiAppWindow::SetWindowCaption(char* pcCaption)
{
    delete[] m_pWindowCaption;
    const int iStrLength = strlen(pcCaption) + 1;
    m_pWindowCaption = new char[iStrLength];
    strcpy(m_pWindowCaption, pcCaption);
}
//---------------------------------------------------------------------------
void NiAppWindow::StatusWindowCreate()
{
}
//---------------------------------------------------------------------------
void NiAppWindow::WriteToStatusWindow(const unsigned int uiPane, char *pcMsg)
    const
{
}
//---------------------------------------------------------------------------
void NiAppWindow::StatusWindowDestroy()
{
}
//---------------------------------------------------------------------------
NiWindowRef NiAppWindow::CreateMainWindow(int iWinMode, NiWindowRef hWnd)
{
    NiWindowRef pWnd = NULL;

    // Create window

    SetWindowReference(pWnd);

    // Create render window

    SetRenderWindowReference(pWnd);

    return pWnd;
}
//---------------------------------------------------------------------------
