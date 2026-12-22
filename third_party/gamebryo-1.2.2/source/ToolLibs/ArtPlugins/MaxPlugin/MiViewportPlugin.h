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
#ifndef MI_VIEWPORT_PLUGIN
#define MI_VIEWPORT_PLUGIN


#include <guplib.h>
#include "MiViewWindow.h"

//#include <SceneViewer.h>
//#include <SceneViewerDll.h>
//#include <NiWin32SceneViewerWindow.h>
//#include "windows.h"
//#include "NiMAX.h"
//#include "MiResource.h"

extern TCHAR *GetString(int id);

extern HINSTANCE hInstance;

#define MI_VIEWPORT_CLASS_ID Class_ID(0x29c8124c, 0x3bc73632)

class MiViewport : public GUP {
    public:
        static HWND hParams;

        // GUP Methods
        DWORD   Start( );
        void    Stop( );
        DWORD   Control( DWORD parameter );
        
        // Loading/Saving
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

        
        //Constructor/Destructor
        MiViewport();
        ~MiViewport();
      
      //static thread function
        static void ThreadFunc( void *me);
    
    protected:

      unsigned long m_thread;
      bool m_terminate;
      MiViewWindow m_kViewWindow;


};

extern ClassDesc2* GetMAXViewportClassDesc();

#endif
#endif