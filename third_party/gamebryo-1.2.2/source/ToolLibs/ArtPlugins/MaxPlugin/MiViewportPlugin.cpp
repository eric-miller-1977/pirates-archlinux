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
#include "MiViewportPlugin.h"
#include "MiViewWindow.h"

#include <process.h>
//---------------------------------------------------------------------------

class MiViewportPluginClassDesc:public ClassDesc2 {
    public:
    int             IsPublic() {return 1;}
    void *          Create(BOOL loading = FALSE) {return new MiViewport();}
    const TCHAR *   ClassName() {return GetString(IDS_VIEWPORT_CLASSNAME);}
    SClass_ID       SuperClassID() {return GUP_CLASS_ID;}
    Class_ID        ClassID() {return MI_VIEWPORT_CLASS_ID;}
    const TCHAR*    Category() {return GetString(IDS_VIEWPORT_CATEGORY);}
    const TCHAR*    InternalName() { return _T("MiViewportPlugin"); }   // returns fixed parsable name (scripter-visible name)
    HINSTANCE       HInstance() { return hInstance; }               // returns owning module handle
};
//---------------------------------------------------------------------------

static MiViewportPluginClassDesc MiViewportPluginDesc;

//---------------------------------------------------------------------------

ClassDesc2* GetMAXViewportClassDesc() 
{
    return &MiViewportPluginDesc;
}

//---------------------------------------------------------------------------
MiViewport::MiViewport()
{
   m_thread = 0;
   m_terminate = false;
}

//---------------------------------------------------------------------------
MiViewport::~MiViewport()
{
}


// Activate and Stay Resident
//---------------------------------------------------------------------------
DWORD MiViewport::Start( )
{
   m_kViewWindow.SetUtility( this);
   Max()->RegisterViewWindow(&m_kViewWindow);
    
   return GUPRESULT_KEEP;
}


//---------------------------------------------------------------------------
void MiViewport::Stop( )
{
    
   m_terminate = true;
}

//---------------------------------------------------------------------------
DWORD MiViewport::Control( DWORD parameter )
{
    return 0;
}

//---------------------------------------------------------------------------
IOResult MiViewport::Save(ISave *isave)
{
   //nothing important
    return IO_OK;
}

//---------------------------------------------------------------------------
IOResult MiViewport::Load(ILoad *iload)
{
   //nothing important
    return IO_OK;
}


#endif