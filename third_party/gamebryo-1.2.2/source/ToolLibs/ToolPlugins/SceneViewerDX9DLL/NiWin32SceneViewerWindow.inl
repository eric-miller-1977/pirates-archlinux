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
inline const char* NiWin32SceneViewerWindow::GetWindowClassName()
{
    return ms_pcWindowClassName;
}
//---------------------------------------------------------------------------
inline void NiWin32SceneViewerWindow::SetWindowClassName(
    const char* pcClassName)
{
    if (pcClassName != NULL)
    {
        delete ms_pcWindowClassName;
        ms_pcWindowClassName = new char[strlen(pcClassName) + 1];
        strcpy(ms_pcWindowClassName, pcClassName);
    }
}
//---------------------------------------------------------------------------
inline unsigned long NiWin32SceneViewerWindow::GetWindowStyle()
{
    return m_ulWindowStyle;
}
//---------------------------------------------------------------------------
inline void NiWin32SceneViewerWindow::SetWindowStyle(
    unsigned long ulWindowStyle)
{
    m_ulWindowStyle = ulWindowStyle;
}
//---------------------------------------------------------------------------
inline const char* NiWin32SceneViewerWindow::GetWindowCaption() const
{
    return m_pcWindowCaption;
}
//---------------------------------------------------------------------------
inline void NiWin32SceneViewerWindow::SetWindowCaption(char* pcString) 
{
    m_pcWindowCaption = pcString;
}
//---------------------------------------------------------------------------
inline unsigned int NiWin32SceneViewerWindow::GetMenuID() const
{
    return m_uiMenuID;
}
//---------------------------------------------------------------------------
