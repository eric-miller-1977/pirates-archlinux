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

#include <NiMain.h>
#include <NiAnimation.h>

#include "RenderedTexture.h"
#include "FlightController.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new RenderedTexture;
}
//---------------------------------------------------------------------------
RenderedTexture::RenderedTexture() : 
    NiApplication("Tutorial: Rendered Texture", 640, 480)
{
#if defined (WIN32) && !defined(_XBOX)
    SetMediaPath("../../../DATA/WIN32/");   
#elif defined(_XBOX)
    SetMediaPath("D:/DATA/WIN32/");
#elif defined(PS2)
    SetMediaPath("..\\..\\DATA\\PS2\\");
#endif
}
//---------------------------------------------------------------------------
void RenderedTexture::Terminate()
{
    NiApplication::Terminate();

    if (m_spExtraCamera)
        m_spExtraCamera->SetScene(0);    
}
//---------------------------------------------------------------------------
void RenderedTexture::OnIdle()
{
    NiApplication::OnIdle();

    // Framerate limited
    if (m_fAccumTime == m_fLastFrame)
    {
        m_spScene->Update(m_fAccumTime);

        // Render our screen texture
        m_spRenderer->SetRenderTarget(m_spTexture); 

        m_spExtraCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
            NiRenderer::CLEAR_ZBUFFER);
        m_spExtraCamera->Click();
        m_spRenderer->SwapBuffers();
        m_spRenderer->SetRenderTarget(NULL);
    }
}
//---------------------------------------------------------------------------
bool RenderedTexture::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool RenderedTexture::CreateScene()
{
    // Because our scene will have some billboards with alpha, we use 
    // a NiAlphaAccumulator in order that our alpha gets sorted and drawn
    // correctly.
    NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
    m_spRenderer->SetSorter(pkAccum);

    NiStream kStream;

    // Load in the scenegraph for our world...
    bool bSuccess = kStream.Load(
        NiApplication::ConvertMediaFilename("WORLD.NIF"));
    
    if (!bSuccess)
    {
        NiMessageBox("WORLD.NIF file could not be loaded!", "NIF Error");
        return false;
    }

    m_spScene = (NiNode*) kStream.GetObjectAt(0);
    assert(NiIsKindOf(NiNode, m_spScene));

    // We expect the world to have been exported with a camera, so we 
    // look for it here.
    if (!FindSceneCamera())
    {
        NiMessageBox("The NIF file has no camera!", "Camera Error");
        return false;
    }

    // The world is also expected to have a node named "AttachmentBox".
    // This is the location that we will attach the helicopter to.
    NiNode* pkAttachPt = (NiNode*) m_spScene->GetObjectByName(
        "AttachmentBox");
    assert(NiIsKindOf(NiNode, pkAttachPt));

    if (!pkAttachPt)
    {
        NiMessageBox("There needs to be an object in the WORLD.NIF named"
            " \"AttachmentBox\".", "NIF Error");
        return false;
    }

    // Now we load our object (helicopter) and attach it within the world.
    bSuccess = kStream.Load(
        NiApplication::ConvertMediaFilename("OBJECT.NIF"));
    
    if (!bSuccess)
    {
        NiMessageBox("OBJECT.NIF file cannot be loaded!", "NIF Error");
        return false;
    }

    NiNode* pkHeli = (NiNode*) kStream.GetObjectAt(0);
    assert(NiIsKindOf(NiNode, pkHeli));
    pkAttachPt->AttachChild(pkHeli);

    // Create a controller for our attachment point that will 
    // move the helicopter based on the gamepad
    FlightController* pkFlightController = new FlightController(35.0f);
    pkFlightController->SetTarget(pkAttachPt);
    pkFlightController->SetApplication(this);

    // Create a controller to focus the camera on the helicopter
    NiNode* pkControlled = (NiNode*)m_spScene->GetObjectByName("Controlled");
    NiLookAtInterpolator* pkLookAtInterpolator = new NiLookAtInterpolator(
        pkAttachPt, NiLookAtInterpolator::Z, false);
    NiTransformController* pkTransformController = new NiTransformController;
    pkTransformController->SetInterpolator(pkLookAtInterpolator);
    pkTransformController->SetTarget(pkControlled);
    pkTransformController->ResetTimeExtrema();

    // Set up our screen texture display
    CreateScreenTexture();

    // Set up our rendered texture display
    ReplaceDisplayTextureWithRenderedTexture();   

    // Find the helicopters attached camera and store it.
    m_spExtraCamera = FindCamera(pkHeli); 
    assert(m_spExtraCamera);

    // We want our helicam frustum to be a little greater.
    NiFrustum kFrustum = m_spExtraCamera->GetViewFrustum();
    kFrustum.m_fFar = 2000.0f;
    m_spExtraCamera->SetViewFrustum(kFrustum);

    // A node named "MainScene" is expected to live in the world. This
    // allows us to isolate the world from the remote control for 
    // rendering purposes.
    NiNode* pkMainScene = (NiNode*)(m_spScene->GetObjectByName("MainScene"));
    assert(pkMainScene);

    m_spExtraCamera->SetScene(pkMainScene);
    m_spExtraCamera->SetRenderer(m_spRenderer);

    return bSuccess;
}
//---------------------------------------------------------------------------
bool RenderedTexture::FindSceneCamera()
{
    if (m_spScene)
    {
        m_spCamera = FindCamera(m_spScene);
        if (m_spCamera)
            m_spCamera->SetRenderer(m_spRenderer);
    }

    return (m_spCamera != NULL);
}
//---------------------------------------------------------------------------
NiCamera* RenderedTexture::FindCamera(NiAVObject* pkObject)
{
    if (NiIsKindOf(NiCamera, pkObject))
    {
        return (NiCamera*) pkObject;
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiCamera* pkFoundCamera = FindCamera(pkNode->GetAt(ui));
            if (pkFoundCamera)
                return pkFoundCamera;
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
void RenderedTexture::CreateScreenTexture()
{
    // Here, we create a screen texture for our application.
    // For our screen texture, we use a nifty NDL logo,
    // so it should look really cool!
    NiSourceTexture* pkTexture = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename("NDL.TGA"));

    NiScreenTexture* pkScreenTexture = new NiScreenTexture(pkTexture);
    pkScreenTexture->AddNewScreenRect(32, 32,
        pkTexture->GetWidth(), pkTexture->GetHeight(), 0, 0);

    m_spScreenSpaceCamera->AttachScreenTexture(pkScreenTexture);
}
//---------------------------------------------------------------------------
void RenderedTexture::ReplaceDisplayTextureWithRenderedTexture()
{
    NiAVObject* pkObject = m_spScene->GetObjectByName("DisplayScreen");
    assert(pkObject);

    NiTexturingProperty* pkTexturing = 
        (NiTexturingProperty*)pkObject->GetProperty(NiProperty::TEXTURING);
    assert(pkTexturing);

    m_spTexture = NiRenderedTexture::Create(256,256, m_spRenderer);
    
    pkTexturing->SetBaseTexture(m_spTexture);
}
//---------------------------------------------------------------------------
