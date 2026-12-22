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

#ifndef NIAPPWINDOW_H
#define NIAPPWINDOW_H

#include "NiUniversalTypes.h"

class NiAppWindow {
    
public:
    NiAppWindow
    (
        const char* pWindowCaption,     // caption of window
        unsigned int uiWidth,           // client window width
        unsigned int uiHeight,          // client window height
        unsigned int uiNumStatusPanes = 0, // number of panes in status window
        unsigned long dwWindowStyle = 0  // client window style
    );
    virtual ~NiAppWindow();
    
    void SetWindowReference (NiWindowRef pWnd);
    NiWindowRef GetWindowReference ();
    void SetRenderWindowReference (NiWindowRef pWnd);
    NiWindowRef GetRenderWindowReference ();

    static const char* GetWindowClassName ();
    unsigned long GetWindowStyle ();

    // window caption
    void SetWindowCaption (char* pCaption);
    const char* GetWindowCaption () const;

    // window size
    void SetWidth (unsigned int uiWidth);
    unsigned int GetWidth () const;
    void SetHeight (unsigned int uiHeight);
    unsigned int GetHeight () const;

    void SetParentWidth (unsigned int uiWidth);
    unsigned int GetParentWidth () const;
    void SetParentHeight (unsigned int uiHeight);
    unsigned int GetParentHeight () const;

    // status window
    void SetStatusWindowReference (NiStatusWindowRef pWnd, 
        const unsigned int uiPane);
    NiStatusWindowRef GetStatusWindowReference(const unsigned int uiPane) 
        const;
    unsigned int GetNumStatusPanes() const;
    void StatusWindowCreate ();
    void WriteToStatusWindow (const unsigned int uiPane, char *msg) const;
    void StatusWindowDestroy ();

    // Window creation
    virtual NiWindowRef CreateMainWindow (int iWinMode,
        NiWindowRef hWnd = NULL);

protected:
    NiWindowRef m_pWnd;
    NiWindowRef m_pRenderWnd;
    NiStatusWindowRef* m_pStatusWnd;

    static char ms_pWindowClassName[];

    char* m_pWindowCaption;
    unsigned int m_uiWidth, m_uiParentWidth;
    unsigned int m_uiHeight, m_uiParentHeight;
    unsigned int m_uiNumStatusPanes;
    unsigned long m_dwWindowStyle;
};
//---------------------------------------------------------------------------
inline void NiAppWindow::SetWindowReference (NiWindowRef pWnd)
{
    m_pWnd = pWnd;
}
//---------------------------------------------------------------------------
inline NiWindowRef NiAppWindow::GetWindowReference ()
{
    return m_pWnd;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetRenderWindowReference (NiWindowRef pWnd)
{
    m_pRenderWnd = pWnd;
}
//---------------------------------------------------------------------------
inline NiWindowRef NiAppWindow::GetRenderWindowReference ()
{
    return m_pRenderWnd;
}
//---------------------------------------------------------------------------
inline const char* NiAppWindow::GetWindowClassName ()
{
    return ms_pWindowClassName;
}

//---------------------------------------------------------------------------
inline unsigned long NiAppWindow::GetWindowStyle ()
{
    return m_dwWindowStyle;
}
//---------------------------------------------------------------------------
inline const char* NiAppWindow::GetWindowCaption () const
{
    return m_pWindowCaption;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetWidth (unsigned int uiWidth)
{
    m_uiWidth = uiWidth;
}
//---------------------------------------------------------------------------
inline unsigned int NiAppWindow::GetWidth () const
{
    return m_uiWidth;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetHeight (unsigned int uiHeight)
{
    m_uiHeight = uiHeight;
}
//---------------------------------------------------------------------------
inline unsigned int NiAppWindow::GetHeight () const
{
    return m_uiHeight;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetParentWidth (unsigned int uiWidth)
{
    m_uiParentWidth = uiWidth;
}
//---------------------------------------------------------------------------
inline unsigned int NiAppWindow::GetParentWidth () const
{
    return m_uiParentWidth;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetParentHeight (unsigned int uiHeight)
{
    m_uiParentHeight = uiHeight;
}
//---------------------------------------------------------------------------
inline unsigned int NiAppWindow::GetParentHeight () const
{
    return m_uiParentHeight;
}
//---------------------------------------------------------------------------
inline void NiAppWindow::SetStatusWindowReference (NiStatusWindowRef pWnd, 
    const unsigned int uiPane = 0)
{
    if (uiPane < GetNumStatusPanes())
    {
        if (m_pStatusWnd == NULL)
            m_pStatusWnd = new NiStatusWindowRef[GetNumStatusPanes()];
        m_pStatusWnd[uiPane] = pWnd;
    }
}
//---------------------------------------------------------------------------
inline NiStatusWindowRef NiAppWindow::GetStatusWindowReference
    (const unsigned int uiPane = 0) const
{
    if (uiPane < GetNumStatusPanes() && m_pStatusWnd)
        return m_pStatusWnd[uiPane];
    else
        return NULL;
}
//---------------------------------------------------------------------------
inline unsigned int NiAppWindow::GetNumStatusPanes () const
{
    return m_uiNumStatusPanes;
}
//---------------------------------------------------------------------------


#endif // NIAPPWINDOW_H
