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

#ifdef ALLOW_VIEWPORT_RENDERER
#ifndef MIVIEWPORTTIMELISTENER_H
#define MIVIEWPORTTIMELISTENER_H

#include "NiMax.h"

#define WM_SCENE_TIME_CHANGED_NOTIFY WM_USER+0x127

class MiViewportTimeListener : public TimeChangeCallback
{
    public:
        void SetWindowHandle(HWND hWnd);
        void TimeChanged (TimeValue t);
    protected:
        HWND m_hWnd;
};
#endif
#endif