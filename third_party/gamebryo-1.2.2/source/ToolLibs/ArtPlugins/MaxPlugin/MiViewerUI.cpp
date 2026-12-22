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
#include <NiMemStream.h>
#include <NiViewerPluginInfo.h>

#include "MiViewerPlugin.h"
#include "MiUtils.h"

#include "MiDlgProcAbout.h"
#include "MiDlgProcRegister.h"
#include "MiDlgProcRender.h"
#include "MiDlgProcInteraction.h"

#include "NiMAXAnimationConverter.h"
#include "NiMAXCameraConverter.h"
#include "NiMAXHierConverter.h"
#include "NiMAXLODConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiMAXMorphConverter.h"
#include "NiMAXLightConverter.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXTextureConverter.h"

bool MiViewerPlugin::ms_bViewButtonVisible = true;

#define NIUTIL_PARAM_MAIN_LENGTH 0
#define NIUTIL_PARAM_ABOUT_LENGTH 0
#define NIUTIL_PARAM_QUICKSAVE_LENGTH 0

static int NvRendererIDs[] = 
{
    IDC_DX8_VIEWER,
    IDC_DX9_VIEWER,
    IDC_XBOX_VIEWER,
    IDC_PS2_VIEWER,
    IDC_GAMECUBE_VIEWER,
    IDC_SCENEIMMERSE_VIEWER,
    IDC_ANIMATION_VIEWER,
    IDC_CUSTOM_VIEWER
};

static ParamUIDesc NvDescParamRenderer[] = 
{
    ParamUIDesc(PB_RENDERTYPE, TYPE_RADIO,
            NvRendererIDs, 9),
    ParamUIDesc(PB_WINDOWED, TYPE_SINGLECHEKBOX,
            IDC_WINDOWED),
    ParamUIDesc(PB_WINDOW_X, EDITTYPE_INT,
            IDC_SP_WINDOW_X, IDC_SP_WINDOW_X_SPIN,
            1.0f, 2000.0f, 1.0f),   
    ParamUIDesc(PB_WINDOW_Y, EDITTYPE_INT,
            IDC_SP_WINDOW_Y, IDC_SP_WINDOW_Y_SPIN,
            1.0f, 2000.0f, 1.0f), 
    ParamUIDesc(PB_STRIPIFY_FOR_VIEWER, TYPE_SINGLECHEKBOX,
            IDC_STRIPIFYCHECK)
};
#define NIUTIL_PARAM_RENDERER_LENGTH 5

static ParamUIDesc NvDescParamInteraction[] = 
{
    ParamUIDesc(PB_CS_AS_KEYFRAME, TYPE_SINGLECHEKBOX, IDC_CS_AS_KEYFRAME)
};

#define NIUTIL_PARAM_INTERACTION_LENGTH 1

static ParamBlockDescID NvDescIDsv0[] = 
{
{ TYPE_INT, NULL, FALSE, PB_RENDERTYPE },     // renderer type
{ TYPE_INT, NULL, FALSE, PB_WINDOWED },       // windowed
{ TYPE_INT, NULL, FALSE, PB_WINDOW_X },       // window x resolution
{ TYPE_INT, NULL, FALSE, PB_WINDOW_Y },       // window y resolution
{ TYPE_INT, NULL, FALSE, PB_IKSOLVER },       // ik solver
{ TYPE_INT, NULL, FALSE, PB_IKSOLVEMODE },    // ik solver mode
{ TYPE_INT, NULL, FALSE, PB_CS_AS_KEYFRAME }, // convert CS animation as keyframe
{ TYPE_INT, NULL, FALSE, PB_FIELD_MODE },     // PSX2 tool field mode
{ TYPE_INT, NULL, FALSE, PB_PS2NTSC },        // PS2 video mode
{ TYPE_INT, NULL, FALSE, PB_PS2Z24 } ,        // PS2 Z Buffer resolution
{ TYPE_INT, NULL, FALSE, PB_STRIPIFY_FOR_VIEWER } // Stripify for viewer check
};

#define NUM_OLDVERSIONS 0

// Current version
#define NI_CURRENT_VERSION 0
static ParamVersionDesc NvCurVersion(NvDescIDsv0,
    sizeof(NvDescIDsv0) / sizeof(NvDescIDsv0[0]),
    NI_CURRENT_VERSION);
//---------------------------------------------------------------------------
void MiViewerPlugin::EnableView()
{
    ms_bViewButtonVisible = true;
    if(m_pRendererPMap != NULL)
    {
       SendMessage(m_pRendererPMap->GetHWnd(), WM_HIDEVIEW,0,0);
    }
}
//---------------------------------------------------------------------------

void MiViewerPlugin::DisableView()
{
    ms_bViewButtonVisible = false;
    if(m_pRendererPMap != NULL)
    {
       SendMessage(m_pRendererPMap->GetHWnd(), WM_HIDEVIEW,0,0);
    }
}
//---------------------------------------------------------------------------
void MiViewerPlugin::RunOnWin32()
{
}

//---------------------------------------------------------------------------
void MiViewerPlugin::RunOnXBox()
{
}
//---------------------------------------------------------------------------

void MiViewerPlugin::RunOnPSX2()
{

}
//---------------------------------------------------------------------------
void MiViewerPlugin::View(ViewerType eViewerType) 
{
    CHECK_MEMORY();
    NiMAXOptions::ReadOptions(GetCOREInterface());
    NiPluginToolkitRenderer eRenderer = RENDER_UNKNOWN;
    

    if (eViewerType <= MAX_USE_OPTIONS_VIEWER)
        eViewerType = (ViewerType) NiMAXOptions::GetInt(NI_VIEWER_TYPE);
    
    if (eViewerType >= MAX_VIEWER_TYPES)
    {
        NiMessageBox("You tried to launch an unknown viewer.",
            "Gamebryo Viewer Plugin Error!");
        return;
    }

    NiScriptInfoPtr spScript = NULL;

    if (eViewerType == MAX_PS2_VIEWER)
    {
        spScript = NiMAXOptions::GetPS2ViewerScript();
        eRenderer = RENDER_PS2;
    }
    else if (eViewerType == MAX_XBOX_VIEWER)
    {
        spScript = NiMAXOptions::GetXboxViewerScript();
        eRenderer = RENDER_XBOX;
    }
    else if (eViewerType == MAX_GAMECUBE_VIEWER)
    {
        spScript = NiMAXOptions::GetGameCubeViewerScript();
        eRenderer = RENDER_GAMECUBE;
    }
    else if (eViewerType == MAX_DX8_VIEWER)
    {
        spScript = NiMAXOptions::GetDX8ViewerScript();
        eRenderer = RENDER_DX8;
    }
    else if (eViewerType == MAX_DX9_VIEWER)
    {
        spScript = NiMAXOptions::GetDX9ViewerScript();
        eRenderer = RENDER_DX9;
    }
    else if (eViewerType == MAX_SCENEIMMERSE_VIEWER)
    {
        spScript = NiMAXOptions::GetSceneImmerseViewerScript();
        eRenderer = RENDER_DX8;
    }
    else if (eViewerType == MAX_ANIMATION_VIEWER)
    {
        spScript = NiMAXOptions::GetAnimationViewerScript();
        eRenderer = RENDER_DX8;
    }
    else if (eViewerType == MAX_CUSTOM_VIEWER)
    {
        spScript = NiMAXOptions::GetCustomViewerScript();
        if (spScript)
        {
            for (unsigned int ui = 0; ui < spScript->GetPluginInfoCount(); 
                ui++)
            {
                NiPluginInfo* pkInfo = spScript->GetPluginInfoAt(ui);
                if (NiIsKindOf(NiViewerPluginInfo, pkInfo))
                    eRenderer = ((NiViewerPluginInfo*)pkInfo)->GetRenderer();
            }
        }
    }
    else 
    {
        return;
    }

    if (!spScript || eRenderer == RENDER_UNKNOWN)
        return;
    
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && !pkManager->VerifyScriptInfo(spScript))
    {
        char acString[1024];
        sprintf(acString, "The viewer, \"%s\", cannot execute.\n"
            "This could be due to missing DLL's, invalid parameters, or missing files.",
            (const char*) spScript->GetName());
        
        NiMessageBox(acString, "Viewer Error");
        return;
    }
 


    CHECK_MEMORY();
    NiMAXExporter::ExportScene(GetCOREInterface(), NiMAXExporter::TO_VIEWER,
        eRenderer, spScript);
    CHECK_MEMORY();

    NiMAXOptions::WriteOptions(GetCOREInterface()); 
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------

BOOL MiViewerPlugin::SetValue(int i, TimeValue t, int v)
{
    CHECK_MEMORY();
    bool bWriteOptions = true;
    switch (i)
    {
    case PB_RENDERTYPE: 
        NiMAXOptions::SetInt(NI_VIEWER_TYPE, v); 
        break;
    case PB_WINDOWED:
        NiMAXOptions::SetBool(NI_WINDOWED, v != 0 ? true : false);
        break;
    case PB_WINDOW_X:
        NiMAXOptions::SetInt(NI_RESX, v);
        break;
    case PB_WINDOW_Y:
        NiMAXOptions::SetInt(NI_RESY, v);
        break;
    case PB_CS_AS_KEYFRAME:
        NiMAXOptions::SetBool(NI_CONVERT_CSASKEYFRAMES, v != 0 ? true : false);
        break;
    case PB_STRIPIFY_FOR_VIEWER:
        NiMAXOptions::SetBool(NI_VIEWER_STRIPIFY, v != 0 ? true : false);
        break;
    default:
        bWriteOptions = false;
        break;
    }

    if (bWriteOptions)
        NiMAXOptions::WriteOptions(GetCOREInterface());

   CHECK_MEMORY();
   return(TRUE);
}

//---------------------------------------------------------------------------
BOOL MiViewerPlugin::GetValue(int i, TimeValue t, int &v, Interval &iValid)
{
    switch (i)
    {
    case PB_RENDERTYPE: 
        v = NiMAXOptions::GetInt(NI_VIEWER_TYPE);
        break;
    case PB_WINDOWED:
        v = (int) NiMAXOptions::GetBool(NI_WINDOWED);
        break;
    case PB_WINDOW_X:
        v = NiMAXOptions::GetInt(NI_RESX);
        break;
    case PB_WINDOW_Y:
        v = NiMAXOptions::GetInt(NI_RESY);
        break;
    case PB_CS_AS_KEYFRAME:
        v = (int) NiMAXOptions::GetBool(NI_CONVERT_CSASKEYFRAMES);
        break;
    case PB_STRIPIFY_FOR_VIEWER:
        v = (int) NiMAXOptions::GetBool(NI_VIEWER_STRIPIFY);
        break;
    }
    return(TRUE);
}

//---------------------------------------------------------------------------
BOOL MiViewerPlugin::SetValue(int i, TimeValue t, float v)
{
    return SetValue(i, t, (int) v);
}

//---------------------------------------------------------------------------
BOOL MiViewerPlugin::GetValue(int i, TimeValue t, float& v, Interval& iValid)
{
    int iVal = (int) v;
    BOOL b = GetValue(i, t, iVal, iValid);
    v = (float) iVal;
    return(b);
}

//---------------------------------------------------------------------------
void MiViewerPlugin::BeginEditParams(Interface* pIntf, IUtil* pIUtil) 
{

    CHECK_MEMORY();
    m_pIntf = pIntf;

    NiMAXOptions::ReadOptions(GetCOREInterface());
    m_pAboutPMap = CreateCPParamMap(
        NULL,
        NIUTIL_PARAM_ABOUT_LENGTH,
        this,
        pIntf,
        hInstance,
        MAKEINTRESOURCE(IDD_ABOUT_PANEL),
        GetString(IDS_NI_ABOUT_LABEL),
        (m_iFlags & ROLLUP11_OPEN) ? 0 : APPENDROLL_CLOSED);

#ifdef QUICKSAVE
    m_pQuickSavePMap = CreateCPParamMap(
        NULL,   
        NIUTIL_PARAM_QUICKSAVE_LENGTH,
        this,
        pIntf,
        hInstance,
        MAKEINTRESOURCE(IDD_QUICKSAVE_PANEL),
        GetString(IDS_NI_QUICKSAVE_LABEL),
        (m_iFlags & ROLLUP2_OPEN) ? 0 : APPENDROLL_CLOSED);
#endif

    m_pRendererPMap = CreateCPParamMap(
        NvDescParamRenderer,
        NIUTIL_PARAM_RENDERER_LENGTH,
        this,
        pIntf,
        hInstance,
        MAKEINTRESOURCE(IDD_RENDERER_PANEL),
        GetString(IDS_NI_VIEWER_TYPE_LABEL),
        (m_iFlags & ROLLUP3_OPEN) ? 0 : APPENDROLL_CLOSED);

    m_pInteractionPMap = CreateCPParamMap(
        NvDescParamInteraction,
        NIUTIL_PARAM_INTERACTION_LENGTH,
        this,
        pIntf,
        hInstance,
        MAKEINTRESOURCE(IDD_INTERACTION_PANEL),
        GetString(IDS_NI_INTERACTION_LABEL),
        (m_iFlags & ROLLUP4_OPEN) ? 0 : APPENDROLL_CLOSED);
    

    if (m_pAboutPMap)
        m_pAboutPMap->SetUserDlgProc(new MiDlgProcAbout(this));

#ifdef QUICKSAVE
    if (m_pQuickSavePMap)
        m_pQuickSavePMap->SetUserDlgProc(new MiDlgProcQuickSave(pIntf));
#endif
    if (m_pRendererPMap)
        m_pRendererPMap->SetUserDlgProc(new MiDlgProcRenderer(this));
    if (m_pInteractionPMap)
        m_pInteractionPMap->SetUserDlgProc(new MiDlgProcInteraction(this));
    CHECK_MEMORY();

}
    
//---------------------------------------------------------------------------
void MiViewerPlugin::EndEditParams(Interface* pIntf, IUtil* pIUtil) 
{
    CHECK_MEMORY();
    m_iFlags = 0;

    NiMAXOptions::WriteOptions(GetCOREInterface());

    if (m_pAboutPMap)
    {
        if (IsRollupPanelOpen(m_pAboutPMap->GetHWnd()))
            m_iFlags |= ROLLUP11_OPEN;
        DestroyCPParamMap(m_pAboutPMap); 
        m_pAboutPMap = NULL;
    }

#ifdef QUICKSAVE
    if (m_pQuickSavePMap)
    {
        if (IsRollupPanelOpen(m_pQuickSavePMap->GetHWnd()))
            m_iFlags |= ROLLUP2_OPEN;
        DestroyCPParamMap(m_pQuickSavePMap); 
        m_pQuickSavePMap = NULL;
    }
#endif

    if (m_pRendererPMap)
    {
        if (IsRollupPanelOpen(m_pRendererPMap->GetHWnd()))
            m_iFlags |= ROLLUP3_OPEN;
        DestroyCPParamMap(m_pRendererPMap); 
        m_pRendererPMap = NULL;
    }

    if (m_pInteractionPMap)
    {
        if (IsRollupPanelOpen(m_pInteractionPMap->GetHWnd()))
            m_iFlags |= ROLLUP4_OPEN; 
        DestroyCPParamMap(m_pInteractionPMap); 
        m_pInteractionPMap = NULL;
    }
    m_pIntf = NULL;
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void MiViewerPlugin::CleanUp()
{
}


//---------------------------------------------------------------------------
Value* DoGamebryoView_cf(Value** arg_list, int count) 
{
    // check we have 1 arg and that it's a string
    check_arg_count(openFile, 1, count);
    type_check(arg_list[0], Integer, "DoGamebryoView ViewerType");
    int iViewerType = arg_list[0]->to_int();

    MiViewerPlugin::View((MiViewerPlugin::ViewerType) iViewerType);
    return &ok;
}

def_visible_primitive( DoGamebryoView,
                      "DoGamebryoView");
//---------------------------------------------------------------------------

