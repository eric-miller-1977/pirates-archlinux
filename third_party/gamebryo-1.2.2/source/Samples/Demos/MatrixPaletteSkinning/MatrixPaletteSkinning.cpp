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

#include "MatrixPaletteSkinning.h"
#include <NiAnimation.h>
#include <NiD3DDefines.h>

#include <NiShader.h>
#include <NiShaderFactory.h>
#include <NiShaderLibrary.h>
#include <NiShaderLibraryDesc.h>
#include <NiD3DShaderProgramFactory.h>
#include <NiD3DRendererHeaders.h>

// We will trigger lib vs dll builds based on the NIMAIN_IMPORT define.
#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.
    #define _LIB
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
    #undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
        #pragma comment(lib, "NSBShaderLibDX8.lib")
        #pragma comment(lib, "NSFParserLibDX8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
        #pragma comment(lib, "NSBShaderLibDX9.lib")
        #pragma comment(lib, "NSFParserLibDX9.lib")
    #elif defined(_XBOX)
        #pragma comment(lib, "NiBinaryShaderLib.lib")
        #pragma comment(lib, "NSBShaderLib.lib")
        #pragma comment(lib, "NSFParserLib.lib")
    #endif
#endif  //#if !defined(NIMAIN_IMPORT)

// Setup the library and parser files we will be using
#if defined(_DX8)
    #if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC60.dp8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC60.dl8", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC70.dp8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC70.dl8", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC71.dp8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC71.dl8", 
                    ""
                };
        #endif //_MSC_VER
    #else   //#if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC60.np8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC60.nl8", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC70.np8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC70.nl8", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX812VC71.np8",
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX812VC71.nl8", 
                    ""
                };
        #endif //_MSC_VER
    #endif  //#if defined(_DEBUG)
#elif defined(_DX9)
    #if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC60.dp9", 
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC60.dl9", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC70.dp9", 
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC70.dl9", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC71.dp9", 
                    ""
                };

            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC71.dl9", 
                    ""
                };
        #endif //_MSC_VER
    #else   //#if defined(_DEBUG)
        #if (_MSC_VER == 1200) //VC6.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC60.np9", 
                    ""
                };
            
            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC60.nl9", 
                    ""
                };
        #elif (_MSC_VER == 1300) //VC7.0
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC70.np9", 
                    ""
                };
            
            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC70.nl9", 
                    ""
                };
        #elif (_MSC_VER == 1310) //VC7.1
            char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
                {
                    "NSFParserLibDX912VC71.np9", 
                    ""
                };
            
            char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
                {
                    "NSBShaderLibDX912VC71.nl9", 
                    ""
                };
        #endif //_MSC_VER
    #endif  //#if defined(_DEBUG)
#elif defined(_XBOX)
    char* MatrixPaletteSkinning::ms_apcShaderParsers[] = 
        {
            "NSFParserLib.npx", 
            ""
        };

    char* MatrixPaletteSkinning::ms_apcShaderLibraries[] = 
        {
            "NSBShaderLib.nlx", 
            ""
        };
#endif

const char* MatrixPaletteSkinning::ms_pFilename =
    "HarleyTumbleStrips.nif";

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
    return new MatrixPaletteSkinning;    
}
//---------------------------------------------------------------------------
MatrixPaletteSkinning::MatrixPaletteSkinning() : 
    NiApplication("MatrixPaletteSkinning", 640, 480)
{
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
bool MatrixPaletteSkinning::Initialize()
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
void MatrixPaletteSkinning::OnIdle()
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

    m_iClicks++;
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::Terminate()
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
    NiMessageBox(pStr, "MatrixPaletteSkinning Stats");
#else
    NiOutputDebugString("MatrixPaletteSkinning Stats: ");
    NiOutputDebugString(pStr);
    NiOutputDebugString("\n");
#endif
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::CreateScene()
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
    SetupMatrixPaletteSkinningTest();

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
NiNodePtr MatrixPaletteSkinning::CreateRoom()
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
bool MatrixPaletteSkinning::CreateFontAndLabel()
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
void MatrixPaletteSkinning::ProcessInput()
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
            NiOutputDebugString("Exiting MatrixPaletteSkinning Sample!\n");
            QuitApplication();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
            ToggleShader();
    }

}
/*
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::OnCharPress (char cCharCode, long lModifiers)
{
    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();

    switch (cCharCode)
    {
        case 'z':
        case 'Z':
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
            break;
        }
        case 'h':
        case 'H':
            {
                m_spRoom->SetAppCulled(!m_spRoom->GetAppCulled());
                m_spRoom->Update(0.0f);
                m_spRoom->UpdateProperties();
            }
            break;
        case 'S':
        case 's':
            SceneTranslateZ(-fFactor);
            break;
        case 'W':
        case 'w':
            SceneTranslateZ( fFactor);
            break;
        case 'A':
        case 'a':
            SceneTranslateY(-fFactor);
            break;
        case 'D':
        case 'd':
            SceneTranslateY( fFactor);
            break;
        case 'e':
        case 'E':
            SceneTranslateX(-fFactor);
            break;
        case 'c':
        case 'C':
            SceneTranslateX( fFactor);
            break;
        case 'j':
        case 'J':
            SceneRotateZ(-0.1f);
            break;
        case 'l':
        case 'L':
            SceneRotateZ( 0.1f);
            break;
        case 'u':
        case 'U':
            SceneRotateY(-0.1f);
            break;
        case 'o':
        case 'O':
            SceneRotateY( 0.1f);
            break;
        case 'i':
        case 'I':
            SceneRotateX(-0.1f);
            break;
        case 'k':
        case 'K':
            SceneRotateX( 0.1f);
            break;
        case 'q':
        case 'Q':
        case NiKeyboard::KEY_ESCAPE:
            QuitApplication();
            return 0;
    }

    m_spScene->Update(0.0f);

    return 0;
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::OnPadButtonPress(NiGamePad::Button eButton, 
    long lModifiers)
{
    switch (eButton)
    {
        case NiGamePad::GPAD_BUTTON_RUP:
            if (lModifiers & NiGamePad::GMOD_START)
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
            break;
        case NiGamePad::GPAD_BUTTON_SELECT:
            if ( lModifiers & NiGamePad::GMOD_START )
            {
                NiOutputDebugString("Exiting MatrixPaletteSkinning Sample!\n");
                QuitApplication();
            }
            return true;
        default:
            break;
    }

    return false;
}
*/
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneTranslateX(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.x -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneTranslateY(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.y -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneTranslateZ(float fFactor)
{
    NiPoint3 trn;

    trn = m_spCameraNode->GetTranslate();
    trn.z -= fFactor;
    m_spCameraNode->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneRotateX(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeXRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneRotateY(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeYRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::SceneRotateZ(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeZRotation(fAngle);
    m_spCameraNode->SetRotate(rot * m_spCameraNode->GetRotate());
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::ResetAnimation(NiObjectNET *pObject)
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
void MatrixPaletteSkinning::RemoveLights(NiAVObject* pObj)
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
void MatrixPaletteSkinning::RotateModelXToVector(const NiPoint3& vec, 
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
void MatrixPaletteSkinning::SetupMatrixPaletteSkinningTest(void)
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
//    DebugBreak();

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

//                DebugBreak();

                if (bResult)
                {
                    pkSkin->SetSkinPartition(pkSkinPartition);
                }
            }

            pkGeometry->GetModelData()->SetConsistency(NiGeometryData::STATIC);
            pkD3DRenderer->PrecacheGeometry(pkGeometry, 0, 0);
        }

        // Force the precache to debug the settings...
//        DebugBreak();
        pkD3DRenderer->PerformPrecache();
    }
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::SetupShaderSystem()
{
    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers())
    {
#if defined(_XBOX)
#else   //#if defined(_XBOX)
        MessageBox(0, "Failed to run shader parsers!", "ERROR", MB_OK);
#endif  //#if defined(_XBOX)
        return false;
    }

    if (!RegisterShaderLibraries())
    {
#if defined(_XBOX)
#else   //#if defined(_XBOX)
        MessageBox(0, "Failed to register shader libraries!", "ERROR", 
            MB_OK);
#endif  //#if defined(_XBOX)
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::RunShaderParsers()
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    int iIndex = 0;
    char* pacLibName = ms_apcShaderParsers[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            pacLibName, ConvertMediaFilename(""), true);

        char szTemp[256];
        sprintf(szTemp, "Parsed %d shaders from %s!\n", uiCount, pacLibName);
        NiOutputDebugString(szTemp);

        iIndex++;
        pacLibName = ms_apcShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::RegisterShaderLibraries()
{
#if defined(_LIB_BUILD) || defined(_XBOX)
    // This call doesn't HAVE to be surround by the _LIB_BUILD check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    char* pacProgDir = 0;
#if defined(_DX8)
    pacProgDir = "./../../Data/DX8/";
#elif defined(_DX9)
    pacProgDir = "./../../Data/DX9/";
#elif defined(_XBOX)
    pacProgDir = "D:\\Data\\XBox\\";
#endif
    assert(pacProgDir);

    assert (NiD3DShaderProgramFactory::GetInstance());
    NiD3DShaderProgramFactory::GetInstance()->AddProgramDirectory(
        pacProgDir);

    unsigned int uiCount = 1;
    char* apacDirectories[1];
    apacDirectories[0] = (char*)ConvertMediaFilename("");

    int iIndex = 0;
    char* pacLibName = ms_apcShaderLibraries[iIndex];
    while (strcmp(pacLibName, ""))
    {
        assert(pacLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pacLibName, 
            uiCount, apacDirectories, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        iIndex++;
        pacLibName = ms_apcShaderLibraries[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool MatrixPaletteSkinning::CleanupShaderLibraries()
{
    // Note that we don't have to do anything here. The scene will clean up
    // the shader instances, and the renderer shutdown code will take care
    // of the factory!
    return true;
}
//---------------------------------------------------------------------------
void MatrixPaletteSkinning::AttachShader(NiAVObject* pkObject)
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
void MatrixPaletteSkinning::DetachShader(NiAVObject* pkObject)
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
bool MatrixPaletteSkinning::ToggleShader()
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
bool MatrixPaletteSkinning::LibraryClassCreate(
    const char* pacLibFile, NiRenderer* pkRenderer, int iDirectoryCount, 
    char* pacDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB_BUILD) || defined(_XBOX)
    char szTemp[_MAX_PATH];
    strcpy(szTemp, pacLibFile);
    if (strstr(szTemp, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pacDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return false;
}
//---------------------------------------------------------------------------
unsigned int MatrixPaletteSkinning::RunParser(const char* pacLibFile, 
    NiRenderer* pkRenderer, const char* pacDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB_BUILD) || defined(_XBOX)
    char szTemp[_MAX_PATH];
    strcpy(szTemp, pacLibFile);
    if (strstr(szTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pacDirectory, 
            bRecurseSubFolders);
    }
#endif  //#if defined(_LIB_BUILD) || defined(_XBOX)

    return 0;
}
//---------------------------------------------------------------------------
