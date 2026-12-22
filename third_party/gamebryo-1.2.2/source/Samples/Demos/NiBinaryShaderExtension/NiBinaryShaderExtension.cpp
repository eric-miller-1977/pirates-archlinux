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

#include "NiBinaryShaderExtension.h"
#include <NiAnimation.h>
#include <NiD3DDefines.h>

#include <NiShader.h>
#include <NiShaderFactory.h>
#include <NiShaderLibrary.h>
#include <NiShaderLibraryDesc.h>
#include <NiD3DShaderProgramFactory.h>
#include <NiD3DRendererHeaders.h>

#include <NiBinaryShader.h>
#include <NSBShader.h>

#if defined(_USRDLL)
    #if defined(_DX9)
    #elif defined(_DX8)
    #endif  //#if defined(_DX9)
#endif  //#if defined(_USRDLL)

#include "MyBinaryShader.h"
#include "ShaderHelper.h"

const char* NiBinaryShaderExtension::ms_pFilename =
#if defined(_TEST_PARTITIONING_)
    "HarleyTumbleStrips.nif";
#else   //#if defined(_TEST_PARTITIONING_)
    "HarleyTumblePartitioned.nif";
#endif  //#if defined(_TEST_PARTITIONING_)

    //  MANY PIECES IN THE HARLEY!
#define OBJECT_COUNT    12
    char* g_pacHarleyChunks[OBJECT_COUNT] = {
        "ankles",       // 0
        "costume",      // 1
        "face01",       // 2
        "hat",          // 3
        "lashes",       // 4
        "shoes",        // 5
        "collar",       // 6
        "eyewhite",     // 7
        "gloves",       // 8
        "iris",         // 9
        "pupil",        // 10
        "wrists"        // 11
    };

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    NSBShader::SetCreateNiBinaryShaderCallback(
        NiBinaryShaderExtension::MyCreateNiBinaryShaderCallback);

    return new NiBinaryShaderExtension;    
}
//---------------------------------------------------------------------------
NiBinaryShaderExtension::NiBinaryShaderExtension() : 
    NiApplication("NiBinaryShaderExtension", 640, 480)
{
    m_pkShaderHelper = 0;

    m_iClicks = 0;
    m_bZoomMode = false;
    m_spClown = 0;
    m_spRoom = 0;
    m_spTex = 0;
    m_spCameraNode = 0;
    m_spCameraFollowNode = 0;
    m_bUseIndexPal20 = true;

    m_uiWidth = 640;
    m_uiHeight = 480;
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::Initialize()
{
    if (!CreateRenderer())
        return false;

    if (!CreateInputSystem())
        return false;

    if (!CreateScene())
        return false;

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);
    m_spCamera->Update(0.0f);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();
    m_spScene->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::OnIdle()
{
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    // Update animated character
    m_spClown->Update(m_fAccumTime);

    if (m_bZoomMode)
    {
        m_spCamera->LookAtWorldPoint (
            m_spCameraFollowNode->GetWorldTranslate() +
            NiPoint3(0.0f, 0.0f, 10.0f), NiPoint3::UNIT_Z);
        m_spCamera->Update(0.0f);
    }

    // Render
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
    m_spCamera->Click();

    if (m_spLabel)
    {
        m_spRenderer->BeginPaint();
        m_spLabel->Draw(m_spRenderer);
        m_spRenderer->EndPaint();
    }

    m_spCamera->SwapBuffers();

#if defined(_XBOX_PROFILE_BUILD_)
    if (D3DPERF_QueryRepeatFrame())
    {
        m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
            NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
        m_spCamera->Click();

        if (m_spLabel)
        {
            m_spRenderer->BeginPaint();
            m_spLabel->Draw(m_spRenderer);
            m_spRenderer->EndPaint();
        }

        m_spCamera->SwapBuffers();
    }
#endif  //#if defined(_XBOX_PROFILE_BUILD_)

    m_iClicks++;
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::Terminate()
{
    CleanupShaderLibraries();

    m_spTex = 0;
    m_spClown = 0;
    m_spRoom = 0;
    m_spCameraNode = 0;
    m_spCameraFollowNode = 0;

    NiApplication::Terminate();

    // display frame rate
    char pStr[256];
    m_fFrameRate = m_iClicks/m_fAccumTime;
    sprintf(pStr,"%d Frames, %f Secs, %f FPS\n",
        m_iClicks, m_fAccumTime, m_fFrameRate);
#if (defined(WIN32) && !defined(_XBOX))
    NiMessageBox(pStr, "NiBinaryShaderExtension Stats");
#else
    NiOutputDebugString("NiBinaryShaderExtension Stats: ");
    NiOutputDebugString(pStr);
    NiOutputDebugString("\n");
#endif
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::CreateScene()
{
    // Register our shader libraries
    if (!SetupShaderSystem())
    {
    }

    NiApplication::CreateScene();

    // Load character from file
    NiStream stream;

    if (! stream.Load(ConvertMediaFilename(ms_pFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return false;
    }

    int count = stream.GetObjectCount();
    assert( count > 0 );
    
    bool bFirst = true;

    // Find root of scene graph and the animated camera
    for (int i = 0; i < count; i++)
    {
        NiObject* pObject = stream.GetObjectAt(i);

        if (NiIsKindOf(NiNode, pObject))
        {
            // Set first node as root
            m_spClown = (NiNode*)pObject;

            // Detach any lights that might have been attached in the modeler
            RemoveLights(m_spClown);
        }
        else if (NiIsKindOf(NiCamera, pObject))
        {
            // set the display for the camera
            m_spCamera = (NiCamera*)pObject;

            // Create parent node for camera and other camera-related objects
            m_spCameraNode = new NiNode;

            // Copy camera transforms into new node, and then set the 
            // transforms in the camera to the identity
            m_spCameraNode->SetRotate(m_spCamera->GetRotate());
            m_spCameraNode->SetTranslate(m_spCamera->GetTranslate());
            m_spCamera->SetRotate(NiMatrix3::IDENTITY);
            m_spCamera->SetTranslate(NiPoint3::ZERO);

            // If the camera was attached inside the scene, detach it and 
            // attach the new camera parent in its place.  Then, attach the
            // camera as a child of the new parent node
            NiNode* pParent = NiDynamicCast(NiNode, m_spCamera->GetParent());
            if(pParent)
                pParent->AttachChild(m_spCameraNode);

            m_spCameraNode->AttachChild(m_spCamera);

            bFirst = false;
        }
    }

    // Move the character into the center of the scene
    m_spClown->SetTranslate(
        m_spClown->GetTranslate()-NiPoint3(-100.0f,100.0f,0.0f));

    m_spClown->UpdateProperties();
    //  Precache the clown...
    SetupNiBinaryShaderExtensionTest();

    // Create the 3-walled room
    m_spRoom = CreateRoom();

    // Attach both the room and the character to the scene
    m_spScene->AttachChild(m_spRoom);
    m_spScene->AttachChild(m_spClown);

    NiDitherProperty* pD = new NiDitherProperty;
    pD->SetDithering(true);
    m_spScene->AttachProperty(pD);

    m_spTex = new NiTexturingProperty(ConvertMediaFilename("base.bmp"));
    m_spTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spClown->AttachProperty(m_spTex);

    // use z-buffering
    NiZBufferPropertyPtr pZBuffer = new NiZBufferProperty;
    pZBuffer->SetZBufferTest(true);
    pZBuffer->SetZBufferWrite(true);
    m_spScene->AttachProperty(pZBuffer);

    NiPoint3 lightDir(0.0f, -4.0f, -1.0f);
    
    // Create a rotation matrix that will rotate the model-space X vector
    // towards the desired light direction
    NiMatrix3 rot;
    RotateModelXToVector(lightDir, rot);

    // Create a basic light, pointing towards the face of the character
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetRotate(rot);
    spLight->SetAmbientColor(NiColor(0.75f,0.75f,0.75f));
    spLight->SetDiffuseColor(NiColor(1.0f,1.0f,1.0f));
    spLight->SetSpecularColor(NiColor(0.0f,0.0f,0.0f));
    spLight->SetDimmer(1.0f);
    spLight->AttachAffectedNode(m_spScene);
    m_spScene->AttachChild(spLight);

    // Reset the animations and set them to loop
    ResetAnimation(m_spScene);

    m_spCameraFollowNode = (NiNode*)(m_spClown->GetObjectByName("Bip01"));

    m_spCameraFollowNode->Update(0.0f);

    CreateFontAndLabel();

    return true;
}
//---------------------------------------------------------------------------
NiNodePtr NiBinaryShaderExtension::CreateRoom()
{
    NiNodePtr spNode = new NiNode;

    // Create the rectangular floor object

    NiPoint3* pPtsF = new NiPoint3[4];
        
    pPtsF[0] = NiPoint3(-250.0f, -250.0f, -7.5f);
    pPtsF[1] = NiPoint3(250.0f, -250.0f, -7.5f);
    pPtsF[2] = NiPoint3(250.0f, 250.0f, -7.5f);
    pPtsF[3] = NiPoint3(-250.0f, 250.0f, -7.5f);

    NiPoint2* pTUVsF = new NiPoint2[4];
    pTUVsF[0] = NiPoint2(-5.0f, -5.0f);
    pTUVsF[1] = NiPoint2(5.0f, -5.0f);
    pTUVsF[2] = NiPoint2(5.0f, 5.0f);
    pTUVsF[3] = NiPoint2(-5.0f, 5.0f);

    NiColorA* pColsF = new NiColorA[4];
    pColsF[0] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsF[1] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsF[2] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsF[3] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);

    unsigned short* pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spFloor = new NiTriShape(4, pPtsF, NULL, pColsF, pTUVsF,
        1, NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spFloor->CalculateNormals();
    spNode->AttachChild(spFloor);

    NiTexturingProperty* pTex = new NiTexturingProperty(
        ConvertMediaFilename("stone.rgb"));
    pTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spFloor->AttachProperty(pTex);

    // Create the rectangular side wall object

    NiPoint3* pPtsW1 = new NiPoint3[4];
    pPtsW1[0] = NiPoint3(250.0f, 250.0f, -7.5f);
    pPtsW1[1] = NiPoint3(250.0f, -250.0f, -7.5f);
    pPtsW1[2] = NiPoint3(250.0f, -250.0f, 250.0f-7.5f);
    pPtsW1[3] = NiPoint3(250.0f,  250.0f, 250.0f-7.5f);

    NiPoint2* pTUVsW1 = new NiPoint2[4];
    pTUVsW1[0] = NiPoint2(-1.0f, -1.0f);
    pTUVsW1[1] = NiPoint2(1.0f, -1.0f);
    pTUVsW1[2] = NiPoint2(1.0f, 1.0f);
    pTUVsW1[3] = NiPoint2(-1.0f, 1.0f);

    NiColorA* pColsW1 = new NiColorA[4];
    pColsW1[0] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pColsW1[1] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pColsW1[2] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);
    pColsW1[3] = NiColorA(0.3f, 0.3f, 0.2f, 1.0f);

    pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spSideWall = new NiTriShape(4, pPtsW1, NULL, pColsW1, 
        pTUVsW1, 1, NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spSideWall->CalculateNormals();
    spNode->AttachChild(spSideWall);

    // Create the rectangular back wall object

    NiPoint3* pPtsW2 = new NiPoint3[4];
    pPtsW2[0] = NiPoint3(250.0f, -250.0f, -7.5f);
    pPtsW2[1] = NiPoint3(-250.0f, -250.0f, -7.5f);
    pPtsW2[2] = NiPoint3(-250.0f, -250.0f, 250.0f-7.5f);
    pPtsW2[3] = NiPoint3(250.0f,  -250.0f, 250.0f-7.5f);

    NiPoint2* pTUVsW2 = new NiPoint2[4];
    pTUVsW2[0] = NiPoint2(-1.0f, -1.0f);
    pTUVsW2[1] = NiPoint2(1.0f, -1.0f);
    pTUVsW2[2] = NiPoint2(1.0f, 1.0f);
    pTUVsW2[3] = NiPoint2(-1.0f, 1.0f);

    NiColorA* pColsW2 = new NiColorA[4];
    pColsW2[0] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsW2[1] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsW2[2] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);
    pColsW2[3] = NiColorA(0.5f, 0.5f, 0.4f, 1.0f);

    pConn = new unsigned short[6];
    pConn[0] = 0;
    pConn[1] = 1;
    pConn[2] = 3;
    pConn[3] = 1;
    pConn[4] = 2;
    pConn[5] = 3;

    NiTriShapePtr spBackWall = new NiTriShape(4, pPtsW2, NULL, pColsW2, 
        pTUVsW2, 1, NiGeometryData::NBT_METHOD_NONE, 2, pConn);
    spBackWall->CalculateNormals();
    spNode->AttachChild(spBackWall);


    NiVertexColorProperty* pVertexColor = new NiVertexColorProperty;
    pVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);

    pVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    spNode->AttachProperty(pVertexColor);

    pTex = new NiTexturingProperty(ConvertMediaFilename("wall.rgb"));
    pTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spNode->AttachProperty(pTex);

    return spNode;
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::CreateFontAndLabel()
{
    m_spFont = NiFont::Create(m_spRenderer, 
        ConvertMediaFilename("CourierNew10.NFF"));
    if (!m_spFont)
        return false;

    NiColorA kColor(1.0f, 1.0f, 0.0f, 1.0f);

    m_spLabel = new NiString2D(m_spFont, NiFontString::COLORED, 64, 
        "IndexPal20 Shader", kColor, 40, 20);
    if (!m_spLabel)
        return false;
    return true;
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::ProcessInput()
{
    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();

    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Z))
        {
            const float fZoom = 2.5f;
            NiFrustum kFrust = m_spCamera->GetViewFrustum();
            if (m_bZoomMode)
            {
                kFrust.m_fLeft *= fZoom;
                kFrust.m_fRight *= fZoom;
                kFrust.m_fTop *= fZoom;
                kFrust.m_fBottom *= fZoom;
                m_spCamera->LookAtWorldPoint(NiPoint3(0.0f, -30.0f, 45.0f),
                    NiPoint3::UNIT_Z);
                m_spCamera->Update(0.0f);
                m_bZoomMode = false;
            }
            else
            {
                kFrust.m_fLeft /= fZoom;
                kFrust.m_fRight /= fZoom;
                kFrust.m_fTop /= fZoom;
                kFrust.m_fBottom /= fZoom;
                m_bZoomMode = true;
            }
            m_spCamera->SetViewFrustum(kFrust);
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_H))
        {
            m_spRoom->SetAppCulled(!m_spRoom->GetAppCulled());
            m_spRoom->Update(0.0f);
            m_spRoom->UpdateProperties();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
            SceneTranslateZ(-fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
            SceneTranslateZ( fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
            SceneTranslateY(-fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
            SceneTranslateY( fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_E))
            SceneTranslateX(-fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_C))
            SceneTranslateX( fFactor);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_J))
            SceneRotateZ(-0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
            SceneRotateZ( 0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_U))
            SceneRotateY(-0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_O))
            SceneRotateY( 0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_I))
            SceneRotateX(-0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
            SceneRotateX( 0.1f);

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SPACE))
            ToggleShader();
    }

    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            const float fZoom = 2.5f;
            NiFrustum kFrust = m_spCamera->GetViewFrustum();
            if (m_bZoomMode)
            {
                kFrust.m_fLeft *= fZoom;
                kFrust.m_fRight *= fZoom;
                kFrust.m_fTop *= fZoom;
                kFrust.m_fBottom *= fZoom;
                m_spCamera->LookAtWorldPoint(NiPoint3(0.0f, -30.0f, 45.0f),
                    NiPoint3::UNIT_Z);
                m_spCamera->Update(0.0f);
                m_bZoomMode = false;
            }
            else
            {
                kFrust.m_fLeft /= fZoom;
                kFrust.m_fRight /= fZoom;
                kFrust.m_fTop /= fZoom;
                kFrust.m_fBottom /= fZoom;
                m_bZoomMode = true;
            }
            m_spCamera->SetViewFrustum(kFrust);
        }

        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
            NiOutputDebugString("Exiting NiBinaryShaderExtension Sample!\n");
            QuitApplication();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
            ToggleShader();
    }

}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneTranslateX(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.x -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneTranslateY(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.y -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneTranslateZ(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.z -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneRotateX(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeXRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneRotateY(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeYRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::SceneRotateZ(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeZRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::ResetAnimation(NiObjectNET *pObject)
{
    NiTimeController *pControl;

    // Process any animation controllers to set them to LOOP and be APP_TIMEd
    for (pControl = pObject->GetControllers(); pControl;
        pControl = pControl->GetNext())
     {
         pControl->SetCycleType(NiTimeController::LOOP);
         pControl->SetAnimType(NiTimeController::APP_TIME);
     }

    // Do the same for any animation controllers attached to the rendering 
    // properties
    if (NiIsKindOf(NiAVObject, pObject))
    {
        NiAVObject* pAVObj = (NiAVObject*)pObject;
        
        NiTListIterator kPos = pAVObj->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty *pProp = pAVObj->GetPropertyList().GetNext(kPos);
            if (pProp)
            {
                for (pControl = pProp->GetControllers(); pControl; 
                     pControl = pControl->GetNext())
                {
                    pControl->SetCycleType(NiTimeController::LOOP);
                    pControl->SetAnimType(NiTimeController::APP_TIME);
                }
            }
        }

    }

    // Recurse over all children
    if (NiIsKindOf(NiNode, pObject))
    {        
        NiNode *pNode;
        unsigned int i;

        pNode = NiDynamicCast(NiNode, pObject);

        for (i = 0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject *pChild;
            
            pChild = pNode->GetAt(i);
            if (pChild)
                ResetAnimation(pChild);
        }
    }
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::RemoveLights(NiAVObject* pObj)
{
    pObj->RemoveProperty(NiTexturingProperty::GetType());

    if(NiIsKindOf(NiNode, pObj))
    {
        NiNode *pNode = (NiNode*)pObj;

        pNode->DetachAllEffects();

        for (unsigned int i=0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if(pChild)
                RemoveLights(pChild);
        }
    }
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::RotateModelXToVector(const NiPoint3& vec, 
    NiMatrix3& rot)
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
void NiBinaryShaderExtension::SetupNiBinaryShaderExtensionTest(void)
{
    // Can't partition and prepack if card does not support skinning
    if (!(m_spRenderer->GetFlags() & NiRenderer::CAPS_HARDWARESKINNING))
        return;

    //---------------------------------------------------------------
    //  Grab the platform specific renderer
    NiD3DRenderer* pkD3DRenderer = 
        NiDynamicCast(NiD3DRenderer, m_spRenderer);

    m_spClown->UpdateProperties();
    
    //---------------------------------------------------------------
    //  Precache the geometry - primarily to debug the packing...

    // The new exporters will partition the geometry, but we are still
    // doing it by hand in this sample.
    for (unsigned int ui = 0; ui < OBJECT_COUNT; ui++)
    {
        NiNode* pkNode = (NiNode*)m_spClown->GetObjectByName(
            g_pacHarleyChunks[ui]);
        assert(pkNode);

        AttachShader(pkNode);

        NiGeometry* pkGeometry = (NiGeometry*)(pkNode->GetAt(0));
        if (pkGeometry)
        {
            if (strcmp(g_pacHarleyChunks[ui], "costume") == 0)
            {
                // Make sure we attach the texturing shader
                if (m_bUseIndexPal20)
                {
                    NiShaderFactory::AttachShader(pkGeometry, 
                        "IndexPal20_Textured", 0);
                }
                else
                {
                    NiShaderFactory::AttachShader(pkGeometry, 
                        "MatrixPaletteSkinning_Textured", 0);
                }
            }

            NiColorA kColorA(1.0f, 1.0f, 1.0f, 1.0f);

            NiColorExtraData* pkColorED = new NiColorExtraData(kColorA);
            assert(pkColorED);
            
            pkGeometry->AddExtraData("SelectedColor", 
                (NiExtraData*)pkColorED);

            // Partition skin
            NiSkinInstance* pkSkin = pkGeometry->GetSkinInstance();
            if (pkSkin && (pkSkin->GetSkinPartition() == NULL))
            {
                NiSkinPartition* pkSkinPartition = new NiSkinPartition;

                bool bResult = pkSkinPartition->MakePartitions(
                    (NiTriBasedGeomData*)(pkGeometry->GetModelData()), 
                    pkSkin->GetSkinData(), 20, 4, true);
//                    pkSkin->GetSkinData(), 8, 4, true);
//                    pkSkin->GetSkinData(), 4, 4, true);
                if (bResult)
                {
                    pkSkin->SetSkinPartition(pkSkinPartition);
                }
            }

            pkGeometry->GetModelData()->SetConsistency(NiGeometryData::STATIC);
            pkD3DRenderer->PrecacheGeometry(pkGeometry, 0, 0);
        }

        // Force the precache to debug the settings...
        pkD3DRenderer->PerformPrecache();
    }
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::SetupShaderSystem()
{
    m_pkShaderHelper = new ShaderHelper();
    if (!m_pkShaderHelper)
        return false;

    char acShaderPath[NI_MAX_PATH];
    strcpy(acShaderPath, ConvertMediaFilename(""));

    int iDirectoryCount = 1;
    char* pacDirectories[1];
    pacDirectories[0] = acShaderPath;

    int iProgramDirectoryCount = 1;
    char* pacProgramDirectories[1];

    char acProgramPath[NI_MAX_PATH];
    strcpy(acProgramPath, ConvertMediaFilename(""));
#if defined(_DX8)
    strcat(acProgramPath, "DX8/");
#elif defined(_DX9)
    strcat(acProgramPath, "DX9/");
#elif defined(_XBOX)
    strcat(acProgramPath, "XBox\\");
#endif
    pacProgramDirectories[0] = acProgramPath;

    if (!m_pkShaderHelper->SetupShaderSystem(iDirectoryCount, 
        pacDirectories, iProgramDirectoryCount, pacProgramDirectories))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::CleanupShaderLibraries()
{
    delete m_pkShaderHelper;
    return true;
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::AttachShader(NiAVObject* pkObject)
{
    if (!pkObject)
        return;

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;

        unsigned int uiChildren = pkNode->GetChildCount();
        for (unsigned int ui = 0; ui < uiChildren; ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                if (NiIsKindOf(NiGeometry, pkChild))
                {
                    NiGeometry* pkGeometry = (NiGeometry*)pkChild;
                    if (m_bUseIndexPal20)
                    {
                        NiShaderFactory::AttachShader(pkGeometry, 
                            "IndexPal20", 0);
                    }
                    else
                    {
                        NiShaderFactory::AttachShader(pkGeometry, 
                            "MatrixPaletteSkinning", 0);
                    }
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiBinaryShaderExtension::DetachShader(NiAVObject* pkObject)
{
    if (!pkObject)
        return;

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*)pkObject;
        
        unsigned int uiChildren = pkNode->GetChildCount();
        for (unsigned int ui = 0; ui < uiChildren; ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                if (NiIsKindOf(NiGeometry, pkChild))
                {
                    NiGeometry* pkGeometry = (NiGeometry*)pkChild;
                    NiShaderFactory::DetachShader(pkGeometry);
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiBinaryShaderExtension::ToggleShader()
{
    m_bUseIndexPal20 = !m_bUseIndexPal20;
    if (m_bUseIndexPal20)
        m_spLabel->sprintf("IndexPal20 Shader");
    else
        m_spLabel->sprintf("MatrixPaletteSkinning Shader");

    for (unsigned int ui = 0; ui < OBJECT_COUNT; ui++)
    {
        NiNode* pkNode = (NiNode*)m_spClown->GetObjectByName(
            g_pacHarleyChunks[ui]);
        assert(pkNode);

        AttachShader(pkNode);
        NiGeometry* pkGeometry = (NiGeometry*)(pkNode->GetAt(0));
        if (pkGeometry)
        {
            if (strcmp(g_pacHarleyChunks[ui], "costume") == 0)
            {
                // Make sure we attach the texturing shader
                if (m_bUseIndexPal20)
                {
                    NiShaderFactory::AttachShader(pkGeometry, 
                        "IndexPal20_Textured", 0);
                }
                else
                {
                    NiShaderFactory::AttachShader(pkGeometry, 
                        "MatrixPaletteSkinning_Textured", 0);
                }
            }
        }
    }
    return true;
}
//---------------------------------------------------------------------------
NiBinaryShader* NiBinaryShaderExtension::MyCreateNiBinaryShaderCallback(
    const char* pacClassName)
{
    char acTemp[256];

    sprintf(acTemp, "MPS> Create callback for %s\n", pacClassName);
    NiOutputDebugString(acTemp);

    // Testing...
    if (pacClassName && stricmp(pacClassName, "TestClass") == 0)
    {
        NiOutputDebugString("    Creating a MyBinaryShader instance\n");
        return new MyBinaryShader();
    }
    else
    {
        NiOutputDebugString("    Don't know what to do for this!\n");
    }

    return 0;
}
//---------------------------------------------------------------------------
