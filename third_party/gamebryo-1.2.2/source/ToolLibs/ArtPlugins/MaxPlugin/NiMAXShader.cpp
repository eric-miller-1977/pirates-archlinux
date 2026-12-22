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
#include "NiMAXShader.h"
#include "NiMAXShaderDialog.h"
#include "NiMAXShaderClassDesc.h"
#include "MiViewerPlugin.h"
#include "MiUtils.h"

//---------------------------------------------------------------------------
NiMAXShaderClassDesc NIShaderCD;

//---------------------------------------------------------------------------
// The order of the following parameters is:
//
//      the permanent position independent id of the parameter
//      the internal name
//      the param type
//      table size - only if the param type is one of the table types
//      flags - P_ANIMATABLE indicates the parameter can be animated
//      the localized name for the parameters (in the string table)
//
// these mandatory fields are followed by a bunch of optional fields
// (e.g. p_default) which are terminated by and "end"

#define L_DEFAULT 0
#define K_DEFAULT -275
static ParamBlockDesc2 shader_param_blk ( shader_params, 
                                         _T("shaderParameters"),  
                                         0, &NIShaderCD, 
                                         P_AUTO_CONSTRUCT, 0, 
    // params
    sk_amb, _T("ambient"), TYPE_RGBA, P_ANIMATABLE, IDS_NI_AMBIENT, 
        p_default, Color(1.0f, 0.0f, 0.0f), 
        end,
    sk_diff, _T("diffuse"), TYPE_RGBA, P_ANIMATABLE, IDS_NI_DIFFUSE, 
        p_default, Color(0.0f, 1.0f, 0.0f), 
        end,
    sk_spec, _T("specular"), TYPE_RGBA, P_ANIMATABLE, IDS_NI_SPECULAR, 
        p_default, Color(0.0f, 0.0f, 1.0f), 
        end,
    sk_emit, _T("emittance"), TYPE_RGBA, P_ANIMATABLE, IDS_NI_EMITTANCE, 
        p_default, Color(0.0f, 0.0f, 0.0f), 
        end,
    sk_shininess, _T("shininess"), TYPE_FLOAT, P_ANIMATABLE, 
                IDS_NI_SHININESS, 
        p_default, 10.0f,
        p_range,    0.0f, 128.0f,
        p_ui,       TYPE_SPINNER, EDITTYPE_FLOAT, 
                        IDC_SHININESS_EDIT, IDC_SHININESS_SPIN, 0.01f,
        end,
    sk_alpha, _T("alpha"), TYPE_PCNT_FRAC, P_ANIMATABLE, IDS_NI_ALPHA, 
        p_default, 1.0f,
        p_range,    0.0f, 1.0f,
        end,
    sk_bump_magnitude, _T("Magnitude"), TYPE_FLOAT, P_ANIMATABLE, 
                IDS_NI_BUMP_MAGNITUDE, 
        p_default, 1.0f,
        p_range,    -2.0f, 2.0f,
        p_ui,       TYPE_SPINNER, EDITTYPE_FLOAT, 
                        IDC_BUMP_MAGNITUDE_EDIT, IDC_BUMP_MAGNITUDE_SPIN, 0.01f,
        end,
    sk_luma_scale, _T("Luma Scale"), TYPE_FLOAT, P_ANIMATABLE, 
                IDS_NI_LUMA_SCALE, 
        p_default, 1.0f,
        p_range,    0.0f, 1.0f,
        p_ui,       TYPE_SPINNER, EDITTYPE_FLOAT, 
                        IDC_LUMA_SCALE_EDIT, IDC_LUMA_SCALE_SPIN, 0.01f,
        end,
    sk_luma_offset, _T("Luma Offset"), TYPE_FLOAT, P_ANIMATABLE, 
                IDS_NI_LUMA_OFFSET, 
        p_default, 0.0f,
        p_range,    0.0f, 1.0f,
        p_ui,       TYPE_SPINNER, EDITTYPE_FLOAT, 
                        IDC_LUMA_OFFSET_EDIT, IDC_LUMA_OFFSET_SPIN, 0.01f,
        end, 
    sk_test_ref, _T("TestRef"), TYPE_INT, P_ANIMATABLE, IDS_NI_TEST_REF, 
        p_default, 0,
        p_range,    0, 255,
        end,
    sk_srcBlend, _T("srcBlend"), TYPE_INT, 0,   IDS_NI_SRC_BLEND,   
        p_default,      6, 
        p_ui,           TYPE_INTLISTBOX, IDC_ALPHA_SRC_MODE, 0, 
        end, 
    sk_destBlend, _T("destBlend"), TYPE_INT, 0, IDS_NI_DEST_BLEND,  
        p_default,      7, 
        p_ui,           TYPE_INTLISTBOX, IDC_ALPHA_DEST_MODE, 0, 
        end,
    sk_testmode, _T("TestMode"), TYPE_INT, 0,   IDS_NI_TEST_MODE,   
        p_default,      4, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEST_MODE2, 0, 
        end, 
    sk_alphatest_enable, _T("AlphaTestEnable"), TYPE_BOOL, P_ANIMATABLE, 
                                            IDS_NI_ALPHATESTENABLE,     
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_ALPHATESTING_ON, 
        end,
    sk_applyMode, _T("ApplyMode"), TYPE_INT, 0, IDS_NI_APPLY_MODE,  
        p_default,      2, 
        p_ui,           TYPE_INTLISTBOX, IDC_APPLY_MODE, 0, 
        end, 
    sk_srcVertexMode, _T("SrcVertexMode"), TYPE_INT, 0, 
                                              IDS_NI_SRC_VERTEX_MODE,   
        p_default,      2, 
        p_ui,           TYPE_INTLISTBOX, IDC_SRC_MODE, 0, 
        end, 
    sk_lightingMode, _T("LightingMode"), TYPE_INT, 0,   IDS_NI_LIGHTING_MODE,
        p_default,      1, 
        p_ui,           TYPE_INTLISTBOX, IDC_LIGHT_MODE, 0, 
        end, 
    sk_vertexColors_enable, _T("VertexColorsEnable"), TYPE_BOOL, 
                                    P_ANIMATABLE, IDS_NI_VERTEXCOLORENABLE,
        p_default,      TRUE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_VERTEXCOLORS_ON, 
        end,
    sk_specular_enable, _T("SpecularEnable"), TYPE_BOOL, P_ANIMATABLE, 
                                                    IDS_NI_SPECULARENABLE,  
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_SPECULAR_ON, 
        end,
    sk_no_sorter, _T("NoSorter"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_NOSORTER,
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_NOSORTER, 
        end,
    sk_dither, _T("Dither"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_DITHER,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_DITHER, 
        end,

    // L
    // base
    sk_l_base, _T("L"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_BASE, IDC_L_SPIN_BASE, 1.0f,
        end,
        // 2 - dark
    sk_l_dark, _T("L2"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L2, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_DARK, IDC_L_SPIN_DARK, 1.0f,
        end,
        // 3 - detail 
    sk_l_detail, _T("L3"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L3, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_DETAIL, IDC_L_SPIN_DETAIL, 1.0f,
        end,
        // 4 - decal 1
    sk_l_decal1, _T("L4"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L4, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_DECAL1, IDC_L_SPIN_DECAL1, 1.0f,
        end,
        // 5 - decal 2
    sk_l_decal2, _T("L5"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L5, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_DECAL2, IDC_L_SPIN_DECAL2, 1.0f,
        end,
        // 6 - glow
    sk_l_glow, _T("L6"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L6, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_GLOW, IDC_L_SPIN_GLOW, 1.0f,
        end,

        // K
        // base
    sk_k_base, _T("K"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_BASE, IDC_K_SPIN_BASE, 1.0f,
        end,
        // 2 - dark
    sk_k_dark, _T("K2"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K2, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_DARK, IDC_K_SPIN_DARK, 1.0f,
        end,
        // 3 - detail 
    sk_k_detail, _T("K3"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K3, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_DETAIL, IDC_K_SPIN_DETAIL, 1.0f,
        end,
        // 4 - decal 1
    sk_k_decal1, _T("K4"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K4, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_DECAL1, IDC_K_SPIN_DECAL1, 1.0f,
        end,
        // 5 - decal 2
    sk_k_decal2, _T("K5"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K5, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_DECAL2, IDC_K_SPIN_DECAL2, 1.0f,
        end,
        // 6 - glow
    sk_k_glow, _T("K6"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K6, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_GLOW, IDC_K_SPIN_GLOW, 1.0f,
        end,

        // LOn
        // base
    sk_lon_base, _T("LOn"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_BASE, 
        end,
        // 2 - dark
    sk_lon_dark, _T("LOn2"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON2,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_DARK, 
        end,
        // 3 - detail 
    sk_lon_detail, _T("LOn3"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON3,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_DETAIL, 
        end,
        // 4 - decal 1
    sk_lon_decal1, _T("LOn4"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON4,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_DECAL1, 
        end,
        // 5 - decal 2
    sk_lon_decal2, _T("LOn5"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON5,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_DECAL2, 
        end,
        // 6 - glow
    sk_lon_glow, _T("LOn6"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON6,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_GLOW, 
        end,

        // KOn
        // base
    sk_kon_base, _T("KOn"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_BASE, 
        end,
        // 2 - dark
    sk_kon_dark, _T("KOn2"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON2,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_DARK, 
        end,
        // 3 - detail 
    sk_kon_detail, _T("KOn3"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON3,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_DETAIL, 
        end,
        // 4 - decal 1
    sk_kon_decal1, _T("KOn4"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON4,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_DECAL1, 
        end,
        // 5 - decal 2
    sk_kon_decal2, _T("KOn5"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON5,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_DECAL2, 
        end,
        // 6 - glow
    sk_kon_glow, _T("KOn6"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON6,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_GLOW, 
        end,
    sk_alphaMode, _T("alphaMode"), TYPE_INT, 0, IDS_NI_ALPHA_MODE,
        p_default,      0, // Automatic
        p_range,        0,  5,
        p_ui,           TYPE_RADIO, 6, IDC_ALPHA_AUTOMATIC, IDC_ALPHA_NONE,
                                       IDC_ALPHA_STANDARD, 
                                       IDC_ALPHA_ADDITIVE, IDC_ALPHA_MULT,
                                       IDC_ALPHA_ADVANCED,
        end,
    sk_ps2_dark_rgb, _T("darkRGB"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_PS2_DARK_RGB,
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_PS2_DARK_RGB, 
        end,

    sk_ps2_detail_rgb, _T("detailRGB"), TYPE_BOOL, P_ANIMATABLE,
            IDS_NI_PS2_DETAIL_RGB,
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_PS2_DETAIL_RGB, 
        end,
    sk_base_export, _T("BaseTextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_BASE,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_BASE, 0, 
        end, 
    sk_dark_export, _T("DarkTextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_DARK,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_DARK, 0, 
        end, 
    sk_detail_export, _T("DetailTextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_DETAIL,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_DETAIL, 0, 
        end, 
    sk_decal1_export, _T("Decal1TextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_DECAL1,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_DECAL1, 0, 
        end, 
    sk_decal2_export, _T("Decal2TextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_DECAL2,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_DECAL2, 0, 
        end, 
    sk_gloss_export, _T("GlossTextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_GLOSS,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_GLOSS, 0, 
        end, 
    sk_glow_export, _T("GlowTextureExport"), TYPE_INT, 0,   IDS_NI_TEXPORT_GLOW,   
        p_default,      0, 
        p_ui,           TYPE_INTLISTBOX, IDC_TEXTURE_EXPORT_GLOW, 0, 
        end, 
    sk_shader_name, _T("CustomShader"), TYPE_STRING, 0, IDS_NI_SHADER_NAME,
        p_default,      NI_DEFAULT_SHADER_NAME,
        end,
    sk_shader_viewer_technique, _T("ShaderViewerTechnique"), TYPE_INT, 0, 
        IDS_NI_VIEWER_TECHNIQUE_NAME,
        p_default,      NI_DEFAULT_SHADER_TECHNIQUE_INDEX,
        end,
    sk_shader_export_technique, _T("ShaderExportTechnique"), TYPE_INT, 0, 
        IDS_NI_EXPORT_TECHNIQUE_NAME,
        p_default,      NI_DEFAULT_SHADER_TECHNIQUE_INDEX,
        end,
    sk_use_normal_maps, _T("UseNormalMaps"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_USENORMALMAPS,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_NORMAL_MAP_CHECK, 
        end,
    sk_normal_map_technique, _T("NormalMapTechnique"), TYPE_INT, 0, 
        IDS_NI_NORMALMAP_TECHNIQUE_NAME,
        p_default,      0,
        end,
    // In order to make life easier for ourselves, we're adding Gloss L&K settings
    // to the end of this parameter block..
    sk_l_gloss, _T("L7"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_L7, 
        p_default,  L_DEFAULT,
        p_range,    0, 3,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_L_EDIT_GLOSS, IDC_L_SPIN_GLOSS, 1.0f,
        end,
    sk_lon_gloss, _T("LOn7"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_LON7,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_L_ON_GLOSS, 
        end,
    sk_k_gloss, _T("K7"), TYPE_INT, P_ANIMATABLE, 
                IDS_NI_K7, 
        p_default,  K_DEFAULT,
        p_range,    -2047, 2047,
        p_ui,       TYPE_SPINNER, EDITTYPE_INT, 
                    IDC_K_EDIT_GLOSS, IDC_K_SPIN_GLOSS, 1.0f,
        end,
    sk_kon_gloss, _T("KOn7"), TYPE_BOOL, P_ANIMATABLE, IDS_NI_KON7,    
        p_default,      FALSE, 
        p_ui,           TYPE_SINGLECHEKBOX, IDC_K_ON_GLOSS, 
        end,

    end
);
//---------------------------------------------------------------------------
// Create the dialog panels themselves
#if MAX_RELEASE < 4000
ShaderParamDlg* NiMAXShader::CreateParamDialog(HWND hOldRollup, 
    HWND hwMtlEdit, IMtlParams *imp, StdMat2* theMtl, int rollupOpen ) 
#else
ShaderParamDlg* NiMAXShader::CreateParamDialog(HWND hOldRollup, 
    HWND hwMtlEdit, IMtlParams *imp, StdMat2* theMtl, int rollupOpen, int t) 
#endif
{
    CHECK_MEMORY();
    Interval v;
    Update(imp->GetTime(),v);
    
    CHECK_MEMORY();
    NiMAXShaderDialog *pDlg = new NiMAXShaderDialog(hwMtlEdit, imp);
    CHECK_MEMORY();
    pDlg->SetThings( theMtl, this  );
    CHECK_MEMORY();
    TCHAR* dlgTemplate;

    //Commented out by Shaun Kime 6-25-01 because all PSX2 functionality
    //was moved to the Texture Export dialog box
    /*if (IsPSX2Available())
    {
        dlgTemplate = MAKEINTRESOURCE(IDD_NETIMMERSE_SHADER_PSX2);
    }
    else
    {*/
        dlgTemplate = MAKEINTRESOURCE(IDD_NETIMMERSE_SHADER);
    //}


    CHECK_MEMORY();
    // If it already exists, replace it
    if ( hOldRollup ) 
    {
        pDlg->m_hRollup = imp->ReplaceRollupPage( 
            hOldRollup,
            hInstance,
            dlgTemplate,
            GamebryoShaderDlgProc, 
            GetString(IDS_NETIMMERSE_DESC),
            (LPARAM)pDlg , 
            rollupOpen);
    } 
    else
    {
        // otherwise, add one
        pDlg->m_hRollup = imp->AddRollupPage( 
            hInstance,
            dlgTemplate,
            GamebryoShaderDlgProc, 
            GetString(IDS_NETIMMERSE_DESC), 
            (LPARAM)pDlg , 
            rollupOpen);
    }

    CHECK_MEMORY();
    return (ShaderParamDlg*)pDlg;   
}

//---------------------------------------------------------------------------
// Update the UI
RefResult NiMAXShader::NotifyRefChanged(Interval changeInt, 
                                        RefTargetHandle hTarget, 
                                        PartID& partID, 
                                        RefMessage message ) 
{
    switch (message) 
    {
        case REFMSG_CHANGE:
            m_validInterval.SetEmpty();
            if (hTarget == m_pblock)
            {
                // update UI if paramblock changed, possibly from scripter
                ParamID changingParam = m_pblock->LastNotifyParamID();
                // reload the dialog if present
                if (m_pDlg)
                    m_pDlg->UpdateDialog(changingParam);

                // notify our dependents that we've changed
                NotifyChanged();
            }
            break;
    }
    CHECK_MEMORY();

    return(REF_SUCCEED);
}

//---------------------------------------------------------------------------
ClassDesc * 
GetGamebryoShaderDesc()
{ 
    return &NIShaderCD; 
}
//---------------------------------------------------------------------------
NiMAXShader::NiMAXShader() 
{ 
    m_pblock = NULL; 
    m_pDlg = NULL; 
    m_curTime = 0;
    m_validInterval.SetEmpty(); 
    m_diffuse = m_decal = m_bump = m_gloss = m_glow = Color(0.0f, 0.0f, 0.0f);
    m_dark = m_detail = Color(1.0f, 1.0f, 1.0f);
}

//---------------------------------------------------------------------------
// Cloning and coping standard parameters
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
void NiMAXShader::CopyStdParams( Shader* pFrom )
{
    CHECK_MEMORY();
    // We don't want to see this parameter copying in macrorecorder
    macroRecorder->Disable(); 

    SetAmbientClr( pFrom->GetAmbientClr(0,0), m_curTime );
    SetDiffuseClr( pFrom->GetDiffuseClr(0,0), m_curTime );

    macroRecorder->Enable();
    m_validInterval.SetEmpty();  
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
RefTargetHandle NiMAXShader::Clone( RemapDir &remap )
{
    CHECK_MEMORY();
    NiMAXShader* pNew = new NiMAXShader();

    pNew->ReplaceReference(0, remap.CloneRef(m_pblock));
    pNew->m_validInterval.SetEmpty();    
    pNew->m_ambient = m_ambient;
    pNew->m_diffuse = m_diffuse;
    pNew->m_specular = m_specular;
    pNew->m_emittance = m_emittance;
    pNew->m_fShininess = m_fShininess;
    pNew->m_fBumpMagnitude = m_fBumpMagnitude;
    pNew->m_fLumaOffset = m_fLumaOffset;
    pNew->m_fLumaScale = m_fLumaScale;
    pNew->m_fAlpha = m_fAlpha;
    pNew->m_ucTestRef = m_ucTestRef;
    pNew->m_iSrcBlend = m_iSrcBlend;
    pNew->m_iDestBlend = m_iDestBlend;
    pNew->m_iAlphaTestMode = m_iAlphaTestMode;
    pNew->m_bAlphaTestOn = m_bAlphaTestOn;
    pNew->m_iApplyMode = m_iApplyMode;
    pNew->m_iSrcVertexMode = m_iSrcVertexMode;
    pNew->m_iLightingMode = m_iLightingMode;
    pNew->m_bVertexColorsOn = m_bVertexColorsOn;
    pNew->m_bSpecularOn = m_bSpecularOn;
    pNew->m_bNoSorter = m_bNoSorter;
    pNew->m_bDither = m_bDither;
    pNew->m_iAlphaMode = m_iAlphaMode;
    pNew->m_bDarkRGB = m_bDarkRGB;
    pNew->m_bDetailRGB = m_bDetailRGB;

    for (int i = 0; i < NiMAXShader::LK_SLOTS; i++ )
    {
        pNew->m_iL[i] = m_iL[i];
        pNew->m_iK[i] = m_iK[i];
        pNew->m_bLOn[i] = m_bLOn[i];
        pNew->m_bKOn[i] = m_bKOn[i];
    }

    CHECK_MEMORY();
    return (RefTargetHandle) pNew;
}

//---------------------------------------------------------------------------
// Shader state
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
void NiMAXShader::Update(TimeValue t, Interval &valid) 
{
    CHECK_MEMORY();
    float fTemp;
    Point3 p;
    int iTemp;

    if (!m_validInterval.InInterval(t)) 
    {
        m_validInterval.SetInfinite();

        m_pblock->GetValue( sk_amb, t, p, m_validInterval );
        Color kCol = Color(p.x,p.y,p.z);
        m_ambient = Bound(kCol);

        m_pblock->GetValue( sk_diff, t, p, m_validInterval );
        kCol = Color(p.x,p.y,p.z);
        m_diffuse = Bound(kCol);

        m_pblock->GetValue( sk_spec, t, p, m_validInterval );
        kCol = Color(p.x,p.y,p.z);
        m_specular = Bound(kCol);

        m_pblock->GetValue( sk_emit, t, p, m_validInterval );
        kCol = Color(p.x,p.y,p.z);
        m_emittance = Bound(kCol);
        
        m_pblock->GetValue( sk_shininess, t, fTemp, m_validInterval );
        m_fShininess = Bound(fTemp, 0.0f, 128.0f);

        m_pblock->GetValue( sk_alpha, t, fTemp, m_validInterval );
        m_fAlpha = Bound(fTemp);

        m_pblock->GetValue( sk_bump_magnitude, t, fTemp, m_validInterval );
        m_fBumpMagnitude = Bound(fTemp, -2.0f, 2.0f);
        m_pblock->GetValue( sk_luma_offset, t, fTemp, m_validInterval) ;
        m_fLumaOffset = Bound(fTemp, 0.0f, 1.0f);
        m_pblock->GetValue( sk_luma_scale, t, fTemp, m_validInterval );
        m_fLumaScale = Bound(fTemp, 0.0f, 1.0f);
        
        m_pblock->GetValue( sk_test_ref, t, iTemp, m_validInterval);
        m_ucTestRef = iTemp;

        m_iSrcBlend = m_pblock->GetInt(sk_srcBlend);

        m_iDestBlend = m_pblock->GetInt(sk_destBlend);

        m_iAlphaMode = m_pblock->GetInt(sk_alphaMode);

        m_pblock->GetValue( sk_testmode, t, iTemp, m_validInterval);
        m_iAlphaTestMode = iTemp;

        m_bAlphaTestOn = m_pblock->GetInt(sk_alphatest_enable) ? true : false;

        m_pblock->GetValue( sk_applyMode, t, iTemp, m_validInterval);
        m_iApplyMode = iTemp;

        m_pblock->GetValue( sk_srcVertexMode, t, iTemp, m_validInterval);
        m_iSrcVertexMode = iTemp;

        m_pblock->GetValue( sk_lightingMode, t, iTemp, m_validInterval);
        m_iLightingMode = iTemp;

        m_bVertexColorsOn = 
            m_pblock->GetInt(sk_vertexColors_enable) ? true : false;
        m_bSpecularOn = m_pblock->GetInt(sk_specular_enable) ? true : false;
        m_bNoSorter = m_pblock->GetInt(sk_no_sorter) ? true : false;
        m_bDither = m_pblock->GetInt(sk_dither) ? true : false;

        // psx2 only
        for (int i = 0; i < NiMAXShader::LK_SLOTS; i++)
        {
            int iLSlot   = i + sk_l_base;
            int iKSlot   = i + sk_k_base;
            int iLOnSlot = i + sk_lon_base;
            int iKOnSlot = i + sk_kon_base;

            if (i == LK_GLOSS)
            {
                iLSlot   = sk_l_gloss;
                iKSlot   = sk_k_gloss;
                iLOnSlot = sk_lon_gloss;
                iKOnSlot = sk_kon_gloss;
            }

            m_pblock->GetValue( iLSlot, t, iTemp, m_validInterval);
            m_iL[i] = (int)Bound((float)iTemp, 0.0f, 3.0f);
            m_pblock->GetValue( iKSlot, t, iTemp, m_validInterval);
            m_iK[i] = (int)Bound((float)iTemp, -2047, 2047);
            m_bLOn[i] = m_pblock->GetInt(iLOnSlot) ? true : false;
            m_bKOn[i] = m_pblock->GetInt(iKOnSlot) ? true : false;

        }
        m_bDarkRGB = m_pblock->GetInt(sk_ps2_dark_rgb) ? true : false;
        m_bDetailRGB = m_pblock->GetInt(sk_ps2_detail_rgb) ? true : false;

        // end psx2 only

        m_curTime = t;
    }

    valid &= m_validInterval;
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXShader::Reset()
{
    CHECK_MEMORY();
    // Create and intialize paramblock2
    NIShaderCD.MakeAutoParamBlocks(this);   
   // NITexExportCD.MakeAutoParamBlocks(this);

    m_validInterval.SetEmpty();
    SetAmbientClr( Color(1.0f,0.0f,0.0f), 0 );
    SetDiffuseClr( Color(0.0f,1.0f,0.0f), 0 );
    NiStdMat * pkMat = GetMtl();
    if (pkMat)
    {
        Color color = pkMat->GetDiffuse(0);
        Color defaultColor = Color(0.588235f, 0.588235f, 0.588235f);

        if (NiOptimize::CloseTo(color.r, defaultColor.r) && 
            NiOptimize::CloseTo(color.g, defaultColor.g) &&
            NiOptimize::CloseTo(color.b, defaultColor.b))
        {
            pkMat->SetDiffuse(Color(1.0f, 1.0f, 1.0f), 0);
        }
        color = pkMat->GetAmbient(0);
        if (NiOptimize::CloseTo(color.r, defaultColor.r) && 
            NiOptimize::CloseTo(color.g, defaultColor.g) &&
            NiOptimize::CloseTo(color.b, defaultColor.b))
        {
            pkMat->SetAmbient(Color(0.0f, 0.0f, 0.0f), 0);
        }
        
    }
    SetSpecularClr( Color(0.0f,0.0f,1.0f), 0 );
    SetEmittance( Color(0.0f,0.0f,0.0f), 0 );
    SetShininess( 10.0f,0);   
    SetAlpha( 1.0f,0);   
    SetTestRef( 0, 0);
    SetSrcBlend( NiAlphaProperty::ALPHA_SRCALPHA, 0);
    SetDestBlend( NiAlphaProperty::ALPHA_INVSRCALPHA, 0); 
    SetAlphaMode(0, 0);         // automatic
    SetAlphaTestMode( 4, 0);    // greater
    SetAlphaTestOn(false, 0);
    SetTextureApplyMode(2, 0);  // modulate
    SetSourceVertexMode(2, 0);  // amb_diff
    SetLightingMode(1, 0);      // e_a_d
    SetVertexColorsOn(true, 0);
    SetSpecularOn(false, 0);
    SetNoSorter(false, 0);
    SetDither(false, 0);

    // psx2 only
    for (int i = 0; i < NiMAXShader::LK_SLOTS; i++)
    {
        this->
        SetL(0,0, (NiMAXShader::LKSlot) i);
        SetK(-200, 0, (NiMAXShader::LKSlot) i);
        SetLOn(false,0, (NiMAXShader::LKSlot) i);
        SetKOn(false,0, (NiMAXShader::LKSlot) i);
    }
    SetDarkRGB(false, 0);
    SetDetailRGB(false, 0);
    // end psx2 only
    CHECK_MEMORY();
}


//---------------------------------------------------------------------------
// Shader load/save
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#define SHADER_VERS_CHUNK 0x6500

IOResult NiMAXShader::Save(ISave *isave) 
{ 
   CHECK_MEMORY();
   ULONG nb;

    isave->BeginChunk(SHADER_VERS_CHUNK);
    int version = NI_MAX_SHADER_VERSION;
    isave->Write(&version,sizeof(version),&nb);         
    isave->EndChunk();
    CHECK_MEMORY();

    return IO_OK;
}       

//---------------------------------------------------------------------------
// This class exists as a callback that runs through the enumerated 
// dependents, looking for a Material. It stores the Material if it finds it
// and returns. This is done to fit in with Max's scheme of finding dependents
class CheckForMapsDlg : public DependentEnumProc 
{
    public:     
        BOOL bfound;
        ReferenceMaker *m_pkme;
        ReferenceMaker *m_pkmap;
        CheckForMapsDlg(ReferenceMaker *m) 
        {
            bfound = FALSE;
            m_pkme = m;
            m_pkmap = NULL;
        }
        int proc(ReferenceMaker *rmaker) 
        {
            if (rmaker==m_pkme) 
                return 0;
            if (rmaker->SuperClassID()==SClass_ID(MATERIAL_CLASS_ID)) 
            {
                bfound = TRUE;
                m_pkmap = rmaker;
                return 1;
            }
            return 0;
        }
};
//---------------------------------------------------------------------------
// This callback exists solely to initialize values that did not exist in
// the previous version of the NiMAXShader
class NiMAXShaderCB: public PostLoadCallback 
{
    public:
        NiMAXShader *m_pks;
        int iloadVersion;
        NiMAXShaderCB(NiMAXShader *newS, int loadVers) 
        { 
            m_pks = newS; 
            iloadVersion = loadVers; 
        }
        void proc(ILoad *iload) 
        {
            m_pks->AddRedefineShaderCustAttribCallback();
            
            if (iloadVersion < 2)
            {
                // set values that were previously stored outside the PB
                // In order to locate the Material, we must search through all 
                // references to our shader. This is done in the CheckForMapsDlg
                // class.
                CheckForMapsDlg kcheck(m_pks);
                m_pks->EnumDependents(&kcheck);
                // Make sure that we have found the map in the enumerations
                // Make sure that the map is not equal to null
                if(kcheck.bfound && kcheck.m_pkmap != NULL)
                {
                    // Should probably check to make sure this is a StdMat 
                    // before we cast
                    StdMat* pkmaterial = ((StdMat*) (kcheck.m_pkmap));
                    // Make sure we survived the cast
                    if(pkmaterial != NULL)
                    {
                        // Get the bump map amount from the previous version
                        // setup the current bump map magnitude based on the old 
                        // amount
                        float fBumpAmt = pkmaterial->GetTexmapAmt(S_BUMP, 0);
                        m_pks->SetBumpMagnitude(fBumpAmt );
                    }
                }
                CHECK_MEMORY();
            }

            if (iloadVersion < 4)
            {
                if (m_pks->GetNormalMapTechnique() == 
                    NiMAXShader::MAX_NBT_COUNT)
                {
                    m_pks->SetNormalMapTechnique(NiMAXShader::MAX_NBT_ATI);
                }
            }
        }
};

//---------------------------------------------------------------------------

IOResult NiMAXShader::Load(ILoad *iload) 
{ 
    ULONG nb;
    int id;
    int version = 0;

    IOResult res;
    while (IO_OK==(res=iload->OpenChunk())) 
    {
        switch(id = iload->CurChunkID())  
        {
            case SHADER_VERS_CHUNK:
                res = iload->Read(&version,sizeof(version), &nb);
                break;
        }
        iload->CloseChunk();
        if (res!=IO_OK) 
            return res;
    }

    CHECK_MEMORY();
    iload->RegisterPostLoadCallback(new NiMAXShaderCB(this, version));
    if(version < NI_MAX_SHADER_VERSION)
    {
        iload->SetObsolete();
    }
    return IO_OK;
}

//---------------------------------------------------------------------------
TCHAR* NiMAXShader::GetShaderName()
{
    CHECK_MEMORY();
    TCHAR* pcName = m_pblock->GetStr(sk_shader_name);
    int iLen = strlen(pcName);
    TCHAR* pcCopiedName = new TCHAR[iLen + 1];
    sprintf(pcCopiedName, "%s", pcName);
    return pcCopiedName;
}
//---------------------------------------------------------------------------
void NiMAXShader::SetShaderName(TCHAR* pcWhichShader)
{
    TCHAR* pcShaderName = new TCHAR[MAX_PATH];
    sprintf(pcShaderName, pcWhichShader);
    m_pblock->SetValue(sk_shader_name, 0, pcShaderName);
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
unsigned int NiMAXShader::GetViewerShaderTechnique()
{
    CHECK_MEMORY();
    return (unsigned int) m_pblock->GetInt(sk_shader_viewer_technique);
}
//---------------------------------------------------------------------------
unsigned int NiMAXShader::GetExportShaderTechnique()
{
    CHECK_MEMORY();
    return (unsigned int) m_pblock->GetInt(sk_shader_export_technique);
}
//---------------------------------------------------------------------------
void NiMAXShader::SetViewerShaderTechnique(unsigned int uiWhichTechnique)
{
    CHECK_MEMORY();
    m_pblock->SetValue(sk_shader_viewer_technique, 0, (int) uiWhichTechnique);
}
//---------------------------------------------------------------------------
void NiMAXShader::SetExportShaderTechnique(unsigned int uiWhichTechnique)
{
   CHECK_MEMORY();
   m_pblock->SetValue(sk_shader_export_technique, 0, (int) uiWhichTechnique);
}
//---------------------------------------------------------------------------

BOOL NiMAXShader::GetUseNormalMap()
{
    CHECK_MEMORY();
    return (BOOL) m_pblock->GetInt(sk_use_normal_maps);
}
//---------------------------------------------------------------------------

void NiMAXShader::SetUseNormalMap(BOOL bUse)
{
    m_pblock->SetValue(sk_use_normal_maps, 0, (int) bUse);
}
//---------------------------------------------------------------------------

NiMAXShader::NBT_Method NiMAXShader::GetNormalMapTechnique()
{
    CHECK_MEMORY();
    return (NBT_Method) m_pblock->GetInt(sk_normal_map_technique);
}
//---------------------------------------------------------------------------

void NiMAXShader::SetNormalMapTechnique(NBT_Method eWhichTechnique)
{
    if (eWhichTechnique < MAX_NBT_COUNT)
        m_pblock->SetValue(sk_normal_map_technique, 0, (int) eWhichTechnique);
}
//---------------------------------------------------------------------------
unsigned int NiMAXShader::ConvertNiMAXShaderToTechnique(unsigned int uiWhichTechnique)
{
    if (uiWhichTechnique == 0)
        return NiShader::DEFAULT_IMPLEMENTATION;
    else
        return uiWhichTechnique - 1;
}
//---------------------------------------------------------------------------
