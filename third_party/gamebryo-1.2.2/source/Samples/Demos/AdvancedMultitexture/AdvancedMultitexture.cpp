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
#include "AdvancedMultitexture.h"
#include "NiInputSystem.h"

#ifdef SHADOW
    #include "ShadowObject.h"
#endif

#if defined(WIN32)
const char* AdvancedMultitexture::ms_pFilename = 
    "HarleyTumblePartitioned.nif";
#else   //#if defined(WIN32)
const char* AdvancedMultitexture::ms_pFilename = "HarleyTumbleStrips.nif";
#endif  //#if defined(WIN32)

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new AdvancedMultitexture;    
}
//---------------------------------------------------------------------------
AdvancedMultitexture::AdvancedMultitexture()
: NiApplication("AdvancedMultitexture",640,480)
{
#ifdef SHADOW
    m_pShadow = 0;
#endif
    m_iClicks = 0;

    m_bZoomMode = false;
}
//---------------------------------------------------------------------------
bool AdvancedMultitexture::Initialize()
{
    if ( !CreateRenderer() )
        return false;

    if ( !CreateScene() )
        return false;

    if ( !CreateInputSystem() )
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
void AdvancedMultitexture::OnIdle()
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

#ifdef SHADOW
    if(m_pShadow)
    {
        bool bSpot = m_spSpot->GetSwitch();
        m_spSpot->SetSwitch(false);

        bool bFog = m_spFogMap->GetSwitch();
        m_spFogMap->SetSwitch(false);

        bool bEnv = m_spEnvMap->GetSwitch();
        m_spEnvMap->SetSwitch(false);

        bool bClouds = m_spClouds->GetSwitch();
        m_spClouds->SetSwitch(false);

        m_pShadow->ClickAndStuff(m_fAccumTime);

        m_spSpot->SetSwitch(bSpot);
        m_spFogMap->SetSwitch(bFog);
        m_spEnvMap->SetSwitch(bEnv);
        m_spClouds->SetSwitch(bClouds);
    }
#endif

    // Change the glow map image over time to make the glowing effect change
    // colors
    if(m_spTex && m_spTex->GetGlowMap() && m_spTex->GetGlowMap()->GetTexture())
        m_spTex->GetGlowMap()->SetTexture(
        m_spGlow[(int)(NiFmod(m_fAccumTime*2.0f, 4.4f))]);

    // Animate the dynamic effects
    UpdateDynamicMultitextureEffects();
    
    // Render
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER | NiRenderer::CLEAR_STENCIL);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();

    m_iClicks++;
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::Terminate()
{
#ifdef SHADOW
    if(m_pShadow)
        delete m_pShadow;
#endif

    m_spTex = 0;
    unsigned int i;
    for (i = 0; i < 5; i++)
        m_spGlow[i] = 0;
    m_spBump = 0;
    m_spGloss = 0;
    m_spDetail = 0;

    m_spClown = 0;

    m_spClouds = 0;
    m_spSpot = 0;
    m_spEnvMap = 0;
    m_spFogMap = 0;

    m_spCameraNode = 0;
    m_spCameraFollowNode = 0;

    NiApplication::Terminate();

#if !defined(PS2)
    // display frame rate
    char pStr[256];
    m_fFrameRate = m_iClicks/m_fAccumTime;
    sprintf(pStr,"%d Frames, %f Secs, %f FPS\n",
        m_iClicks, m_fAccumTime, m_fFrameRate);
#if (defined(WIN32) && !defined(_XBOX))
    NiMessageBox(pStr, "AdvancedMultitexture Stats");
#else
    NiOutputDebugString("AdvancedMultitexture Stats: ");
    NiOutputDebugString(pStr);
    NiOutputDebugString("\n");
#endif
#endif
}
//---------------------------------------------------------------------------
bool AdvancedMultitexture::CreateScene()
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

    // create a sequence of images to be used as the glow map animation
    m_spGlow[0] = NiSourceTexture::Create(ConvertMediaFilename("glow.bmp"));
    m_spGlow[1] = NiSourceTexture::Create(ConvertMediaFilename("glow2.bmp"));
    m_spGlow[2] = NiSourceTexture::Create(ConvertMediaFilename("glow3.bmp"));
    m_spGlow[3] = NiSourceTexture::Create(ConvertMediaFilename("glow4.bmp"));
    m_spGlow[4] = NiSourceTexture::Create(ConvertMediaFilename("glow5.bmp"));

    
#ifdef PS2
    m_spGloss = NiSourceTexture::Create(ConvertMediaFilename("gloss.tga"));
    NiDevImageConverter* pkDev = 
        (NiDevImageConverter*)NiImageConverter::GetImageConverter();
    NiPixelData* pkData = 
        pkDev->ReadImageFile(ConvertMediaFilename("detail.tga"), 0);
    if (pkDev->ScalePixelDataAlpha(pkData, 128.0f))
        m_spDetail = NiSourceTexture::Create(pkData);
    else   
        m_spDetail = 0;
#else
    m_spGloss = NiSourceTexture::Create(ConvertMediaFilename("gloss.bmp"));
    m_spDetail = NiSourceTexture::Create(ConvertMediaFilename("detail.bmp"));
#endif

    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::BUMPMAP;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
    m_spBump = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename("bump.tga"), kPrefs);

    m_spTex = new NiTexturingProperty(ConvertMediaFilename("base.bmp"));
    m_spTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spClown->AttachProperty(m_spTex);

    // Create a multitexture property and attach the first gloss map in the
    // series, the glow map, and the detail map
    m_spTex->SetGlossMap(new NiTexturingProperty::Map(m_spGloss, 0,
        NiTexturingProperty::WRAP_S_WRAP_T,
        NiTexturingProperty::FILTER_TRILERP));
    NiTexturingProperty::BumpMap* pkBumpMap = new NiTexturingProperty::
        BumpMap(0, 0, NiTexturingProperty::WRAP_S_WRAP_T, 
        NiTexturingProperty::FILTER_TRILERP);
    m_spTex->SetBumpMap(pkBumpMap);
    m_spTex->SetGlowMap(new NiTexturingProperty::Map(m_spGlow[0], 0));
    m_spTex->SetDetailMap(new NiTexturingProperty::Map(m_spDetail, 0, 
        NiTexturingProperty::WRAP_S_WRAP_T,
        NiTexturingProperty::FILTER_TRILERP));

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

    // Attempt to create a rendered shadow caster
#ifdef SHADOW
    m_pShadow = ShadowObject::Create(m_spRenderer, 7);

    // If the creation function succeded, then set the direction of the light
    // casting the shadow to be the direction of the vertex light that was
    // created above.  Then, set the character as the object casting the
    // shadow.  Finally, Attach the dynamic effect representing the shadow to
    // the room
    if(m_pShadow)
    {
        m_pShadow->SetLightDirection(lightDir); 

        m_pShadow->SetCaster(m_spClown);
        m_pShadow->GetShadowEffect()->AttachAffectedNode(spRoom);
    }
#endif

    // Create all of the other dynamic texturing effects
    CreateDynamicMultitextureEffects();

    // Reset the animations and set them to loop
    ResetAnimation(m_spScene);

    m_spCameraFollowNode = (NiNode*)(m_spClown->GetObjectByName("Bip01"));
    m_spCameraFollowNode->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
NiNodePtr AdvancedMultitexture::CreateRoom()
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
void AdvancedMultitexture::HandleKeyboard()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    if (!pkKeyboard)
        return;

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
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_MINUS))
    {
        float fBump = m_spTex->GetBumpMap()->GetBumpMat00() - 0.1f;
        m_spTex->GetBumpMap()->SetBumpMat00(fBump);
        m_spTex->GetBumpMap()->SetBumpMat11(fBump);
    }
    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_EQUALS))
    {
        float fBump = m_spTex->GetBumpMap()->GetBumpMat00() + 0.1f;
        m_spTex->GetBumpMap()->SetBumpMat00(fBump);
        m_spTex->GetBumpMap()->SetBumpMat11(fBump);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_B))
    {
        ToggleBump();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_C))
    {
        ToggleClouds();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
    {
        ToggleDetail();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_E))
    {
        ToggleEnv();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
    {
        ToggleFog();
    }

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_G))
    {
        ToggleGloss();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
    {
        ToggleSpot();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
    {
        ToggleShadow();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
    {
        ToggleGlow();
    }
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication();
    }


}
//---------------------------------------------------------------------------
void AdvancedMultitexture::HandleGamePad()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (!pkGamePad)
        return;

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
    {
        ToggleGlow();
    }

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
    {
        ToggleDetail();
    }

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LLEFT))
    {
        ToggleGloss();
    }

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LRIGHT))
    {
        ToggleEnv();
    }

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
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
        else
        {
            ToggleFog();
        }
    }


    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            ToggleBump();
        }
        else
        {
            ToggleShadow();
        }
    }


    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            float fBump = m_spTex->GetBumpMap()->GetBumpMat00() - 0.1f;
            m_spTex->GetBumpMap()->SetBumpMat00(fBump);
            m_spTex->GetBumpMap()->SetBumpMat11(fBump);
        }
        else
        {
            ToggleSpot();
        }
    }


    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            float fBump = m_spTex->GetBumpMap()->GetBumpMat00() + 0.1f;
            m_spTex->GetBumpMap()->SetBumpMat00(fBump);
            m_spTex->GetBumpMap()->SetBumpMat11(fBump);
        }
        else
        {
            ToggleClouds();
        }
    }


    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting AdvancedMultitexture Sample!\n");
        QuitApplication();
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::CreateDynamicMultitextureEffects()
{
    // Create the cloud map effect
    m_spClouds = new NiTextureEffect;
    
    NiPoint3 moonDir = NiPoint3(0.5f, -0.25f, -1.0f);
    moonDir.Unitize();
    NiMatrix3 cloudMat(NiMatrix3::ZERO);
    cloudMat.SetEntry( 0,0, 0.5f ); 
    cloudMat.SetEntry( 0,2, moonDir.x ); 
    cloudMat.SetEntry( 1,1, 0.5f ); 
    cloudMat.SetEntry( 1,2, moonDir.y );
    m_spClouds->SetModelProjectionMatrix(cloudMat);

    m_spClouds->SetModelProjectionTranslation(NiPoint3::ZERO);

    m_spClouds->SetScale(400.0f);

#ifdef PS2
    NiDevImageConverter* pkDev = 
        (NiDevImageConverter*)NiImageConverter::GetImageConverter();
    NiPixelData* pkData = 
        pkDev->ReadImageFile(ConvertMediaFilename("clouds.tga"), 0);
    NiTexture* pClouds; 
    if (pkDev->ScalePixelDataAlpha(pkData, 100.0f))
        pClouds = NiSourceTexture::Create(pkData);
    else   
        pClouds = 0;
    m_spClouds->SetEffectTexture(pClouds);
#else
    m_spClouds->SetEffectTexture(NiSourceTexture::Create(
        ConvertMediaFilename("clouds.bmp")));
#endif
    m_spClouds->SetTextureType(NiTextureEffect::PROJECTED_LIGHT);
    m_spClouds->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spClouds->SetTextureClamp(NiTexturingProperty::WRAP_S_WRAP_T);
    m_spClouds->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);
    m_spClouds->AttachAffectedNode(m_spScene);
    m_spClouds->SetSwitch(false);
    m_spClouds->Update(0.0f);

    m_spSpot = new NiTextureEffect;
    
    NiMatrix3 spotMat(NiMatrix3::ZERO);
    spotMat.SetEntry( 0,0, 1.0f );
    spotMat.SetEntry( 1,2, 1.0f );
    m_spSpot->SetModelProjectionMatrix(spotMat);

    m_spSpot->SetModelProjectionTranslation(NiPoint3::ZERO);
    
    m_spSpot->SetScale(100.0f);

#ifdef PS2
    pkData = pkDev->ReadImageFile(ConvertMediaFilename("spot.tga"), 0);
    pkData = pkDev->ConvertForPS2ThreePass(pkData, 216.0f);
    NiTexture* pSpot = NiSourceTexture::Create(pkData);
    m_spSpot->SetEffectTexture(pSpot);
#else
    m_spSpot->SetEffectTexture(NiSourceTexture::Create(
        ConvertMediaFilename("spot.bmp")));
#endif
    m_spSpot->SetTextureType(NiTextureEffect::PROJECTED_LIGHT);
    m_spSpot->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spSpot->SetTextureClamp(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spSpot->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);
    m_spSpot->SetTranslate(NiPoint3(0.0f,250.0f,0.0f));
    m_spSpot->AttachAffectedNode(m_spScene);
    m_spSpot->SetSwitch(false);
    m_spSpot->Update(0.0f);
    
    m_spEnvMap = new NiTextureEffect;
    m_spEnvMap->SetEffectTexture(NiSourceTexture::Create(
        ConvertMediaFilename("envmap.bmp")));
    m_spEnvMap->SetTextureType(NiTextureEffect::ENVIRONMENT_MAP);
    m_spEnvMap->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spEnvMap->SetTextureClamp(NiTexturingProperty::WRAP_S_WRAP_T);
    m_spEnvMap->SetTextureCoordGen(NiTextureEffect::SPHERE_MAP);
    m_spEnvMap->AttachAffectedNode(m_spClown);
    m_spEnvMap->SetSwitch(false);
    m_spEnvMap->Update(0.0f);
    
    m_spFogMap = new NiTextureEffect;

    NiMatrix3 fogMat(NiMatrix3::ZERO);
    fogMat.SetEntry( 0,0, 0.15f );
    fogMat.SetEntry( 1,1, 1.0f );
    m_spFogMap->SetModelProjectionMatrix(fogMat);

    m_spFogMap->SetModelProjectionTranslation(NiPoint3(0.0f, -0.25f, 0.0f));
    
    m_spFogMap->SetScale(20.0f);

    NiSourceTexture* pkFogTexture;
#ifdef PS2
    pkData = pkDev->ReadImageFile(ConvertMediaFilename("fog.tga"), 0);
    pkDev->ScalePixelDataAlpha(pkData, 128.0f);

    pkFogTexture = NiSourceTexture::Create(pkData);
#else
    pkFogTexture = NiSourceTexture::Create(ConvertMediaFilename("fog.tga"));
#endif

    m_spFogMap->SetEffectTexture(pkFogTexture);
    m_spFogMap->SetTextureType(NiTextureEffect::FOG_MAP);
    m_spFogMap->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spFogMap->SetTextureClamp(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spFogMap->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);
    m_spCameraNode->AttachChild(m_spFogMap);
    m_spFogMap->AttachAffectedNode(m_spScene);
    m_spFogMap->SetSwitch(false);
    m_spFogMap->Update(0.0f);
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::UpdateDynamicMultitextureEffects()
{
    // move the cloud layer over time in the horizontal plane
    // modulate the value that is used to translate the NiTextureEffect --
    // this is necessary to prevent texture coordinate overflow on PS2,
    // modulation amount chosen as texture size, but any value that
    // limits magnitude of generated texture coordinates would work
    float fWrap = NiFmod(m_fAccumTime, 64.0f);
    m_spClouds->SetTranslate(75.0f * fWrap, 50.0f * fWrap, 0.0f);
    m_spClouds->Update(0.0f);

    float fRadians = m_fAccumTime*NI_PI;

    // spin the spotlight over time by computing two rotation angles, and 
    // then creating a rotation matrix about two axes
    float fYAngle = NI_PI*0.25f*NiSin(fRadians);
    float fZAngle = NI_PI*0.125f*(NiSin(fRadians*0.5f) - 1.0f);

    NiMatrix3   rotY, rotZ, rot;

    rotY.MakeYRotation( fYAngle );
    rotZ.MakeZRotation( fZAngle );
    rot = rotY * rotZ;
    m_spSpot->SetRotate( rot );
    m_spSpot->Update(0.0f);

    // fade the fog effect in and out over time by scaling this entire effect
    // Increased uniform scale will tend to move the fog out further in 
    // distance while making the fog layer thicker.
    m_spFogMap->SetScale((float)NiSin(fRadians*0.4f)*10.0f+20.0f);
    m_spFogMap->Update(0.0f);
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ResetAnimation(NiObjectNET *pObject)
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
        NiNode *pNode = (NiNode*) pObject;
        unsigned int i;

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
void AdvancedMultitexture::RemoveLights(NiAVObject* pObj)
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
void AdvancedMultitexture::RotateModelXToVector(const NiPoint3& vec, 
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
void AdvancedMultitexture::ToggleBump()
{
    if (m_spTex && m_spTex->GetBumpMap())
    {
        if (m_spTex->GetBumpMap()->GetTexture())
        {
            m_spTex->GetBumpMap()->SetTexture(0);
            NiOutputDebugString("Disabled - BUMP\n");
        }
        else
        {
            m_spTex->GetBumpMap()->SetTexture(m_spBump);
            NiOutputDebugString("Enabled - BUMP\n");
        }
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleGlow()
{
    if (m_spTex && m_spTex->GetGlowMap())
    {
        if (m_spTex->GetGlowMap()->GetTexture())
        {
            m_spTex->GetGlowMap()->SetTexture(0);
            NiOutputDebugString("Disabled - GLOW\n");
        }
        else
        {
            m_spTex->GetGlowMap()->SetTexture(m_spGlow[0]);
            NiOutputDebugString("Enabled - GLOW\n");
        }
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleGloss()
{
    if (m_spTex && m_spTex->GetGlossMap())
    {
        if (m_spTex->GetGlossMap()->GetTexture())
        {
            m_spTex->GetGlossMap()->SetTexture(0);
            NiOutputDebugString("Disabled - GLOSS\n");
        }
        else
        {
            m_spTex->GetGlossMap()->SetTexture(m_spGloss);
            NiOutputDebugString("Enabled - GLOSS\n");
        }
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleDetail()
{
    if (m_spTex && m_spTex->GetDetailMap())
    {
        if (m_spTex->GetDetailMap()->GetTexture())
        {
            m_spTex->GetDetailMap()->SetTexture(0);
            NiOutputDebugString("Disabled - DETAIL\n");
        }
        else
        {
            m_spTex->GetDetailMap()->SetTexture(m_spDetail);
            NiOutputDebugString("Enabled  - DETAIL\n");
        }
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleSpot()
{
    if (m_spSpot)
    {
        m_spSpot->SetSwitch(!m_spSpot->GetSwitch());
        
        if (m_spSpot->GetSwitch())
            NiOutputDebugString("Enabled  - SPOT\n");
        else
            NiOutputDebugString("Disabled - SPOT\n");
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleClouds()
{
    if (m_spClouds)
    {
        m_spClouds->SetSwitch(!m_spClouds->GetSwitch());

        if (m_spClouds->GetSwitch())
            NiOutputDebugString("Enabled  - CLOUDS\n");
        else
            NiOutputDebugString("Disabled - CLOUDS\n");
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleFog()
{
    if (m_spFogMap)
    {
        m_spFogMap->SetSwitch(!m_spFogMap->GetSwitch());
        
        if (m_spFogMap->GetSwitch())
            NiOutputDebugString("Enabled  - FOG\n");
        else
            NiOutputDebugString("Disabled - FOG\n");
    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleEnv()
{
    if (m_spEnvMap)
    {
        m_spEnvMap->SetSwitch(!m_spEnvMap->GetSwitch());
        if (m_spEnvMap->GetSwitch())
        {
            NiOutputDebugString("Enabled  - ENVMAP\n");
        }
        else
        {
            NiOutputDebugString("Disabled - ENVMAP\n");
        }

    }
}
//---------------------------------------------------------------------------
void AdvancedMultitexture::ToggleShadow()
{
#ifdef SHADOW
    if (m_pShadow)
    {
        m_pShadow->GetShadowEffect()->
            SetSwitch(!m_pShadow->GetShadowEffect()->GetSwitch());
        
        if (m_pShadow->GetShadowEffect()->GetSwitch())
            NiOutputDebugString("Enabled  - SHADOW\n");
        else
            NiOutputDebugString("Disabled - SHADOW\n");
    }
#endif
}
//---------------------------------------------------------------------------
