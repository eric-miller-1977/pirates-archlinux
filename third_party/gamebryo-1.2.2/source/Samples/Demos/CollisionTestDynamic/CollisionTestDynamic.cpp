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

#if !defined(PS2) && !defined(NGC)
#define MAX_BULLETS 90
#define MAX_FRAME_RATE 60.0f
#else
#define MAX_BULLETS 50
#define MAX_FRAME_RATE 30.0f
#endif
#define BULLET_INTERVAL (1.0f/6.0f) // 6 bullets / sec.
#define MAX_STATUS_STR_LEN 35


#include "CollisionTestDynamic.h"
#include <NiFont.h>
#include <NiString2D.h>

NiPoint3 CollisionTestDynamic::ms_kGravity(0.0f, -0.098f, 0.0f);

//---------------------------------------------------------------------------
void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot)
{
    NiPoint3 xvec = vec;
    xvec.Unitize();

    NiPoint3 yvec = xvec.Perpendicular();
    NiPoint3 zvec = xvec.UnitCross(yvec);

    rot.SetCol( 0, xvec );
    rot.SetCol( 1, yvec );
    rot.SetCol( 2, zvec );
}
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
#if defined(_XBOX)
    SetMediaPath("D:\\DATA\\WIN32\\");
#elif defined(WIN32)
    SetMediaPath("../../DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("../DATA/PS2/");
#endif

    return new CollisionTestDynamic;
}
//---------------------------------------------------------------------------
CollisionTestDynamic::CollisionTestDynamic() : NiApplication(
    "Dynamic Collision Test", 800, 600),
    m_fLastBulletTime(0.0f), m_uiBulletCount(0), m_bEnableBullet(true),
    m_pcOutOfAmmoMsg(NULL)
{
    SetMaxFrameRate(MAX_FRAME_RATE);
}
//---------------------------------------------------------------------------
bool CollisionTestDynamic::CreateScene()
{
    m_pkInteract = new Interact;
    m_spScene = new NiNode;

    const unsigned short usVertices = 4;
    NiPoint2 akTexUV[] = 
    {
        NiPoint2(0, 0), 
        NiPoint2(2, 0), 
        NiPoint2(0, 3), 
        NiPoint2(2, 3)
    };
    NiPoint2 akTexSquareUV[] = 
    {
        NiPoint2(0, 0), 
        NiPoint2(3, 0), 
        NiPoint2(0, 3), 
        NiPoint2(3, 3)
    };
    NiPoint2 akTexBackWallUV[] = 
    {
        NiPoint2(0, 0), 
        NiPoint2(2, 0), 
        NiPoint2(0, 2.7f), 
        NiPoint2(2, 1.5f)
    };

    const unsigned short usTriangles = 2;
    unsigned short ausTrilist[] = {0, 3, 1, 0, 2, 3};

    NiTriShape* pkShape;
    NiNode* pkWall;
    NiTexturingProperty* pkTexture
        = new NiTexturingProperty(ConvertMediaFilename("brick.tga"));
    pkTexture->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);

    NiPoint3* pkFrontVertex = new NiPoint3[usVertices]; // Front wall.
    pkFrontVertex[0] = NiPoint3(0, 0, -1);
    pkFrontVertex[1] = NiPoint3(0, 0, 1);
    pkFrontVertex[2] = NiPoint3(0, 1, -1);
    pkFrontVertex[3] = NiPoint3(0, 1, 1);
    NiPoint2* pkFrontTexUV = new NiPoint2[usVertices];
    memcpy(pkFrontTexUV, akTexUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusFrontTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusFrontTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkFrontVertex, 0, 0, pkFrontTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusFrontTrilist);
    pkShape->CalculateNormals();
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);

    // Initialize front wall for collision detection.  Other walls are
    // initialized the same way.
    // Note that AddWall() will add the wall as a collidee, and in this case,
    // will indirectly create collision data with CollisionMode set to USE_OBB.
    m_pkInteract->AddWall(pkWall);

    m_spScene->AttachChild(pkWall);
    pkWall->SetName("wall front");

    NiPoint3* pkBackVertex = new NiPoint3[usVertices];  // Back wall.
    pkBackVertex[0] = NiPoint3(3, 1, -1);
    pkBackVertex[1] = NiPoint3(3, 1, 1);
    pkBackVertex[2] = NiPoint3(3, 0.1f, -1);
    pkBackVertex[3] = NiPoint3(3, 0.5f, 1);
    NiPoint2* pkBackTexUV = new NiPoint2[usVertices];
    memcpy(pkBackTexUV, akTexBackWallUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusBackTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusBackTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkBackVertex, 0, 0, pkBackTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusBackTrilist);
    pkShape->CalculateNormals();
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("wall back");

    NiPoint3* pkRightVertex = new NiPoint3[usVertices]; // Right wall.
    pkRightVertex[0] = NiPoint3(0, 0, 1);
    pkRightVertex[1] = NiPoint3(3, 0, 1);
    pkRightVertex[2] = NiPoint3(0, 1, 1);
    pkRightVertex[3] = NiPoint3(3, 1, 1);
    NiPoint2* pkRightTexUV = new NiPoint2[usVertices];
    memcpy(pkRightTexUV, akTexUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusRightTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusRightTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkRightVertex, 0, 0, pkRightTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusRightTrilist);
    pkShape->CalculateNormals();
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("wall right");

    NiPoint3* pkLeftVertex = new NiPoint3[usVertices];  // Left wall.
    pkLeftVertex[0] = NiPoint3(0, 1, -1);
    pkLeftVertex[1] = NiPoint3(3, 1, -1);
    pkLeftVertex[2] = NiPoint3(0, 0, -1);
    pkLeftVertex[3] = NiPoint3(3, 0, -1);
    NiPoint2* pkLeftTexUV = new NiPoint2[usVertices];
    memcpy(pkLeftTexUV, akTexUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusLeftTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusLeftTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkLeftVertex, 0, 0, pkLeftTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusLeftTrilist);
    pkShape->CalculateNormals();
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("wall left");

    NiPoint3* pkBottomVertex = new NiPoint3[usVertices];   // Floor.
    pkBottomVertex[0] = NiPoint3(2, 0, -1);
    pkBottomVertex[1] = NiPoint3(2, 0, 1);
    pkBottomVertex[2] = NiPoint3(0, 0, -1);
    pkBottomVertex[3] = NiPoint3(0, 0, 1);
    NiPoint2* pkBottomTexUV = new NiPoint2[usVertices];
    memcpy(pkBottomTexUV, akTexSquareUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusBottomTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusBottomTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkBottomVertex, 0, 0, pkBottomTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusBottomTrilist);
    pkShape->CalculateNormals();
    pkTexture = new NiTexturingProperty(ConvertMediaFilename(
        "FloorTile.tga"));
    pkTexture->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("floor");

    NiPoint3* pkTopVertex = new NiPoint3[usVertices];    // Ceiling.
    pkTopVertex[0] = NiPoint3(0, 1, -1);
    pkTopVertex[1] = NiPoint3(0, 1, 1);
    pkTopVertex[2] = NiPoint3(3, 1, -1);
    pkTopVertex[3] = NiPoint3(3, 1, 1);
    NiPoint2* pkTopTexUV = new NiPoint2[usVertices];
    memcpy(pkTopTexUV, akTexUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusTopTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusTopTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkTopVertex, 0, 0, pkTopTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusTopTrilist);
    pkShape->CalculateNormals();
    pkTexture = new NiTexturingProperty(ConvertMediaFilename("marble.tga"));
    pkTexture->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("wall ceiling");

    const float fHeight0 = 0.1f;    // Slanted grate.
    const float fHeight1 = 0.5f;
    pkTexture = new NiTexturingProperty(ConvertMediaFilename("grate.tga"));
    pkTexture->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexture->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    NiPoint3* pkSlantVertex = new NiPoint3[usVertices];
    pkSlantVertex[0] = NiPoint3(2, 0, -1);
    pkSlantVertex[1] = NiPoint3(3, fHeight0, -1);
    pkSlantVertex[2] = NiPoint3(2, 0, 1);
    pkSlantVertex[3] = NiPoint3(3, fHeight1, 1);
    NiPoint2* pkSlantTexUV = new NiPoint2[usVertices];
    memcpy(pkSlantTexUV, akTexUV, usVertices * sizeof(NiPoint2));
    unsigned short* pusSlantTrilist = new unsigned short[3 * usTriangles];
    memcpy(pusSlantTrilist, ausTrilist, 3 * usTriangles 
        * sizeof(unsigned short));
    pkShape = new NiTriShape(usVertices, pkSlantVertex, 0, 0, pkSlantTexUV,
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusSlantTrilist);
    pkShape->CalculateNormals();
    pkShape->AttachProperty(pkTexture);
    pkWall = new NiNode;
    pkWall->AttachChild(pkShape);
    m_pkInteract->AddWall(pkWall);
    m_spScene->AttachChild(pkWall);
    pkWall->SetName("grate");

    NiVertexColorProperty* pkVertexColor = new NiVertexColorProperty;
    pkVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spScene->AttachProperty(pkVertexColor);

    NiMaterialProperty* pkMaterial = new NiMaterialProperty;
    pkMaterial->SetAmbientColor(NiColor(0.5f, 0.5f, 0.5f));
    pkMaterial->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
    m_spScene->AttachProperty(pkMaterial);

    NiPoint3 kLightDir(0.0f, -4.0f, -1.0f);
    NiMatrix3 kRot;
    RotateModelXToVector(kLightDir, kRot);
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetRotate(kRot);
    spLight->SetAmbientColor(NiColor(0.75f, 0.75f, 0.75f));
    spLight->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
    spLight->SetSpecularColor(NiColor(0.0f,0.0f,0.0f));
    spLight->SetDimmer(1.0f);
    spLight->AttachAffectedNode(m_spScene);
    m_spScene->AttachChild(spLight);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    m_spFont = NiFont::Create(m_spRenderer,
        ConvertMediaFilename("CourierNew10.NFF"));

    return true;
}
//---------------------------------------------------------------------------
bool CollisionTestDynamic::CreateCamera()
{
    if (!NiApplication::CreateCamera())
        return false;

    float fCone = (float)tan(0.475f);   // ~ 35 mm. lens
    NiCamera::Frustum kFrustum(-fCone, fCone, fCone * 0.75f, -fCone * 0.75f,
        0.01f, 100.0f);
    
    m_spCamera->SetViewFrustum(kFrustum);

    // Position camera inside the room and above the floor.
    m_spCamera->SetTranslate(NiPoint3(0.05f, 0.3f, 0.0f));

    // Initial shooting of bullet places bullet in front of camera.  This
    // adjustment is multiplied by the camera direction and added to the
    // camera position to obtain the initial bullet location.
    m_fBulletAdjust = 2.8f * kFrustum.m_fNear;

    return true;
}
//---------------------------------------------------------------------------
bool CollisionTestDynamic::Initialize()
{
    if (!NiApplication::Initialize())
        return false;

    m_pkFrameRate = new NiFrameRate;
    assert(m_pkFrameRate);
    m_pkFrameRate->Init(true);

    // Set up camera turret.
    m_spTrnNode = new NiNode;
    m_spRotNode = new NiNode;
    m_spRotNode->AttachChild(m_spCamera);
    m_spTrnNode->AttachChild(m_spRotNode);

    float fTrnSpeed = 0.01f;
    float fRotSpeed = 0.01f;
    m_kTurret.SetStandardTrn(fTrnSpeed, m_spTrnNode);
    m_kTurret.SetStandardRot(fRotSpeed, m_spTrnNode, m_spRotNode);

    m_spTrnNode->Update(0.0f);

    NiCollisionData::SetEnableVelocity(true);   // Enable dynamic collisions.

    if (GetFullscreen())
        HidePointer();

    return true;
}
//---------------------------------------------------------------------------
void CollisionTestDynamic::Terminate()
{
    delete m_pkInteract;
    delete m_pcOutOfAmmoMsg;
    m_spText = 0;
    m_spFont = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
bool CollisionTestDynamic::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void CollisionTestDynamic::OnIdle()
{
    if (!MeasureTime())
        return;

    // Update the input system and handle user input.
    UpdateInput();
    ProcessInput();

    if (m_kTurret.Read())
        m_spTrnNode->Update(m_fAccumTime);

    m_pkInteract->UpdateCollisions(m_fAccumTime);
    
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER
        | NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();

    if (m_bFrameRateEnabled)
    {
        if (m_pkFrameRate)
        {
            m_pkFrameRate->TakeSample();
            m_pkFrameRate->Update();
        }
        assert(m_spScreenSpaceCamera);
        m_spScreenSpaceCamera->Click();
    }

    if (m_spText)
    {
        m_spRenderer->BeginPaint();
        m_spText->Draw(m_spRenderer);
        m_spRenderer->EndPaint();
    }

    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void CollisionTestDynamic::ProcessInput()
{
    // Check for whether keyboard exists.
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_SPACE))
        {
            ShootBullet();
        }
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
        {
            EnableFrameRate(!m_bFrameRateEnabled);
        }
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            NiOutputDebugString("Exiting CollisionTestDynamic Sample!\n");
            QuitCollideDemo();
        }
    }

    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check for whether gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_RDOWN))
        {
            ShootBullet();
        }
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            EnableFrameRate(!m_bFrameRateEnabled);
        }
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            NiOutputDebugString("Exiting CollisionTestDynamic Sample!\n");
            QuitCollideDemo();
        }
    }
}
//---------------------------------------------------------------------------
void CollisionTestDynamic::ShootBullet()
{
    if (!m_bEnableBullet)
        return;

    // Timer to delay slightly between bullets.
    if ((m_fAccumTime - m_fLastBulletTime) < BULLET_INTERVAL)
        return;
    m_fLastBulletTime = m_fAccumTime;

    m_uiBulletCount++;
    if (m_uiBulletCount > MAX_BULLETS)
    {
        CreateMessage();    // Report there are no more bullets.

        m_bEnableBullet = false;
        return;
    }

    NiPoint3 kVel = 2.4f * m_spCamera->GetWorldDirection();

    // Offset bullet slightly from camera center, so the individual bullets
    // don't completely obscure each other from the camera.
    NiPoint3 kPos = m_spCamera->GetWorldLocation()
        + NiPoint3(0.0f, -0.03f, 0.0f);
    kPos += m_fBulletAdjust * m_spCamera->GetWorldDirection();

    char acName[12];
    sprintf(acName,"bullet %u",m_uiBulletCount);
    NiNode* pkBullet = m_pkInteract->ShootBullet(acName, kPos, kVel,
        ms_kGravity);

    m_spScene->AttachChild(pkBullet);
    pkBullet->UpdateProperties();
    pkBullet->UpdateEffects();

    m_spScene->Update(m_fAccumTime);
}
//---------------------------------------------------------------------------
void CollisionTestDynamic::QuitCollideDemo()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
bool CollisionTestDynamic::CreateMessage()
{
    if (!m_spFont)
        return false;

    NiColorA kColor(1.0f, 1.0f, 0.5f, 1.0f);

    m_pcOutOfAmmoMsg = new char[MAX_STATUS_STR_LEN];
    sprintf(m_pcOutOfAmmoMsg, "Out of ammo...  (%d bullets)", MAX_BULLETS);

    unsigned int uiWinWidth = m_spRenderer->GetBackbufferWidth();
    float fTextWidth = 0;
    float fTextHeight = 0;
    m_spFont->GetTextExtent(m_pcOutOfAmmoMsg, fTextWidth, fTextHeight);
    
    m_spText = new NiString2D(m_spFont, NiFontString::COLORED, 
        MAX_STATUS_STR_LEN, m_pcOutOfAmmoMsg, kColor,
#if defined(_XBOX) || defined(PS2) || defined(NGC)
          uiWinWidth - (32 + (unsigned int)(fTextWidth)), 32);
#else
          uiWinWidth - (8 + (unsigned int)(fTextWidth)), 8);
#endif

    if (!m_spText)
        return false;

    return true;
}
//---------------------------------------------------------------------------
