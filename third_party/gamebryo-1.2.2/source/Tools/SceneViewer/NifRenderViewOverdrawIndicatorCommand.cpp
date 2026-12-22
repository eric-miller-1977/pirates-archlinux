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

// NifRenderViewOverdrawIndicatorCommand.cpp

#include "stdafx.h"
#include "NifRenderViewOverdrawIndicatorCommand.h"
#include "NifRenderView.h"
#include "NifDoc.h"

NiScreenPolygonPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spBlueLevel = NULL;
NiScreenPolygonPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spGreenLevel = NULL;
NiScreenPolygonPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spYellowLevel = NULL;
NiScreenPolygonPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spRedLevel = NULL;
NiScreenPolygonPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spWarning = NULL;
NiStencilPropertyPtr 
CNifRenderViewOverdrawIndicatorCommand::ms_spStencil = NULL;

//---------------------------------------------------------------------------
bool CNifRenderViewOverdrawIndicatorCommand::Execute(CNifRenderView* pkView)
{
    if(pkView)
    {
        m_pkView = pkView;
        CNifDoc* pkDoc = pkView->GetDocument();
        if(pkDoc)
        {
            m_spScene = pkDoc->GetSceneGraph();

            if(ms_spStencil == NULL)
                CreateOverdrawIndicator();

            if(GetStencilProperty(m_spScene))
            {
                SetOverdraw(false);
            }
            else
            {
                SetOverdraw(true);
            }
        }
        // No document == error
        else 
            return false;
    }
    // No view == error
    else 
        return false;

    return true;
}
//---------------------------------------------------------------------------
CNifRenderViewOverdrawIndicatorCommand::
    CNifRenderViewOverdrawIndicatorCommand()
{
    m_spCamera = NULL;
    m_spScene = NULL;
    m_pkView = NULL;
}
//---------------------------------------------------------------------------
CNifRenderViewOverdrawIndicatorCommand::
    ~CNifRenderViewOverdrawIndicatorCommand()
{
    m_spCamera = NULL;
    m_spScene = NULL;
    m_pkView = NULL;
}
//---------------------------------------------------------------------------
NiStencilProperty* CNifRenderViewOverdrawIndicatorCommand::GetStencilProperty(
    NiNode* scene)
{
    // properties
    NiProperty* pkProp;
    NiPropertyList* pPropList = &scene->GetPropertyList();

    NiTListIterator kIter = pPropList->GetHeadPos();
    while(kIter)
    {
        pkProp = pPropList->GetNext(kIter);
        if(NiIsKindOf(NiStencilProperty, pkProp))
            return (NiStencilProperty*)pkProp;
    }
    return NULL;
}
//---------------------------------------------------------------------------
void CNifRenderViewOverdrawIndicatorCommand::SetOverdraw(bool bEnable)
{
    if(!m_pkView)
        return;

    CNifDoc* pkDoc = m_pkView->GetDocument();
    if(!pkDoc)
        return;

    CNifCameraList* pkCamList = pkDoc->GetCameraList();
    if(!pkCamList)
        return;

    if (bEnable)
    {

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

        m_pkView->GetRenderer()->SetStencilClear(1);

        NiCameraInfoIndex kIndex;
        kIndex.uiCameraIndex = 0;
        kIndex.uiRootIndex = 0;

        while(kIndex.uiCameraIndex != (unsigned int) -1 && 
              kIndex.uiRootIndex != (unsigned int) -1)
        {
            NiCamera *pkCamera;

            pkCamera = pkCamList->GetCamera(kIndex);
            pkCamera->DetachScreenPoly(ms_spBlueLevel);
            pkCamera->DetachScreenPoly(ms_spGreenLevel);
            pkCamera->DetachScreenPoly(ms_spYellowLevel);
            pkCamera->DetachScreenPoly(ms_spRedLevel);
            pkCamera->DetachScreenPoly(ms_spWarning);
            pkCamera->AttachScreenPoly(ms_spBlueLevel);
            pkCamera->AttachScreenPoly(ms_spGreenLevel);
            pkCamera->AttachScreenPoly(ms_spYellowLevel);
            pkCamera->AttachScreenPoly(ms_spRedLevel);
            pkCamera->AttachScreenPoly(ms_spWarning);
            pkCamera->UpdateProperties();
            kIndex = pkCamList->GetNextCameraInfoIndex(kIndex);
        }

        if (m_spScene)
        {
            m_spScene->AttachProperty(ms_spStencil);
            m_spScene->UpdateProperties();
        }
    }
    else
    {
        NiCameraInfoIndex kIndex;
        kIndex.uiCameraIndex = 0;
        kIndex.uiRootIndex = 0;

        while(kIndex.uiCameraIndex != (unsigned int) -1 && 
              kIndex.uiRootIndex != (unsigned int) -1)
        {
            NiCamera *pkCamera;

            pkCamera = pkCamList->GetCamera(kIndex);
            pkCamera->DetachScreenPoly(ms_spBlueLevel);
            pkCamera->DetachScreenPoly(ms_spGreenLevel);
            pkCamera->DetachScreenPoly(ms_spYellowLevel);
            pkCamera->DetachScreenPoly(ms_spRedLevel);
            pkCamera->DetachScreenPoly(ms_spWarning);
            pkCamera->UpdateProperties();
            kIndex = pkCamList->GetNextCameraInfoIndex(kIndex);
        }

        if (m_spScene)
        {
            m_spScene->DetachProperty(ms_spStencil);
            m_spScene->UpdateProperties();
        }
    }
}
//---------------------------------------------------------------------------
void CNifRenderViewOverdrawIndicatorCommand::CreateOverdrawIndicator()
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

    // This test should _always_ fail.  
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
void CNifRenderViewOverdrawIndicatorCommand::CleanUp()
{
    ms_spBlueLevel = NULL;
    ms_spGreenLevel = NULL;
    ms_spYellowLevel = NULL;
    ms_spRedLevel = NULL;
    ms_spWarning = NULL;
    ms_spStencil = NULL;
}
//---------------------------------------------------------------------------
