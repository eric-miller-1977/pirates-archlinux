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


#include <windows.h>
#include <NiMain.h>

#include <NiDirectXVersion.h>

#if defined(_DX8)
#include <NiDX8Renderer.h>
#pragma comment(lib, "NiDX8Renderer.lib")
#else #if defined(_DX9)
#include <NiDX9Renderer.h>
#pragma comment(lib, "NiDX9Renderer.lib")
#endif

static NiWireframePropertyPtr gs_spWireframe;

//---------------------------------------------------------------------------
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
    switch (msg) 
    {
        case WM_CHAR:
        {
            switch ((unsigned char)wparam)
            {
            case 'w': // toggle wireframe mode
            case 'W':
                gs_spWireframe->SetWireframe(!gs_spWireframe->GetWireframe());
                break;

            case 'q': // terminate the application (ALT+F4 works also)
            case 'Q':
            case VK_ESCAPE:
                PostMessage(hWnd, WM_DESTROY, 0, 0);
                break;
            }
            break;
        }
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            break;
        }
    }

    return DefWindowProc(hWnd, msg, wparam, lparam);
}
//---------------------------------------------------------------------------
int WINAPI WinMain(HINSTANCE hI, HINSTANCE hPI, LPSTR cmdline, int iWinMode)
{
    //***** basic window setup *****
    static char lpszName[] = "Simple Application";

    // register the window class
    WNDCLASS wc;
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hI;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszMenuName  = 0;
    wc.lpszClassName = lpszName;
    RegisterClass(&wc);

    // create a window with client area 640x480
    RECT rect = {0, 0, 640, 480};
    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&rect, dwStyle, false);
    HWND hWnd = CreateWindow(lpszName, lpszName, dwStyle, 0, 0, 
        rect.right-rect.left, rect.bottom-rect.top, NULL, NULL, hI, NULL);

    ShowWindow(hWnd, iWinMode);
    UpdateWindow(hWnd);


    //***** Gamebryo initialization *****

    NiInit();

    // create a camera
    NiCameraPtr spCamera = new NiCamera;
    spCamera->SetTranslate(-60.0f, 0.0f, 0.0f);
    NiCamera::Frustum kFrustum(-0.25f, 0.25, 0.1875f, -0.1875f, 1.0f, 
        1000.0f);
    NiRect<float> kPort(0.0f, 1.0f, 1.0f, 0.0f);
    spCamera->SetViewFrustum(kFrustum);
    spCamera->SetViewPort(kPort);

    NiImageConverter::SetImageConverter(new NiDevImageConverter);

    // create a renderer
#if defined(_DX8)
    NiRendererPtr spRenderer = NiDX8Renderer::Create(0, 0,
        NiDX8Renderer::USE_16BITBUFFERS, hWnd, NULL);
#elif defined(_DX9)
    NiRendererPtr spRenderer = NiDX9Renderer::Create(0, 0,
        NiDX9Renderer::USE_16BITBUFFERS, hWnd, NULL);
#endif

    if (!spRenderer)
    {
        OutputDebugString("Direct3D renderer creation error: ");
        OutputDebugString(NiRenderer::GetLastErrorString());
        OutputDebugString("\n");
        NiShutdown();
        return -1;
    }
    else
    {
        spRenderer->SetBackgroundColor(NiColor(0.5f, 0.5f, 0.5f));

        // create a scene
        NiStream kStream;
        bool bLoaded = kStream.Load("../../Data/Spitfire.nif");
        assert(bLoaded);
        NiNodePtr spScene = NiDynamicCast(NiNode, kStream.GetObjectAt(0));
        assert(spScene);
        kStream.RemoveAllObjects();
        gs_spWireframe = new NiWireframeProperty;
        spScene->AttachProperty(gs_spWireframe);

        // connect the parts and do initial update
        spCamera->SetRenderer(spRenderer);
        spCamera->SetScene(spScene);
        spScene->Update(0.0f);
        spScene->UpdateProperties();
        spScene->UpdateEffects();
        spCamera->Update(0.0f);


        //***** application idle loop *****
        while (true)
        {
            // message pump
            MSG msg;
            if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_QUIT)
                    break;

                if (!TranslateAccelerator(hWnd, NULL, &msg))
                {
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
            }
            else
            {
                // idle loop, just do basic rendering
                spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
                    NiRenderer::CLEAR_ZBUFFER);
                spCamera->Click();
                spCamera->SwapBuffers();
            }
        }


        //***** Gamebryo termination *****
        spCamera->SetScene(0);
        spCamera->SetRenderer(0);
        gs_spWireframe = 0;
        spScene = 0;
        spCamera = 0;
        spRenderer = 0;
    }

    NiShutdown();

    return 0;
}
//---------------------------------------------------------------------------
