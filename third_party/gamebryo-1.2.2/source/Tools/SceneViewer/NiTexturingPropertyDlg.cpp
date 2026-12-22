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

// NiTexturingPropertyDlg.cpp

#include "stdafx.h"
#include "SceneViewer.h"
#include "NiTexturingPropertyDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//---------------------------------------------------------------------------
// CNiTexturingPropertyDlg dialog
//---------------------------------------------------------------------------
CNiTexturingPropertyDlg::CNiTexturingPropertyDlg(CWnd* pParent /*=NULL*/)
    : CNiObjectDlg(CNiTexturingPropertyDlg::IDD, pParent)
{
    //{{AFX_DATA_INIT(CNiTexturingPropertyDlg)
    //}}AFX_DATA_INIT
}
//---------------------------------------------------------------------------
void CNiTexturingPropertyDlg::DoDataExchange(CDataExchange* pDX)
{
    CNiObjectDlg::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(CNiTexturingPropertyDlg)
    DDX_Control(pDX, IDC_TEXTURINGPROP_TEXTURENAME_EDIT, m_wndTextureNameEdit);
    DDX_Control(pDX, IDC_TEXTURINGPROP_TEXTURECLASS_EDIT, m_wndTextureClassEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_WIDTH_EDIT, m_wndWidthEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_TEXTURESET_EDIT, m_wndTextureSetEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_PIXELLAYOUT_COMBO, m_wndPixelLayoutCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MIPMAPMODE_COMBO, m_wndMipMapCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MATRIX11_EDIT, m_wndMatrix11Edit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MATRIX10_EDIT, m_wndMatrix10Edit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MATRIX01_EDIT, m_wndMatrix01Edit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MATRIX00_EDIT, m_wndMatrix00Edit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_MAPLIST, m_wndMapList);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_LUMAOFFSET_EDIT, m_wndLumaOffsetEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_LUMA_SCALE_EDIT, m_wndLumaScaleEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_L_EDIT, m_wndLEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_K_EDIT, m_wndKEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_HEIGHT_EDIT, m_wndHeightEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_FILTERMODE_COMBO, m_wndFilterModeCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_CLAMPMODE_COMBO, m_wndClampModeCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_APPLYMODE_COMBO, m_wndApplyModeCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_ALPHAFORMAT_COMBO, m_wndAlphaFormatCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_TRANSFORM_TYPE_COMBO, m_wndTransformTypeCombo);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_CENTER_U_EDIT, m_wndCenterUOffsetEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_CENTER_V_EDIT, m_wndCenterVOffsetEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_SCALE_U_EDIT, m_wndTilingUEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_SCALE_V_EDIT, m_wndTilingVEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_TRANSLATE_U_EDIT, m_wndTranslateUEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_TRANSLATE_V_EDIT, m_wndTranslateVEdit);
    DDX_Control(pDX, IDC_NITEXTURINGPROPERTY_ROTATE_W_EDIT, m_wndWRotationEdit);
    //}}AFX_DATA_MAP
}
//---------------------------------------------------------------------------
BEGIN_MESSAGE_MAP(CNiTexturingPropertyDlg, CNiObjectDlg)
    //{{AFX_MSG_MAP(CNiTexturingPropertyDlg)
    ON_NOTIFY(NM_CLICK, IDC_NITEXTURINGPROPERTY_MAPLIST, OnClkMapList)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()
//---------------------------------------------------------------------------
// CNiTexturingPropertyDlg message handlers
//---------------------------------------------------------------------------
BOOL CNiTexturingPropertyDlg::OnInitDialog() 
{
    CDialog::OnInitDialog();
    
    if(!NiIsKindOf(NiTexturingProperty, m_pkObj))
        return FALSE;

    m_wndMapList.InsertColumn(0, "Map:");
    CRect rect;
    m_wndMapList.GetWindowRect(&rect);
    int cx = rect.Width();
    m_wndMapList.SetColumnWidth(0, cx-4);

    RebuildMapList();
    m_wndMapList.SetItemState(0,LVIS_SELECTED, LVIS_SELECTED);
    

    m_wndFilterModeCombo.AddString("FILTER_NEAREST");
    m_wndFilterModeCombo.AddString("FILTER_BILERP");
    m_wndFilterModeCombo.AddString("FILTER_TRILERP");
    m_wndFilterModeCombo.AddString("FILTER_NEAREST_MIPNEAREST");
    m_wndFilterModeCombo.AddString("FILTER_NEAREST_MIPLERP");
    m_wndFilterModeCombo.AddString("FILTER_BILERP_MIPNEAREST");

    m_wndClampModeCombo.AddString("CLAMP_S_CLAMP_T");
    m_wndClampModeCombo.AddString("CLAMP_S_WRAP_T");
    m_wndClampModeCombo.AddString("WRAP_S_CLAMP_T");
    m_wndClampModeCombo.AddString("WRAP_S_WRAP_T");

    m_wndApplyModeCombo.AddString("APPLY_REPLACE");
    m_wndApplyModeCombo.AddString("APPLY_DECAL");
    m_wndApplyModeCombo.AddString("APPLY_MODULATE");
    m_wndApplyModeCombo.AddString("APPLY_HILIGHT");
    m_wndApplyModeCombo.AddString("APPLY_HILIGHT2");

    m_wndAlphaFormatCombo.AddString("NONE");
    m_wndAlphaFormatCombo.AddString("BINARY");
    m_wndAlphaFormatCombo.AddString("SMOOTH");
    m_wndAlphaFormatCombo.AddString("ALPHA_DEFAULT");
    
    m_wndPixelLayoutCombo.AddString("PALETTIZED");
    m_wndPixelLayoutCombo.AddString("HIGH_COLOR_16");
    m_wndPixelLayoutCombo.AddString("TRUE_COLOR_32");
    m_wndPixelLayoutCombo.AddString("COMPRESSED");
    m_wndPixelLayoutCombo.AddString("BUMPMAP");
    m_wndPixelLayoutCombo.AddString("PALETTIZED_4");
    m_wndPixelLayoutCombo.AddString("PIX_DEFAULT");
    
    m_wndMipMapCombo.AddString("NO");
    m_wndMipMapCombo.AddString("YES");
    m_wndMipMapCombo.AddString("MIP_DEFAULT");
    
    m_wndTransformTypeCombo.AddString("MAYA");
    m_wndTransformTypeCombo.AddString("MAX");
    m_wndTransformTypeCombo.AddString("NONE");
    

    DoUpdate();
    
    return TRUE;
}
//---------------------------------------------------------------------------
void CNiTexturingPropertyDlg::DoUpdate()
{
    if( m_wndMapList.GetSelectedCount() == 0)
        return;

    char acString[512];
    int iIndex = m_wndMapList.GetNextItem(-1, LVIS_SELECTED);

    if(iIndex == -1 || !NiIsKindOf(NiTexturingProperty, m_pkObj))
        return;

    NiTexturingProperty* pkProp = (NiTexturingProperty*) m_pkObj;

    NiTexturingProperty::Map* pkMap = m_kMapArray.GetAt((unsigned int)iIndex);
    
    if(!pkMap)
        return;

    // Basic info
    NiTexture* pkTexture = pkMap->GetTexture();
    if(!pkTexture)
        return;


    sprintf(acString, "%s", pkTexture->GetRTTI()->GetName());
    m_wndTextureClassEdit.SetWindowText(acString);

    sprintf(acString, "%d", pkMap->GetTextureIndex());
    m_wndTextureSetEdit.SetWindowText(acString);

    if(NiIsKindOf(NiSourceTexture, pkTexture))
    {
        NiSourceTexture* pkSourceTexture = 
            (NiSourceTexture*) pkTexture;

        if(pkSourceTexture->GetFilename())
            sprintf(acString, "%s", pkSourceTexture->GetFilename());
        else
            sprintf(acString, "0x%.8x", (long) pkTexture);
    }
    else if(pkTexture != NULL)
        sprintf(acString, "0x%.8x", (long) pkTexture);

    m_wndTextureNameEdit.SetWindowText(acString);
    
    sprintf(acString, "%d", pkTexture->GetWidth());
    m_wndWidthEdit.SetWindowText(acString);
    sprintf(acString, "%d", pkTexture->GetHeight());
    m_wndHeightEdit.SetWindowText(acString);


    int iPixelLayout = (int)
        pkTexture->GetFormatPreferences().m_ePixelLayout;
    m_wndPixelLayoutCombo.SetCurSel(iPixelLayout);
    m_wndMipMapCombo.SetCurSel((int)
        pkTexture->GetFormatPreferences().m_eMipMapped);
    m_wndAlphaFormatCombo.SetCurSel((int)
        pkTexture->GetFormatPreferences().m_eAlphaFmt);

    m_wndFilterModeCombo.SetCurSel((int)pkMap->GetFilterMode());
    m_wndClampModeCombo.SetCurSel((int)pkMap->GetClampMode());
    m_wndApplyModeCombo.SetCurSel((int)pkProp->GetApplyMode());
    
    // PS 2 MipMapping
    sprintf(acString, "%d", pkMap->GetL());
    m_wndLEdit.SetWindowText(acString);
    sprintf(acString, "%d", pkMap->GetK());
    m_wndKEdit.SetWindowText(acString);

    if(iIndex == m_iBumpMapIndex)
    {
        NiTexturingProperty::BumpMap* pkBumpMap = 
            (NiTexturingProperty::BumpMap*) pkMap;
        sprintf(acString, "%.4f", pkBumpMap->GetBumpMat11());
        m_wndMatrix11Edit.SetWindowText(acString);
        sprintf(acString, "%.4f", pkBumpMap->GetBumpMat10());
        m_wndMatrix10Edit.SetWindowText(acString);
        sprintf(acString, "%.4f", pkBumpMap->GetBumpMat01());
        m_wndMatrix01Edit.SetWindowText(acString);
        sprintf(acString, "%.4f", pkBumpMap->GetBumpMat00());
        m_wndMatrix00Edit.SetWindowText(acString);
        sprintf(acString, "%.4f", pkBumpMap->GetLumaOffset());
        m_wndLumaOffsetEdit.SetWindowText(acString);
        sprintf(acString, "%.4f", pkBumpMap->GetLumaScale());
        m_wndLumaScaleEdit.SetWindowText(acString);
    }
    else
    {
        sprintf(acString, "N/A");
        m_wndMatrix11Edit.SetWindowText(acString);
        m_wndMatrix10Edit.SetWindowText(acString);
        m_wndMatrix01Edit.SetWindowText(acString);
        m_wndMatrix00Edit.SetWindowText(acString);
        m_wndLumaOffsetEdit.SetWindowText(acString);
        m_wndLumaScaleEdit.SetWindowText(acString);
    }

    NiTextureTransform* pkTransform = pkMap->GetTextureTransform();
    if (pkTransform)
    {
        m_wndTransformTypeCombo.SetCurSel((int)pkTransform->GetTransformMethod());

        sprintf(acString, "%f", pkTransform->GetCenter().x);
        m_wndCenterUOffsetEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetCenter().y);
        m_wndCenterVOffsetEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetScale().x);
        m_wndTilingUEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetScale().y);
        m_wndTilingVEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetTranslate().x);
        m_wndTranslateUEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetTranslate().y);
        m_wndTranslateVEdit.SetWindowText(acString);;
        
        sprintf(acString, "%f", pkTransform->GetRotate());
        m_wndWRotationEdit.SetWindowText(acString);;
    }
    else
    {
        m_wndTransformTypeCombo.SetCurSel(2);

        m_wndCenterUOffsetEdit.SetWindowText("");;
        m_wndCenterVOffsetEdit.SetWindowText("");;
        m_wndTilingUEdit.SetWindowText("");;
        m_wndTilingVEdit.SetWindowText("");;
        m_wndTranslateUEdit.SetWindowText("");;
        m_wndTranslateVEdit.SetWindowText("");;
        m_wndWRotationEdit.SetWindowText("");;
    }
}
//---------------------------------------------------------------------------
void CNiTexturingPropertyDlg::RebuildMapList()
{
    if(!NiIsKindOf(NiTexturingProperty, m_pkObj))
        return;

    m_wndMapList.DeleteAllItems();
    m_iBumpMapIndex = -1;
    NiTexturingProperty* pkProp = (NiTexturingProperty*) m_pkObj;
    m_kMapArray.SetSize(pkProp->GetMaps().GetEffectiveSize());

    int nItem = 0;

    if(pkProp->GetBaseMap())
    {
        m_kMapArray.SetAt(nItem, pkProp->GetBaseMap());
        m_wndMapList.InsertItem(nItem++, "Base Map");
    }

    if(pkProp->GetDarkMap())
    {
        m_kMapArray.SetAt(nItem, pkProp->GetDarkMap());
        m_wndMapList.InsertItem(nItem++, "Dark Map");
    }

    if(pkProp->GetDetailMap())
    {
        m_kMapArray.SetAt(nItem, pkProp->GetDetailMap());
        m_wndMapList.InsertItem(nItem++, "Detail Map");
    }

    if(pkProp->GetGlossMap())
    {
        m_kMapArray.SetAt(nItem, pkProp->GetGlossMap());
        m_wndMapList.InsertItem(nItem++, "Gloss Map");
    }

    if(pkProp->GetGlowMap())
    {
        m_kMapArray.SetAt(nItem, pkProp->GetGlowMap());
        m_wndMapList.InsertItem(nItem++, "Glow Map");
    }

    if(pkProp->GetBumpMap())
    {
        m_iBumpMapIndex = nItem;
        m_kMapArray.SetAt(nItem, pkProp->GetBumpMap());
        m_wndMapList.InsertItem(nItem++, "Bump Map");
    }

    int iDecal = 0;
    for(unsigned int ui = 0; ui < pkProp->GetDecalArrayCount();ui++)
    {
        if(pkProp->GetDecalMap(ui))
        {
            char acString[256];
            m_kMapArray.SetAt(nItem, pkProp->GetDecalMap(ui));
            sprintf(acString, "Decal Map %d", iDecal);
            m_wndMapList.InsertItem(nItem++, acString);
        }
    }

}
//---------------------------------------------------------------------------
void CNiTexturingPropertyDlg::OnClkMapList(NMHDR* pNMHDR, LRESULT* pResult)
{
    DoUpdate();
}
//---------------------------------------------------------------------------
