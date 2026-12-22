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

#include "DotProduct3App.h"

#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderFactory.h>

// We will trigger lib vs dll builds based on the NIMAIN_IMPORT define.
#if !defined(NIMAIN_IMPORT)
    // We need to define _LIB here so the headers expose the functions we
    // need to access.
    #define _LIB
#if defined(_DX9)
        #include <NiD3DXEffectShaderLib.h>
#endif  //#if defined(_DX9)
        #include <NSBShaderLib.h>
        #include <NSFParserLib.h>
    #undef _LIB

    #if defined(_DX8)
        #pragma comment(lib, "NiBinaryShaderLibDX8.lib")
        #pragma comment(lib, "NSBShaderLibDX8.lib")
        #pragma comment(lib, "NSFParserLibDX8.lib")
    #elif defined(_DX9)
        #pragma comment(lib, "NiD3DXEffectShaderLibDX9.lib")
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
        char* DotProduct3App::ms_apcShaderParsers[] = 
            {
                "NSFParserLib.dp8",
                ""
            };

        char* DotProduct3App::ms_apcShaderLibraries[] = 
            {
                "NSBShaderLib.dl8", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* DotProduct3App::ms_apcShaderParsers[] = 
            {
                "NSFParserLib.np8",
                ""
            };

        char* DotProduct3App::ms_apcShaderLibraries[] = 
            {
                "NSBShaderLib.nl8", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_DX9)
    char* DotProduct3App::ms_apcShaderParsers[] = 
        {
            ""
        };
    #if defined(_DEBUG)
        char* DotProduct3App::ms_apcShaderLibraries[] = 
            {
                "NiD3DXEffectShaderLib.dl9", 
                ""
            };
    #else   //#if defined(_DEBUG)
        char* DotProduct3App::ms_apcShaderLibraries[] = 
            {
                "NiD3DXEffectShaderLib.nl9", 
                ""
            };
    #endif  //#if defined(_DEBUG)
#elif defined(_XBOX)
    char* DotProduct3App::ms_apcShaderParsers[] = 
        {
            "NSFParserLib.npx",
            ""
        };

    char* DotProduct3App::ms_apcShaderLibraries[] = 
        {
            "NSBShaderLib.nlx", 
            ""
        };
#endif

// Generate build errors if necessary
#if defined(_DX8) && defined(NIDX9RENDERER_IMPORT)
#error NiApplication must be built using DX9
#elif defined(_DX9) && defined(NIDX8RENDERER_IMPORT)
#error NiApplication must be built using DX8
#endif

const char* DotProduct3App::ms_pcBumpMappingShader = "Dot3BumpMapping";
const char* DotProduct3App::ms_pcNormalMapShader = "NormalMap";
//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new DotProduct3App;
}
//---------------------------------------------------------------------------
DotProduct3App::DotProduct3App() : 
    NiApplication("DotProduct3App",640,480),
    m_fHorz(0),
    m_fVert(0),
    m_bBumpMapping(false)
{
}
//---------------------------------------------------------------------------
DotProduct3App::~DotProduct3App()
{
}
//---------------------------------------------------------------------------
bool DotProduct3App::CreateScene ()
{
    // Register our shader libraries
    if (!SetupShaderSystem())
        return false;

    m_spScene = new NiNode();
    assert(m_spScene);

    // position object in center of screen (determined from experimenting)
    // use the camera to prevent problems w/ the 'lights' in the shader!
    m_spCamera->SetTranslate(NiPoint3(-7.5f,0.0f,0.0f));

    SetupDotProduct3();

    // use z-buffer
    NiZBufferProperty* pZBuffer = new NiZBufferProperty;
    pZBuffer->SetZBufferTest(true);
    pZBuffer->SetZBufferWrite(true);
    m_spScene->AttachProperty(pZBuffer);

    //  wireframe...
    m_spWireframe = new NiWireframeProperty;
    m_spWireframe->SetWireframe(false);
    m_spScene->AttachProperty(m_spWireframe);

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    // change near and far clipping planes
    NiFrustum frustum = m_spCamera->GetViewFrustum();
    
    frustum.m_fNear = 0.1f;
    frustum.m_fFar = 500.0f;

    m_spCamera->SetViewFrustum(frustum);

    //  Set the background color to black...
    m_spRenderer->SetBackgroundColor(NiColor::BLACK);

    return true;
}
//---------------------------------------------------------------------------
void DotProduct3App::Terminate()
{
    CleanupShaderLibraries();

    //  Shut them down...
    m_spWireframe = 0;
    m_spPlane = 0;
    m_spBumpMappingShader = 0;
    m_spNormalMapShader = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void DotProduct3App::OnIdle()
{
    m_fLastFrameTime = m_fLastFrame;

    if (MeasureTime() == false)
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    //  Display the frame rate.
    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample( );
        m_pkFrameRate->Update( );
    }
    
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();
    
    m_iClicks++;
}
//---------------------------------------------------------------------------
void DotProduct3App::UpdateLightLocation(int iHorz, int iVert)
{
    // Range for sticks is -100..100
    float fZ = (float)(iHorz * 0.01f);
    float fY = (float)(iVert * 0.01f);

    // Adjust the point light's position
    NiPoint3 kLightLocation = m_pkLightNode->GetTranslate();

    kLightLocation.x  = 0.0f;
    kLightLocation.y += fY * 0.1f;
    kLightLocation.y *= 0.875f;
    kLightLocation.z += fZ * 0.1f;
    kLightLocation.z *= 0.875f;

    float fLen = kLightLocation.Length();
    if (fLen > 1.0f)
    {
        float fOneDivLen = 1.0f/fLen;
        kLightLocation.y *= fOneDivLen;
        kLightLocation.z *= fOneDivLen;
    }
    else
    {
        kLightLocation.x = -NiSqrt(1.0f - 
            kLightLocation.z * kLightLocation.z -
            kLightLocation.y * kLightLocation.y);
    }

    m_pkLightNode->SetTranslate(kLightLocation);

    m_spScene->Update(0.0f);

    NiPoint3 kWorldLightPosition = m_pkLightNode->GetWorldTranslate();

    // This is only possible because on PC/XBox, NiPoint3 contains just 
    // 3 floats.  Otherwise we'd need to use a temp float array.
    NiD3DShaderFactory::UpdateGlobalShaderConstant("WorldSpaceLightPos", 
        3 * sizeof(float), &kWorldLightPosition);
}
//---------------------------------------------------------------------------
void DotProduct3App::ProcessInput()
{
    int iVert = 0;
    int iHorz = 0;

    // Check for the keyboard
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
        {
            ToggleWireframe();
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_N))
        {
            if (m_bBumpMapping)
                AttachShader(m_spPlane, ms_pcNormalMapShader);
            else
                AttachShader(m_spPlane, ms_pcBumpMappingShader);
        }
        
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
            pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            QuitDotProduct3();
        }

        // Simulate analog stick with IJKL
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_I))
        {
            m_fVert += 100.0f * (m_fCurrentTime - m_fLastFrameTime);
        }
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_K))
        {
            m_fVert -= 100.0f * (m_fCurrentTime - m_fLastFrameTime);
        }
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_L))
        {
            m_fHorz += 100.0f * (m_fCurrentTime - m_fLastFrameTime);
        }
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_J))
        {
            m_fHorz -= 100.0f * (m_fCurrentTime - m_fLastFrameTime);
        }

        if (m_fVert > 100.0f)
            m_fVert = 100.0f;
        else if (m_fVert < -100.0f)
            m_fVert = -100.0f;
        
        if (m_fHorz > 100.0f)
            m_fHorz = 100.0f;
        else if (m_fHorz < -100.0f)
            m_fHorz = -100.0f;

        iVert = (int)m_fVert;
        iHorz = (int)m_fHorz;
    }

    // Check for the gamepad
    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
        {
            if (m_bBumpMapping)
                AttachShader(m_spPlane, ms_pcNormalMapShader);
            else
                AttachShader(m_spPlane, ms_pcBumpMappingShader);
        }
        
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
        {
            ToggleWireframe();
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            NiOutputDebugString("Exiting DotProduct3App tutorial!\n");
            QuitDotProduct3();
        }
        
        int iGPHorz = 0;
        int iGPVert = 0;
        pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, iGPHorz, 
            iGPVert);

        if (abs(iGPHorz) > abs(iHorz))
            iHorz = iGPHorz;
        if (abs(iGPVert) > abs(iVert))
            iVert = iGPVert;
    }
    
    UpdateLightLocation(iHorz, iVert);
}
//---------------------------------------------------------------------------
void DotProduct3App::ToggleWireframe()
{
    m_spWireframe->SetWireframe(!m_spWireframe->GetWireframe());
}
//---------------------------------------------------------------------------
void DotProduct3App::QuitDotProduct3()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
NiGeometry* DotProduct3App::CreatePlane(float fSize, bool bTexCoords)
{
    // The arrays of model data
    NiPoint3* pkVerts = new NiPoint3[4];
    NiPoint2* pkTUVs = NULL;
    assert(pkVerts);

    pkVerts[0].x = -fSize;
    pkVerts[0].y = -fSize;
    pkVerts[0].z =  0.0f;

    pkVerts[1].x =  fSize;
    pkVerts[1].y = -fSize;
    pkVerts[1].z =  0.0f;

    pkVerts[2].x = -fSize;
    pkVerts[2].y =  fSize;
    pkVerts[2].z =  0.0f;

    pkVerts[3].x =  fSize;
    pkVerts[3].y =  fSize;
    pkVerts[3].z =  0.0f;

    if (bTexCoords)
    {
        pkTUVs = new NiPoint2[4];

        assert(pkTUVs);

        pkTUVs[0].x = 0.0f;
        pkTUVs[0].y = 1.0f;

        pkTUVs[1].x = 1.0f;
        pkTUVs[1].y = 1.0f;

        pkTUVs[2].x = 0.0f;
        pkTUVs[2].y = 0.0f;

        pkTUVs[3].x = 1.0f;
        pkTUVs[3].y = 0.0f;
    }

    // mesh connectivity setup
    unsigned short* pusConn = new unsigned short[6];

    unsigned short* pusTmp = pusConn;
    *pusTmp++ = 0;
    *pusTmp++ = 3;
    *pusTmp++ = 2;

    *pusTmp++ = 0;
    *pusTmp++ = 1;
    *pusTmp++ = 3;

    // Create the TriShape
    NiTriShape* pkShape = new NiTriShape(4, pkVerts, 0, 0, pkTUVs, 
        (bTexCoords ? 1 : 0), NiGeometryData::NBT_METHOD_NONE, 2, pusConn);

    return pkShape;
}
//---------------------------------------------------------------------------
void DotProduct3App::SetupDotProduct3()
{
    // Create the plane in the same coordinate system as the normal map
    // X = right, Y = up, Z = into camera
    m_spPlane = CreatePlane(1.0f, true);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty(
        ConvertMediaFilename("beethoven.bmp"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    NiTexture* pkNormalMap = NiSourceTexture::Create(
        ConvertMediaFilename("beethovennm.tga"));
    NiTexturingProperty::ShaderMap* pkNormal = 
        new NiTexturingProperty::ShaderMap(pkNormalMap, 0);
    pkTexProp->SetShaderMap(0, pkNormal);
    m_spPlane->AttachProperty(pkTexProp);

    // Rotate to face the camera 
    NiMatrix3 kRotate;
    kRotate.MakeYRotation(NI_PI*0.5f);
    m_spPlane->SetRotate(kRotate);

    //  Attach to the scene
    m_spScene->AttachChild(m_spPlane);

    // Create a node to represent the light
    m_pkLightNode = new NiNode;

    m_pkLightNode->SetTranslate(0.0f, 0.0f, 0.0f);
    m_pkLightNode->SetRotate(kRotate);

    m_spScene->AttachChild(m_pkLightNode);

    // Add a blue square to represent light source
    NiGeometry* pkLight = CreatePlane(0.1f, false);

    NiVertexColorProperty* pkVCProp = new NiVertexColorProperty;
    pkVCProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkVCProp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkLight->AttachProperty(pkVCProp);

    NiMaterialProperty* pkMat = new NiMaterialProperty;
    pkMat->SetEmittance(NiColor(0.5f, 0.5f, 1.0f));
    pkLight->AttachProperty(pkMat);

    m_pkLightNode->AttachChild(pkLight);

    // Store shaders to prevent them being deleted when detached
    AttachShader(m_spPlane, ms_pcNormalMapShader);
    m_spNormalMapShader = m_spPlane->GetShader();
    AttachShader(m_spPlane, ms_pcBumpMappingShader);
    m_spBumpMappingShader = m_spPlane->GetShader();

}
//---------------------------------------------------------------------------
bool DotProduct3App::SetupShaderSystem()
{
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
        NiMessageBox("Failed to register shader libraries!", "ERROR");
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool DotProduct3App::RunShaderParsers()
{
#if !defined(NIMAIN_IMPORT)
    // This call doesn't HAVE to be surround by the NIMAIN_IMPORT check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterRunParserCallback(RunParser);
#endif //#if !defined(NIMAIN_IMPORT)

    char* pcDirectory;
#if defined(_DX8)
    pcDirectory = (char*)ConvertMediaFilename("DX8");
#elif defined(_DX9)
    pcDirectory = (char*)ConvertMediaFilename("DX9");
#elif defined(_XBOX)
    pcDirectory = (char*)ConvertMediaFilename("XBOX");
#endif

    unsigned int uiIndex = 0;
    char* pcLibName = ms_apcShaderParsers[0];
    while (strcmp(pcLibName, ""))
    {
        assert(pcLibName);

        unsigned int uiCount = NiShaderFactory::LoadAndRunParserLibrary(
            pcLibName, pcDirectory, true);

        char acTemp[256];
        sprintf(acTemp, "Parsed %d shaders from %s!\n", uiCount, pcLibName);
        NiOutputDebugString(acTemp);

        uiIndex++;
        pcLibName = ms_apcShaderParsers[uiIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool DotProduct3App::RegisterShaderLibraries()
{
#if !defined(NIMAIN_IMPORT)
    // This call doesn't HAVE to be surround by the NIMAIN_IMPORT check.
    // It just shows that a lib build requires this to be set!
    NiShaderFactory::RegisterClassCreationCallback(LibraryClassCreate);
#endif

    // Look for library and shader files in the same directory
    unsigned int uiCount = 1;
    char* apcDirectories[1];
#if defined(_DX8)
    apcDirectories[0] = (char*)ConvertMediaFilename("DX8");
#elif defined(_DX9)
    apcDirectories[0] = (char*)ConvertMediaFilename("DX9");
#elif defined(_XBOX)
    apcDirectories[0] = (char*)ConvertMediaFilename("XBOX");
#endif
    assert(apcDirectories[0]);

    char* pcProgDir = apcDirectories[0];
    NiShaderFactory::AddShaderProgramFileDirectory(pcProgDir);

    unsigned int uiIndex = 0;
    char* pcLibName = ms_apcShaderLibraries[0];
    while (strcmp(pcLibName, ""))
    {
        assert(pcLibName);

        if (!NiShaderFactory::LoadAndRegisterShaderLibrary(pcLibName, 
            uiCount, apcDirectories, true))
        {
            NiMessageBox("Failed to load shader library!", "ERROR");
            return false;
        }

        uiIndex++;
        pcLibName = ms_apcShaderLibraries[uiIndex];
    }

    return true;
}
//---------------------------------------------------------------------------
bool DotProduct3App::CleanupShaderLibraries()
{
    // Note that we don't have to do anything here. The scene will clean up
    // the shader instances, and the renderer shutdown code will take care
    // of the factory!
    return true;
}
//---------------------------------------------------------------------------
void DotProduct3App::AttachShader(NiGeometry* pkGeometry, const char* pcShader)
{
    NiShaderFactory::AttachShader(pkGeometry, pcShader, 0);

    m_bBumpMapping = (pcShader == ms_pcBumpMappingShader);
}
//---------------------------------------------------------------------------
bool DotProduct3App::LibraryClassCreate(const char* pcLibFile, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* pcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    // In DLL-based builds, these functions won't be defined!
#if !defined(NIMAIN_IMPORT)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "NSBShaderLib"))
    {
        // Create the D3DXEffect Shader Library...
        return NSBShaderLib_LoadShaderLibrary(pkRenderer, iDirectoryCount, 
            pcDirectories, bRecurseSubFolders, ppkLibrary);
    }
#if defined(_DX9)
    else if (strstr(acTemp, "NiD3DXEffectShaderLib"))
    {
        // Create the D3DXEffect Shader Library...
        return NiD3DXEffectShaderLib_LoadShaderLibrary(pkRenderer, 
            iDirectoryCount, pcDirectories, bRecurseSubFolders, ppkLibrary);
    }
#endif  //#if defined(_DX9)
#endif //#if !defined(NIMAIN_IMPORT)

    return false;
}
//---------------------------------------------------------------------------
unsigned int DotProduct3App::RunParser(const char* pcLibFile, 
    NiRenderer* pkRenderer, const char* pcDirectory, 
    bool bRecurseSubFolders)
{
    // In DLL-based builds, these functions won't be defined!
#if !defined(NIMAIN_IMPORT)
    char acTemp[_MAX_PATH];
    strcpy(acTemp, pcLibFile);
    if (strstr(acTemp, "NSFParserLib"))
    {
        // Run the NSF Parser...
        return NSFParserLib_RunShaderParser(pcDirectory, 
            bRecurseSubFolders);
    }
#endif //#if !defined(NIMAIN_IMPORT)

    return 0;
}
//---------------------------------------------------------------------------