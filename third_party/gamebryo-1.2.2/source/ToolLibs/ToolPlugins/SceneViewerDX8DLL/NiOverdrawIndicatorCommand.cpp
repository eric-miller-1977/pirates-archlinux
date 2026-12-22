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
#include "stdafx.h"  
#include "NiOverdrawIndicatorCommand.h"
#include "NiMain.h"

#if defined (WIN32)
#include <windows.h>
#endif

NiCommandID NiOverdrawIndicatorCommand::ms_kID = 0;
NiWindowRef NiOverdrawIndicatorCommand::m_kWnd = 0;
int NiOverdrawIndicatorCommand::m_iMsgID = 0;
NiScreenPolygonPtr NiOverdrawIndicatorCommand::ms_spBlueLevel = NULL;
NiScreenPolygonPtr NiOverdrawIndicatorCommand::ms_spGreenLevel = NULL;
NiScreenPolygonPtr NiOverdrawIndicatorCommand::ms_spYellowLevel = NULL;
NiScreenPolygonPtr NiOverdrawIndicatorCommand::ms_spRedLevel = NULL;
NiScreenPolygonPtr NiOverdrawIndicatorCommand::ms_spWarning = NULL;
NiStencilPropertyPtr NiOverdrawIndicatorCommand::ms_spStencil = NULL;
//---------------------------------------------------------------------------
NiOverdrawIndicatorCommand::NiOverdrawIndicatorCommand()
{
    if (ms_spStencil == NULL)
        CreateOverdrawIndicator();
}
//---------------------------------------------------------------------------
bool NiOverdrawIndicatorCommand::Apply(NiSceneViewer* pkViewer)
{
    if (GetStencilProperty(pkViewer->GetMasterScene()) != NULL)
        SetOverdraw(false, pkViewer);
    else
        SetOverdraw(true, pkViewer);

    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiOverdrawIndicatorCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiOverdrawIndicatorCommand::~NiOverdrawIndicatorCommand()
{

}
//---------------------------------------------------------------------------
NiStencilProperty* NiOverdrawIndicatorCommand::GetStencilProperty(
    NiNode* pkScene)
{
    // properties
    NiProperty* pkProp;
    NiPropertyList* pkPropList;

    pkPropList = &pkScene->GetPropertyList();
    NiTListIterator kIter = pkPropList->GetHeadPos();
    while (kIter)
    {
        pkProp = pkPropList->GetNext(kIter);
        if (NiIsKindOf(NiStencilProperty, pkProp))
            return (NiStencilProperty*)pkProp;
    }
    return NULL;
}
//---------------------------------------------------------------------------
NiSceneCommand* NiOverdrawIndicatorCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiOverdrawIndicatorCommand();
}
//---------------------------------------------------------------------------
void NiOverdrawIndicatorCommand::SetOverdraw(bool bEnable, 
    NiSceneViewer* pkSceneViewer)
{
    if (pkSceneViewer == NULL)
        return;
    NiNode* pkMasterScene = pkSceneViewer->GetMasterScene();
    
    if (bEnable)
    {

#if defined (WIN32)
        if (m_kWnd != 0)
            SendMessage(m_kWnd, (UINT) m_iMsgID, TRUE , 0);
#endif
        // We clear to 1 so that we can use 0 as a "known unused" value
        // This is important below when we draw the warning polygon to
        // any pixels that equate to the (unused) 0 stencil value.  In other
        // words, any pixel that reports that it is equal to a stencil value
        // of 0 shows that stencil buffering is not supported.  So, we draw
        // a warning texture to those pixels.  In general, either all pixels
        // or no pixels will equate to 0.
        // The depth complexity at a pixel is equal to the stencil value - 1,
        // unless you consider clearing to be a pixel write, in which case 
        // the stencil value equals the depth complexity

        pkSceneViewer->GetRenderer()->SetStencilClear(1);

        for (unsigned int i = 0; i < pkSceneViewer->GetCameraCount(); i++)
        {
            NiCamera* pkCamera;

            pkCamera = pkSceneViewer->GetCamera(i);
            pkCamera->AttachScreenPoly(ms_spBlueLevel);
            pkCamera->AttachScreenPoly(ms_spGreenLevel);
            pkCamera->AttachScreenPoly(ms_spYellowLevel);
            pkCamera->AttachScreenPoly(ms_spRedLevel);
            pkCamera->AttachScreenPoly(ms_spWarning);
            pkCamera->UpdateProperties();
        }

        if (pkMasterScene)
        {
            pkMasterScene->AttachProperty(ms_spStencil);
            pkMasterScene->UpdateProperties();
        }
    }
    else
    {
#if defined (WIN32)
        if (m_kWnd != 0)
            SendMessage(m_kWnd, (UINT) m_iMsgID, FALSE , 0);
#endif

        for (unsigned int i = 0; i < pkSceneViewer->GetCameraCount(); i++)
        {
            NiCamera* pkCamera;

            pkCamera = pkSceneViewer->GetCamera(i);
            pkCamera->DetachScreenPoly(ms_spBlueLevel);
            pkCamera->DetachScreenPoly(ms_spGreenLevel);
            pkCamera->DetachScreenPoly(ms_spYellowLevel);
            pkCamera->DetachScreenPoly(ms_spRedLevel);
            pkCamera->DetachScreenPoly(ms_spWarning);
        }

        if (pkMasterScene)
        {
            pkMasterScene->DetachProperty(ms_spStencil);
            pkMasterScene->UpdateProperties();
        }
    }
}
//---------------------------------------------------------------------------
void NiOverdrawIndicatorCommand::CreateOverdrawIndicator()
{
    // The material color is to be used directly
    NiVertexColorProperty* pkVert = new NiVertexColorProperty;
    pkVert->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkVert->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);

    // use z-buffer as read-only
    NiZBufferProperty* pkZB = new NiZBufferProperty;
    pkZB->SetZBufferTest(false);
    pkZB->SetZBufferWrite(false);

    // geometry
    NiPoint3 akPts[4] =
    {
        NiPoint3(0.0f, 0.0f, 0.1f),
        NiPoint3(1.0f, 0.0f, 0.1f),
        NiPoint3(1.0f, 1.0f, 0.1f),
        NiPoint3(0.0f, 1.0f, 0.1f)
    };

    // texture coordinates
    NiPoint2 akTUVs[4] =
    {
        NiPoint2(0.0f, 1.0f),
        NiPoint2(1.0f, 1.0f),
        NiPoint2(1.0f, 0.0f),
        NiPoint2(0.0f, 0.0f)
    };

    ms_spBlueLevel = new NiScreenPolygon(4, akPts, NULL, NULL);
    ms_spGreenLevel = new NiScreenPolygon(4, akPts, NULL, NULL);
    ms_spYellowLevel = new NiScreenPolygon(4, akPts, NULL, NULL);
    ms_spRedLevel = new NiScreenPolygon(4, akPts, NULL, NULL);
    ms_spWarning = new NiScreenPolygon(4, akPts, akTUVs, NULL);

    NiMaterialPropertyPtr spMaterial = new NiMaterialProperty;
    spMaterial->SetEmittance(NiColor(0.0f, 0.0f, 1.0f));

    // This screen polygon will be drawn to any pixels that have 1 or
    // fewer 3D polygon writes from the scene
    NiStencilPropertyPtr spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(3);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_GREATER);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);

    ms_spBlueLevel->AttachProperty(spMaterial);
    ms_spBlueLevel->AttachProperty(spStencil);
    ms_spBlueLevel->AttachProperty(pkVert);
    ms_spBlueLevel->AttachProperty(pkZB);

    spMaterial = new NiMaterialProperty;
    spMaterial->SetEmittance(NiColor(0.0f, 1.0f, 0.0f));

    // This screen polygon will be drawn to any pixels that have 2 or
    // more 3D polygon writes from the scene
    spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(3);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_LESSEQUAL);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);

    ms_spGreenLevel->AttachProperty(spMaterial);
    ms_spGreenLevel->AttachProperty(spStencil);
    ms_spGreenLevel->AttachProperty(pkVert);
    ms_spGreenLevel->AttachProperty(pkZB);

    spMaterial = new NiMaterialProperty;
    spMaterial->SetEmittance(NiColor(1.0f, 1.0f, 0.0f));

    // This screen polygon will be drawn to any pixels that have 3 or
    // more 3D polygon writes from the scene
    spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(4);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_LESSEQUAL);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);

    ms_spYellowLevel->AttachProperty(spMaterial);
    ms_spYellowLevel->AttachProperty(spStencil);
    ms_spYellowLevel->AttachProperty(pkVert);
    ms_spYellowLevel->AttachProperty(pkZB);

    spMaterial = new NiMaterialProperty;
    spMaterial->SetEmittance(NiColor(1.0f, 0.0f, 0.0f));

    // This screen polygon will be drawn to any pixels that have 4 or
    // more 3D polygon writes from the scene
    spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(5);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_LESSEQUAL);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);

    ms_spRedLevel->AttachProperty(spMaterial);
    ms_spRedLevel->AttachProperty(spStencil);
    ms_spRedLevel->AttachProperty(pkVert);
    ms_spRedLevel->AttachProperty(pkZB);

    // texture for screen space polygon
    NiTexturingProperty* pkText 
        = new NiTexturingProperty("Data/stencilwarn.BMP");
    pkText->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    NiTexturingProperty::Map* pkBase = pkText->GetBaseMap();
    pkBase->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    pkBase->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    ms_spWarning->AttachProperty(pkText);

    // This test should _always_ fail.  However, if the HW doesn't
    // really support stencil buffering, the polygon will be drawn
    // and it will show the "No Stencil Support" warning on the screen
    spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(0);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_EQUAL);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    ms_spWarning->AttachProperty(spStencil);

    // The stencil buffer is incremented for all visible pixel writes
    ms_spStencil = new NiStencilProperty;
    ms_spStencil->SetStencilOn(true);
    ms_spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
    ms_spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    ms_spStencil->SetStencilPassAction(NiStencilProperty::ACTION_INCREMENT);
    ms_spStencil->SetStencilPassZFailAction(
        NiStencilProperty::ACTION_INCREMENT);
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiOverdrawIndicatorCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Overdraw");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiOverdrawIndicatorCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("OVERDRAW",
        NiOverdrawIndicatorCommand::Create);
}
//---------------------------------------------------------------------------
void NiOverdrawIndicatorCommand::RegisterListener(NiWindowRef kWnd, 
    int iMsgID)
{
    m_kWnd = kWnd;
    m_iMsgID = iMsgID;
}
//---------------------------------------------------------------------------
void NiOverdrawIndicatorCommand::CleanUp()
{
    ms_spBlueLevel = NULL;
    ms_spGreenLevel = NULL;
    ms_spYellowLevel = NULL;
    ms_spRedLevel = NULL;
    ms_spWarning = NULL;
    ms_spStencil = NULL;
}
//---------------------------------------------------------------------------
