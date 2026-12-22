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

#include "MaxImmerse.h"
#ifdef ALLOW_VIEWPORT_RENDERER
#include "MiViewportTimeListener.h"
//---------------------------------------------------------------------------
void MiViewportTimeListener::SetWindowHandle(HWND hWnd)
{
    m_hWnd = hWnd;
}
//---------------------------------------------------------------------------

void  MiViewportTimeListener::TimeChanged (TimeValue t)
{
    SendMessage(m_hWnd, WM_SCENE_TIME_CHANGED_NOTIFY, t, 0);
}
//---------------------------------------------------------------------------

#endif