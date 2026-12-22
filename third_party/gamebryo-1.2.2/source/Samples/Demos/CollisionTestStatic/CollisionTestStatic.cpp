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

#include "CollisionTestStatic.h"
#include "CTScene.h"
#include <NiCollision.h>
#include <NiAnimation.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new CollisionTestStatic;
}
//---------------------------------------------------------------------------
void CTColPerSec::SetValue(unsigned int uiValue)
{
    m_uiFrameRate = uiValue; 
    
    assert (m_spScreenGeometry);

    unsigned int uiTempFrameRate = m_uiFrameRate;
    unsigned int auiNums[NUM_DIGITS];
    unsigned int i = NUM_DIGITS;
    while (i--)
    {
        auiNums[i] = uiTempFrameRate % 10;
        uiTempFrameRate /= 10;
    }

    bool bFirstDigit = false;
    for (i = 0; i < NUM_DIGITS; i++)
    {
        // Update screen elements
        NiScreenGeometryData::ScreenElement* pkElement = 
            m_spScreenGeometry->GetScreenElement(i);

        unsigned int uiDigit = auiNums[i];
        if (uiDigit == 0 && bFirstDigit == false)
            uiDigit = 10;
        else
            bFirstDigit = true;

        float fBottom = (float)uiDigit * m_fDigitHeight;
        float fTop = fBottom + (float)m_fDigitHeight;

        pkElement->SetTextureCoord(0, 0, NiPoint2(0.0f, fBottom));
        pkElement->SetTextureCoord(0, 1, NiPoint2(0.0f, fTop));
        pkElement->SetTextureCoord(0, 2, NiPoint2(1.0f, fTop));
        pkElement->SetTextureCoord(0, 3, NiPoint2(1.0f, fBottom));
    }

    m_spScreenGeometry->UpdateGeometryData();
    m_spScreenGeometry->GetModelData()->MarkAsChanged(
        NiScreenGeometryData::TEXTURE_MASK);
    
    m_spScreenGeometry->SetTranslate(m_fXLocation, m_fYLocation, 0.0f);
    m_spScreenGeometry->Update(0.0f);

    return;
}
//---------------------------------------------------------------------------
CollisionTestStatic::CollisionTestStatic() : 
    NiApplication("Static Collision Test", 800, 600)
{
    m_pkCTScene = 0;
    m_fSecsPerRateDisplay = 0.5f;
    m_fTrnBaseSpeed = 0.005f;
    m_fRotBaseSpeed = 0.0002f;
    m_fTrnSpeed = 60 * m_fTrnBaseSpeed;
    m_fRotSpeed = 60 * m_fRotBaseSpeed;
}
//---------------------------------------------------------------------------
bool CollisionTestStatic::Initialize()
{
    if (!CreateRenderer())
        return false;

    if (!CreateInputSystem())
        return false;

    if (!CreateScene())
        return false;

    if (!CreateCamera())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    // Set up the frame rate
    m_pkFrameRate = new NiFrameRate;
    assert(m_pkFrameRate);
    m_pkFrameRate->SetColor(NiColor(1.0f, 0.0f, 0.0f));
    m_pkFrameRate->Init(true);
    m_pkFrameRate->AddToCamera(m_spScreenSpaceCamera);
    m_spScreenSpaceCamera->GetScene()->Update(0.0f);
    EnableFrameRate(true);

    // Set up the frames per collision display
    NiColor kColor(0.0f, 1.0f, 0.0f);
    m_pkColPerSecRate = new CTColPerSec;
    m_pkColPerSecRate->Init(true);
    m_pkColPerSecRate->SetColor(kColor);
    float fX, fY;
    m_pkFrameRate->GetLocation(fX, fY);
    m_pkColPerSecRate->SetLocation(fX, fY + 20);

    m_iCollisionLevel = 4;
    m_fCollisionFreq = 1.0f/16.0f;
    m_pkColPerSecRate->SetValue( 16 );

    assert(m_pkColPerSecRate);
    m_pkColPerSecRate->AddToCamera(m_spScreenSpaceCamera);
    m_spScreenSpaceCamera->GetScene()->Update(0.0f);

    m_spTrnNode = new NiNode;
    m_spTrnNode->SetTranslate(-140.0f, -1.6f * 
        m_pkCTScene->GetRoot()->GetWorldBound().GetRadius(), 65.0f);
    NiMatrix3 kMat3;
    kMat3.SetRow(0,0,0,1);
    kMat3.SetRow(1,1,0,0);
    kMat3.SetRow(2,0,1,0);
    m_spCamera->SetRotate(kMat3);
    
    // set up the high-level relationships
    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);
    m_spTrnNode->AttachChild(m_spCamera);
    
    // Update the camera
    m_spTrnNode->Update(0.0f);     

    bool bSelective;
    bool bRigid;
    m_spScene->SetSelectiveUpdateFlags(bSelective, true, bRigid);
    m_spScene->UpdateNodeBound();

    // Update the scene
    m_spScene->Update(0.0f);       
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    m_spCamera->SetTranslate(150.0f,0.0f,0.0f);
    m_spCamera->Update(0.0f);

    // So we don't slow down due to mouse events
    HidePointer();

    return true;
}
//---------------------------------------------------------------------------
void CollisionTestStatic::Terminate()
{
    // ensure that all dynamic data is deleted and smart pointers set to 0
    delete m_pkCTScene;
    delete m_pkColPerSecRate;

    m_spTrnNode = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void CollisionTestStatic::OnIdle()
{
    static float sfNextRateDisplayTime = 0;
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();
    // Handle User Input
    ProcessInput();

    m_pkFrameRate->TakeSample();

    if (m_fAccumTime > sfNextRateDisplayTime)
    {
        // display frame rate periodically to prevent flashing numbers
        sfNextRateDisplayTime = m_fAccumTime + m_fSecsPerRateDisplay;
        m_pkFrameRate->Update();
    }

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    m_pkCTScene->Update(m_fAccumTime, m_fCollisionFreq);
    m_spCamera->Click();
    m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();
    m_iClicks++;
}
//---------------------------------------------------------------------------
void CollisionTestStatic::ProcessInput()
{
    // Check for the keyboard
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    if (pkKeyboard)
    {
        // Check the Number keys and check the Frames per collision
        for (unsigned int eKey = NiInputKeyboard::KEY_1;
        eKey <= NiInputKeyboard::KEY_9; eKey++)
        {
            if (pkKeyboard->KeyWasPressed((NiInputKeyboard::KeyCode)eKey))
            {
                unsigned int uiFramesPerCollision = 
                    1 << (eKey - 1);
                
                m_fCollisionFreq = 1.0f/(float)uiFramesPerCollision;
                m_pkColPerSecRate->SetValue( uiFramesPerCollision );
            }
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
        {
            m_pkCTWireframe->SelectModel();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F1))
        {
            m_pkCTWireframe->ToggleWireABVs();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F2))
        {
            m_pkCTWireframe->ToggleWireABVProxies();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F9))
        {
            m_pkCTScene->SaveScene(ConvertMediaFilename("CT Scene.nif"));
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }
        
        // handle model movement
        NiNode* pkModel = m_pkCTWireframe->GetSelectedModel();
        if (pkModel)
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD7))
            {
                Translate(pkModel, NiPoint3::UNIT_Y, m_fTrnSpeed);
            }
            
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD1))
            {
                Translate(pkModel, NiPoint3::UNIT_Y, -m_fTrnSpeed);
            }
            
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD4))
            {
                Translate(pkModel, NiPoint3::UNIT_X, -m_fTrnSpeed);
            }
            
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD6))
            {
                Translate(pkModel, NiPoint3::UNIT_X, m_fTrnSpeed);
            }
            
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD8))
            {
                Translate(pkModel, NiPoint3::UNIT_Z, m_fTrnSpeed);
            }
            
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_NUMPAD2))
            {
                Translate(pkModel, NiPoint3::UNIT_Z, -m_fTrnSpeed);
            }
        }
    }

    // Check for the gamepad
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    if (pkGamePad)
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            QuitApplication();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
        {
            m_pkCTWireframe->SelectModel();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            m_pkCTWireframe->ToggleWireABVProxies();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        {
            m_pkCTWireframe->ToggleWireABVs();
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
        {
            m_iCollisionLevel++;
            m_iCollisionLevel %= 8;
            
            unsigned int uiFramesPerCollision = 1 << m_iCollisionLevel;
            m_fCollisionFreq = 1.0f / (float)(uiFramesPerCollision);
            m_pkColPerSecRate->SetValue( uiFramesPerCollision );
        }
        
        PollAnalog();
    }
}
//---------------------------------------------------------------------------
bool CollisionTestStatic::CreateScene()
{
    // create scene graph with node for controlling the boy's motion
    m_pkCTScene = new CTScene;
    assert(m_pkCTScene);

    m_pkCTWireframe = m_pkCTScene->GetWireframe();

    m_spScene = m_pkCTScene->GetRoot();
    assert(m_spScene);

    return true;
}
//---------------------------------------------------------------------------
bool CollisionTestStatic::CreateCamera()
{
    m_spCamera = new NiCamera;
    assert(m_spCamera);

    // set near and far planes to enclose bounding kSphere of scene
    NiCamera::Frustum kFrustum = m_spCamera->GetViewFrustum();
    kFrustum.m_fNear = 1.0f;
    kFrustum.m_fFar = 25.0f * m_spScene->GetWorldBound().GetRadius();
    m_spCamera->SetViewFrustum(kFrustum);

    return true;
}
//---------------------------------------------------------------------------
bool CollisionTestStatic::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void CollisionTestStatic::PollAnalog()
{
    NiNode* pkModel = m_pkCTWireframe->GetSelectedModel();
    if (!pkModel)
        return;

    int iHorz;
    int iVert;

    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);

    if (!pkGamePad)
        return;

    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, iHorz, iVert);
    
#ifdef PS2    
    static int siMinDeadZone = -96;
    static int siMaxDeadZone = 96;
#else
    static int siMinDeadZone = -32;
    static int siMaxDeadZone = 32;
#endif
    
    if (iHorz < siMinDeadZone)      
        Translate(pkModel, NiPoint3::UNIT_X, -m_fTrnSpeed);
    else if (iHorz > siMaxDeadZone) 
        Translate(pkModel, NiPoint3::UNIT_X, m_fTrnSpeed);
    
    if (iVert < siMinDeadZone)      
        Translate(pkModel, NiPoint3::UNIT_Z, m_fTrnSpeed);
    else if (iVert > siMaxDeadZone) 
        Translate(pkModel, NiPoint3::UNIT_Z, -m_fTrnSpeed);
    
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_RIGHT, iHorz, iVert);
    
    if (iVert < siMinDeadZone)      
        Translate(pkModel, NiPoint3::UNIT_Y, m_fTrnSpeed);
    else if (iVert > siMaxDeadZone) 
        Translate(pkModel, NiPoint3::UNIT_Y, -m_fTrnSpeed);
}
//---------------------------------------------------------------------------
