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

#include "StencilShadow.h"

const float fW = 5.0f;
const float fH = 5.0f;
const float fTop = 10.0f;
const float fBot = -100.0f;

NiPoint3 StencilShadow::ms_pPts[10] =
{
    NiPoint3(0.0f, fTop, 0.0f),
    NiPoint3(fW, fTop, -fH),
    NiPoint3(-fW, fTop, -fH), 
    NiPoint3(-fW, fTop, fH),
    NiPoint3(fW, fTop, fH),

    NiPoint3(0.0f, fBot, 0.0f), 
    NiPoint3(fW, fBot, -fH), 
    NiPoint3(-fW, fBot, -fH), 
    NiPoint3(-fW, fBot, fH),
    NiPoint3(fW, fBot, fH)
};

unsigned short StencilShadow::ms_pConn[48] =
{
    // top
    0, 1, 2,
    0, 2, 3,
    0, 3, 4,

    // side 0
    1, 6, 7,
    1, 7, 2,

    // side 1
    2, 7, 8,
    2, 8, 3,

    // side 2
    3, 8, 9,
    3, 9, 4,

    // side 3
    0, 5, 6,
    0, 6, 1,

    // side 4
    4, 9, 5,
    4, 5, 0,

    // bottom
    5, 6, 7,
    5, 7, 8,
    5, 8, 9
};

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new StencilShadow;
}
//---------------------------------------------------------------------------
StencilShadow::StencilShadow () : NiApplication("StencilShadow",640,480)
{
    SetStencil(true);
}
//---------------------------------------------------------------------------
bool StencilShadow::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool StencilShadow::CreateScene()
{
    m_spScene = new NiNode;

    NiVertexColorProperty* pVertexColor = new NiVertexColorProperty;
    pVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spScene->AttachProperty(pVertexColor);


    NiNodePtr spRoom = CreateRoom();
    m_spScene->AttachChild(spRoom);

    // load the model
    NiStream stream;
    if ( !stream.Load(ConvertMediaFilename("Spitfire.nif")) )
        return false;

    NiNodePtr spPlane = (NiNode*) stream.GetObjectAt(0);
    spPlane->SetRotate(NI_PI*0.5f, 1.0f, 0.0f, 0.0f);
    spPlane->SetTranslate(0.0f, -9.5f, 0.0f);
    spPlane->SetScale(2.0f);

    RemoveProperties(spPlane);
    m_spScene->AttachChild(spPlane);

    m_spScene->SetTranslate(NiPoint3(60.0f,0.0f,0.0f));

    NiMatrix3 rotY, rotZ, rot;

    rotY.MakeYRotation(  NI_PI*0.3f );
    rotZ.MakeZRotation( -NI_PI*0.25f );
    rot = rotZ * rotY;
    m_spScene->SetRotate( rot );

    CreateShadowVolume();
    CreateShadowOverlay();

    // make camera the default node that user input alters
    m_spObject = m_spShadow;

    return true;
}
//---------------------------------------------------------------------------
NiNodePtr StencilShadow::CreateRoom()
{
    NiNodePtr spNode = new NiNode;

    // Create the rectangular floor object

    NiPoint3* pPtsF = new NiPoint3[4];
    pPtsF[0] = NiPoint3(10.0f, -10.0f, -10.0f);
    pPtsF[1] = NiPoint3(-10.0f, -10.0f, -10.0f);
    pPtsF[2] = NiPoint3(-10.0f, -10.0f, 10.0f);
    pPtsF[3] = NiPoint3(10.0f,  -10.0f, 10.0f);

    NiPoint2* pTUVsF = new NiPoint2[4];
    pTUVsF[0] = NiPoint2(-1.0f, -1.0f);
    pTUVsF[1] = NiPoint2(1.0f, -1.0f);
    pTUVsF[2] = NiPoint2(1.0f, 1.0f);
    pTUVsF[3] = NiPoint2(-1.0f, 1.0f);

    unsigned short* pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spFloor = 
        new NiTriShape(4, pPtsF, NULL, NULL, pTUVsF, 1, 
        NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spFloor->CalculateNormals();
    spNode->AttachChild(spFloor);

    NiTexturingProperty* pTex = new NiTexturingProperty(
        ConvertMediaFilename("stone.rgb"));
    pTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spFloor->AttachProperty(pTex);

    // Create the rectangular side wall object

    NiPoint3* pPtsW1 = new NiPoint3[4];
    pPtsW1[0] = NiPoint3(-10.0f, -10.0f, -10.0f);
    pPtsW1[1] = NiPoint3(10.0f, -10.0f, -10.0f);
    pPtsW1[2] = NiPoint3(10.0f, 10.0f, -10.0f);
    pPtsW1[3] = NiPoint3(-10.0f, 10.0f, -10.0f);

    NiPoint2* pTUVsW1 = new NiPoint2[4];
    pTUVsW1[0] = NiPoint2(-1.0f, -1.0f);
    pTUVsW1[1] = NiPoint2(1.0f, -1.0f);
    pTUVsW1[2] = NiPoint2(1.0f, 1.0f);
    pTUVsW1[3] = NiPoint2(-1.0f, 1.0f);

    pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spSideWall = 
        new NiTriShape(4, pPtsW1, NULL, NULL, pTUVsW1, 1, 
        NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spSideWall->CalculateNormals();
    spNode->AttachChild(spSideWall);

    pTex = new NiTexturingProperty(ConvertMediaFilename("wall.rgb"));
    pTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spSideWall->AttachProperty(pTex);

    // Create the rectangular back wall object

    NiPoint3* pPtsW2 = new NiPoint3[4];
    pPtsW2[0] = NiPoint3(10.0f, 10.0f, -10.0f);
    pPtsW2[1] = NiPoint3(10.0f, -10.0f, -10.0f);
    pPtsW2[2] = NiPoint3(10.0f, -10.0f, 10.0f);
    pPtsW2[3] = NiPoint3(10.0f,  10.0f, 10.0f);

    NiPoint2* pTUVsW2 = new NiPoint2[4];
    pTUVsW2[0] = NiPoint2(-1.0f, 1.0f);
    pTUVsW2[1] = NiPoint2(-1.0f, -1.0f);
    pTUVsW2[2] = NiPoint2(1.0f, -1.0f);
    pTUVsW2[3] = NiPoint2(1.0f, 1.0f);

    pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spBackWall = 
        new NiTriShape(4, pPtsW2, NULL, NULL, pTUVsW2, 1, 
        NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spBackWall->CalculateNormals();
    spNode->AttachChild(spBackWall);

    pTex = new NiTexturingProperty(ConvertMediaFilename("wall.rgb"));
    spBackWall->AttachProperty(pTex);

    return spNode;
}
//---------------------------------------------------------------------------
void StencilShadow::CreateShadowVolume()
{
    m_spShadow = new NiNode;

    m_spScene->AttachChild(m_spShadow);

    // The material color is to be used directly
    NiVertexColorProperty* pVert = new NiVertexColorProperty;
    pVert->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pVert->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    m_spShadow->AttachProperty(pVert);

    // use z-buffer as read-only
    NiZBufferProperty* pZB = new NiZBufferProperty;
    pZB->SetZBufferTest(true);
    pZB->SetZBufferWrite(false);
    m_spShadow->AttachProperty(pZB);
    
    // the shadow volume must be partially or totally translucent
    NiAlphaProperty* pAlpha = new NiAlphaProperty;
    pAlpha->SetAlphaBlending(true);
    m_spShadow->AttachProperty(pAlpha);

    // Add the shadow volume object
    NiPoint3* pPts = new NiPoint3[10];
    memcpy(pPts, ms_pPts, sizeof(NiPoint3)*10);

    unsigned short* pConn = new unsigned short[48];
    memcpy(pConn, ms_pConn, sizeof(unsigned short)*48);

    NiTriShapePtr spShaft = 
        new NiTriShape(10, pPts, NULL, NULL, NULL, 0, 
        NiGeometryData::NBT_METHOD_NONE, 16, pConn);
    m_spShadow->AttachChild(spShaft);

    // At the start, the shadow volume is 10% opaque
    m_spMaterial = new NiMaterialProperty;
    m_spMaterial->SetEmittance(NiColor(0.0f,0.0f,0.0f));
    m_spMaterial->SetAlpha(0.1f);
    spShaft->AttachProperty(m_spMaterial);

    // The stencil buffer is incremented for all visible pixel writes
    NiStencilPropertyPtr spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_INCREMENT);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    spShaft->AttachProperty(spStencil);

    // Create the visible shadow caster polygon
    pPts = new NiPoint3[5];
    memcpy(pPts, ms_pPts, sizeof(NiPoint3)*5);

    pConn = new unsigned short[9];
    memcpy(pConn, ms_pConn, sizeof(unsigned short)*9);

    NiTriShapePtr spBlocker = 
        new NiTriShape(5, pPts, NULL, NULL, NULL, 0, 
        NiGeometryData::NBT_METHOD_NONE, 3, pConn);
    m_spShadow->AttachChild(spBlocker);

    // Bluish and mainly opaque
    NiMaterialProperty* pMat = new NiMaterialProperty;
    pMat->SetEmittance(NiColor(0.75f,1.0f,1.0f));
    pMat->SetAlpha(0.75f);
    spBlocker->AttachProperty(pMat);

    // Write all visible pixels, and zero the stencil so that the shadow
    // is never drawn on top of the caster
    spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_ZERO);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    spBlocker->AttachProperty(spStencil);

    // Create a light that faces in the direction of the cast shadow
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetSwitch(true);
    spLight->SetRotate(NI_PI*0.5f, 0.0f, 0.0f, 1.0f);
    spLight->SetAmbientColor(NiColor(0.6f, 0.6f, 0.4f));
    spLight->SetDiffuseColor(NiColor(1.0f, 1.0f, 0.6f));
    m_spShadow->AttachChild(spLight);
    spLight->AttachAffectedNode(m_spScene);
}
//---------------------------------------------------------------------------
void StencilShadow::CreateShadowOverlay()
{
    // geometry
    NiPoint3 pPts[4] =
    {
        NiPoint3(0.0f, 0.0f, 0.0f),
        NiPoint3(1.0f, 0.0f, 0.0f),
        NiPoint3(1.0f, 1.0f, 0.0f),
        NiPoint3(0.0f, 1.0f, 0.0f)
    };

    NiScreenPolygon* pPoly = new NiScreenPolygon(4,pPts,NULL,NULL);

    // use material emissive only
    NiVertexColorProperty* pVertex = new NiVertexColorProperty;
    pVertex->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pPoly->AttachProperty(pVertex);

    // Overlay will darken shadowed objects to 15%
    NiMaterialProperty* pMat = new NiMaterialProperty;
    pMat->SetEmittance(NiColor(0.15f, 0.15f, 0.15f));
    pPoly->AttachProperty(pMat);

    // Stencil causes pixels to be written only if an odd number of
    // shadow volume polygons have been written - this only happens
    // at pixels that fall inside of the shadow volumes
    NiStencilPropertyPtr spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilReference(1);
    spStencil->SetStencilMask(0x1);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_EQUAL);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    pPoly->AttachProperty(spStencil);

    // Polygon modulates existing pixel if drawn
    NiAlphaProperty* pAlpha = new NiAlphaProperty;
    pAlpha->SetAlphaBlending(true);
    pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ZERO);
    pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_SRCCOLOR);
    pPoly->AttachProperty(pAlpha);

    // No depth testing
    NiZBufferPropertyPtr pZB = new NiZBufferProperty;
    pZB->SetZBufferTest(false);
    pZB->SetZBufferWrite(false);
    pPoly->AttachProperty(pZB);

    m_spScreenSpaceCamera->AttachScreenPoly(pPoly);
}
//---------------------------------------------------------------------------
void StencilShadow::OnIdle()
{
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    // Render, clearing the stencil buffer
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
    m_spCamera->Click();
    m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();

    m_iClicks++;
}
//---------------------------------------------------------------------------
void StencilShadow::Terminate ()
{
    m_spObject = 0;
    m_spMaterial = 0;
    m_spShadow = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void StencilShadow::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void StencilShadow::HandleKeyboard()
{
    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();
    
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    
    if (!pkKeyboard)
        return;
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_V))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            m_spMaterial->SetAlpha(0.1f);
        }
        else
        {
            m_spMaterial->SetAlpha(0.0f);
        }
    }

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
    {
        SwitchObject();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Z))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneTranslateZ(fFactor);
        }
        else
        {
            SceneTranslateZ(-fFactor);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Y))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneTranslateY(fFactor);
        }
        else
        {
            SceneTranslateY(-fFactor);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_X))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneTranslateX(fFactor);
        }
        else
        {
            SceneTranslateX(-fFactor);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneRotateZ(0.1f);
        }
        else
        {
            SceneRotateZ(-0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneRotateY(0.1f);
        }
        else
        {
            SceneRotateY(-0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_P))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneRotateX(0.1f);
        }
        else
        {
            SceneRotateX(-0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            SceneScaleUp(1.1f);
        }
        else
        {
           SceneScaleDown(1.1f);
        }
    }
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication( );
    }
    
    m_spScene->Update(0.0f);
}
//---------------------------------------------------------------------------
void StencilShadow::HandleGamePad()
{
    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();
    
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    
    // Check the gamepad exists
    if (!pkGamePad)
        return;
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateZ(0.1f);
        else
            SceneTranslateY(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateZ(-0.1f);
        else
            SceneTranslateY(fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateY(0.1f);
        else
            SceneTranslateZ(fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateY(-0.1f);
        else
            SceneTranslateZ(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateX(-0.1f);
        else
            SceneTranslateX(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L2))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateX(0.1f);
        else
            SceneTranslateX(fFactor);
    }
        
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_A))
        SceneScaleDown(1.1f);
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_B))
        SceneScaleUp(1.1f);
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
        SwitchObject();
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        QuitApplication( );
    }
    
    m_spScene->Update(0.0f);
}
//---------------------------------------------------------------------------
void StencilShadow::SceneTranslateX( float fFactor )
{
    NiPoint3 trn;

    trn = m_spObject->GetTranslate();
    trn.x -= fFactor;
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void StencilShadow::SceneTranslateY( float fFactor )
{
    NiPoint3 trn;

    trn = m_spObject->GetTranslate();
    trn.y -= fFactor;
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void StencilShadow::SceneTranslateZ( float fFactor )
{
    NiPoint3 trn;

    trn = m_spObject->GetTranslate();
    trn.z -= fFactor;
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void StencilShadow::SceneRotateX( float fAngle )
{
    NiMatrix3 rot;

    rot.MakeXRotation(fAngle);
    m_spObject->SetRotate(rot*m_spObject->GetRotate());
}
//---------------------------------------------------------------------------
void StencilShadow::SceneRotateY( float fAngle )
{
    NiMatrix3 rot;

    rot.MakeYRotation(fAngle);
    m_spObject->SetRotate(rot*m_spObject->GetRotate());
}
//---------------------------------------------------------------------------
void StencilShadow::SceneRotateZ( float fAngle )
{
    NiMatrix3 rot;

    rot.MakeZRotation(fAngle);
    m_spObject->SetRotate(rot*m_spObject->GetRotate());
}
//---------------------------------------------------------------------------
void StencilShadow::SceneScaleUp( float fFactor )
{
    m_spObject->SetScale(m_spObject->GetScale()*fFactor);
}
//---------------------------------------------------------------------------
void StencilShadow::SceneScaleDown( float fFactor )
{
    m_spObject->SetScale(m_spObject->GetScale()/fFactor);
}
//---------------------------------------------------------------------------
void StencilShadow::SwitchObject( void )
{
    if( m_spObject == NiSmartPointerCast(NiAVObject,m_spScene) )
        m_spObject = NiSmartPointerCast(NiAVObject,m_spShadow);
    else
        m_spObject = NiSmartPointerCast(NiAVObject,m_spScene);
}
//---------------------------------------------------------------------------
void StencilShadow::RemoveProperties(NiAVObject* pObj)
{
    pObj->RemoveProperty(NiVertexColorProperty::GetType());
    pObj->RemoveProperty(NiMaterialProperty::GetType());

    NiProperty* pkText = pObj->GetProperty(NiTexturingProperty::GetType());
    if (pkText)
    {
        ((NiTexturingProperty*)pkText)->SetApplyMode(
            NiTexturingProperty::APPLY_MODULATE);
    }

    if(NiIsKindOf(NiNode, pObj))
    {
        NiNode *pNode = (NiNode*)pObj;

        pNode->DetachAllEffects();

        for (unsigned int i=0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if(pChild)
                RemoveProperties(pChild);
        }
    }
}
//---------------------------------------------------------------------------
