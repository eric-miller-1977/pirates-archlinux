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
#include "MiUtils.h"
#include "NiMAXPerTextureDialog.h"
#include "NiMAX.h"

//
// Static data member initializations :
//

NiMAXPerTextureDialog* NiMAXPerTextureDialog::theDlg = 0;


const char* 
NiMAXPerTextureDialog::ms_aTextureExportSettingStrings[NI_NUM_EXPORT_SETTINGS] = 
{
    "Global settings",
    "Image Defaults",
    "High Color (16 bit)",
    "Compressed (DXT1)",
    "Palettized (8 bit)"   
};

// L and K - psx2 only


const int NiMAXPerTextureDialog::ms_aIDC_L_EDIT[NUM_PSX2_CHANNELS] = 
{
    IDC_L_EDIT_BASE,
    IDC_L_EDIT_DARK,
    IDC_L_EDIT_DETAIL,
    IDC_L_EDIT_DECAL1,
    IDC_L_EDIT_DECAL2,
    IDC_L_EDIT_GLOW,
    IDC_L_EDIT_GLOSS
};
const int NiMAXPerTextureDialog::ms_aIDC_L_SPIN[NUM_PSX2_CHANNELS] = 
{
    IDC_L_SPIN_BASE,
    IDC_L_SPIN_DARK,
    IDC_L_SPIN_DETAIL,
    IDC_L_SPIN_DECAL1,
    IDC_L_SPIN_DECAL2,
    IDC_L_SPIN_GLOW,
    IDC_L_SPIN_GLOSS
};
const int NiMAXPerTextureDialog::ms_aIDC_K_EDIT[NUM_PSX2_CHANNELS] = 
{
    IDC_K_EDIT_BASE,
    IDC_K_EDIT_DARK,
    IDC_K_EDIT_DETAIL,
    IDC_K_EDIT_DECAL1,
    IDC_K_EDIT_DECAL2,
    IDC_K_EDIT_GLOW,
    IDC_K_EDIT_GLOSS
};
const int NiMAXPerTextureDialog::ms_aIDC_K_SPIN[NUM_PSX2_CHANNELS] = 
{
    IDC_K_SPIN_BASE,
    IDC_K_SPIN_DARK,
    IDC_K_SPIN_DETAIL,
    IDC_K_SPIN_DECAL1,
    IDC_K_SPIN_DECAL2,
    IDC_K_SPIN_GLOW,
    IDC_K_SPIN_GLOSS
};
const int NiMAXPerTextureDialog::ms_aIDC_L_ON[NUM_PSX2_CHANNELS] = 
{
    IDC_L_ON_BASE,
    IDC_L_ON_DARK,
    IDC_L_ON_DETAIL,
    IDC_L_ON_DECAL1,
    IDC_L_ON_DECAL2,
    IDC_L_ON_GLOW,
    IDC_L_ON_GLOSS
};
const int NiMAXPerTextureDialog::ms_aIDC_K_ON[NUM_PSX2_CHANNELS] = 
{
    IDC_K_ON_BASE,
    IDC_K_ON_DARK,
    IDC_K_ON_DETAIL,
    IDC_K_ON_DECAL1,
    IDC_K_ON_DECAL2,
    IDC_K_ON_GLOW,
    IDC_K_ON_GLOSS
};

const int NiMAXPerTextureDialog::m_aiKHandles[NUM_PSX2_CHANNELS] =
{
    sk_k_base,
    sk_k_dark,
    sk_k_detail,
    sk_k_decal1,
    sk_k_decal2,
    sk_k_glow,
    sk_k_gloss
};

const int NiMAXPerTextureDialog::m_aiLHandles[NUM_PSX2_CHANNELS] = 
{
    sk_l_base,
    sk_l_dark,
    sk_l_detail,
    sk_l_decal1,
    sk_l_decal2,
    sk_l_glow,
    sk_l_gloss
};

const int NiMAXPerTextureDialog::m_aiKOnHandles[NUM_PSX2_CHANNELS] = 
{
    sk_kon_base,
    sk_kon_dark,
    sk_kon_detail,
    sk_kon_decal1,
    sk_kon_decal2,
    sk_kon_glow,
    sk_kon_gloss
};

const int NiMAXPerTextureDialog::m_aiLOnHandles[NUM_PSX2_CHANNELS] = 
{
    sk_lon_base,
    sk_lon_dark,
    sk_lon_detail,
    sk_lon_decal1,
    sk_lon_decal2,
    sk_lon_glow,
    sk_lon_gloss
};

const int 
NiMAXPerTextureDialog::m_aiTextureFilenameWinHandles[ NI_NUM_MAP_TYPES] =
{
    IDC_FILE_BASE,
    IDC_FILE_DARK,
    IDC_FILE_DETAIL,
    IDC_FILE_DECAL1,
    IDC_FILE_DECAL2,
    IDC_FILE_GLOW,
    IDC_FILE_GLOSS
};

const int NiMAXPerTextureDialog::m_ai3PassRGBOnHandles[2] = 
{
    sk_ps2_dark_rgb,
    sk_ps2_detail_rgb
};
// End PSX2 Only

const int 
NiMAXPerTextureDialog::m_aiTextureExportSettingsHandles[ NI_NUM_MAP_TYPES] =
{
    sk_base_export,
    sk_dark_export,
    sk_detail_export,
    sk_decal1_export,
    sk_decal2_export,
    sk_glow_export,
    sk_gloss_export
};

const int NiMAXPerTextureDialog::ms_aIDC_TEXTURE_EXPORT[ NI_NUM_MAP_TYPES] = 
{
    IDC_TEXTURE_EXPORT_BASE,
    IDC_TEXTURE_EXPORT_DARK,
    IDC_TEXTURE_EXPORT_DETAIL,
    IDC_TEXTURE_EXPORT_DECAL1,
    IDC_TEXTURE_EXPORT_DECAL2,
    IDC_TEXTURE_EXPORT_GLOW,
    IDC_TEXTURE_EXPORT_GLOSS
};

//---------------------------------------------------------------------------
NiMAXPerTextureDialog::NiMAXPerTextureDialog(ShaderParamDlg * Parent, 
                                                   IParamBlock2* pblock)
{ 
    m_pkParent = Parent;
    m_pblock = pblock;
} 
 



static const int aiMapsToMAXChannels[] = 
{   //BASE  DARK  DETAIL DECAL1 BUMP   GLOSS  GLOW   DECAL2
        0,   1,     2,    3,      -1,     6,    5  ,    -1
};

//---------------------------------------------------------------------------

NiMAXPerTextureDialog::~NiMAXPerTextureDialog()
{ 
    for (int i = 0; i < NUM_PSX2_CHANNELS; i++ )
    {
        ReleaseISpinner(m_pLSpinner[i]);
        ReleaseISpinner(m_pKSpinner[i]);
    }

    m_pkParent = 0;
} 
//---------------------------------------------------------------------------

int NiMAXPerTextureDialog::GetMaxMapType()
{ 
    return NI_NUM_MAP_TYPES;
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetupListBoxItems(HWND hwndCS)
{
    SendMessage(hwndCS, CB_RESETCONTENT, 0L, 0L);

    for (int j = 0; j < NI_NUM_EXPORT_SETTINGS; j++) 
    {
        SendMessage(hwndCS, CB_ADDSTRING, 
                    0L, (LPARAM)(ms_aTextureExportSettingStrings[j]) );
    }
}


//---------------------------------------------------------------------------

int NiMAXPerTextureDialog::GetTextureSettingForMap(MapType map)
{ 
    return m_pblock->GetInt(m_aiTextureExportSettingsHandles[map], 0);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetTextureSettingForMap(MapType map, 
                                  NiMAXShader::TextureExportSetting setting)
{ 
    if(map < 0 || setting < 0)
        return;
    else
        m_pblock->SetValue(m_aiTextureExportSettingsHandles[map], 0, setting);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetTextureMapName(HWND hDlg, MapType map, 
                                              char* filename)
{
    if (map < NI_NUM_MAP_TYPES)
        SetDlgItemText(hDlg,m_aiTextureFilenameWinHandles[map] , filename);
}

 //---------------------------------------------------------------------------

int NiMAXPerTextureDialog::GetLForMap(MapType map)
{ 
    return m_pblock->GetInt(m_aiLHandles[map], 0);
} 

//---------------------------------------------------------------------------

BOOL NiMAXPerTextureDialog::GetLOnForMap(MapType map)
{ 
    return m_pblock->GetInt(m_aiLOnHandles[map], 0) ? true : false;
} 

//---------------------------------------------------------------------------

int NiMAXPerTextureDialog::GetKForMap(MapType map)
{ 
    return m_pblock->GetInt(m_aiKHandles[map], 0);
} 

//---------------------------------------------------------------------------

BOOL NiMAXPerTextureDialog::GetKOnForMap(MapType map)
{ 
    return m_pblock->GetInt(m_aiKOnHandles[map], 0) ? true : false ;;
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetLForMap(MapType map, int value)
{ 
   m_pblock->SetValue(m_aiLHandles[map], 0, value);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetLOnForMap(MapType map, BOOL flag)
{ 
    m_pblock->SetValue(m_aiLOnHandles[map], 0, flag);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetKForMap(MapType map, int value)
{ 
    m_pblock->SetValue(m_aiKHandles[map], 0, value);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetKOnForMap(MapType map, BOOL flag)
{ 
    m_pblock->SetValue(m_aiKOnHandles[map], 0, flag);
} 

//---------------------------------------------------------------------------

BOOL NiMAXPerTextureDialog::GetThreePassRGBDark()
{ 
    return m_pblock->GetInt(sk_ps2_dark_rgb, 0) ? true : false ;
} 

//---------------------------------------------------------------------------

BOOL NiMAXPerTextureDialog::GetThreePassRGBDetail()
{ 
    return m_pblock->GetInt(sk_ps2_detail_rgb, 0) ? true : false ;
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetThreePassRGBDark(BOOL flag)
{ 
    m_pblock->SetValue(sk_ps2_dark_rgb, 0, flag);
} 

//---------------------------------------------------------------------------

void NiMAXPerTextureDialog::SetThreePassRGBDetail(BOOL flag)
{ 
    m_pblock->SetValue(sk_ps2_detail_rgb, 0, flag);
} 

//---------------------------------------------------------------------------
int  NiMAXPerTextureDialog::IDC_ToIndex(int idc, const int ms_aIDCTable[], 
                                        bool isPSX2)
{
    int max = 0;
    if(isPSX2)
        max = NUM_PSX2_CHANNELS;
    else
        max =  NI_NUM_MAP_TYPES;

    for (int i = 0; i < max; i++)
    {
        if (idc == ms_aIDCTable[i])
            return i;
    }
    assert (0);
    return -1;
}
//---------------------------------------------------------------------------
// Our static message handler
// In order to avoid making everything static, I keep a ptr to the actual
// instance of the texture export settings dialog window
BOOL NiMAXPerTextureDialog::PanelProc(HWND hDlg, UINT iMsg, WPARAM wParam, 
                                      LPARAM lParam)
{
    if(theDlg)
    {
        theDlg->HandleMessages(hDlg,iMsg,wParam,lParam);
    }

    switch (iMsg)
    {
        case WM_INITDIALOG:
            theDlg = (NiMAXPerTextureDialog*) lParam;
            CenterWindow(hDlg, GetWindow(hDlg, GW_OWNER));
            theDlg->HandleMessages(hDlg,iMsg,wParam,lParam);
            return TRUE;

        case WM_COMMAND:
            switch(LOWORD(wParam))
            {
                case IDC_OK_BUTTON:
                case WM_CLOSE:
                case WM_DESTROY: 
                   theDlg = NULL;
                   EndDialog(hDlg, TRUE); 
                   break;
            }
    }
    return FALSE;
}

//---------------------------------------------------------------------------
BOOL NiMAXPerTextureDialog::HandleMessages(HWND hDlg, UINT iMsg, WPARAM wParam,
                                         LPARAM lParam)
{
    CHECK_MEMORY();
    int id = LOWORD(wParam);
    int code = HIWORD(wParam);

    int i = 0;
    int iSel = 0;
    int iOn = 0;

    switch (iMsg)
    {
        case WM_INITDIALOG:
            LoadParams(hDlg);
            return TRUE;
            break;
        case WM_COMMAND:
            int iSel;
            switch(id)
            {
                case IDC_TEXTURE_EXPORT_BASE:
                case IDC_TEXTURE_EXPORT_DARK:
                case IDC_TEXTURE_EXPORT_DETAIL:
                case IDC_TEXTURE_EXPORT_DECAL1:
                case IDC_TEXTURE_EXPORT_DECAL2:
                case IDC_TEXTURE_EXPORT_GLOSS:
                case IDC_TEXTURE_EXPORT_GLOW:
                    // Get the index from the windows id code
                    i = IDC_ToIndex(id, ms_aIDC_TEXTURE_EXPORT, false);
                    iSel = SendDlgItemMessage(hDlg, id, CB_GETCURSEL, 0, 0);
                    SetTextureSettingForMap((MapType)i, 
                        (NiMAXShader::TextureExportSetting)iSel);
                    break;
                case IDC_L_ON_BASE:
                case IDC_L_ON_DARK:
                case IDC_L_ON_DETAIL:
                case IDC_L_ON_DECAL1:
                case IDC_L_ON_DECAL2:
                case IDC_L_ON_GLOW:
                case IDC_L_ON_GLOSS:
                    {
                        iOn = IsDlgButtonChecked(hDlg, id);
                        i = IDC_ToIndex(id, ms_aIDC_L_ON, true);
                        SetLOnForMap((MapType) i, iOn);     
                        // Enable/Disable the components associated with the checkbox
                        EnableWindow(GetDlgItem(hDlg,ms_aIDC_L_EDIT[i]),iOn);
                        EnableWindow(GetDlgItem(hDlg, ms_aIDC_L_SPIN[i]), iOn);
                        break;
                    }
                case IDC_K_ON_BASE:
                case IDC_K_ON_DARK:
                case IDC_K_ON_DETAIL:
                case IDC_K_ON_DECAL1:
                case IDC_K_ON_DECAL2:
                case IDC_K_ON_GLOW:
                case IDC_K_ON_GLOSS:
                    {
                        iOn = IsDlgButtonChecked(hDlg, id);
                        i = IDC_ToIndex(id, ms_aIDC_K_ON, true);
                        SetKOnForMap((MapType) i, iOn);
                        // Enable/Disable the components associated with the checkbox
                        EnableWindow(GetDlgItem(hDlg, ms_aIDC_K_EDIT[i]), iOn);
                        EnableWindow(GetDlgItem(hDlg, ms_aIDC_K_SPIN[i]), iOn);
                        break;
                    }
                case IDC_L_EDIT_BASE:
                case IDC_L_EDIT_DARK:
                case IDC_L_EDIT_DETAIL:
                case IDC_L_EDIT_DECAL1:
                case IDC_L_EDIT_DECAL2:
                case IDC_L_EDIT_GLOW:
                case IDC_L_EDIT_GLOSS:
                    {
                        i = IDC_ToIndex(id, ms_aIDC_L_EDIT, true);
                        ISpinnerControl *spin =
                            GetISpinner(GetDlgItem(hDlg, ms_aIDC_L_SPIN[i]));
                        iSel = spin->GetIVal();
                        ReleaseISpinner(spin);
                        SetLForMap((MapType) i, iSel);
                        break;
                    }
                case IDC_K_EDIT_BASE:
                case IDC_K_EDIT_DARK:
                case IDC_K_EDIT_DETAIL:
                case IDC_K_EDIT_DECAL1:
                case IDC_K_EDIT_DECAL2:
                case IDC_K_EDIT_GLOW:
                case IDC_K_EDIT_GLOSS:
                    {
                        i = IDC_ToIndex(id, ms_aIDC_K_EDIT, true);
                        ISpinnerControl *spin =
                            GetISpinner(GetDlgItem(hDlg, ms_aIDC_K_SPIN[i]));
                        iSel = spin->GetIVal();
                        ReleaseISpinner(spin);
                        SetKForMap((MapType) i, iSel);
                        break;
                    }
                case IDC_PS2_DARK_RGB:
                    SetThreePassRGBDark(IsDlgButtonChecked(hDlg, 
                        IDC_PS2_DARK_RGB));
                    break;
                case IDC_PS2_DETAIL_RGB:
                    SetThreePassRGBDetail(IsDlgButtonChecked(hDlg, 
                        IDC_PS2_DETAIL_RGB));
                    break;
                case IDC_OK_BUTTON:
                case WM_CLOSE:
                case WM_DESTROY: 
                   SaveParams(hDlg);
                   break;

            }
            break;
        case CC_SPINNER_CHANGE: 
            if (!theHold.Holding()) 
                theHold.Begin();

            switch (id) 
            {
                case IDC_L_SPIN_BASE: 
                case IDC_L_SPIN_DARK: 
                case IDC_L_SPIN_DETAIL: 
                case IDC_L_SPIN_DECAL1: 
                case IDC_L_SPIN_DECAL2: 
                case IDC_L_SPIN_GLOW: 
                case IDC_L_SPIN_GLOSS: 
                    {
                        i = IDC_ToIndex(id, ms_aIDC_L_SPIN,true);
                        SetLForMap((MapType) i, m_pLSpinner[i]->GetIVal()); 
                        break;
                    }
                case IDC_K_SPIN_BASE: 
                case IDC_K_SPIN_DARK: 
                case IDC_K_SPIN_DETAIL: 
                case IDC_K_SPIN_DECAL1: 
                case IDC_K_SPIN_DECAL2: 
                case IDC_K_SPIN_GLOW: 
                case IDC_K_SPIN_GLOSS: 
                    {
                        i = IDC_ToIndex(id, ms_aIDC_K_SPIN,true);
                        SetKForMap((MapType) i, m_pKSpinner[i]->GetIVal()); 
                        break;
                    }
                    break;
            }
        break;

        case CC_SPINNER_BUTTONDOWN:
            theHold.Begin();
            break;

        case WM_CUSTEDIT_ENTER:
        case CC_SPINNER_BUTTONUP: 
            if (HIWORD(wParam) || iMsg==WM_CUSTEDIT_ENTER) 
                theHold.Accept(GetString(IDS_PARAMCHG));
            else 
                theHold.Cancel();
            break;
    }
    return FALSE;
}


//---------------------------------------------------------------------------
void  NiMAXPerTextureDialog::ShowDialog(HINSTANCE hInstance, IParamBlock2* pblock)
{
    m_pblock = pblock;
    if(NiMAXOptions::IsPS2ViewerAvailable())
    {
        DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_TEXTURE_EXPORT_PSX2), 
            GetActiveWindow(), (DLGPROC)PanelProc , (LPARAM) this);
    }
    else
    {
        DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_TEXTURE_EXPORT), 
            GetActiveWindow(), (DLGPROC)PanelProc , (LPARAM) this);
    }
}

//---------------------------------------------------------------------------
void  NiMAXPerTextureDialog::SaveParams(HWND hDlg)
{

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
 
void  NiMAXPerTextureDialog::LoadParams(HWND hDlg)
{
    // Setup the ComboBoxes
    HWND hwndCS;
    for(int i = 0; i <  NI_NUM_MAP_TYPES; i++)
    {
        hwndCS = GetDlgItem(hDlg, ms_aIDC_TEXTURE_EXPORT[i]);
        SetupListBoxItems(hwndCS);
        SendMessage(hwndCS, CB_SETCURSEL, 
            GetTextureSettingForMap((MapType) i), 0L);
    }
    
    Shader* pks = m_pkParent->GetShader() ;
    CheckForMapsDlg kcheck(pks);
    pks->EnumDependents(&kcheck);

    // Make sure that we have found the map in the enumerations
    // Make sure that the map is not equal to null
    if(kcheck.bfound && kcheck.m_pkmap != NULL )
    {
        // Should probably check to make sure this is a StdMat 
        // before we cast
        StdMat2* pkmaterial = ((StdMat2*) (kcheck.m_pkmap));
        // Make sure we survived the cast
        if(pkmaterial)
        {
            SetTextureMapName(hDlg, DECAL2, "None");
            for(int i = 0; i <  NI_NUM_MAP_TYPES; i++)
            {
                
                if(pkmaterial->GetMapState(i) == 2)
                // 0 = no map, 1 = disable, 2 = mapon
                {
                    TSTR filename = pkmaterial->GetMapName(i);
                    if(filename != NULL)
                    {
                        if(aiMapsToMAXChannels[i] == DECAL1)
                        {
                            Texmap *pktmap = pkmaterial->GetSubTexmap(S_DECAL);
                            Class_ID id = pktmap->ClassID();

                            if (( id == Class_ID(MIX_CLASS_ID, 0) ||
                                  id == Class_ID(COMPOSITE_CLASS_ID, 0) ||
                                  id == Class_ID(RGBMULT_CLASS_ID, 0)) &&
                                  pktmap->NumSubTexmaps() > 1) 
                            {
                                Texmap* pksubtmap = pktmap->GetSubTexmap(0);
                                /*if(pksubtmap->ClassID() == Class_ID(BMTEX_CLASS_ID,0))
                                    filename = ((BitmapTex*)pksubtmap)->GetMapName();
                                else*/
                                filename = pksubtmap->GetName();
                                pksubtmap = pktmap->GetSubTexmap(1);
                                /*if(pksubtmap->ClassID() == Class_ID(BMTEX_CLASS_ID,0))
                                {
                                    SetTextureMapName(hDlg, DECAL2, 
                                                ((BitmapTex*)pksubtmap)->GetMapName()); 
                                }
                                else
                                {*/
                                SetTextureMapName(hDlg, DECAL2, 
                                                pksubtmap->GetName());
                                //}

                            }
                            else
                                SetTextureMapName(hDlg, DECAL2, "None");
                        }
                        

                        SetTextureMapName(hDlg,(MapType) aiMapsToMAXChannels[i], filename);
                    }
                }
                else if(aiMapsToMAXChannels[i] != -1)
                {
                    SetTextureMapName(hDlg,(MapType)aiMapsToMAXChannels[i], "None");
                }
            }
        }
       
        // PlayStation2 Only
        // Set up the L&K spinners and enable/disable them based on
        // checkbox settings in the the paramblock
        for (int i = 0; i < NUM_PSX2_CHANNELS; i++ )
        {
            int iLMin = 0, iLMax = 3;
            int iKMin = -2047, iKMax = 2047;

            // L
            m_pLSpinner[i] = SetupIntSpinner(hDlg, ms_aIDC_L_SPIN[i], 
                ms_aIDC_L_EDIT[i], iLMin,iLMax, GetLForMap((MapType) i));

            // K
            m_pKSpinner[i] = SetupIntSpinner(hDlg, ms_aIDC_K_SPIN[i], 
                ms_aIDC_K_EDIT[i], iKMin, iKMax, GetKForMap((MapType) i));

            int iLOn = GetLOnForMap((MapType)i);
            int iKOn = GetKOnForMap((MapType)i);
 
            CheckDlgButton(hDlg, ms_aIDC_L_ON[i], iLOn);
            CheckDlgButton(hDlg, ms_aIDC_K_ON[i], iKOn);

            EnableWindow(GetDlgItem(hDlg, ms_aIDC_L_EDIT[i]), iLOn);
            EnableWindow(GetDlgItem(hDlg, ms_aIDC_L_SPIN[i]), iLOn);
            EnableWindow(GetDlgItem(hDlg, ms_aIDC_K_EDIT[i]), iKOn);
            EnableWindow(GetDlgItem(hDlg, ms_aIDC_K_SPIN[i]), iKOn);

        }

        CheckDlgButton(hDlg, IDC_PS2_DARK_RGB, GetThreePassRGBDark());
        CheckDlgButton(hDlg, IDC_PS2_DETAIL_RGB,GetThreePassRGBDetail());

    }
}