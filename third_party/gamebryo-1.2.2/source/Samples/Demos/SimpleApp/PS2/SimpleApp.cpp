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

#include <eetypes.h>
#include <libpad.h>
#include <sifrpc.h>
#include <libgraph.h>
#include <NiPS2Renderer.h>
#include <NiMain.h>
#include <NiSystem.h>
#ifdef __MWERKS__
#include <mwutils.h>
#endif

u_long128 guPadDmaBuf[scePadDmaBufferMax] __attribute__((aligned(64)));

//---------------------------------------------------------------------------
int main()
{
#ifdef __MWERKS__
    //***** CodeWarrior initialization *****
    mwInit();
#endif

    sceSifInitRpc(0);

    while (!sceSifRebootIop("host:../../../../sdk/PS2/" IOP_IMAGE_FILE))
    {
    }

    while (!sceSifSyncIop())
    {
    }

    sceSifInitRpc(0);

    if (sceSifLoadModule("host:../../../../sdk/PS2/sio2man.irx", 0, NULL) < 0)
    {
        NiOutputDebugString("ERROR: Cannot load sio2man module.\n" );
    }

    if (sceSifLoadModule("host:../../../../sdk/PS2/padman.irx", 0, NULL ) < 0)
    {
        NiOutputDebugString("ERROR: Cannot load padman module.\n" );
    }

    if (scePadInit(0) != 1)
    {
        NiOutputDebugString("ERROR: scePadInit failed.\n" );
    }

    if (scePadPortOpen(0, 0, guPadDmaBuf) != 1)
    {
        NiOutputDebugString("ERROR: scePadPortOpen failed.\n");
    }

    //***** Gamebryo initialization *****

    NiInit();   

    // create a camera
    NiCameraPtr spCamera = new NiCamera;
    spCamera->SetTranslate(-60.0f, 0.0f, 0.0f);
    NiCamera::Frustum kFrustum(-0.25f, 0.25f, 0.1875f, -0.1875f,
        1.0f, 1000.0f);
    spCamera->SetViewFrustum(kFrustum);

    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    // create a renderer
    NiRendererPtr spRenderer = new NiPS2Renderer(640, 224, SCE_GS_PSMCT32,
        SCE_GS_PSMZ24, true, SCE_GS_NTSC, true, false, 1024, 128, 1, 0, NULL);

    spRenderer->SetBackgroundColor(NiColor(0.5f, 0.5f, 0.5f));

    // create a scene
    NiStream kStream;
    bool bLoaded = kStream.Load("../Data/Spitfire.nif");
    assert(bLoaded);
    NiNodePtr spScene = (NiNode*) kStream.GetObjectAt(0);
    assert(NiIsKindOf(NiNode, spScene));

    NiWireframePropertyPtr spWireframe = new NiWireframeProperty;
    spScene->AttachProperty(spWireframe);

    // connect the parts and do initial update
    spCamera->SetRenderer(spRenderer);
    spCamera->SetScene(spScene);
    spScene->Update(0.0f);
    spScene->UpdateProperties();
    spScene->UpdateEffects();
    spCamera->Update(0.0f);

    //***** application idle loop *****

    bool bDown = false;

    for (;;)
    {
        // Check gamepad
        unsigned char aucRdata[32];
        unsigned int uiPadData;

        if (scePadRead(0, 0, aucRdata) > 0)
        {
            uiPadData = 0xffff ^ ((aucRdata[2] << 8) | aucRdata[3]);

            if (uiPadData & SCE_PADRdown)
            {
                if (!bDown)
                {
                    spWireframe->SetWireframe(!spWireframe->GetWireframe());
                    bDown = true;
                }
            }
            else
            {
                bDown = false;
            }

            if (uiPadData & SCE_PADselect)
            {
                break;
            }
        }

        // Render
        spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
            NiRenderer::CLEAR_ZBUFFER);
        spCamera->Click();
        spCamera->SwapBuffers();
    }

    //***** Gamebryo termination *****
    spCamera->SetScene(0);
    spCamera->SetRenderer(0);
    spWireframe = 0;
    spScene = 0;
    spCamera = 0;
    spRenderer = 0;
    NiShutdown();

#ifdef __MWERKS__
    //***** CodeWarrior termination *****
    mwExit();
#endif

    return 0;
}
