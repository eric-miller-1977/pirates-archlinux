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

#include <NiApplication.h>

#include "ObjectPick.h"
#include <NiInputSystem.h>
#include <NiAnimation.h>
#include <NiSystemCursor.h>

const char* ObjectPick::ms_pcFilename = 
#if defined(WIN32)
    "HarleyTumblePartitioned.nif";
#else   //#if defined(WIN32)
    "HarleyTumbleStrips.nif";
#endif  //#if defined(WIN32)

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new ObjectPick;
}
//---------------------------------------------------------------------------
ObjectPick::ObjectPick() : 
    NiApplication("ObjectPick", 640, 480), 
    m_uiPickNumber(0), 
    m_bPickWholeScene(true)
{
}
//---------------------------------------------------------------------------
bool ObjectPick::Initialize()
{
    if (!CreateCamera())
        return false;

    if (!CreateRenderer())
        return false;

    if (!CreateScreenSpaceCamera())
        return false;

    if (!CreateScene())
        return false;

#if defined(WIN32) && !defined(_XBOX)
    // Disable system cursor since we're using NiCursor.
    m_bExclusiveMouse = true;
#endif

    if (!CreateInputSystem())
        return false;

    if (!CreatePicker())
        return false;

    if (!CreateViewScreenGeometry())
        return false;

    if (!CreateMousePointer())
        return false;

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);
    m_spCamera->Update(0.0f);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    m_pkCurrentPick = NULL;

    return true;
}
//---------------------------------------------------------------------------
bool ObjectPick::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void ObjectPick::OnIdle()
{
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    // Update animated character
    m_spScene->Update(m_fAccumTime);

    PerformPick();

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);

    m_spRenderer->BeginPaint();
    
    m_spRenderer->SetCameraData(m_spCamera->GetWorldTranslate(),
        m_spCamera->GetWorldDirection(), m_spCamera->GetWorldUpVector(),
        m_spCamera->GetWorldRightVector(), m_spCamera->GetViewFrustum(),
        m_spCamera->GetViewPort());
    m_spScene->CullShow(m_spCamera);

    m_spText->Draw(m_spRenderer);

    m_spRenderer->EndPaint();

    // Demonstration purpose only - show the pick texture in the upper left
    if (m_uiPickNumber)
        m_spScreenSpaceCamera->Click();

    m_spCursor->Draw(0);
    m_spCamera->SwapBuffers();

    m_iClicks++;
}
//---------------------------------------------------------------------------
void ObjectPick::PerformPick()
{
    bool bPerformPick = false;
    int iX = 0;
    int iY = 0;

    NiInputMouse* pkMouse = GetInputSystem()->GetMouse();
    if (pkMouse)
    {
        if (pkMouse->ButtonWasPressed(NiInputMouse::NIM_LEFT))
            bPerformPick = true;
    }

    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
            bPerformPick = true;
    }

    if (bPerformPick)
    {
        m_spCursor->GetScreenSpacePosition(iX, iY);

        char acTemp[1024];
        sprintf(acTemp, "Pick at = %4d,%4d\n", iX, iY);
        NiOutputDebugString(acTemp);

        if (m_spColorPicker)
        {
            m_spColorPicker->StartPick(m_spCamera, iX, iY);
            if (m_bPickWholeScene)
            {
                // Render the entire scene for picking
                m_spColorPicker->RecursivePickRender(m_spScene);
            }
            else
            {
                // Render a subset of the scene for picking
                m_spColorPicker->RecursivePickRender(m_spHarley);
                m_spColorPicker->RecursivePickRender(m_spClone);
            }
            m_pkCurrentPick = m_spColorPicker->EndPick();

            char acBuf[512];
            if (m_pkCurrentPick)
            {
                sprintf(acBuf, "Picked Object: \"%s\"", 
                    m_pkCurrentPick->GetName());
                unsigned int uiCurrentEnd = strlen(acBuf);
                NiAVObject* pkPicked = 
                    ((NiAVObject*)m_pkCurrentPick)->GetParent();
                while (pkPicked)
                {
                    sprintf(acBuf + uiCurrentEnd, ",\n  child of \"%s\"", 
                        pkPicked->GetName());
                    uiCurrentEnd = strlen(acBuf);
                    pkPicked = pkPicked->GetParent();
                }
            }
            else
            {
                sprintf(acBuf, "No object picked");
            }

            m_spText->sprintf("Pick number %d\n"
                "Pick %s room geometry\n"
                "Location: %4d, %4d\n%s", m_uiPickNumber, 
                (m_bPickWholeScene ? "includes" : "does not include"),
                iX, iY, acBuf);
            m_uiPickNumber++;
        }
    }
}
//---------------------------------------------------------------------------
void ObjectPick::ProcessInput()
{
    HandleMouse();
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void ObjectPick::Terminate()
{
    m_spColorPicker = 0;
    m_spHarley = 0;
    m_spClone = 0;
    
    if (m_spRenderer)
        m_spRenderer->PurgeAllTextures(true);

    NiSystemCursor::Shutdown();

    NiApplication::Terminate();

    // display frame rate
    char acStr[256];
    m_fFrameRate = m_iClicks/m_fAccumTime;
    sprintf(acStr,"%d Frames, %f Secs, %f FPS\n",
        m_iClicks, m_fAccumTime, m_fFrameRate);
    NiOutputDebugString("Terminator Stats: ");
    NiOutputDebugString(acStr);
    NiOutputDebugString("\n");
}
//---------------------------------------------------------------------------
bool ObjectPick::CreateScene()
{
    m_spScene = new NiNode;
    if (!m_spScene)
        return false;
    m_spScene->SetName("Scene Root");

    // Load character from file
    NiStream kStream;

    if (!kStream.Load(ConvertMediaFilename(ms_pcFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return false;
    }

    unsigned int uiCount = kStream.GetObjectCount();
    assert(uiCount > 0 );
    
    // Find root of scene graph and the animated camera
    for (unsigned int i = 0; i < uiCount; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);

        if (NiIsKindOf(NiNode, pkObject))
        {
            // Set first node as root
            m_spHarley = (NiNode*)pkObject;

            // Detach any lights that might have been attached in the modeler
            RemoveLights(m_spHarley);
        }
        else if (NiIsKindOf(NiCamera, pkObject))
        {
            // set the display for the camera
            m_spCamera = (NiCamera*)pkObject;
        }
    }

    // Move the character into the center of the scene
    assert (m_spHarley);
    m_spHarley->SetTranslate(
        m_spHarley->GetTranslate() - NiPoint3(-100.0f, 100.0f, 0.0f));
    m_spHarley->SetName("Harley Root");

    NiTexturingProperty* pkTexProp = 
        new NiTexturingProperty(ConvertMediaFilename("base.bmp"));
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spHarley->AttachProperty(pkTexProp);
    m_spScene->AttachChild(m_spHarley);

    // Clone the clown
    NiObjectNET::SetDefaultCopyType(NiObjectNET::COPY_EXACT);
    m_spClone = (NiNode*)m_spHarley->Clone();
    m_spClone->SetName("Cloned Harley Root");
    m_spClone->SetTranslate(
        m_spClone->GetTranslate() + NiPoint3(50.0f, 0.0f, 0.0f));
    m_spScene->AttachChild(m_spClone);

    // Create the 3-walled room
    NiNodePtr spRoom = CreateRoom();

    // Attach both the room and the character to the scene
    m_spScene->AttachChild(spRoom);

    NiDitherProperty* pD = new NiDitherProperty;
    pD->SetDithering(true);
    m_spScene->AttachProperty(pD);

    // Create a rotation matrix that will rotate the model-space X vector
    // towards the desired light direction
    NiMatrix3 kRot;
    kRot.MakeZRotation(NI_HALF_PI);

    // Create a basic light, pointing towards the face of the character
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetRotate(kRot);
    spLight->SetAmbientColor(NiColor(0.75f,0.75f,0.75f));
    spLight->SetDiffuseColor(NiColor(1.0f,1.0f,1.0f));
    spLight->SetSpecularColor(NiColor(0.0f,0.0f,0.0f));
    spLight->SetDimmer(1.0f);
    spLight->AttachAffectedNode(m_spScene);
    m_spScene->AttachChild(spLight);

    // Reset the animations and set them to loop
    ResetAnimation(m_spScene);

    m_spFont = NiFont::Create(m_spRenderer, 
        ConvertMediaFilename("CourierNew10.NFF"));
    assert (m_spFont);   

    NiColorA kColor(1.0f, 0.5f, 0.5f, 1.0f);
    m_spText = new NiString2D(m_spFont, NiFontString::COLORED, 512, 
        NULL, kColor, 32, 360);
    assert (m_spText);

    return true;
}
//---------------------------------------------------------------------------
NiNodePtr ObjectPick::CreateRoom()
{
    NiNodePtr spNode = new NiNode;
    spNode->SetName("Room Node");

    // Create the rectangular floor object

    NiPoint3* pkFloorVerts = new NiPoint3[4];
        
    pkFloorVerts[0] = NiPoint3(-250.0f, -250.0f, -7.5f);
    pkFloorVerts[1] = NiPoint3(250.0f, -250.0f, -7.5f);
    pkFloorVerts[2] = NiPoint3(250.0f, 250.0f, -7.5f);
    pkFloorVerts[3] = NiPoint3(-250.0f, 250.0f, -7.5f);

    NiPoint2* pkFloorTexCoords = new NiPoint2[4];
    pkFloorTexCoords[0] = NiPoint2(-5.0f, -5.0f);
    pkFloorTexCoords[1] = NiPoint2(5.0f, -5.0f);
    pkFloorTexCoords[2] = NiPoint2(5.0f, 5.0f);
    pkFloorTexCoords[3] = NiPoint2(-5.0f, 5.0f);

    NiColorA* pkFloorColors = new NiColorA[4];
    pkFloorColors[0] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkFloorColors[1] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkFloorColors[2] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkFloorColors[3] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);

    unsigned short* pusConn = new unsigned short[6];
    pusConn[0] = 0;
    pusConn[1] = 1;
    pusConn[2] = 3;
    pusConn[3] = 1;
    pusConn[4] = 2;
    pusConn[5] = 3;

    NiTriShapePtr spFloor = new NiTriShape(4, pkFloorVerts, NULL, 
        pkFloorColors, pkFloorTexCoords, 1, NiGeometryData::NBT_METHOD_NONE, 
        2, pusConn);
    spFloor->CalculateNormals();
    spFloor->SetName("Floor");
    spNode->AttachChild(spFloor);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty(
        ConvertMediaFilename("stone.rgb"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spFloor->AttachProperty(pkTexProp);

    // Create the rectangular side wall object

    NiPoint3* pkWall1Verts = new NiPoint3[4];
    pkWall1Verts[0] = NiPoint3(250.0f, 250.0f, -7.5f);
    pkWall1Verts[1] = NiPoint3(250.0f, -250.0f, -7.5f);
    pkWall1Verts[2] = NiPoint3(250.0f, -250.0f, 250.0f-7.5f);
    pkWall1Verts[3] = NiPoint3(250.0f,  250.0f, 250.0f-7.5f);

    NiPoint2* pkWall1TexCoords = new NiPoint2[4];
    pkWall1TexCoords[0] = NiPoint2(-1.0f, -1.0f);
    pkWall1TexCoords[1] = NiPoint2(1.0f, -1.0f);
    pkWall1TexCoords[2] = NiPoint2(1.0f, 1.0f);
    pkWall1TexCoords[3] = NiPoint2(-1.0f, 1.0f);

    NiColorA* pkWall1Colors = new NiColorA[4];
    pkWall1Colors[0] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pkWall1Colors[1] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pkWall1Colors[2] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pkWall1Colors[3] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);

    pusConn = new unsigned short[6];
    pusConn[0] = 0;
    pusConn[1] = 1;
    pusConn[2] = 3;
    pusConn[3] = 1;
    pusConn[4] = 2;
    pusConn[5] = 3;

    NiTriShapePtr spSideWall = new NiTriShape(4, pkWall1Verts, NULL, 
        pkWall1Colors, pkWall1TexCoords, 1, NiGeometryData::NBT_METHOD_NONE, 
        2, pusConn);
    spSideWall->CalculateNormals();
    spSideWall->SetName("Side Wall");
    spNode->AttachChild(spSideWall);

    // Create the rectangular back wall object
    NiPoint3* pkWall2Verts = new NiPoint3[4];
    pkWall2Verts[0] = NiPoint3(250.0f, -250.0f, -7.5f);
    pkWall2Verts[1] = NiPoint3(-250.0f, -250.0f, -7.5f);
    pkWall2Verts[2] = NiPoint3(-250.0f, -250.0f, 250.0f-7.5f);
    pkWall2Verts[3] = NiPoint3(250.0f,  -250.0f, 250.0f-7.5f);

    NiPoint2* pkWall2TexCoords = new NiPoint2[4];
    pkWall2TexCoords[0] = NiPoint2(-1.0f, -1.0f);
    pkWall2TexCoords[1] = NiPoint2(1.0f, -1.0f);
    pkWall2TexCoords[2] = NiPoint2(1.0f, 1.0f);
    pkWall2TexCoords[3] = NiPoint2(-1.0f, 1.0f);

    NiColorA* pkWall2Colors = new NiColorA[4];
    pkWall2Colors[0] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkWall2Colors[1] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkWall2Colors[2] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pkWall2Colors[3] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);

    pusConn = new unsigned short[6];
    pusConn[0] = 0;
    pusConn[1] = 1;
    pusConn[2] = 3;
    pusConn[3] = 1;
    pusConn[4] = 2;
    pusConn[5] = 3;

    NiTriShapePtr spBackWall = new NiTriShape(4, pkWall2Verts, NULL, 
        pkWall2Colors, pkWall2TexCoords, 1, NiGeometryData::NBT_METHOD_NONE, 
        2, pusConn);
    spBackWall->CalculateNormals();
    spBackWall->SetName("Back Wall");
    spNode->AttachChild(spBackWall);

    NiVertexColorProperty* pkVCProp = new NiVertexColorProperty;
    pkVCProp->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pkVCProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    spNode->AttachProperty(pkVCProp);

    pkTexProp = new NiTexturingProperty(ConvertMediaFilename("wall.rgb"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spNode->AttachProperty(pkTexProp);

    return spNode;
}
//---------------------------------------------------------------------------
void ObjectPick::RemoveLights(NiAVObject* pkObject)
{
    pkObject->RemoveProperty(NiTexturingProperty::GetType());

    // Recurse over all children
    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        pkNode->DetachAllEffects();

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RemoveLights(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void ObjectPick::ResetAnimation(NiAVObject* pkObject)
{
    NiTimeController* pkController = pkObject->GetControllers();

    // Process any animation controllers to set them to LOOP and be APP_TIMEd
    while (pkController)
    {
        pkController->SetCycleType(NiTimeController::LOOP);
        pkController->SetAnimType(NiTimeController::APP_TIME);
        pkController = pkController->GetNext();
    }

    // Do the same for any animation controllers attached to the rendering 
    // properties
    NiTListIterator kPos = pkObject->GetPropertyList().GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProp = pkObject->GetPropertyList().GetNext(kPos);
        if (pkProp)
        {
            pkController = pkProp->GetControllers();
            while (pkController)
            {
                pkController->SetCycleType(NiTimeController::LOOP);
                pkController->SetAnimType(NiTimeController::APP_TIME);
                pkController = pkController->GetNext();
            }
        }
    }

    // Recurse over all children
    if (NiIsKindOf(NiNode, pkObject))
    {        
        NiNode* pkNode = (NiNode*)pkObject;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                ResetAnimation(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
bool ObjectPick::CreateViewScreenGeometry()
{
    NiPoint2* pkPoints = new NiPoint2[4];
    pkPoints[0] = NiPoint2(32.0f, 96.0f);
    pkPoints[1] = NiPoint2(96.0f, 96.0f);
    pkPoints[2] = NiPoint2(96.0f, 32.0f);
    pkPoints[3] = NiPoint2(32.0f, 32.0f);

    NiPoint2* pkTexCoords = new NiPoint2[4];
    pkTexCoords[0] = NiPoint2(0.0f, 1.0f);
    pkTexCoords[1] = NiPoint2(1.0f, 1.0f);
    pkTexCoords[2] = NiPoint2(1.0f, 0.0f);
    pkTexCoords[3] = NiPoint2(0.0f, 0.0f);

    NiScreenGeometry* pkScreenGeom = 
        new NiScreenGeometry(new NiScreenGeometryData);
    pkScreenGeom->SetName("ViewScreen");
    pkScreenGeom->SetPixelAccurate(true);
    pkScreenGeom->AddScreenElement(4, pkPoints, NULL, pkTexCoords, 1);
    pkScreenGeom->UpdateGeometryData();

    pkScreenGeom->SetTranslate(0.0f, 0.0f, 0.3f);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty;

    pkTexProp->SetBaseTexture(m_spColorPicker->GetRenderTexture());
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_NEAREST);
    pkScreenGeom->AttachProperty(pkTexProp);

    m_spScreenSpaceCamera->AttachScreenGeometry(pkScreenGeom);

    // White Border
    pkPoints = new NiPoint2[4];
    pkPoints[0] = NiPoint2(30.0f, 98.0f);
    pkPoints[1] = NiPoint2(98.0f, 98.0f);
    pkPoints[2] = NiPoint2(98.0f, 30.0f);
    pkPoints[3] = NiPoint2(30.0f, 30.0f);

    NiScreenGeometry* pkScreenGeomBorder = 
        new NiScreenGeometry(new NiScreenGeometryData);
    pkScreenGeomBorder->SetName("Border");
    pkScreenGeomBorder->SetPixelAccurate(true);
    pkScreenGeomBorder->AddScreenElement(4, pkPoints, NULL, NULL, 0);
    pkScreenGeomBorder->UpdateGeometryData();

    pkScreenGeomBorder->SetTranslate(0.0f, 0.0f, 0.5f);

    NiMaterialProperty* pkMatProp = new NiMaterialProperty;
    pkMatProp->SetEmittance(NiColor::WHITE);
    pkMatProp->SetAlpha(1.0f);
    pkScreenGeomBorder->AttachProperty(pkMatProp);

    NiVertexColorProperty* pkVCProp = new NiVertexColorProperty;
    pkVCProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkVCProp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkScreenGeomBorder->AttachProperty(pkVCProp);

    m_spScreenSpaceCamera->AttachScreenGeometry(pkScreenGeomBorder);

    // Red pixel

    pkPoints = new NiPoint2[4];
    pkPoints[0] = NiPoint2(64.0f, 68.0f);
    pkPoints[1] = NiPoint2(68.0f, 68.0f);
    pkPoints[2] = NiPoint2(68.0f, 64.0f);
    pkPoints[3] = NiPoint2(64.0f, 64.0f);

    NiScreenGeometry* pkScreenGeomPixel = 
        new NiScreenGeometry(new NiScreenGeometryData);
    pkScreenGeomPixel->SetName("Border");
    pkScreenGeomPixel->SetPixelAccurate(true);
    pkScreenGeomPixel->AddScreenElement(4, pkPoints, NULL, NULL, 0);
    pkScreenGeomPixel->UpdateGeometryData();

    pkScreenGeomPixel->SetTranslate(0.0f, 0.0f, 0.1f);

    pkMatProp = new NiMaterialProperty;
    pkMatProp->SetEmittance(NiColor(1.0f, 0.0f, 0.0f));
    pkMatProp->SetAlpha(0.5f);
    pkScreenGeomPixel->AttachProperty(pkMatProp);

    pkVCProp = new NiVertexColorProperty;
    pkVCProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkVCProp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkScreenGeomPixel->AttachProperty(pkVCProp);

    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(true);
    pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    pkScreenGeomPixel->AttachProperty(pkAlpha);

    m_spScreenSpaceCamera->AttachScreenGeometry(pkScreenGeomPixel);

    m_spScreenSpaceCamera->GetScene()->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool ObjectPick::CreatePicker()
{
    m_spColorPicker = new ColorPicker(m_spRenderer, 
        m_spRenderer->GetBackbufferWidth(), 
        m_spRenderer->GetBackbufferHeight());
    if (m_spColorPicker)
        return true;

    return false;
}
//---------------------------------------------------------------------------
const NiAVObject* ObjectPick::GetPickedObject()
{
    return m_pkCurrentPick;
}
//---------------------------------------------------------------------------
bool ObjectPick::CreateMousePointer()
{
    NiRect<int> kRect;

    kRect.m_left = 0;
    kRect.m_top = 0;
    kRect.m_right = m_spRenderer->GetBackbufferWidth();
    kRect.m_bottom = m_spRenderer->GetBackbufferHeight();

    m_spCursor = NiSystemCursor::Create(m_spRenderer, kRect, 
        NiCursor::IMMEDIATE, NiSystemCursor::STANDARD);

    if (m_spCursor == 0)
        return false;

    m_spCursor->SetPosition(0.0f, 320, 240);
    m_spCursor->Show(true);

    return true;
}
//---------------------------------------------------------------------------
void ObjectPick::HandleMouse()
{
    // Check for the mouse
    NiInputMouse* pkMouse = GetInputSystem()->GetMouse();
    if (pkMouse)
    {
        int iX, iY, iZ = 0;
        if (pkMouse->GetPositionDelta(iX, iY, iZ))
        {
            if ((iX != 0) || (iY != 0))
                m_spCursor->Move(0.0f, iX, iY);
        }
    }
}
//---------------------------------------------------------------------------
void ObjectPick::HandleKeyboard()
{
    // Check for the keyboard
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (!pkKeyboard)
        return;

    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
        SceneTranslateZ(fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
        SceneTranslateZ(-fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
        SceneTranslateY(fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
        SceneTranslateY(-fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
        SceneTranslateX(-fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
        SceneTranslateX(fFactor);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_I))
        SceneRotateZ(-0.1f);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
        SceneRotateZ(0.1f);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
        SceneRotateY(0.1f);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_J))
        SceneRotateY(-0.1f);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Y))
        SceneRotateX(0.1f);
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_H))
        SceneRotateX(-0.1f);

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
        m_bPickWholeScene = !m_bPickWholeScene;
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitObjectPick();
    }
}
//---------------------------------------------------------------------------
void ObjectPick::HandleGamePad()
{
    // Check for the gamepad
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    if (!pkGamePad)
        return;

    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateZ(0.1f);
        else
            SceneTranslateY(-fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateZ(-0.1f);
        else
            SceneTranslateY(fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateY(0.1f);
        else
            SceneTranslateZ(fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateY(-0.1f);
        else
            SceneTranslateZ(-fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L1))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateX(-0.1f);
        else
            SceneTranslateX(-fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L2))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            SceneRotateX(0.1f);
        else
            SceneTranslateX(fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        m_bPickWholeScene = !m_bPickWholeScene;

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting ObjectPick!\n");
        QuitObjectPick();
    }

    int iX = 0;
    int iY = 0;
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, iX, iY);

    if ((iX != 0) || (iY != 0))
    {
        // Scale down the value a bit, so the cursor doesn't move quite so
        // fast.
        m_spCursor->Move(0.0f, iX / 16, iY / 16);
    }
}
//---------------------------------------------------------------------------
void ObjectPick::SceneTranslateX(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.x -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void ObjectPick::SceneTranslateY(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.y -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void ObjectPick::SceneTranslateZ(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.z -= fFactor;
    m_spScene->SetTranslate(kTrn);
}
//---------------------------------------------------------------------------
void ObjectPick::SceneRotateX(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeXRotation(fAngle);
    m_spScene->SetRotate(kRot*m_spScene->GetRotate());
}
//---------------------------------------------------------------------------
void ObjectPick::SceneRotateY(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeYRotation(fAngle);
    m_spScene->SetRotate(kRot*m_spScene->GetRotate());
}
//---------------------------------------------------------------------------
void ObjectPick::SceneRotateZ(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeZRotation(fAngle);
    m_spScene->SetRotate(kRot*m_spScene->GetRotate());
}
//---------------------------------------------------------------------------
void ObjectPick::QuitObjectPick()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
