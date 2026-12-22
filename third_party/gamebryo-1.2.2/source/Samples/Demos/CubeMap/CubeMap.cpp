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

#include <NiAnimation.h>
#include "CubeMap.h"

#include "CubeMapCamera.h"

#include <NiShaderFactory.h>

#include <NiD3DRendererHeaders.h>


#if defined(_XBOX)
    // Ensure that _LIB is defined
    #ifndef _LIB
        #define _LIB
    #endif  //#ifndef _LIB
    const char* CubeMap::ms_pFilename = "HarleyTumblePartitioned.nif";
#else   //#if defined(_XBOX)
    const char* CubeMap::ms_pFilename = "HarleyTumbleStrips.nif";
#endif  //#if defined(_XBOX)

#if defined(_LIB)
    #include <NSBShaderLib.h>
    #include <NSFParserLib.h>

#if defined(_DX9)
    #pragma comment(lib, "NiBinaryShaderLibDX9.lib")
    #pragma comment(lib, "NSBShaderLibDX9.lib")
    #pragma comment(lib, "NSFParserLibDX9.lib")
#elif defined(_DX8)
    #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
    #pragma comment(lib, "NSBShaderLibDX8.lib")
    #pragma comment(lib, "NSFParserLibDX8.lib")
#elif defined(_XBOX)
    #pragma comment(lib, "NiBinaryShaderLib.lib")
    #pragma comment(lib, "NSBShaderLib.lib")
    #pragma comment(lib, "NSFParserLib.lib")
#else
    #error "_DX8, _DX9 or _XBOX must be defined!"
#endif  //#if defined(_DX9)
#endif  //#if defined(_LIB)

// Setup the library and parser files we will be using
#if defined(_DX8)
    #if defined(_DEBUG)
        char* CubeMap::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.dp8",
                ""
            };

        char* CubeMap::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.dl8", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* CubeMap::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.np8",
                ""
            };

        char* CubeMap::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.nl8", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_DX9)
    #if defined(_DEBUG)
        char* CubeMap::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.dp9", 
                ""
            };

        char* CubeMap::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.dl9", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* CubeMap::ms_apszShaderParsers[] = 
            {
                "NSFParserLib.np9", 
                ""
            };
        
        char* CubeMap::ms_apszShaderLibraries[] = 
            {
                "NSBShaderLib.nl9", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_XBOX)
    char* CubeMap::ms_apszShaderParsers[] = 
        {
            "NSFParserLib.npx", 
            ""
        };

    char* CubeMap::ms_apszShaderLibraries[] = 
        {
            "NSBShaderLib.nlx", 
            ""
        };
#endif

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new CubeMap;    
}
//---------------------------------------------------------------------------
CubeMap::CubeMap() : NiApplication("CubeMap",640,480)
{
    m_iClicks = 0;
    m_bShaderSupport = true;

    m_pkCubeCamera = NULL;
}
//---------------------------------------------------------------------------
bool CubeMap::Initialize()
{
    if ( !CreateRenderer() )
        return false;

    SetupShaderSystem();

#if !defined(_XBOX)
    //Test shader support levels here.  Minimum spec is vs.1.1 and ps.1.4
#if defined(_DX8)
    D3DCAPS8 caps;
    NiDX8Renderer* pkDXRenderer = NiSmartPointerCast(NiDX8Renderer,
        m_spRenderer);
#elif defined(_DX9)
    D3DCAPS9 caps;
    NiDX9Renderer* pkDXRenderer = NiSmartPointerCast(NiDX9Renderer,
        m_spRenderer);
#endif
    pkDXRenderer->GetD3DDevice()->GetDeviceCaps(&caps);    
    if( caps.VertexShaderVersion < D3DVS_VERSION(1,1) ||
        caps.PixelShaderVersion < D3DPS_VERSION(1,1))
    {
        m_bShaderSupport = false;
        ShowPointer();
        NiMessageBox("This sample requires support for vertex shader version\n"
            "1.1 and pixel shader version 1.1 to see all effects.  Your\n"
            "graphics hardware does not support these versions.  Bump maps\n"
            "will be disabled.", 
            "Insufficent Shader Support");
        HidePointer();
    }
#endif  //#if !defined(_XBOX)

    // WARNING!!!!  Due to hardware limitations of some cards (most notably
    // the GeForce256 and GeForce2) that cannot be exposed via D3D, 
    // W-Buffering cannot be used with cube maps.  As a result, we 
    // pre-emptively disable it for this app, which does not need W-Buffering
    // in any case.
    m_spRenderer->SetUseWBuffer(false);

    if ( !CreateInputSystem() )
        return false;

    if ( !CreateScene() )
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
void CubeMap::OnIdle()
{
    if (!MeasureTime())
        return;

    UpdateInput();
    ProcessInput();

    float fCos = (float)cos(m_fAccumTime);
    float fSin = (float)sin(m_fAccumTime);
    m_spSphere->SetTranslate(
        140.0f + 50.0f * fCos, 50.0f * fSin - 130.0f, 30.0f);
    m_spSphere->Update(m_fAccumTime);

    // Update animated character
    m_spClown->Update(m_fAccumTime);

    if (m_spCurrentProperty == m_spRenderedCubeProperty)
    {
        m_spSphere->SetAppCulled(true);
        m_pkCubeCamera->RenderFaces();
        m_spSphere->SetAppCulled(false);
    }

    // Render
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();

    m_iClicks++;
}
//---------------------------------------------------------------------------
void CubeMap::Terminate()
{
    m_spClown = 0;
    m_spCameraNode = 0;
    m_spTex = 0;
    m_spCubeMap = 0;
    m_spFileCube = 0;
    m_spRenderedCube = 0;
    m_spSphere = 0;
    m_spShaderSphere = 0;
    m_spDefPipeSphere = 0;

    m_spRenderedCubeProperty = 0;
    m_spSourceCubeProperty = 0;
    m_spCurrentProperty = 0;

    delete m_pkCubeCamera;

    NiApplication::Terminate();

    // display frame rate
    char pStr[256];
    m_fFrameRate = m_iClicks/m_fAccumTime;
    sprintf(pStr,"%d Frames, %f Secs, %f FPS\n",
        m_iClicks, m_fAccumTime, m_fFrameRate);
#if (defined(WIN32) && !defined(_XBOX))
    NiMessageBox(pStr, "CubeMap Stats");
#else
    NiOutputDebugString("CubeMap Stats: ");
    NiOutputDebugString(pStr);
    NiOutputDebugString("\n");
#endif
}
//---------------------------------------------------------------------------
bool CubeMap::CreateScene()
{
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
    
    // Create the 3-walled room
    NiNodePtr spRoom = CreateRoom();

    // Attach both the room and the character to the scene
    m_spScene->AttachChild(spRoom);
    m_spScene->AttachChild(m_spClown);

    NiDitherProperty* pD = new NiDitherProperty;
    pD->SetDithering(true);
    m_spScene->AttachProperty(pD);

    m_spTex = new NiTexturingProperty(ConvertMediaFilename("base.bmp"));
    m_spTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spClown->AttachProperty(m_spTex);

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

    // Create all of the other dynamic texturing effects
    CreateDynamicMultitextureEffects();

    // Reset the animations and set them to loop
    ResetAnimation(m_spScene);

    return true;
}
//---------------------------------------------------------------------------
NiNodePtr CubeMap::CreateRoom()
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

    NiTriShapePtr spFloor = 
        new NiTriShape(4, pPtsF, NULL, pColsF, pTUVsF, 1, 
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

    NiTriShapePtr spSideWall = 
        new NiTriShape(4, pPtsW1, NULL, pColsW1, pTUVsW1, 1, 
        NiGeometryData::NBT_METHOD_NONE, 2, pConn);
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

    NiTriShapePtr spBackWall = 
        new NiTriShape(4, pPtsW2, NULL, pColsW2, pTUVsW2, 1, 
        NiGeometryData::NBT_METHOD_NONE, 2, pConn);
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
void CubeMap::ToggleCubeMapSource(void)
{
    if (m_spCurrentProperty == m_spRenderedCubeProperty)
    {
        m_spCurrentProperty = m_spSourceCubeProperty;
        m_spShaderSphere->RemoveProperty(NiTexturingProperty::GetType());
        m_spShaderSphere->AttachProperty(m_spSourceCubeProperty);
        m_spCubeMap->SetEffectTexture(m_spFileCube);
        NiOutputDebugString("Static Cube Map\n");
    }
    else
    {
        m_spCurrentProperty = m_spRenderedCubeProperty;
        m_spShaderSphere->RemoveProperty(NiTexturingProperty::GetType());
        m_spShaderSphere->AttachProperty(m_spRenderedCubeProperty);
        m_spCubeMap->SetEffectTexture(m_spRenderedCube);
        NiOutputDebugString("Rendered Cube Map\n");
    }
    m_spShaderSphere->UpdateProperties();
    m_spDefPipeSphere->UpdateProperties();
    m_spDefPipeSphere->UpdateEffects();
}
//---------------------------------------------------------------------------
void CubeMap::ToggleCubeMapMethod(void)
{
    if (m_spCubeMap->GetTextureCoordGen() ==
        NiTextureEffect::SPECULAR_CUBE_MAP)
    {
        m_spCubeMap->SetTextureCoordGen(NiTextureEffect::DIFFUSE_CUBE_MAP);
        NiOutputDebugString("Diffuse Cube Map\n");
    }
    else
    {
        m_spCubeMap->SetTextureCoordGen(NiTextureEffect::SPECULAR_CUBE_MAP);
        NiOutputDebugString("Specular Cube Map\n");
    }
}
//---------------------------------------------------------------------------
void CubeMap::ToggleBumpMap()
{
    if (m_bDefaultPipe)
    {
        m_spSphere->DetachChild(m_spDefPipeSphere);
        m_spSphere->AttachChild(m_spShaderSphere);
        m_bDefaultPipe = false;
    }
    else
    {
        m_spSphere->DetachChild(m_spShaderSphere);
        m_spSphere->AttachChild(m_spDefPipeSphere);
        m_bDefaultPipe = true;
    }
}
//---------------------------------------------------------------------------
void CubeMap::IncrementBumpiness(float fIncrement)
{
    float fBump = m_pkBumpScale->GetValue();
    fBump += fIncrement;
    fBump = NiMax(0.0f, fBump);
    fBump = NiMin(1.0f, fBump);
    m_pkBumpScale->SetValue(fBump);
}
//---------------------------------------------------------------------------
void CubeMap::ProcessInput()
{

    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_B))
        {
            ToggleBumpMap();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_C))
        {
            ToggleCubeMapSource();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_M))
        {
            ToggleCubeMapMethod();
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
                pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
            {
                IncrementBumpiness(0.05f);
            }
            else
            {
                IncrementBumpiness(-0.05f);
            }
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
        {
            NiStream kStream;

            kStream.InsertObject(m_spScene);
            kStream.Save("C:\\Foo.nif");
        }

        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitApplication();
        }

    }       


    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            ToggleCubeMapSource();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
        {
            ToggleCubeMapMethod();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
        {
            ToggleBumpMap();
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
        {
            IncrementBumpiness(-0.05f);;
        }

        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
        {
            IncrementBumpiness(0.05f);
        }

        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT))
        {
                NiOutputDebugString(
                    "Exiting CubeMap Sample!\n");
                QuitApplication();
        }
    }
}
//---------------------------------------------------------------------------
void CubeMap::CreateDynamicMultitextureEffects()
{

    m_spRenderedCube = NiRenderedCubeMap::Create(256, m_spRenderer);

    if (!m_spRenderedCube)
    {
        NiOutputDebugString("\nCUBE MAP DEMO WARNING: "
        "Device does not support NiRenderedCubeMaps\n");
    }

    // IMPORTANT - because ConvertMediaFilename uses static storage for its
    // result, we cannot simply make 6 calls to it in the NiSourceCubeMap
    // Create function, or else all six filenames will be the same file.
    char acPosX[256], acNegX[256], acPosY[256], acNegY[256], 
        acPosZ[256], acNegZ[256];

    strcpy(acPosX, ConvertMediaFilename("cubeposx.tga"));
    strcpy(acNegX, ConvertMediaFilename("cubenegx.tga"));
    strcpy(acPosY, ConvertMediaFilename("cubeposy.tga"));
    strcpy(acNegY, ConvertMediaFilename("cubenegy.tga"));
    strcpy(acPosZ, ConvertMediaFilename("cubeposz.tga"));
    strcpy(acNegZ, ConvertMediaFilename("cubenegz.tga"));

    m_spFileCube = NiSourceCubeMap::Create(acPosX, acNegX, acPosY, acNegY, 
        acPosZ, acNegZ, m_spRenderer);
    if (!m_spFileCube)
    {
        NiOutputDebugString("\nCUBE MAP DEMO WARNING: "
        "Device does not support NiSourceCubeMaps\n");
    }

    NiStream kStream;
    kStream.Load(ConvertMediaFilename("Sphere.NIF"));
    NiObject* pkObject = kStream.GetObjectAt(0);
    m_spShaderSphere = NiDynamicCast(NiNode, pkObject);

    // NOTE: We either have to DEEP_COPY clone the sphere, or simply load it
    // a second time for the two object. We cannot have the geometry data 
    // shared between the two instances. 
    // Since the ShaderSphere uses the packing definition in the shader, if 
    // the bump-mapped version is rendered first it will potentially cause 
    // the default shader pipeline to fail rendering the object. If the 
    // DefPipeSphere is rendered first, the shader version may not work, as 
    // required data (Binormal and Tangent) may not be packed. 
    NiStream kStream2;
    kStream2.Load(ConvertMediaFilename("Sphere.NIF"));
    NiObject* pkObject2 = kStream2.GetObjectAt(0);
    m_spDefPipeSphere = NiDynamicCast(NiNode, pkObject2);

    m_spSphere = new NiNode();
    m_spSphere->SetTranslate(90.0f, -100.0f, 30.0f);
    if (m_bShaderSupport)
    {
        m_spSphere->AttachChild(m_spShaderSphere);
        m_bDefaultPipe = false;
    }
    else
    {
        m_spSphere->AttachChild(m_spDefPipeSphere);
        m_bDefaultPipe = true;
    }
    m_spScene->AttachChild(m_spSphere);

    SetupShaderSphere();
    SetupDefPipeSphere();

    m_pkCubeCamera = CubeMapCamera::Create(m_spRenderedCube, m_spRenderer, 
        m_spScene, m_spSphere);

    //We have enough graphics card power in general now to update all the
    //faces of the cube map each frame.  We could easily scale for performance
    //by changing 6 down to 2 or 3.
    if (m_pkCubeCamera)
        m_pkCubeCamera->SetCamerasPerUpdate(6);
}
//---------------------------------------------------------------------------
void CubeMap::ResetAnimation(NiObjectNET *pObject)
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
void CubeMap::RemoveLights(NiAVObject* pObj)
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
void CubeMap::RotateModelXToVector(const NiPoint3& vec, 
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
void CubeMap::SetupShaderSphere()
{
    //We need to get the geometry below the root node and attach a shader.
    //The object was not exported with the shader because the cube map 
    //is dynamic.
    NiAVObject* pkChild = m_spShaderSphere->GetAt(0);
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, pkChild);
    NiShaderFactory::AttachShader(pkGeom, "BumpEnvironment", 0);

    //The bump scale is used in the vertex shader to scale the binormal
    //and tangent components of the texture transform matrix resulting
    //in more or less bumpiness.
    m_pkBumpScale = new NiFloatExtraData(0.6f);
    pkGeom->AddExtraData("BumpScale", m_pkBumpScale);
    
    //We need to attach a texturing property to the object that we populate
    //with the appropriate maps.  We, in fact, create two so that we can change
    //between them on the fly.
    pkGeom->RemoveProperty(NiTexturingProperty::GetType());
    m_spRenderedCubeProperty = new NiTexturingProperty(
        ConvertMediaFilename("black.bmp"));
    m_spRenderedCubeProperty->SetBaseFilterMode(
        NiTexturingProperty::FILTER_TRILERP);
    m_spRenderedCubeProperty->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spShaderSphere->AttachProperty(m_spRenderedCubeProperty);
    m_spCurrentProperty = m_spRenderedCubeProperty;

    m_spSourceCubeProperty = new NiTexturingProperty();

    NiTexturingProperty::ShaderMap* pkBump = new NiTexturingProperty::ShaderMap();
    NiSourceTexture* pkCaust0 = NiSourceTexture::Create(
        ConvertMediaFilename("logonormal.tga"));
        //ConvertMediaFilename("blank.tga"));
    pkBump->SetTexture(pkCaust0);
    pkBump->SetFilterMode(NiTexturingProperty::FILTER_BILERP);

    m_spRenderedCubeProperty->SetShaderMap(0, pkBump);

    pkBump = new NiTexturingProperty::ShaderMap();
    pkBump->SetTexture(pkCaust0);
    pkBump->SetFilterMode(NiTexturingProperty::FILTER_BILERP);

    m_spSourceCubeProperty->SetShaderMap(0, pkBump);

    NiTexturingProperty::ShaderMap* pkEnv = new NiTexturingProperty::ShaderMap(
        m_spRenderedCube, 1, NiTexturingProperty::WRAP_S_WRAP_T, 
        NiTexturingProperty::FILTER_BILERP, 1);
    m_spRenderedCubeProperty->SetShaderMap(1, pkEnv);

    NiTexturingProperty::ShaderMap* pkEnvironment = new
        NiTexturingProperty::ShaderMap(m_spFileCube, 1, 
        NiTexturingProperty::WRAP_S_WRAP_T, NiTexturingProperty::FILTER_BILERP, 1);
    m_spSourceCubeProperty->SetShaderMap(1, pkEnvironment);
}
//---------------------------------------------------------------------------
void CubeMap::SetupDefPipeSphere()
{
    NiAVObject* pkChild = m_spDefPipeSphere->GetAt(0);
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, pkChild);

    //We need to attach a texturing property to the object that we populate
    //with the appropriate maps.  
    pkGeom->RemoveProperty(NiTexturingProperty::GetType());
    NiTexturingPropertyPtr spTex = new NiTexturingProperty(
        ConvertMediaFilename("black.bmp"));
    spTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spTex->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spDefPipeSphere->AttachProperty(spTex);
   
    m_spCubeMap = new NiTextureEffect;
    m_spCubeMap->SetEffectTexture(m_spRenderedCube);
    m_spCubeMap->SetTextureCoordGen(NiTextureEffect::SPECULAR_CUBE_MAP);
    m_spCubeMap->SetTextureType(NiTextureEffect::ENVIRONMENT_MAP);
    m_spCubeMap->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spCubeMap->SetTextureClamp(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spCubeMap->AttachAffectedNode(m_spDefPipeSphere);
    m_spCubeMap->SetSwitch(true);
    m_spCubeMap->Update(0.0f);

    m_spDefPipeSphere->UpdateEffects();
    m_spDefPipeSphere->UpdateProperties();
}
//---------------------------------------------------------------------------
// NiShader Functions
//---------------------------------------------------------------------------
bool CubeMap::SetupShaderSystem()
{
    NiShaderFactory::RegisterErrorCallback(ShaderErrorCallback);

    // First, we will run the NSF parser. This is done to make sure that
    // any text-based shader files that have been modified are re-compiled
    // to binary before loading all the binary representations.
    if (!RunShaderParsers())
    {
        NiMessageBox("Failed to run shader parsers!", "ERROR");
        return false;
    }

    if (!RegisterShaderLibraries())
    {
        NiMessageBox("Failed to run shader parsers!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool CubeMap::RunShaderParsers()
{
#if defined(_LIB)
    // This call doesn't HAVE to be surround by the _LIB check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif

    int iIndex = 0;
    char* pszLibName = ms_apszShaderParsers[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
#if defined(_XBOX)
            pszLibName, "D:\\Data\\", true);
#else   //#if defined(_XBOX)
            pszLibName, "../../Data/", true);
#endif  //#if defined(_XBOX)
        
        char szTemp[256];
        sprintf(szTemp, "Parsed %d shaders from %s!\n", uiCount, pszLibName);
        NiOutputDebugString(szTemp);

        iIndex++;
        pszLibName = ms_apszShaderParsers[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool CubeMap::RegisterShaderLibraries()
{
#if defined(_LIB)
    // This call doesn't HAVE to be surround by the _LIB check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif

    char* pszProgDir = 0;

#if defined(_DX9)
    pszProgDir = "../../Data/DX9/";
#elif defined(_DX8)
    pszProgDir = "../../Data/DX8/";
#else
    pszProgDir = "D:\\Data\\XBox\\";
#endif
    assert(pszProgDir);

    NiShaderFactory::AddShaderProgramFileDirectory(pszProgDir);

    unsigned int uiCount = 1;
    char* apszDirectories[1];
#if defined(_XBOX)
    apszDirectories[0] = "D:\\Data\\";
#else   //#if defined(_XBOX)
    apszDirectories[0] = "../../Data/";
#endif  //#if defined(_XBOX)

    int iIndex = 0;
    char* pszLibName = ms_apszShaderLibraries[iIndex];
    while (strcmp(pszLibName, ""))
    {
        assert(pszLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pszLibName, 
            uiCount, apszDirectories, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        iIndex++;
        pszLibName = ms_apszShaderLibraries[iIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool CubeMap::LibraryClassCreate(const char* pszLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* pszDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB)
    if (strstr((char*)pszLibFile, "NSBShaderLib"))
    {
        // Create the NSB Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pszDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_LIB)

    return false;
}
//---------------------------------------------------------------------------
unsigned int CubeMap::RunParser(const char* pszLibFile, 
    NiRenderer* pkRenderer, const char* pszDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if defined(_LIB)
    if (strstr((char*)pszLibFile, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pszDirectory, 
            bRecurseSubFolders);
    }
#endif  //#if defined(_LIB)

    return 0;
}
//---------------------------------------------------------------------------
unsigned int CubeMap::ShaderErrorCallback(const char* pacError, 
    NiShaderError eError, bool bRecoverable)
{
    NiMessageBox(pacError, "Shader Error");
    NiOutputDebugString("ERROR: ");
    NiOutputDebugString(pacError);

    return 0;
}
//---------------------------------------------------------------------------

