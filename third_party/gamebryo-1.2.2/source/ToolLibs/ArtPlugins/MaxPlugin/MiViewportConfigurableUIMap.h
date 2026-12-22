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
#ifndef MI_VIEWPORT_CONFIGURABLE_UIMAP
#define MI_VIEWPORT_CONFIGURABLE_UIMAP

#include <NiConfigurableUIMap.h>
#include <NiWin32SceneViewerWindow.h>
#include <NiMax.h>

class MiViewportConfigurableUIMap: public NiConfigurableUIMap, public CommandModeChangedCallback
{
    public:
        MiViewportConfigurableUIMap(NiConfigurableUIMap* pkUIMap, 
                                    NiWin32SceneViewerWindow* pkWindow);

        NiTQueue<NiSceneCommand*>* CreateMouseCommands();
        NiTQueue<NiSceneCommand*>* CreateKeyboardCommands();

        void SetUseMaxMouseCommands(bool bUseMaxMouse);
        bool GetUseMaxMouseCommands();
        int  GetMode();
        void SetMode(int iMode);
        void ModeChanged(CommandMode *oldM, CommandMode *newM);
        void RegisterCommandSet();
    protected:
        NiSceneCommand* DoCameraMenu();
        bool m_bUseMaxMouseCommands;
        int  m_iCommandMode;
        NiWin32SceneViewerWindow* m_pkWindow;
};
#endif
#endif